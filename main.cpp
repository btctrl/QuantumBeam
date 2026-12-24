#ifdef _WIN32
#define _WIN32_WINNT 0x0A00
#endif

#include "httplib.h"
#include "embedded_web.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <deque>
#include <string>
#include <unordered_map>
#include <set>
#include <mutex>
#include <condition_variable>
#include <thread>
#include <chrono>
#include <ctime>
#include <random>
#include <csignal>

constexpr uint16_t DEFAULT_BEAM_PORT = 19948;
constexpr size_t MAX_PIPE_BUFFER_CHUNKS = 32; // Max ~2 MB Durchlauf-Puffer pro aktivem Stream (Zero-Storage!)

struct LivePipe {
    std::string id;
    std::string encMeta;
    std::string kemPublicKey;   // 1.184 Bytes ML-KEM-768 Public Key vom Empfänger
    std::string kemCiphertext;  // 1.088 Bytes ML-KEM-768 Ciphertext vom Sender
    std::deque<std::string> queue;
    bool receiverConnected = false;
    bool finished = false;
    bool aborted = false;
    uint64_t lastActivity;
    std::mutex mtx;
    std::condition_variable cv;
};

struct RelayState {
    std::mutex mtx;
    std::unordered_map<std::string, std::shared_ptr<LivePipe>> pipes;
    std::set<std::string> knownRelays;
    std::string publicUrl;
    uint64_t totalStreams = 0;
    uint64_t completedStreams = 0;
    uint64_t totalBytesRelayed = 0;
    uint64_t pageViews = 0;
    uint64_t startedAt = static_cast<uint64_t>(std::time(nullptr));
} state;

void saveStats() {
    std::ofstream out("stats.dat", std::ios::trunc);
    if (out) out << state.totalStreams << " " << state.completedStreams << " " << state.totalBytesRelayed << " " << state.pageViews << "\n";
}

void loadStatsFile() {
    std::ifstream in("stats.dat");
    if (in) in >> state.totalStreams >> state.completedStreams >> state.totalBytesRelayed >> state.pageViews;
}

