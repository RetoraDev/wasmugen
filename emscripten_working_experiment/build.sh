#!/usr/bin/env bash
set -euo pipefail

cd "$(dirname "$0")"

if ! command -v emcc >/dev/null 2>&1; then
  for profile in \
    /data/data/com.termux/files/usr/etc/profile.d/emscripten.sh \
    "$HOME/.emsdk/emsdk_env.sh"; do
    if [ -f "$profile" ]; then
      # shellcheck disable=SC1090
      . "$profile"
      break
    fi
  done
fi

if ! command -v emcc >/dev/null 2>&1; then
  echo "emcc not found; install Emscripten or add it to PATH" >&2
  exit 1
fi

emcc test_renderer.c -o test_renderer.js \
  -O2 \
  -sUSE_SDL=2 \
  -sALLOW_MEMORY_GROWTH=1 \
  -sEXPORTED_RUNTIME_METHODS=ccall

emcc test_surface.c -o test_surface.js \
  -O2 \
  -sUSE_SDL=2 \
  -sALLOW_MEMORY_GROWTH=1 \
  -sEXPORTED_RUNTIME_METHODS=ccall

echo "built: test_renderer.js/.wasm test_surface.js/.wasm"
