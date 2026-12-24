# QuantumBeam — Zero-Storage Encrypted Live File Transfer

**A `btctrl-labs` Open-Source Showcase Project** • Live Demo: **`https://quantumbeam.me`**

**QuantumBeam** is a standalone C++20 zero-storage blind relay and browser-based encrypted live file streaming engine. Unlike traditional cloud file-sharing services, QuantumBeam **never writes payload data to disk** and **never holds full files in server memory**. Instead, it bridges sender and receiver through a volatile RAM pipe while performing end-to-end encryption strictly inside the user's browser.

## Cryptographic & Technical Highlights
* **True Zero-Knowledge Key Derivation:** The 6-digit Beam Code is processed locally via **PBKDF2-HMAC-SHA512 (250,000 iterations)** to derive a public 96-bit routing `Pipe-ID` and a strictly private **256-bit AES-GCM** encryption key. The relay server only ever sees the derived routing ID and opaque ciphertext.
* **Zero-Storage Volatile RAM Pipes:** Built in C++20 (`cpp-httplib`) with condition-variable backpressure (`MAX_PIPE_BUFFER_CHUNKS = 32`). Memory usage stays below **10 MB** at idle and never accumulates files on disk.
* **1 MB Turbo Streaming & Smart Compression:** Streams data in 1 MB chunks to minimize HTTP round-trip latency. Already compressed media formats (`.mp4`, `.mov`, `.jpg`, `.zip`) bypass redundant compression automatically, while raw files and logs are compressed on the fly via `CompressionStream('gzip')`.
* **Mobile-Ready (iOS & Android):** Zero app installation required. Integrates the **Screen Wake Lock API** to keep mobile displays active during large transfers.

## Quick Start & Self-Hosting
```bash
make
./QuantumBeam --bind 0.0.0.0 --port 19948 --public-url https://example.com
```

## License & Legal
Released under the **MIT License** by **btctrl-labs** (Zuchwil, Switzerland). See [`SECURITY.md`](SECURITY.md) for vulnerability disclosure.
