#!/bin/sh
set -eu

if [ "$#" -ne 1 ]; then
  printf 'Usage: %s <assets-directory>\n' "$0" >&2
  exit 2
fi

ASSETS=$1
if [ ! -d "$ASSETS" ]; then
  printf 'prune-assets.sh: directory not found: %s\n' "$ASSETS" >&2
  exit 1
fi
ASSETS=$(CDPATH= cd "$ASSETS" && pwd)

TMP=$(mktemp -d)
cleanup() {
  rm -rf "$TMP"
}
trap cleanup 0 1 2 15

cd "$ASSETS"

KEEP="$TMP/keep"
REFS="$TMP/refs"
DEFS="$TMP/defs"
: > "$KEEP"
: > "$REFS"

find . -type f -iname '*.def' -print > "$DEFS"
if [ ! -s "$DEFS" ]; then
  printf 'prune-assets.sh: no .def files found; refusing to prune\n' >&2
  exit 1
fi

sed 's|^\./||' "$DEFS" >> "$KEEP"
if [ -d ./data ]; then
  find ./data -type f -print | sed 's|^\./||' >> "$KEEP"
fi

find . -type f -iname '*.def' -exec awk '
function trim(s) {
  sub(/^[ \t\r]+/, "", s)
  sub(/[ \t\r]+$/, "", s)
  return s
}
{
  line = $0
  sub(/\r$/, "", line)
  sub(/;.*/, "", line)
  if (match(line, /^[ \t]*[^= \t][^=]*=/)) {
    v = substr(line, RSTART + RLENGTH)
    v = trim(v)
    if (v ~ /^".*"$/) {
      v = substr(v, 2, length(v) - 2)
      v = trim(v)
    }
    if (v != "") {
      gsub(/\\/, "/", v)
      base = FILENAME
      sub(/\/[^\/]*$/, "", base)
      print base "\t" v
    }
  }
}' {} + > "$REFS"

TAB=$(printf '\t')
while IFS="$TAB" read -r base val; do
  [ -n "$val" ] || continue
  case "$val" in
    ./*) val=${val#./} ;;
    /*) val=${val#/} ;;
  esac
  [ -n "$val" ] || continue
  for dir in "$base" "." "data" "font"; do
    path="$dir/$val"
    case "$path" in
      ./*) path=${path#./} ;;
    esac
    if [ -f "$path" ]; then
      printf '%s\n' "$path" >> "$KEEP"
    fi
  done
done < "$REFS"

LC_ALL=C sort -u "$KEEP" | awk 'tolower($0) !~ /(^|\/)readme\.txt$/ { print }' > "$TMP/keep.sorted"

find . -type f -print | sed 's|^\./||' | LC_ALL=C sort > "$TMP/all"
LC_ALL=C comm -23 "$TMP/all" "$TMP/keep.sorted" > "$TMP/delete"

DELETED=0
while IFS= read -r file; do
  [ -n "$file" ] || continue
  rm -f -- "$file"
  DELETED=$((DELETED + 1))
done < "$TMP/delete"

printf 'Pruned %s unreferenced file(s) from %s\n' "$DELETED" "$ASSETS"
