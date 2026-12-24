# QuantumBeam — Zero-Storage Encrypted Live File Transfer

**A [`btctrl-labs`](https://github.com/btctrl) Open-Source Showcase Project** • Live Service: **[https://quantumbeam.me](https://quantumbeam.me)**

**QuantumBeam** is a standalone, single-binary C++20 zero-storage blind relay and browser-based encrypted live file streaming engine. Unlike cloud file-sharing services, QuantumBeam **never writes payload data to disk** and **never holds full files in server memory**. Sender and receiver are bridged through a volatile RAM pipe while end-to-end encryption runs 100% locally inside the browser.

---

## Standalone Downloads (Zero Installation)

Download the pre-compiled single-file executables directly from **[GitHub Releases](https://github.com/btctrl/QuantumBeam/releases)**:

| Platform | Binary | Dependencies |
| :--- | :--- | :--- |
| **Windows (x64)** | `QuantumBeam-win-x64.exe` | None (Static C++20 binary with embedded Web UI) |
| **Linux (x64)** | `QuantumBeam-linux-x64` | None (Static C++20 binary with embedded Web UI) |

---

## Quick Start & CLI Options

Run your own private local beam server or public community blind-relay with a single command:

```bash
./QuantumBeam-linux-x64 --bind 0.0.0.0 --port 19948 --public-url https://example.com
```

| Flag | Default | Description |
| :--- | :--- | :--- |
| `-b, --bind <IP>` | `127.0.0.1` | Interface IP to bind (use `0.0.0.0` for LAN/WAN) |
| `-p, --port <PORT>` | `19948` | HTTP port for the embedded Web UI & relay API |
| `--public-url <URL>` | *(empty)* | Public URL announced to the relay mesh |

---

## Cryptographic Security Model

* **Client-Side Key Derivation:** Your 6-digit Beam Code is processed strictly inside the browser via **PBKDF2-HMAC-SHA512 (250,000 iterations)** to derive a public 96-bit routing `Pipe-ID` and a strictly private **256-bit AES-GCM** encryption key.
* **Authenticated Chunk Encryption:** File metadata and every 1 MB stream chunk are encrypted with a unique 96-bit random IV before leaving your device.
* **Volatile RAM-Only Transit:** Relay nodes forward encrypted chunks through a bounded in-memory queue (32 chunks max with condition-variable backpressure) and wipe them immediately upon delivery.

---

## Build from Source

```bash
# Linux
g++ -std=c++20 -O3 -static main.cpp -o QuantumBeam-linux-x64 -lpthread

# Windows (MinGW-w64)
g++ -std=c++20 -O3 -static main.cpp -o QuantumBeam-win-x64.exe -lws2_32
```

---

## License & Security
Released under the **MIT License** by **[btctrl-labs](https://github.com/btctrl)** (Switzerland). See [`SECURITY.md`](SECURITY.md) for responsible disclosure.
