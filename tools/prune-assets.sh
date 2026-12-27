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

if [ ! -f data/mugen.cfg ]; then
  printf 'prune-assets.sh: missing data/mugen.cfg\n' >&2
  exit 1
fi

KEEP="$TMP/keep"
QUEUE="$TMP/queue"
SEEN="$TMP/seen"
REFS="$TMP/refs"
: > "$KEEP"
: > "$QUEUE"
: > "$SEEN"
: > "$REFS"
TAB=$(printf '\t')

add_file() {
  p=$1
  case "$p" in
    ./*) p=${p#./} ;;
  esac
  [ -n "$p" ] || return 0
  [ -f "$p" ] || return 0
  if grep -Fxq -- "$p" "$SEEN" 2>/dev/null; then
    return 0
  fi
  printf '%s\n' "$p" >> "$SEEN"
  printf '%s\n' "$p" >> "$KEEP"
  printf '%s\n' "$p" >> "$QUEUE"
}

extract_def_refs() {
  base=$(dirname "$1")
  awk -v base="$base" '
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
        print base "\t" v
      }
    }
  }' "$1" >> "$REFS"
}

extract_select_refs() {
  base=$(dirname "$1")
  awk -v base="$base" '
  function trim(s) {
    sub(/^[ \t\r]+/, "", s)
    sub(/[ \t\r]+$/, "", s)
    return s
  }
  function emit(v) {
    v = trim(v)
    if (v == "") return
    gsub(/\\/, "/", v)
    print base "\t" v
  }
  {
    line = $0
    sub(/\r$/, "", line)
    sub(/;.*/, "", line)
    line = trim(line)
    if (line == "") next
    if (line ~ /^\[/) {
      sec = tolower(line)
      gsub(/[ \t]/, "", sec)
      next
    }
    if (sec == "[characters]") {
      n = split(line, parts, ",")
      c = trim(parts[1])
      if (c != "" && tolower(c) != "randomselect") {
        gsub(/\\/, "/", c)
        if (c ~ /:/) {
          z = c
          sub(/:.*/, "", z)
          z = trim(z)
          if (z != "") {
            print base "\tchars/" z
            print base "\t" z
          }
        } else if (c ~ /\//) {
          print base "\tchars/" c
          print base "\t" c
        } else if (tolower(c) ~ /\.def$/ || tolower(c) ~ /\.zip$/) {
          print base "\tchars/" c
          print base "\t" c
        } else {
          print base "\tchars/" c "/" c ".def"
        }
      }
      if (n >= 2) {
        st = trim(parts[2])
        if (st != "" && tolower(st) != "random") emit(st)
      }
      for (i = 3; i <= n; i++) {
        p = trim(parts[i])
        if (tolower(p) ~ /^music[ \t]*=/) {
          m = p
          sub(/^[^=]*=/, "", m)
          m = trim(m)
          if (m != "") emit(m)
        }
      }
    } else if (sec == "[extrastages]") {
      if (tolower(line) != "random") {
        split(line, parts, ",")
        emit(parts[1])
      }
    }
  }' "$1" >> "$REFS"
}

extract_lua_refs() {
  grep -oE "require[[:space:]]*\\(?[[:space:]]*[\"'][^\"']+[\"']" "$1" 2>/dev/null |
    sed -E "s/.*[\"']([^\"']+)[\"']/\1/" |
    while IFS= read -r mod; do
      [ -n "$mod" ] || continue
      mod=$(printf '%s' "$mod" | tr '.' '/')
      printf '.\tdata/%s.lua\n' "$mod" >> "$REFS"
    done
}

for seed in data/mugen.cfg data/init.lua data/select.def; do
  add_file "$seed"
done

MOTIF=$(awk '
{
  line = $0
  sub(/\r$/, "", line)
  sub(/;.*/, "", line)
  if (line ~ /^[ \t]*[Mm][Oo][Tt][Ii][Ff][ \t]*=/) {
    sub(/^[^=]*=[ \t]*/, "", line)
    sub(/[ \t]+$/, "", line)
    if (line ~ /^".*"$/) line = substr(line, 2, length(line) - 2)
    value = line
    found = 1
  }
}
END {
  if (!found || value == "") print ""
  else print value
}' data/mugen.cfg)
if [ -z "$MOTIF" ]; then
  add_file "data/system.def"
fi

while [ -s "$QUEUE" ]; do
  mv "$QUEUE" "$TMP/batch"
  : > "$QUEUE"
  : > "$REFS"

  while IFS= read -r file; do
    [ -n "$file" ] || continue
    case "$file" in
      select.def|*/select.def|SELECT.DEF|*/SELECT.DEF|Select.def|*/Select.def)
        extract_select_refs "$file"
        ;;
      *.def|*.DEF|*.Def|*.cfg|*.CFG|*.Cfg)
        extract_def_refs "$file"
        ;;
      *.lua|*.LUA|*.Lua)
        extract_lua_refs "$file"
        ;;
    esac
  done < "$TMP/batch"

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
      add_file "$path"
    done
  done < "$REFS"
done

LC_ALL=C sort -u "$KEEP" | awk 'tolower($0) !~ /(^|\/)readme\.txt$/ { print }' > "$TMP/keep.sorted"

find . -type f -print | sed 's|^\./||' | LC_ALL=C sort > "$TMP/all"
LC_ALL=C comm -23 "$TMP/all" "$TMP/keep.sorted" > "$TMP/delete"

DELETED=0
while IFS= read -r file; do
  [ -n "$file" ] || continue
  rm -f -- "$file"
  DELETED=$((DELETED + 1))
done < "$TMP/delete"

find . -mindepth 1 -depth -type d -empty -delete 2>/dev/null || true

printf 'Pruned %s unreferenced file(s) from %s\n' "$DELETED" "$ASSETS"
