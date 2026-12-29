(function () {
  'use strict';

  var manifestUrl = 'assets-manifest.json';
  var assetBase = 'assets/';
  var concurrency = 8;

  function encodePath(path) {
    return path.split('/').map(encodeURIComponent).join('/');
  }

  function installPathCompat(FS) {
    if (!FS || FS.__jsmugenPathCompat) {
      return;
    }
    FS.__jsmugenPathCompat = true;
    var lookupPath = FS.lookupPath;
    FS.lookupPath = function (path, opts) {
      if (typeof path === 'string') {
        path = path.replace(/\\/g, '/');
      }
      return lookupPath.call(this, path, opts);
    };
  }

  function ensureDir(FS, filePath) {
    var slash = filePath.lastIndexOf('/');
    if (slash > 0) {
      FS.mkdirTree(filePath.slice(0, slash));
    }
  }

  function writeAsset(FS, path, bytes) {
    var full = '/' + path;
    ensureDir(FS, full);
    FS.writeFile(full, bytes);
  }

  function fetchAsset(FS, path) {
    return fetch(assetBase + encodePath(path)).then(function (res) {
      if (!res.ok) {
        throw new Error('Failed to fetch ' + path + ' (' + res.status + ')');
      }
      return res.arrayBuffer();
    }).then(function (buffer) {
      writeAsset(FS, path, new Uint8Array(buffer));
    });
  }

  function fetchAll(FS, paths, onProgress) {
    var next = 0;
    var done = 0;
    var workers = [];
    var i;

    function worker() {
      if (next >= paths.length) {
        return Promise.resolve();
      }
      var path = paths[next++];
      return fetchAsset(FS, path).then(function () {
        done++;
        if (onProgress) {
          onProgress(done, paths.length);
        }
        return worker();
      });
    }

    for (i = 0; i < concurrency; i++) {
      workers.push(worker());
    }
    return Promise.all(workers);
  }

  function loadConfigOverride(FS) {
    var stored = null;
    try {
      stored = window.localStorage.getItem('mugen.cfg');
    } catch (e) {
      stored = null;
    }
    if (stored !== null) {
      writeAsset(FS, 'data/mugen.cfg', new TextEncoder().encode(stored));
    }
  }

  function trackConfigSave(FS) {
    if (FS.__jsmugenConfigTracked) {
      return;
    }
    FS.__jsmugenConfigTracked = true;
    var origClose = FS.close;
    FS.close = function (stream) {
      var path = stream ? stream.path : null;
      var result = origClose.apply(this, arguments);
      if (path === '/data/mugen.cfg') {
        try {
          var text = new TextDecoder('utf-8').decode(FS.readFile(path));
          window.localStorage.setItem('mugen.cfg', text);
        } catch (e) {
          // Storage may be unavailable (private mode); the MEMFS copy stays live.
        }
      }
      return result;
    };
  }

  function showStatus(text) {
    var el = document.getElementById('status');
    if (el) {
      el.textContent = text;
    }
  }

  function load(Module) {
    var FS = Module.FS;
    installPathCompat(FS);
    showStatus('Loading assets...');
    return fetch(manifestUrl).then(function (res) {
      if (!res.ok) {
        throw new Error('Failed to fetch ' + manifestUrl + ' (' + res.status + ')');
      }
      return res.json();
    }).then(function (paths) {
      FS.chdir('/');
      return fetchAll(FS, paths, function (done, total) {
        showStatus('Loading assets... ' + done + '/' + total);
      });
    }).then(function () {
      loadConfigOverride(FS);
      trackConfigSave(FS);
      showStatus('Starting engine...');
      setTimeout(function() {
        showStatus('');
      }, 10);
    });
  }

  window.JSMugenAssetFS = {
    load: load,
    showStatus: showStatus
  };
})();