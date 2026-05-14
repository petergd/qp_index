# QP-INDEX: Pi-Derived Stream Cipher

**QP-INDEX** is an experimental, high-performance Key Derivation Function (KDF) and stream cipher. It uses a 128-bit fixed-point implementation of the Bailey–Borwein–Plouffe (BBP) formula to extract hexadecimal digits of Pi on the fly, using them to anchor a secure cryptographic stream.

Built in memory-safe C, the engine is fully deterministic across all CPU architectures and compiles directly to WebAssembly (WASM) for real-time file encryption directly in the browser.

⚠️ **Disclaimer:** *This is an engineering prototype and educational tool. Do not use custom cryptographic algorithms for production security.*

## 🧠 The Architecture

Instead of utilizing Pi directly as a predictable continuous keystream, QP-INDEX uses Pi as a cryptographic anchor:
1. **The Pi Anchor:** A deeply derived chunk of Pi is calculated in $O(1)$ time using a pure-integer BBP spigot formula.
2. **The Avalanche KDF:** The Pi anchor is mixed with the user's Secret Index and Nonce using a non-reversible bitwise avalanche function.
3. **The Continuous Stream:** The resulting state is continuously hashed against a block counter, generating a blisteringly fast $O(N)$ symmetric keystream without exhausting the CPU with continuous 128-bit math.

## 🚀 Features
* **100% Integer Math:** Completely eliminates floating-point rounding errors. Produces identical keystreams on Windows, macOS, Linux, and WebAssembly.
* **Continuous State Machine:** Safely handles chunked file streaming without resetting the block counter or dropping keystream bytes.
* **WASM Ready:** Includes an ES6 JavaScript wrapper (`QPCipher`) that securely manages C memory pointers and `BigInt` boundaries to prevent heap corruption.

---

## 🛠️ Native C Implementation

The repository includes a C testing suite that verifies mathematical alignment and cryptographic avalanching.

### Compiling Natively (Windows/Mac/Linux)
```bash
gcc qp_test.c qp_math.c qp_cipher.c -o qp_test
```

### Run the executable to verify the math engine:
```bash
./qp_test
```

### 🌐 WebAssembly & JavaScript UI

The project can be compiled to WebAssembly to run locally in your browser, enabling ultra-fast file encryption.

#### Compile the WASM Engine

You must have the Emscripten SDK (emsdk) installed and activated.

For convenience, build scripts are included:

* **Windows**: build_wasm.bat

* **Mac/Linux**: ./build_wasm.sh

Alternatively, run the Emscripten command manually:

```bash
emcc qp_cipher.c qp_math.c -O3 -s WASM=1 -s WASM_BIGINT=1 -s EXPORTED_FUNCTIONS="['_qp_init', '_qp_process', '_malloc', '_free']" -s EXPORTED_RUNTIME_METHODS="['HEAPU8']" -o web/qp_index.js
```

#### Run the Web Interface

*WebAssembly cannot run via the file:// protocol. 
Serve the web/ directory using a local web server (like Python):*

```bash
cd web
python -m http.server 8000
```

*Open http://localhost:8000 in your browser to access the frontend UI.*

```bash
3. JavaScript API Example

// 1. Initialize the Cipher with 64-bit BigInts
const secret = 5000000n;
const nonce = 1n;
const depth_cap = 2000n; // Prevents the browser from freezing on deep Pi lookups
const cipher = new QPCipher(secret, nonce, depth_cap);

// 2. Encrypt an ArrayBuffer or Uint8Array
const text = new TextEncoder().encode("HELLO_SPACE");
const encryptedBytes = cipher.process(text);

// 3. Free the WebAssembly memory
cipher.destroy();
```

### 📄 License

This project is licensed under the MIT License - see the LICENSE file for details.