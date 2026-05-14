#!/bin/bash

echo "========================================="
echo " QP-INDEX WebAssembly Compiler (POSIX)"
echo "========================================="
echo ""

# Ensure the output directory exists
mkdir -p web

echo "Compiling C Engine to WASM..."

emcc qp_cipher.c qp_math.c -O3 \
  -s WASM=1 \
  -s WASM_BIGINT=1 \
  -s EXPORTED_FUNCTIONS="['_qp_init', '_qp_process', '_malloc', '_free']" \
  -s EXPORTED_RUNTIME_METHODS="['HEAPU8']" \
  -o web/qp_index.js

if [ $? -eq 0 ]; then
    echo ""
    echo "[SUCCESS] Build complete! qp_index.js and qp_index.wasm are in the web/ folder."
else
    echo ""
    echo "[ERROR] Compilation failed!"
    echo "Make sure you have Emscripten installed and have run 'source ./emsdk_env.sh' in your terminal."
fi