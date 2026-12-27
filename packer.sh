#!/bin/sh
set -eu

usage() {
  printf 'Usage: %s [--clean] <game-folder> [output.zip]\n' "$0" >&2
  printf 'Packs dist/ with the game assets into www.zip (or output.zip).\n' >&2
  printf '  --clean  keep only game-reachable files (characters, stages, system files, and references)\n' >&2
}

CLEAN=0
TARGET=
OUT=
for arg in "$@"; do
  case "$arg" in
    --clean) CLEAN=1 ;;
    -h|--help) usage; exit 0 ;;
    -*) printf 'packer.sh: unknown option: %s\n' "$arg" >&2; usage; exit 2 ;;
    *)
      if [ -z "$TARGET" ]; then
        TARGET=$arg
      elif [ -z "$OUT" ]; then
        OUT=$arg
      else
        usage
        exit 2
      fi
      ;;
  esac
done

if [ -z "$TARGET" ]; then
  usage
  exit 2
fi

SCRIPT_DIR=$(CDPATH= cd "$(dirname "$0")" && pwd)
DIST="$SCRIPT_DIR/dist"
TOOLS="$SCRIPT_DIR/tools"
OUT=${OUT:-"$PWD/www.zip"}

if [ ! -d "$TARGET" ]; then
  printf 'packer.sh: game folder not found: %s\n' "$TARGET" >&2
  exit 1
fi
TARGET=$(CDPATH= cd "$TARGET" && pwd)

if [ ! -f "$DIST/index.html" ] || [ ! -f "$DIST/mugen.js" ] || [ ! -f "$DIST/mugen.wasm" ]; then
  printf 'packer.sh: dist/ is missing or incomplete; run ./build.sh first.\n' >&2
  exit 1
fi

if ! command -v zip >/dev/null 2>&1; then
  printf 'packer.sh: zip command not found; install zip first.\n' >&2
  exit 1
fi

OUT_DIR=$(CDPATH= cd "$(dirname "$OUT")" && pwd)
OUT="$OUT_DIR/$(basename "$OUT")"

STAGE=$(mktemp -d)
cleanup() {
  rm -rf "$STAGE"
}
trap cleanup 0 1 2 15

cp -a "$DIST/." "$STAGE/"
rm -rf "$STAGE/assets"
rm -f "$STAGE/assets-manifest.json" "$STAGE/manifest.sh" "$STAGE/serve.sh"
mkdir -p "$STAGE/assets"

if [ -f "$TARGET/mugen.exe" ] || [ -f "$TARGET/mugen.cfg" ]; then
  cp -a "$TARGET/." "$STAGE/assets/"
  rm -f "$STAGE/assets/mugen.exe"
  if [ -f "$TARGET/mugen.cfg" ]; then
    mkdir -p "$STAGE/assets/data"
    cp -f "$TARGET/mugen.cfg" "$STAGE/assets/data/mugen.cfg"
    rm -f "$STAGE/assets/mugen.cfg"
  fi
  LAYOUT="MUGEN root"
elif [ -f "$TARGET/data/mugen.cfg" ]; then
  cp -a "$TARGET/." "$STAGE/assets/"
  LAYOUT="assets tree"
else
  printf 'packer.sh: cannot detect layout in %s\n' "$TARGET" >&2
  printf 'Expected an assets tree (data/mugen.cfg) or a MUGEN root (mugen.cfg or mugen.exe).\n' >&2
  exit 1
fi

if [ ! -f "$STAGE/assets/data/mugen.cfg" ]; then
  printf 'packer.sh: packed assets are missing data/mugen.cfg\n' >&2
  exit 1
fi

if [ "$CLEAN" -eq 1 ]; then
  sh "$TOOLS/prune-assets.sh" "$STAGE/assets"
fi

cp "$TOOLS/manifest.sh" "$STAGE/manifest.sh"
cp "$TOOLS/serve.sh" "$STAGE/serve.sh"
chmod +x "$STAGE/manifest.sh" "$STAGE/serve.sh"
sh "$STAGE/manifest.sh" "$STAGE" >/dev/null

rm -f "$OUT"
(
  cd "$STAGE"
  zip -qr "$OUT" .
)
printf 'Packed %s (%s layout) into %s\n' "$TARGET" "$LAYOUT" "$OUT"
