# Security Policy — btctrl-labs / QuantumBeam

* **Client-Side Encryption:** AES-256-GCM with unique 96-bit random IVs per metadata header and per 1 MB stream chunk.
* **Key Derivation:** PBKDF2-HMAC-SHA512 (250,000 iterations) executed exclusively inside the browser Web Crypto API.
* **Relay Isolation:** Relays act strictly as blind transit pipes in volatile RAM and cannot decrypt metadata or file payloads.

To report a security issue, please open a private security advisory on GitHub (`btctrl/QuantumBeam`).
