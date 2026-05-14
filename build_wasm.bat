@echo off
echo =========================================
echo  QP-INDEX WebAssembly Compiler (Windows)
echo =========================================
echo.

:: Ensure the output directory exists
if not exist "web" mkdir web

echo Compiling C Engine to WASM...
emcc qp_cipher.c qp_math.c -O3 -s WASM=1 -s WASM_BIGINT=1 -s EXPORTED_FUNCTIONS="['_qp_init', '_qp_process', '_malloc', '_free']" -s EXPORTED_RUNTIME_METHODS="['HEAPU8']" -o web/qp_index.js

if %errorlevel% neq 0 (
    echo.
    echo [ERROR] Compilation failed!
    echo.
    echo Troubleshooting:
    echo 1. Ensure the Emscripten SDK is installed.
    echo 2. You must run 'emsdk_env.bat' in this terminal BEFORE running this script.
    echo 3. Alternatively, replace 'emcc' in this script with your absolute path to emcc.bat.
    echo.
) else (
    echo.
    echo [SUCCESS] Build complete! qp_index.js and qp_index.wasm are in the web/ folder.
)
pause