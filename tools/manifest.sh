#!/bin/sh
set -eu

SCRIPT_DIR=$(CDPATH= cd "$(dirname "$0")" && pwd)
if [ "$#" -gt 0 ]; then
  ROOT=$1
elif [ -d "$SCRIPT_DIR/assets" ]; then
  ROOT=$SCRIPT_DIR
elif [ -d "$SCRIPT_DIR/../dist/assets" ]; then
  ROOT=$SCRIPT_DIR/../dist
else
  ROOT=$SCRIPT_DIR
fi

if [ ! -d "$ROOT/assets" ]; then
  printf 'manifest.sh: no assets directory at %s/assets\n' "$ROOT" >&2
  exit 1
fi

OUT="$ROOT/assets-manifest.json"
TMP="$OUT.tmp.$$"
cleanup() {
  if [ -n "$TMP" ]; then
    rm -f "$TMP"
  fi
}
trap cleanup 0 1 2 15

(
  cd "$ROOT/assets"
  find . -type f | sed 's|^\./||' | LC_ALL=C sort
) | awk '
  BEGIN { print "[" }
  NR > 1 { printf ",\n" }
  { printf "  \"%s\"", $0 }
  END {
    if (NR > 0) printf "\n"
    print "]"
  }
' > "$TMP"

mv "$TMP" "$OUT"
TMP=""
printf 'Wrote %s\n' "$OUT"
