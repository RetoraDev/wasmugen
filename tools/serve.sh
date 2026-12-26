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

if [ ! -f "$ROOT/index.html" ]; then
  printf 'serve.sh: no web app found at %s\n' "$ROOT" >&2
  exit 1
fi

ROOT=$(CDPATH= cd "$ROOT" && pwd)
PORT=${PORT:-8080}
HOST=${HOST:-127.0.0.1}

if command -v python3 >/dev/null 2>&1; then
  PYTHON=python3
elif command -v python >/dev/null 2>&1; then
  PYTHON=python
else
  printf 'serve.sh: Python 3 is required to run the local server\n' >&2
  exit 1
fi

printf 'Serving %s at http://%s:%s/\n' "$ROOT" "$HOST" "$PORT"
exec "$PYTHON" - "$ROOT" "$PORT" "$HOST" <<'PY'
import http.server
import os
import sys

root, port, host = sys.argv[1], int(sys.argv[2]), sys.argv[3]
os.chdir(root)

class Handler(http.server.SimpleHTTPRequestHandler):
    extensions_map = dict(http.server.SimpleHTTPRequestHandler.extensions_map)
    extensions_map.update({
        '.wasm': 'application/wasm',
        '.js': 'text/javascript; charset=utf-8',
        '.mjs': 'text/javascript; charset=utf-8',
        '.json': 'application/json; charset=utf-8',
        '.ogg': 'audio/ogg',
        '.mid': 'audio/midi',
    })

    def end_headers(self):
        self.send_header('Cache-Control', 'no-cache')
        super().end_headers()

server_cls = getattr(http.server, 'ThreadingHTTPServer', http.server.HTTPServer)
server_cls((host, port), Handler).serve_forever()
PY
