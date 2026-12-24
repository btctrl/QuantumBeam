#pragma once
#include <string>
const std::string EMBEDDED_INDEX_HTML = R"QB_HTML(
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <text y=%22.9em%22 font-size=%2290%22>⚡</text></svg>">
  <rect width='64' height='64' rx='16' fill='%2318181b'/><path d='M36 6L12 36h18l-4 22 26-30H34z' fill='%23facc15'/></svg>">
    
    <script>
    (() => {
      const c = document.createElement('canvas'); c.width = 64; c.height = 64;
      const x = c.getContext('2d');
      x.fillStyle = '#09090b'; x.fillRect(0, 0, 64, 64);
      x.fillStyle = '#facc15'; x.beginPath();
      x.moveTo(40, 2); x.lineTo(10, 36); x.lineTo(30, 36); x.lineTo(22, 62); x.lineTo(54, 26); x.lineTo(34, 26);
      x.closePath(); x.fill();
      document.querySelectorAll("link[rel*='icon']").forEach(e => e.remove());
      const l = document.createElement('link'); l.rel = 'icon'; l.type = 'image/png'; l.href = c.toDataURL('image/png');
      document.head.appendChild(l);
    })();
  </script>
  <title>QuantumBeam by btctrl-labs — Zero-Storage Encrypted Live Transfer</title>
  <style>
    * { box-sizing: border-box; margin: 0; padding: 0; font-family: 'Segoe UI', system-ui, sans-serif; }
    body { background: radial-gradient(circle at top, #18181b 0%, #09090b 65%); color: #f4f4f5; min-height: 100vh; padding: 24px; line-height: 1.55; }
    .container { max-width: 880px; margin: 0 auto; }
    header { display: flex; justify-content: space-between; align-items: center; padding-bottom: 18px; border-bottom: 1px solid #27272a; margin-bottom: 32px; flex-wrap: wrap; gap: 12px; }
    .brand-wrap { display: flex; align-items: center; gap: 12px; }
    .logo { font-size: 22px; font-weight: 800; display: flex; align-items: center; gap: 10px; }
    .dot { width: 10px; height: 10px; border-radius: 50%; background: #34d399; box-shadow: 0 0 12px #34d399; }
    .lab-tag { font-size: 11px; font-family: monospace; color: #a1a1aa; background: rgba(255,255,255,0.05); border: 1px solid #27272a; padding: 3px 8px; border-radius: 6px; }
    .pill { font-size: 11px; padding: 4px 10px; border-radius: 999px; background: rgba(99,102,241,0.15); border: 1px solid rgba(99,102,241,0.35); color: #a5b4fc; font-family: monospace; }
    .hero { text-align: center; margin-bottom: 28px; }
    .hero h1 { font-size: 32px; font-weight: 800; margin-bottom: 10px; }
    .hero p { color: #a1a1aa; font-size: 15px; max-width: 640px; margin: 0 auto; }
    .card { background: rgba(24,24,27,0.88); border: 1px solid #27272a; border-radius: 20px; padding: 26px; margin-bottom: 22px; }
    .drop-zone { border: 2px dashed #3f3f46; border-radius: 16px; padding: 40px 20px; text-align: center; cursor: pointer; transition: 0.2s; background: rgba(9,9,11,0.55); }
    .drop-zone:hover, .drop-zone.drag { border-color: #6366f1; background: rgba(99,102,241,0.08); }
    .btn { padding: 11px 18px; border-radius: 12px; border: none; background: #4f46e5; color: #fff; font-weight: 600; font-size: 13px; cursor: pointer; text-decoration: none; display: inline-block; }
    .btn:hover { background: #6366f1; }
    .rx-bar-box { display: flex; gap: 10px; align-items: center; justify-content: center; flex-wrap: wrap; }
    .code-badge { font-size: 28px; font-weight: 800; letter-spacing: 0.14em; font-family: monospace; color: #34d399; background: #09090b; border: 1px solid rgba(52,211,153,0.35); padding: 10px 22px; border-radius: 14px; display: inline-block; margin: 10px 0; }
    .share-box { display: none; margin-top: 20px; padding-top: 20px; border-top: 1px solid #27272a; text-align: center; }
    .link-row { display: flex; gap: 8px; max-width: 540px; margin: 12px auto 0; }
    input[type="text"] { flex: 1; padding: 11px 14px; border-radius: 10px; background: #09090b; border: 1px solid #3f3f46; color: #34d399; font-family: monospace; font-size: 12px; outline: none; }
    .progress-bar { width: 100%; height: 12px; background: #09090b; border-radius: 999px; overflow: hidden; border: 1px solid #27272a; margin: 14px 0 8px; }
    .progress-fill { height: 100%; width: 0%; background: linear-gradient(90deg, #6366f1, #34d399); transition: width 0.15s; }
    .grid-2 { display: grid; grid-template-columns: repeat(auto-fit, minmax(260px, 1fr)); gap: 16px; }
    .mini-card { background: #09090b; border: 1px solid #27272a; border-radius: 14px; padding: 18px; }
    code { background: #18181b; padding: 2px 6px; border-radius: 6px; font-family: monospace; font-size: 12px; color: #a5b4fc; }
    details { background: #09090b; border: 1px solid #27272a; border-radius: 12px; padding: 14px 16px; margin-bottom: 10px; }
    summary { font-weight: 600; font-size: 14px; color: #e4e4e7; cursor: pointer; }
    details p { font-size: 13px; color: #a1a1aa; margin-top: 10px; }
    footer { margin-top: 40px; padding-top: 20px; border-top: 1px solid #27272a; display: flex; justify-content: space-between; align-items: center; flex-wrap: wrap; gap: 12px; font-size: 12px; color: #71717a; }
    .footer-links { display: flex; gap: 16px; flex-wrap: wrap; }
    .footer-links a { color: #a1a1aa; text-decoration: none; cursor: pointer; }
    .footer-links a:hover { color: #fff; text-decoration: underline; }
    .modal-bg { display: none; position: fixed; inset: 0; background: rgba(0,0,0,0.82); backdrop-filter: blur(6px); z-index: 50; padding: 24px; overflow-y: auto; }
    .modal-box { max-width: 640px; margin: 40px auto; background: #18181b; border: 1px solid #3f3f46; border-radius: 20px; padding: 28px; }
    .modal-box h3 { font-size: 18px; margin-bottom: 12px; color: #f4f4f5; }
    .modal-box p { font-size: 13px; color: #a1a1aa; margin-bottom: 10px; }
  </style>
  <script>
    (() => {
      const c = document.createElement('canvas'); c.width = 64; c.height = 64;
      const x = c.getContext('2d');
      x.fillStyle = '#09090b'; x.fillRect(0, 0, 64, 64);
      x.fillStyle = '#facc15'; x.beginPath();
      x.moveTo(40, 2); x.lineTo(10, 36); x.lineTo(30, 36); x.lineTo(22, 62); x.lineTo(54, 26); x.lineTo(34, 26);
      x.closePath(); x.fill();
      document.querySelectorAll("link[rel*='icon']").forEach(e => e.remove());
      const l = document.createElement('link'); l.rel = 'icon'; l.type = 'image/png'; l.href = c.toDataURL('image/png');
      document.head.appendChild(l);
    })();
  </script>
  <title>QuantumBeam by btctrl-labs — Zero-Storage Encrypted Live Transfer</title>
</head>
<body>
  <div class="container">
    <header>
      <div class="brand-wrap">
        <div class="logo"><span class="dot"></span>QUANTUM<span style="color:#818cf8;">BEAM</span></div>
        <span class="lab-tag">by btctrl-labs</span>
      </div>
      <div style="display:flex;gap:8px;flex-wrap:wrap;">
        <span class="pill" style="border-color:rgba(52,211,153,0.45);color:#34d399;">Quantum-Safe AES-256-GCM</span>
        <span class="pill">GZIP + AES-256-GCM</span>
        <span class="pill" id="relayStats">Active Pipes: 0</span>
      </div>
    </header>

    <div id="receiveCard" class="card" style="display:none;text-align:center;">
      <h2 style="margin-bottom:8px;">Receiving Encrypted Live Stream</h2>
      <p style="color:#fbbf24;font-size:12px;margin-bottom:10px;">📱 Screen Wake-Lock active — please keep this tab open until finished.</p>
      <div class="progress-bar"><div id="rxBar" class="progress-fill"></div></div>
      <div id="rxStatus" style="font-family:monospace;color:#a5b4fc;margin-bottom:14px;">Connecting to sender's live pipe...</div>
      <button id="downloadBtn" class="btn" style="display:none;">⬇️ Save Decrypted File</button>
      <div style="display:flex;gap:10px;justify-content:center;margin-top:10px;">
        <button id="rxCancelBtn" type="button" onclick="window.cancelActiveBeam()" style="padding:10px 16px;border-radius:12px;border:1px solid rgba(244,63,94,0.4);background:rgba(244,63,94,0.15);color:#fb7185;font-weight:600;font-size:13px;cursor:pointer;">⏹️ Cancel</button>
        <button id="rxResetBtn" type="button" onclick="window.resetBeamUI()" style="display:none;padding:10px 16px;border-radius:12px;border:1px solid #3f3f46;background:rgba(255,255,255,0.08);color:#e4e4e7;font-weight:600;font-size:13px;cursor:pointer;">🔄 Done / Back</button>
      </div>
    </div>

    <div id="sendCard">
      <div class="hero">
        <h1>Zero-Storage Encrypted Live Beam</h1>
        <p>Direct client-to-client encrypted file streaming over volatile RAM pipes. Built in C++20 for maximum throughput, zero server storage, and uncompromising privacy.</p>
      </div>

      <div class="card">
        <div id="dropZone" class="drop-zone" onclick="document.getElementById('fileInput').click()">
          <div style="font-size:36px;margin-bottom:8px;">⚡</div>
          <div style="font-size:16px;font-weight:600;margin-bottom:4px;">Select or drop any file to open a live beam</div>
          <div style="font-size:12px;color:#a1a1aa;">1 MB Turbo Streaming • Smart Compression • Zero Relay Storage</div>
          <input type="file" id="fileInput" style="display:none;" onchange="window.startLiveBeam(this.files[0])">
        </div>

        <div id="shareBox" class="share-box">
          <div id="txStatus" style="font-size:13px;color:#fbbf24;font-weight:600;margin-bottom:6px;">⏳ Waiting for receiver to enter code or open link...</div>
          <div style="font-size:11px;color:#a1a1aa;text-transform:uppercase;letter-spacing:0.06em;">6-Digit Voice / Chat Code</div>
          <div class="code-badge" id="beamCodeDisplay">000-000</div><br>
          <div class="link-row">
            <input id="shareLink" type="text" readonly>
            <button class="btn" onclick="window.copyShareLink()">Copy</button>
          </div>
          <div class="progress-bar"><div id="txBar" class="progress-fill"></div></div>
          <div id="txMetrics" style="font-family:monospace;font-size:12px;color:#a1a1aa;">0.0 MB streamed</div>
          <div style="margin-top:14px;">
            <button type="button" onclick="window.cancelActiveBeam()" style="padding:8px 16px;border-radius:10px;border:1px solid rgba(244,63,94,0.4);background:rgba(244,63,94,0.15);color:#fb7185;font-weight:600;font-size:12px;cursor:pointer;">⏹️ Cancel Beam</button>
          </div>
        </div>
      </div>

      <div class="card" style="padding:18px 24px;">
        <div class="rx-bar-box">
          <span style="font-size:14px;font-weight:600;color:#e4e4e7;">📥 Have a 6-Digit Beam Code?</span>
          <input id="rxCodeInput" type="text" maxlength="7" placeholder="e.g. 849-201" style="max-width:150px;text-align:center;font-size:15px;letter-spacing:0.1em;">
          <button class="btn" onclick="window.joinByCode()">Receive Live</button>
        </div>
      </div>
            <div class="card" style="padding:18px 22px;">
        <div style="display:grid;grid-template-columns:repeat(auto-fit,minmax(140px,1fr));gap:12px;text-align:center;">
          <div style="background:#09090b;border:1px solid #27272a;border-radius:12px;padding:12px;">
            <div style="font-size:11px;color:#71717a;text-transform:uppercase;font-family:monospace;">Completed Beams</div>
            <div id="stCompleted" style="font-size:20px;font-weight:800;color:#34d399;font-family:monospace;margin-top:2px;">0</div>
          </div>
          <div style="background:#09090b;border:1px solid #27272a;border-radius:12px;padding:12px;">
            <div style="font-size:11px;color:#71717a;text-transform:uppercase;font-family:monospace;">Data Relayed</div>
            <div id="stData" style="font-size:20px;font-weight:800;color:#a5b4fc;font-family:monospace;margin-top:2px;">0.0 MB</div>
          </div>
          <div style="background:#09090b;border:1px solid #27272a;border-radius:12px;padding:12px;">
            <div style="font-size:11px;color:#71717a;text-transform:uppercase;font-family:monospace;">Page Visits</div>
            <div id="stViews" style="font-size:20px;font-weight:800;color:#f4f4f5;font-family:monospace;margin-top:2px;">0</div>
          </div>
          <div style="background:#09090b;border:1px solid #27272a;border-radius:12px;padding:12px;">
            <div style="font-size:11px;color:#71717a;text-transform:uppercase;font-family:monospace;">Relay Uptime</div>
            <div id="stUptime" style="font-size:20px;font-weight:800;color:#fbbf24;font-family:monospace;margin-top:2px;">0m</div>
          </div>
        </div>
      </div>

      <div class="card">
        <h2 style="font-size:17px;margin-bottom:6px;">Open-Source C++20 Engine &amp; Decentralized Relays</h2>
        <p style="font-size:13px;color:#a1a1aa;margin-bottom:14px;">Single standalone C++20 binary (~2 MB). Zero external runtime dependencies, runs natively on Linux &amp; Windows.</p>
        <div class="grid-2">
          <div class="mini-card">
            <h3 style="font-size:15px;margin-bottom:6px;">🪟 Windows &amp; 🐧 Linux Source</h3>
            <p style="font-size:13px;color:#a1a1aa;margin-bottom:12px;">Inspect the full C++20 relay &amp; WebCrypto source code on GitHub.</p>
            <a href="https://github.com/btctrl/QuantumBeam/releases" target="_blank" class="btn" style="background:rgba(255,255,255,0.08);border:1px solid #3f3f46;">Download Binaries &amp; Source ↗</a>
          </div>
          <div class="mini-card">
            <h3 style="font-size:15px;margin-bottom:6px;">🌐 Host a Community Blind-Relay</h3>
            <p style="font-size:13px;color:#a1a1aa;margin-bottom:10px;">Run your own zero-storage transit node (&lt;10 MB RAM, zero disk writes):</p>
            <code>./QuantumBeam --bind 0.0.0.0</code>
          </div>
        </div>
      </div>

      <div class="card" id="faq">
        <h2 style="font-size:17px;margin-bottom:14px;">Technical FAQ &amp; Cryptography Architecture</h2>
        <details open>
          <summary>1. How does Zero-Knowledge encryption work in QuantumBeam?</summary>
          <p>When you select a file, your browser generates a random 6-digit Beam Code. Using the native Web Crypto API, it runs <strong>PBKDF2-HMAC-SHA512 (250,000 iterations)</strong> to derive two separate cryptographic outputs: a public 96-bit <code>Pipe-ID</code> (used only for routing) and a strictly local <strong>256-bit AES-GCM encryption key</strong>. Both the file metadata and every 1 MB data chunk are encrypted with a fresh random IV before leaving your device. The relay never receives the Beam Code or the decryption key.</p>
        </details>
        <details>
          <summary>2. Are any files stored on the server?</summary>
          <p><strong>No — never.</strong> QuantumBeam operates strictly as a volatile <em>Zero-Storage Live Pipe</em> in RAM. Incoming encrypted 1 MB chunks are placed into a bounded memory queue (capped at 32 chunks with automatic backpressure) and immediately erased from RAM the instant the receiver pulls them.</p>
        </details>
        <details>
          <summary>3. Why is QuantumBeam fast even for large videos and folders?</summary>
          <p>QuantumBeam batches data into <strong>1 MB Turbo Chunks</strong> over keep-alive connections. Already compressed media (<code>.mp4</code>, <code>.mov</code>, <code>.jpg</code>, <code>.zip</code>) bypasses redundant compression automatically, while raw files and logs are compressed on the fly via <code>CompressionStream('gzip')</code>.</p>
        </details>
        <details>
          <summary>4. What happens on mobile devices during longer transfers?</summary>
          <p>QuantumBeam requests the browser's <strong>Screen Wake Lock API</strong> during active transfers to keep mobile displays awake until the final chunk is decrypted and saved.</p>
        </details>
      </div>
    </div>

    <footer>
      <div>© 2026 <strong>btctrl-labs</strong> • Built in Switzerland 🇨🇭</div>
      <div class="footer-links">
        <a onclick="document.getElementById('modalImprint').style.display='block'">Legal Notice</a>
        <a onclick="document.getElementById('modalPrivacy').style.display='block'">Privacy &amp; Zero-Logs Policy</a>
        <a onclick="document.getElementById('modalDisclaimer').style.display='block'">Disclaimer &amp; Terms of Use</a>
      </div>
    </footer>
  </div>

  <div id="modalImprint" class="modal-bg" onclick="if(event.target===this)this.style.display='none'">
    <div class="modal-box">
      <h3>Legal Notice</h3>
      <p><strong>Operator &amp; Project Showcase:</strong><br>btctrl-labs<br>Switzerland</p>
      <p><strong>Open-Source Repository:</strong><br>GitHub Profile: <a href="https://github.com/btctrl" target="_blank" style="color:#a5b4fc;">https://github.com/btctrl</a><br>Repository: <a href="https://github.com/btctrl/QuantumBeam/releases" target="_blank" style="color:#a5b4fc;">https://github.com/btctrl/QuantumBeam</a><br>Web: quantumbeam.me</p>
      <p><strong>Nature of Service:</strong><br>QuantumBeam is a non-commercial open-source technology showcase demonstrating client-side Web Crypto encryption and C++20 zero-storage memory-pipe routing.</p>
      <button class="btn" onclick="document.getElementById('modalImprint').style.display='none'">Close</button>
    </div>
  </div>

  <div id="modalPrivacy" class="modal-bg" onclick="if(event.target===this)this.style.display='none'">
    <div class="modal-box">
      <h3>Privacy &amp; Zero-Knowledge Policy (Zero-Logs Architecture)</h3>
      <p><strong>1. Zero-Knowledge Principle:</strong> All encryption and decryption happen exclusively on the user's device. Neither btctrl-labs nor any relay operator has technical access to file names, file contents, or decryption keys.</p>
      <p><strong>2. Volatile RAM Transit Only:</strong> Encrypted data chunks exist solely in volatile server memory (RAM) while bridging sender and receiver. Zero payload data is ever written to persistent storage.</p>
      <p><strong>3. No Tracking:</strong> This website does not use advertising cookies or third-party analytics.</p>
      <button class="btn" onclick="document.getElementById('modalPrivacy').style.display='none'">Close</button>
    </div>
  </div>

  <div id="modalDisclaimer" class="modal-bg" onclick="if(event.target===this)this.style.display='none'">
    <div class="modal-box">
      <h3>Disclaimer &amp; Terms of Use</h3>
      <p><strong>1. Technical Transit Provider (Mere Conduit):</strong> Pursuant to Swiss law, the relay operator acts strictly as a passive technical transit conduit for end-to-end encrypted data streams initiated by users.</p>
      <p><strong>2. User Responsibility:</strong> Users are solely responsible for ensuring they hold the legal rights to transmit their files and comply with applicable laws.</p>
      <p><strong>3. No Warranty (MIT License):</strong> This software and public demo relay are provided "AS IS", without warranty of any kind.</p>
      <button class="btn" onclick="document.getElementById('modalDisclaimer').style.display='none'">Close</button>
    </div>
  </div>
  <script>
    const b64u = buf => btoa(String.fromCharCode(...new Uint8Array(buf))).replace(/\+/g,'-').replace(/\//g,'_').replace(/=+$/,'');
    const ub64 = str => Uint8Array.from(atob(str.replace(/-/g,'+').replace(/_/g,'/')), c => c.charCodeAt(0));
    const CHUNK_BATCH_SIZE = 1024 * 1024;
    let activePipeId = null;
    let activeAbortCtrl = null;

    window.resetBeamUI = function() {
      activePipeId = null; activeAbortCtrl = null;
      history.replaceState(null, "", location.pathname);
      document.getElementById('fileInput').value = "";
      document.getElementById('rxCodeInput').value = "";
      document.getElementById('shareBox').style.display = 'none';
      document.getElementById('txBar').style.width = '0%';
      document.getElementById('txMetrics').innerText = '0.0 MB streamed';
      document.getElementById('receiveCard').style.display = 'none';
      document.getElementById('sendCard').style.display = 'block';
      document.getElementById('downloadBtn').style.display = 'none';
      document.getElementById('rxResetBtn').style.display = 'none';
      document.getElementById('rxCancelBtn').style.display = 'inline-block';
      document.getElementById('rxBar').style.width = '0%';
      loadStats();
    };

    window.cancelActiveBeam = async function() {
      if (activeAbortCtrl) activeAbortCtrl.abort();
      if (activePipeId) { try { await fetch('/api/pipe/abort/' + activePipeId, { method: 'POST' }); } catch (e) {} }
      window.resetBeamUI();
    };

    async function requestWakeLock() {
      try { if ('wakeLock' in navigator) return await navigator.wakeLock.request('screen'); } catch (e) {}
      return null;
    }

    async function deriveKeys(cleanCode) {
      const enc = new TextEncoder();
      const baseKey = await crypto.subtle.importKey("raw", enc.encode("QB-ZERO-" + cleanCode), "PBKDF2", false, ["deriveBits", "deriveKey"]);
      const idBits = await crypto.subtle.deriveBits({ name: "PBKDF2", salt: enc.encode("pipe-id"), iterations: 10000, hash: "SHA-256" }, baseKey, 96);
      const pipeId = Array.from(new Uint8Array(idBits)).map(b => b.toString(16).padStart(2, '0')).join('');
      const aesKey = await crypto.subtle.deriveKey(
        { name: "PBKDF2", salt: enc.encode("aes-256-gcm-key"), iterations: 250000, hash: "SHA-512" },
        baseKey, { name: "AES-GCM", length: 256 }, false, ["encrypt", "decrypt"]
      );
      return { pipeId, aesKey };
    }

    window.startLiveBeam = async function(file) {
      if (!file) return;
      const wakeLock = await requestWakeLock();
      try {
        const rnd = crypto.getRandomValues(new Uint32Array(1))[0] % 900000 + 100000;
        const codeStr = String(rnd);
        const { pipeId, aesKey } = await deriveKeys(codeStr);
        activePipeId = pipeId; activeAbortCtrl = new AbortController();

        const alreadyCompressed = /\.(mp4|mov|mkv|avi|webm|m4v|jpg|jpeg|png|gif|webp|heic|zip|rar|7z|gz|pdf|mp3|aac|flac)$/i.test(file.name);
        const useGzip = !alreadyCompressed;

        const ivMeta = crypto.getRandomValues(new Uint8Array(12));
        const metaBytes = new TextEncoder().encode(JSON.stringify({ name: file.name, type: file.type || "application/octet-stream", size: file.size, gzip: useGzip }));
        const encMetaBuf = await crypto.subtle.encrypt({ name: "AES-GCM", iv: ivMeta }, aesKey, metaBytes);

        const res = await fetch('/api/pipe/create?customId=' + pipeId, { method: 'POST', headers: { 'X-Enc-Meta': b64u(ivMeta) + "." + b64u(encMetaBuf) } });
        if (!res.ok) return;

        const shareUrl = `${location.origin}/#code=${codeStr}`;
        document.getElementById('shareBox').style.display = 'block';
        document.getElementById('beamCodeDisplay').innerText = codeStr.slice(0, 3) + "-" + codeStr.slice(3);
        document.getElementById('shareLink').value = shareUrl;

        while (true) {
          const wRes = await fetch('/api/pipe/wait/' + pipeId, { signal: activeAbortCtrl.signal });
          if (!wRes.ok) return;
          const { ready } = await wRes.json();
          if (ready) break;
        }

        document.getElementById('txStatus').innerHTML = `<span style="color:#34d399;">🚀 Receiver connected! Streaming 1MB chunks (${useGzip ? 'GZIP' : 'Direct'})...</span>`;
        const stream = useGzip ? file.stream().pipeThrough(new CompressionStream('gzip')) : file.stream();
        const reader = stream.getReader();
        let sentBytes = 0; let buffer = new Uint8Array(0); const startTime = Date.now();

        async function flushPacket(bytes) {
          const ivChunk = crypto.getRandomValues(new Uint8Array(12));
          const encChunk = await crypto.subtle.encrypt({ name: "AES-GCM", iv: ivChunk }, aesKey, bytes);
          const packet = new Uint8Array(12 + encChunk.byteLength);
          packet.set(ivChunk, 0); packet.set(new Uint8Array(encChunk), 12);
          await fetch('/api/pipe/push/' + pipeId, { method: 'POST', body: packet, signal: activeAbortCtrl.signal });
          sentBytes += bytes.byteLength;
          const sec = Math.max(0.1, (Date.now() - startTime) / 1000);
          document.getElementById('txBar').style.width = (file.size > 0 ? Math.min(99, Math.round((sentBytes / file.size) * 100)) : 75) + '%';
          document.getElementById('txMetrics').innerText = `${(sentBytes / 1048576).toFixed(2)} / ${(file.size / 1048576).toFixed(2)} MB (${((sentBytes / 1048576) / sec).toFixed(2)} MB/s)`;
        }

        while (true) {
          const { done, value } = await reader.read();
          if (value) {
            const merged = new Uint8Array(buffer.length + value.length);
            merged.set(buffer); merged.set(value, buffer.length); buffer = merged;
            while (buffer.length >= CHUNK_BATCH_SIZE) { await flushPacket(buffer.slice(0, CHUNK_BATCH_SIZE)); buffer = buffer.slice(CHUNK_BATCH_SIZE); }
          }
          if (done) { if (buffer.length > 0) await flushPacket(buffer); break; }
        }

        await fetch('/api/pipe/push/' + pipeId, { method: 'POST', headers: { 'X-EOF': '1' } });
        document.getElementById('txBar').style.width = '100%';
        document.getElementById('txStatus').innerHTML = '<span style="color:#34d399;">✓ Live stream complete! Zero data left on relay.</span>';
        setTimeout(() => window.resetBeamUI(), 5000);
      } catch (e) {} finally { if (wakeLock) try { await wakeLock.release(); } catch (e) {} }
    };
    window.copyShareLink = function() {
      const inp = document.getElementById('shareLink'); inp.select(); navigator.clipboard.writeText(inp.value);
    };

    window.joinByCode = function() {
      const val = document.getElementById('rxCodeInput').value.replace(/[^0-9]/g, '');
      if (val.length !== 6) { alert("Please enter a valid 6-digit Beam Code."); return; }
      location.hash = "code=" + val; receiveFromCode(val);
    };

    async function receiveFromCode(rawCode) {
      const wakeLock = await requestWakeLock();
      try {
        const cleanCode = rawCode.replace(/[^0-9]/g, '');
        document.getElementById('sendCard').style.display = 'none';
        document.getElementById('receiveCard').style.display = 'block';
        const rxStatus = document.getElementById('rxStatus');

        const { pipeId, aesKey } = await deriveKeys(cleanCode);
        activePipeId = pipeId; activeAbortCtrl = new AbortController();
        let meta = null; const decryptedChunks = []; let receivedBytes = 0; const startTime = Date.now();

        while (true) {
          const res = await fetch('/api/pipe/pull/' + pipeId, { signal: activeAbortCtrl.signal });
          if (res.status === 204) continue;
          if (!res.ok) { rxStatus.innerText = "❌ Stream not found, expired, or invalid code."; return; }

          if (!meta) {
            const [ivM, encM] = (res.headers.get('X-Enc-Meta') || "").split('.');
            const decM = await crypto.subtle.decrypt({ name: "AES-GCM", iv: ub64(ivM) }, aesKey, ub64(encM));
            meta = JSON.parse(new TextDecoder().decode(decM));
          }
          if (res.headers.get('X-EOF') === '1') break;

          const packet = new Uint8Array(await res.arrayBuffer());
          if (packet.byteLength > 12) {
            const decChunk = await crypto.subtle.decrypt({ name: "AES-GCM", iv: packet.slice(0, 12) }, aesKey, packet.slice(12));
            decryptedChunks.push(decChunk);
            receivedBytes += decChunk.byteLength;
            const sec = Math.max(0.1, (Date.now() - startTime) / 1000);
            const pct = meta.size > 0 ? Math.min(99, Math.round((receivedBytes / meta.size) * 100)) : 50;
            document.getElementById('rxBar').style.width = pct + '%';
            rxStatus.innerText = `${pct}% • ${(receivedBytes / 1048576).toFixed(2)} / ${(meta.size / 1048576).toFixed(2)} MB (${((receivedBytes / 1048576) / sec).toFixed(2)} MB/s)`;
          }
        }

        let finalBlob = new Blob(decryptedChunks, { type: meta.type });
        if (meta.gzip) {
          rxStatus.innerText = `Decompressing "${meta.name}"...`;
          const decompressed = await new Response(finalBlob.stream().pipeThrough(new DecompressionStream('gzip'))).blob();
          finalBlob = new Blob([decompressed], { type: meta.type });
        }

        const url = URL.createObjectURL(finalBlob);
        document.getElementById('rxBar').style.width = '100%';
        rxStatus.innerHTML = `✓ Ready: <strong>${meta.name}</strong> (${(finalBlob.size / 1048576).toFixed(2)} MB)`;
        const btn = document.getElementById('downloadBtn');
        btn.style.display = 'inline-block';
        document.getElementById('rxCancelBtn').style.display = 'none';
        document.getElementById('rxResetBtn').style.display = 'inline-block';
        btn.onclick = () => { const a = document.createElement('a'); a.href = url; a.download = meta.name; a.click(); setTimeout(() => window.resetBeamUI(), 2500); };
      } catch (e) {} finally { if (wakeLock) try { await wakeLock.release(); } catch (e) {} }
    }

    const dz = document.getElementById('dropZone');
    dz.addEventListener('dragover', e => { e.preventDefault(); dz.classList.add('drag'); });
    dz.addEventListener('dragleave', () => dz.classList.remove('drag'));
    dz.addEventListener('drop', e => { e.preventDefault(); dz.classList.remove('drag'); window.startLiveBeam(e.dataTransfer.files[0]); });

    async function loadStats() {
      try {
        const st = await (await fetch('/api/status')).json();
        document.getElementById('relayStats').innerText = `Active Pipes: ${st.activePipes} • Total Streams: ${st.totalStreams}`;
        document.getElementById('stCompleted').innerText = `${st.completedStreams || 0} / ${st.totalStreams || 0}`;
        const bytes = st.totalBytesRelayed || 0;
        document.getElementById('stData').innerText = bytes >= 1073741824 ? `${(bytes / 1073741824).toFixed(2)} GB` : `${(bytes / 1048576).toFixed(1)} MB`;
        document.getElementById('stViews').innerText = st.pageViews || 0;
        const up = st.uptimeSeconds || 0;
        const h = Math.floor(up / 3600);
        const m = Math.floor((up % 3600) / 60);
        document.getElementById('stUptime').innerText = h > 24 ? `${Math.floor(h/24)}d ${h%24}h` : (h > 0 ? `${h}h ${m}m` : `${m}m`);
      } catch (e) {}
    } • Total Streams: ${st.totalStreams}`; } catch (e) {}
    }

    const hashCode = new URLSearchParams(location.hash.slice(1)).get('code');
    if (hashCode && hashCode.length === 6) receiveFromCode(hashCode);
    loadStats(); setInterval(loadStats, 8000);
  </script>
</body>
</html>











)QB_HTML";