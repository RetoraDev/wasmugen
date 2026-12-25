#!/usr/bin/env node
'use strict';

const http = require('http');
const fs = require('fs');
const path = require('path');

const root = path.join(__dirname, 'dist');
const port = Number(process.env.PORT) || 8080;

const HOST = process.env.PM_HOST || '127.0.0.1';
const BASE_URL = `http://${HOST}:${port}`;

const mime = {
  '.html': 'text/html; charset=utf-8',
  '.js': 'text/javascript; charset=utf-8',
  '.mjs': 'text/javascript; charset=utf-8',
  '.wasm': 'application/wasm',
  '.json': 'application/json; charset=utf-8',
  '.css': 'text/css; charset=utf-8',
  '.png': 'image/png',
  '.jpg': 'image/jpeg',
  '.gif': 'image/gif',
  '.ico': 'image/x-icon',
  '.svg': 'image/svg+xml',
  '.wav': 'audio/wav',
  '.ogg': 'audio/ogg',
  '.mp3': 'audio/mpeg',
  '.mid': 'audio/midi',
  '.def': 'text/plain; charset=utf-8',
  '.cfg': 'text/plain; charset=utf-8',
  '.txt': 'text/plain; charset=utf-8',
  '.log': 'text/plain; charset=utf-8',
  '.fnt': 'application/octet-stream',
  '.sff': 'application/octet-stream',
  '.snd': 'application/octet-stream'
};

async function readBody(req) {
  const chunks = [];
  for await (const chunk of req) chunks.push(chunk);
  return Buffer.concat(chunks);
}

async function readJson(req) {
  const buf = await readBody(req);
  if (!buf.length) return {};
  try { return JSON.parse(buf.toString('utf8')); }
  catch (e) { throw new Error('Invalid JSON body'); }
}

function resolveFile(urlPath) {
  let decoded;
  try {
    decoded = decodeURIComponent(urlPath.split('?')[0]);
  } catch (e) {
    return null;
  }
  if (decoded === '/') decoded = '/index.html';
  const target = path.normalize(path.join(root, decoded));
  if (target !== root && !target.startsWith(root + path.sep)) {
    return null;
  }
  return target;
}

function serveStatic(req, res) {
  const target = resolveFile(req.url || '/');
  if (target === null) {
    res.writeHead(403);
    res.end('Forbidden');
    return;
  }
  fs.stat(target, (err, stat) => {
    if (err || !stat.isFile()) {
      res.writeHead(404);
      res.end('Not found');
      return;
    }
    const ext = path.extname(target).toLowerCase();
    res.writeHead(200, {
      'Content-Type': mime[ext] || 'application/octet-stream',
      'Content-Length': stat.size,
      'Cache-Control': 'no-cache'
    });
    if (req.method === 'HEAD') {
      res.end();
      return;
    }
    fs.createReadStream(target).pipe(res);
  });
}

async function handleApi(req, res, urlObj) {
  const p = urlObj.pathname;
  const method = req.method || 'GET';
  
  try {
    if (method === 'POST' && p === '/__pm__/log') {
      const { text } = await readJson(req);
      console.log(text);
    }
  } catch (e) {
    
  }
}

const server = http.createServer((req, res) => {
  const urlObj = new URL(req.url || '/', BASE_URL);
  if (urlObj.pathname.startsWith('/__pm__/') || urlObj.pathname === '/__pm__') {
    return handleApi(req, res, urlObj);
  }
  return serveStatic(req, res);
});

server.listen(port, () => {
  console.log(`Serving ${root} at http://localhost:${port}/`);
});
