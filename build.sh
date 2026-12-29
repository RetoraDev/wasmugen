#!/usr/bin/env bash
set -eu

cd "$(dirname "$0")"

ERUDA=0
NO_TEST_MENU=0
for arg in "$@"; do
  case "$arg" in
    --eruda) ERUDA=1 ;;
    --no-test-menu) NO_TEST_MENU=1 ;;
    *)
      printf 'Unknown option: %s\n' "$arg" >&2
      exit 2
      ;;
  esac
done

echo "Building..."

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

SOURCES="$(find src/c -maxdepth 1 -name '*.c')
$(find src/c/third_party -name '*.c' ! -path 'src/c/third_party/glew-1.5.4/*' | sort)
$(find src/c/platform -maxdepth 1 -name '*.c')"


mkdir -p dist
# shellcheck disable=SC2086
emcc $SOURCES \
  -include src/c/platform/win32_compat.h \
  -I src/c/platform \
  -I src/c \
  -I src/c/third_party/lua-5.1.4/src \
  -I src/c/third_party/minizip-0.15 \
  -Wno-ignored-attributes \
  -DPTW32_STATIC_LIB \
  -Wno-incompatible-function-pointer-types \
  -Wl,--allow-multiple-definition \
  -O2 \
  -fno-strict-aliasing \
  -fwrapv \
  -sUSE_SDL=2 \
  -sUSE_SDL_MIXER=2 \
  -sUSE_SDL_TTF=2 \
  -sUSE_LIBPNG \
  -sALLOW_MEMORY_GROWTH=1 \
  -sINITIAL_HEAP=64mb \
  -sFORCE_FILESYSTEM=1 \
  -sCASE_INSENSITIVE_FS=1 \
  -sENVIRONMENT=web \
  -sMODULARIZE=1 \
  -sEXPORT_NAME=MugenFactory \
  -sMIN_WEBGL_VERSION=2 \
  -sMAX_WEBGL_VERSION=2 \
  -sEXPORTED_RUNTIME_METHODS=FS,ccall,callMain \
  -sEXPORTED_FUNCTIONS=_main,_shutdown,_Keyboard_HandleKey,_Input_OnPadButton,_Web_TestPlayQuickVs,_Web_TestPlayQuickVs4,_Web_TestPlayStoryboard,_Web_TestKey \
  -sINVOKE_RUN=0 \
  -msimd128 \
  -lz \
  -o dist/mugen.js

rm -f dist/index.html
cp -a src/index.html dist/index.html
rm -rf dist/js
cp -a src/js dist/js
rm -rf dist/css
cp -a src/css dist/css
rm -rf dist/vendor
mkdir -p dist/vendor
cp -a src/vendor/jszip.min.js dist/vendor/jszip.min.js
rm -rf dist/assets
cp -a src/assets dist/assets
cp tools/manifest.sh dist/manifest.sh
cp tools/serve.sh dist/serve.sh
chmod +x dist/manifest.sh dist/serve.sh
sh dist/manifest.sh dist

if [ "$ERUDA" -eq 1 ]; then
  cp src/vendor/eruda.js dist/js/eruda.js
  awk '{
    if ($0 ~ /<!-- eruda -->/) {
      print "  <script src=\"js/eruda.js\"></script>"
      print "  <script>eruda.init();</script>"
    } else {
      print
    }
  }' src/index.html > dist/index.html
else
  rm -f dist/js/eruda.js
fi

if [ "$NO_TEST_MENU" -eq 1 ]; then
  sed -i 's/window.WASMUGEN_NO_TEST_MENU = false;/window.WASMUGEN_NO_TEST_MENU = true;/' dist/index.html
fi

echo "Built dist/mugen.js + dist/mugen.wasm; copied static files to dist/"