std::string randomId(size_t len = 12) {
    static const char chars[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<size_t> dist(0, sizeof(chars) - 2);
    std::string out;
    for (size_t i = 0; i < len; ++i) out += chars[dist(gen)];
    return out;
}

void cleanupWorker() {
    while (true) {
        std::this_thread::sleep_for(std::chrono::seconds(15));
        uint64_t now = static_cast<uint64_t>(std::time(nullptr));
        std::lock_guard<std::mutex> lock(state.mtx);
        for (auto it = state.pipes.begin(); it != state.pipes.end();) {
            std::lock_guard<std::mutex> pLock(it->second->mtx);
            if (now - it->second->lastActivity > 300 || it->second->finished || it->second->aborted) {
                it = state.pipes.erase(it);
            } else {
                ++it;
            }
        }
    }
}

int main(int argc, char* argv[]) {
    uint16_t port = DEFAULT_BEAM_PORT;
    std::string bindHost = "127.0.0.1";

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "-b" || arg == "--bind") { if (i + 1 < argc) bindHost = argv[++i]; }
        else if (arg == "-p" || arg == "--port") { if (i + 1 < argc) port = static_cast<uint16_t>(std::stoi(argv[++i])); }
        else if (arg == "--public-url") { if (i + 1 < argc) state.publicUrl = argv[++i]; }
        else if (arg == "--peer") { if (i + 1 < argc) state.knownRelays.insert(argv[++i]); }
    }

    if (!state.publicUrl.empty()) state.knownRelays.insert(state.publicUrl);
    loadStatsFile();
    std::thread(cleanupWorker).detach();

    httplib::Server svr;

    svr.Get("/api/status", [](const httplib::Request&, httplib::Response& res) {
        std::lock_guard<std::mutex> lock(state.mtx);
        uint64_t up = static_cast<uint64_t>(std::time(nullptr)) - state.startedAt;
        res.set_content("{\"service\":\"QuantumBeam Zero-Storage Live Pipe\",\"activePipes\":" + std::to_string(state.pipes.size()) +
                        ",\"totalStreams\":" + std::to_string(state.totalStreams) +
                        ",\"completedStreams\":" + std::to_string(state.completedStreams) +
                        ",\"totalBytesRelayed\":" + std::to_string(state.totalBytesRelayed) +
                        ",\"pageViews\":" + std::to_string(state.pageViews) +
                        ",\"uptimeSeconds\":" + std::to_string(up) + "}", "application/json");
    });

    // 1. Sender registriert einen neuen Live-Tunnel (0 Bytes hochgeladen!)
    svr.Post("/api/pipe/create", [](const httplib::Request& req, httplib::Response& res) {
        auto pipe = std::make_shared<LivePipe>();
        pipe->id = (req.has_param("customId") && req.get_param_value("customId").size() == 24) ? req.get_param_value("customId") : randomId(12);
        pipe->encMeta = req.has_header("X-Enc-Meta") ? req.get_header_value("X-Enc-Meta") : "";
        pipe->lastActivity = static_cast<uint64_t>(std::time(nullptr));

        {
            std::lock_guard<std::mutex> lock(state.mtx);
            state.pipes[pipe->id] = pipe;
            state.totalStreams++;
        }
        std::cout << "[PIPE] Created zero-storage stream #" << pipe->id << "\n";
        res.set_content("{\"id\":\"" + pipe->id + "\"}", "application/json");
    });

    // 2. Sender fragt ab, ob der Empfänger den QR-Code geöffnet hat
    svr.Get(R"(/api/pipe/wait/([A-Za-z0-9]+))", [](const httplib::Request& req, httplib::Response& res) {
        std::shared_ptr<LivePipe> pipe;
        {
            std::lock_guard<std::mutex> lock(state.mtx);
            auto it = state.pipes.find(req.matches[1]);
            if (it == state.pipes.end()) { res.status = 404; return; }
            pipe = it->second;
        }
        std::unique_lock<std::mutex> pLock(pipe->mtx);
        pipe->lastActivity = static_cast<uint64_t>(std::time(nullptr));
        pipe->cv.wait_for(pLock, std::chrono::seconds(15), [&]() { return pipe->receiverConnected || pipe->aborted; });
        res.set_content(std::string("{\"ready\":") + (pipe->receiverConnected ? "true" : "false") + "}", "application/json");
    });

    // 3. Sender schiebt einen verschlüsselten Chunk in den Durchlauf-Puffer (wird sofort weitergeleitet!)
    svr.Post(R"(/api/pipe/push/([A-Za-z0-9]+))", [](const httplib::Request& req, httplib::Response& res) {
        std::shared_ptr<LivePipe> pipe;
        {
            std::lock_guard<std::mutex> lock(state.mtx);
            auto it = state.pipes.find(req.matches[1]);
            if (it == state.pipes.end()) { res.status = 404; return; }
            pipe = it->second;
        }
        std::unique_lock<std::mutex> pLock(pipe->mtx);
        pipe->lastActivity = static_cast<uint64_t>(std::time(nullptr));
        // Backpressure: Wartet, falls Empfänger langsamer liest als Sender hochlädt (hält RAM < 2 MB!)
        pipe->cv.wait_for(pLock, std::chrono::seconds(30), [&]() { return pipe->queue.size() < MAX_PIPE_BUFFER_CHUNKS || pipe->aborted; });
        if (pipe->aborted) { res.status = 410; return; }

        if (req.has_header("X-EOF")) {
            pipe->finished = true;
            std::lock_guard<std::mutex> sLock(state.mtx);
            state.completedStreams++;
            saveStats();
        } else {
            pipe->queue.push_back(req.body);
            std::lock_guard<std::mutex> sLock(state.mtx);
            state.totalBytesRelayed += req.body.size();
        }
        pipe->cv.notify_all();
        res.set_content("{\"ok\":true}", "application/json");
    });

    // 4. Empfänger verbindet sich & zieht Chunks live aus der Pipe
    svr.Get(R"(/api/pipe/pull/([A-Za-z0-9]+))", [](const httplib::Request& req, httplib::Response& res) {
        std::shared_ptr<LivePipe> pipe;
        {
            std::lock_guard<std::mutex> lock(state.mtx);
            auto it = state.pipes.find(req.matches[1]);
            if (it == state.pipes.end()) { res.status = 404; return; }
            pipe = it->second;
        }
        std::unique_lock<std::mutex> pLock(pipe->mtx);
        pipe->receiverConnected = true;
        pipe->lastActivity = static_cast<uint64_t>(std::time(nullptr));
        pipe->cv.notify_all();

        res.set_header("X-Enc-Meta", pipe->encMeta);
        pipe->cv.wait_for(pLock, std::chrono::seconds(20), [&]() { return !pipe->queue.empty() || pipe->finished || pipe->aborted; });

        if (!pipe->queue.empty()) {
            std::string chunk = std::move(pipe->queue.front());
            pipe->queue.pop_front();
            pipe->cv.notify_all();
            res.set_content(chunk, "application/octet-stream");
        } else if (pipe->finished) {
            res.set_header("X-EOF", "1");
            res.set_content("", "application/octet-stream");
        } else {
            res.status = 204; // No Content (Heartbeat, Empfänger pollt direkt weiter)
        }
    });

        // Empfänger hinterlegt ML-KEM-768 Public Key (oder Sender fragt ihn ab)
    svr.Post(R"(/api/pipe/kem_pub/([A-Za-z0-9]+))", [](const httplib::Request& req, httplib::Response& res) {
        std::shared_ptr<LivePipe> pipe;
        { std::lock_guard<std::mutex> lock(state.mtx); auto it = state.pipes.find(req.matches[1]); if (it == state.pipes.end()) { res.status = 404; return; } pipe = it->second; }
        std::lock_guard<std::mutex> pLock(pipe->mtx);
        pipe->kemPublicKey = req.body;
        pipe->receiverConnected = true;
        pipe->lastActivity = static_cast<uint64_t>(std::time(nullptr));
        pipe->cv.notify_all();
        res.set_content("{\"ok\":true}", "application/json");
    });

    svr.Get(R"(/api/pipe/kem_pub/([A-Za-z0-9]+))", [](const httplib::Request& req, httplib::Response& res) {
        std::shared_ptr<LivePipe> pipe;
        { std::lock_guard<std::mutex> lock(state.mtx); auto it = state.pipes.find(req.matches[1]); if (it == state.pipes.end()) { res.status = 404; return; } pipe = it->second; }
        std::unique_lock<std::mutex> pLock(pipe->mtx);
        pipe->cv.wait_for(pLock, std::chrono::seconds(15), [&]() { return !pipe->kemPublicKey.empty() || pipe->aborted; });
        if (pipe->kemPublicKey.empty()) { res.status = 204; return; }
        res.set_content(pipe->kemPublicKey, "application/octet-stream");
    });

    // Sender hinterlegt ML-KEM-768 Ciphertext + verschlüsselte Metadaten
    svr.Post(R"(/api/pipe/kem_ct/([A-Za-z0-9]+))", [](const httplib::Request& req, httplib::Response& res) {
        std::shared_ptr<LivePipe> pipe;
        { std::lock_guard<std::mutex> lock(state.mtx); auto it = state.pipes.find(req.matches[1]); if (it == state.pipes.end()) { res.status = 404; return; } pipe = it->second; }
        std::lock_guard<std::mutex> pLock(pipe->mtx);
        pipe->kemCiphertext = req.body;
        if (req.has_header("X-Enc-Meta")) pipe->encMeta = req.get_header_value("X-Enc-Meta");
        pipe->lastActivity = static_cast<uint64_t>(std::time(nullptr));
        pipe->cv.notify_all();
        res.set_content("{\"ok\":true}", "application/json");
    });

    svr.Get(R"(/api/pipe/kem_ct/([A-Za-z0-9]+))", [](const httplib::Request& req, httplib::Response& res) {
        std::shared_ptr<LivePipe> pipe;
        { std::lock_guard<std::mutex> lock(state.mtx); auto it = state.pipes.find(req.matches[1]); if (it == state.pipes.end()) { res.status = 404; return; } pipe = it->second; }
        std::unique_lock<std::mutex> pLock(pipe->mtx);
        pipe->cv.wait_for(pLock, std::chrono::seconds(15), [&]() { return !pipe->kemCiphertext.empty() || pipe->aborted; });
        if (pipe->kemCiphertext.empty()) { res.status = 204; return; }
        res.set_header("X-Enc-Meta", pipe->encMeta);
        res.set_content(pipe->kemCiphertext, "application/octet-stream");
    });

        // 5. Abbruch-Endpunkt: Löscht die Pipe sofort aus dem RAM & benachrichtigt beide Seiten
    svr.Post(R"(/api/pipe/abort/([A-Za-z0-9]+))", [](const httplib::Request& req, httplib::Response& res) {
        std::shared_ptr<LivePipe> pipe;
        {
            std::lock_guard<std::mutex> lock(state.mtx);
            auto it = state.pipes.find(req.matches[1]);
            if (it == state.pipes.end()) { res.status = 404; return; }
            pipe = it->second;
            state.pipes.erase(it);
        }
        {
            std::lock_guard<std::mutex> pLock(pipe->mtx);
            pipe->aborted = true;
            pipe->queue.clear();
            pipe->cv.notify_all();
        }
        std::cout << "[ABORT] Pipe wiped from RAM: " << req.matches[1] << "\n";
        res.set_content("{\"ok\":true}", "application/json");
    });

            auto serveFavicon = [](const httplib::Request&, httplib::Response& res) {
        res.set_header("Cache-Control", "public, max-age=3600");
        res.set_content(R"(<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 64 64"><rect width="64" height="64" rx="16" fill="#18181b"/><path d="M36 6L12 36h18l-4 22 26-30H34z" fill="#facc15"/></svg>)", "image/svg+xml");
    };
    svr.Get("/favicon.svg", serveFavicon);
    svr.Get("/favicon.ico", serveFavicon);

    svr.Get("/", [](const httplib::Request&, httplib::Response& res) {
        { std::lock_guard<std::mutex> lock(state.mtx); state.pageViews++; if (state.pageViews % 5 == 0) saveStats(); }
        std::ifstream f("./web/index.html");
        if (f) {
            std::string liveHtml((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
            res.set_content(liveHtml, "text/html");
        } else {
            res.set_content(EMBEDDED_INDEX_HTML, "text/html");
        }
    });
    std::signal(SIGINT, [](int) { std::exit(0); });
    std::signal(SIGTERM, [](int) { std::exit(0); });

    std::cout << "[HTTP] QuantumBeam Zero-Storage Live Pipe listening on http://" << bindHost << ":" << port << "\n";
    svr.listen(bindHost, port);
    return 0;
}






