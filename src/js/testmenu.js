(function () {
  'use strict';

  function $(id) { return document.getElementById(id); }
  function setStatus(text) {
    const el = $('status');
    if (el) el.textContent = text;
  }

  if (window.WASMUGEN_NO_TEST_MENU === true) return;

  const testMenu = $('testMenu');
  const testMenuPanel = $('testMenuPanel');
  const testContentButton = $('testContentButton');
  const testContentFolderButton = $('testContentFolderButton');
  const testContentClearButton = $('testContentClearButton');
  const debugKeysRow = $('debugKeysRow');
  const input = $('testContentInput');
  const folderInput = $('testContentFolderInput');
  const MAX_TEST_CHARACTERS = 4;
  let testCharacters = [];
  let testStage = '';

  const DEBUG_KEY_CODES = {
    F1: 282, F2: 283, F3: 284, F4: 285, F5: 286, F12: 293
  };

  if (testMenu) {
    testMenu.addEventListener('click', function () {
      if (!testMenuPanel) return;
      testMenuPanel.style.display = testMenuPanel.style.display === 'none' ? 'flex' : 'none';
    });
  }

  if (testContentButton) {
    testContentButton.addEventListener('click', function () {
      if (input) input.click();
    });
  }

  if (testContentFolderButton) {
    testContentFolderButton.addEventListener('click', function () {
      if (folderInput) folderInput.click();
    });
  }

  if (testContentClearButton) {
    testContentClearButton.addEventListener('click', function () {
      testCharacters = [];
      testStage = '';
      setStatus('Test content cleared.');
    });
  }

  [input, folderInput].forEach(function (fileInput) {
    if (!fileInput) return;
    fileInput.addEventListener('change', function () {
      const files = fileInput.files ? Array.from(fileInput.files) : [];
      fileInput.value = '';
      if (files.length) handleFiles(files);
    });
  });

  window.addEventListener('dragover', function (e) { e.preventDefault(); });
  window.addEventListener('drop', function (e) {
    e.preventDefault();
    collectDroppedFiles(e.dataTransfer).then(function (files) {
      if (files.length) handleFiles(files);
    }).catch(function (err) { reportError(err); });
  });

  document.querySelectorAll('.debug-key').forEach(function (btn) {
    const key = btn.dataset.key;
    const code = DEBUG_KEY_CODES[key];
    if (!code) return;
    let usedBridge = false;
    function send(down) {
      const M = window.ModuleReady;
      if (!M) return;
      if (down && typeof M.ccall === 'function') {
        try {
          M.ccall('Web_TestKey', null, ['number'], [code]);
          usedBridge = true;
          return;
        } catch (e) {}
      }
      if (!down && usedBridge) {
        usedBridge = false;
        return;
      }
      if (typeof M._Keyboard_HandleKey === 'function') {
        M._Keyboard_HandleKey(code, down ? 1 : 0);
      }
    }
    btn.addEventListener('pointerdown', function (e) {
      e.preventDefault();
      btn.setPointerCapture(e.pointerId);
      btn.classList.add('active');
      send(true);
    });
    function release() {
      if (!btn.classList.contains('active')) return;
      btn.classList.remove('active');
      send(false);
    }
    btn.addEventListener('pointerup', release);
    btn.addEventListener('pointercancel', release);
    btn.addEventListener('lostpointercapture', release);
  });

  function reportError(err) {
    const msg = err && err.message ? err.message : String(err);
    setStatus('Test content error: ' + msg);
    if (window.console && console.error) console.error(err);
  }

  function waitFS() {
    return new Promise(function (resolve) {
      if (window.Module && window.Module.FS) {
        resolve(window.Module.FS);
        return;
      }
      const timer = setInterval(function () {
        if (window.Module && window.Module.FS) {
          clearInterval(timer);
          resolve(window.Module.FS);
        }
      }, 100);
    });
  }

  function readText(FS, path) {
    const bytes = FS.readFile(path);
    if (bytes.length >= 2 && bytes[0] === 0xFF && bytes[1] === 0xFE) {
      return new TextDecoder('utf-16le').decode(bytes);
    }
    if (bytes.length >= 2 && bytes[0] === 0xFE && bytes[1] === 0xFF) {
      return new TextDecoder('utf-16be').decode(bytes);
    }
    let nulls = 0;
    const sample = Math.min(bytes.length, 128);
    for (let i = 0; i < sample; i++) {
      if (bytes[i] === 0) nulls++;
    }
    if (sample > 8 && nulls > sample / 4) {
      return new TextDecoder('utf-16le').decode(bytes);
    }
    return new TextDecoder('utf-8').decode(bytes);
  }

  function isDebugEnabled() {
    try {
      const FS = window.Module && window.Module.FS;
      if (!FS) return false;
      const s = readText(FS, '/data/mugen.cfg');
      const m = s.match(/\[Debug\][\s\S]*?(?=\r?\n\[|$)/i);
      if (!m) return false;
      return /(?:^|\r?\n)\s*(?:Debug|AllowDebugKeys)\s*=\s*1\b/i.test(m[0]);
    } catch (e) {
      return false;
    }
  }

  function refreshDebug() {
    waitFS().then(function () {
      if (debugKeysRow) debugKeysRow.style.display = isDebugEnabled() ? 'flex' : 'none';
    }).catch(function () {});
  }

  function normalizePath(p) {
    return p.replace(/\\/g, '/');
  }

  function normalizeUploadPath(p) {
    p = normalizePath(p).replace(/^\.\//, '').replace(/^\/+/, '');
    const m = p.match(/(?:^|\/)(chars\/.*|stages\/.*|data\/.*)$/i);
    if (m) return m[1];
    return p;
  }

  function writeFile(FS, path, data) {
    const rel = normalizeUploadPath(path);
    const full = '/' + rel;
    const slash = full.lastIndexOf('/');
    if (slash > 0 && FS.mkdirTree) FS.mkdirTree(full.slice(0, slash));
    FS.writeFile(full, data);
    return '/' + rel;
  }

  function dirName(p) {
    const i = p.lastIndexOf('/');
    return i >= 0 ? p.slice(0, i) : '';
  }

  function baseName(p) {
    const i = p.lastIndexOf('/');
    return i >= 0 ? p.slice(i + 1) : p;
  }

  function defKind(FS, path) {
    try {
      let text = readText(FS, path.startsWith('/') ? path : '/' + path);
      if (text.charCodeAt(0) === 0xFEFF) text = text.slice(1);
      if (/^\s*\[SceneDef\]/mi.test(text)) return 'storyboard';
      if (/^\s*\[StageInfo\]/mi.test(text) || /^\s*\[BGdef\]/mi.test(text)) return 'stage';
      if (/^\s*\[Files\]/mi.test(text)) return 'character';
      if (/^\s*\[Info\]/mi.test(text) && /^\s*\[Palette Keymap\]/mi.test(text)) return 'character';
      const base = baseName(path).toLowerCase();
      const folder = baseName(dirName(path)).toLowerCase();
      if (folder && base === folder + '.def' && /^\s*\[Info\]/mi.test(text)) return 'character';
    } catch (e) {}
    return 'unknown';
  }

  function copyFile(FS, src, dst) {
    const data = FS.readFile(src);
    const slash = dst.lastIndexOf('/');
    if (slash > 0 && FS.mkdirTree) FS.mkdirTree(dst.slice(0, slash));
    FS.writeFile(dst, data);
  }

  function relocateContent(FS, paths) {
    const rels = Array.from(new Set(paths.map(function (p) { return p.replace(/^\/+/, ''); })));
    const seen = new Set(rels);
    const added = [];
    const addedRels = new Set();
    const charDefs = [];
    const stageDefs = [];
    const usedDirs = new Set();

    rels.forEach(function (rel) {
      if (!rel.toLowerCase().endsWith('.def')) return;
      if (/^(chars|stages)\//i.test(rel)) return;
      const kind = defKind(FS, rel);
      if (kind !== 'character' && kind !== 'stage') return;
      const srcDir = dirName(rel);
      const defName = baseName(rel);
      let base = defName.replace(/\.def$/i, '') || (srcDir ? baseName(srcDir) : kind);
      let dstDir = (kind === 'character' ? 'chars/' : 'stages/') + base;
      let suffix = 2;
      while (usedDirs.has(dstDir.toLowerCase()) || rels.some(function (p) {
        return p.toLowerCase().startsWith(dstDir.toLowerCase() + '/');
      })) {
        base = defName.replace(/\.def$/i, '') + '_' + suffix++;
        dstDir = (kind === 'character' ? 'chars/' : 'stages/') + base;
      }
      usedDirs.add(dstDir.toLowerCase());
      const prefix = srcDir ? srcDir + '/' : '';
      const candidates = srcDir
        ? rels.filter(function (other) { return other.startsWith(prefix); })
        : rels;

      candidates.forEach(function (other) {
        const sub = srcDir ? other.slice(prefix.length) : other;
        const dstRel = dstDir + '/' + sub;
        if (seen.has(dstRel)) return;
        seen.add(dstRel);
        copyFile(FS, '/' + other, '/' + dstRel);
        added.push('/' + dstRel);
        addedRels.add(dstRel);
      });

      const dstDef = dstDir + '/' + defName;
      if (kind === 'character') charDefs.push(dstDef);
      else stageDefs.push(dstDef);
      addedRels.add(dstDef);
    });

    return {
      paths: paths.concat(added),
      added: addedRels,
      charDefs: charDefs,
      stageDefs: stageDefs
    };
  }

  function classifyFiles(FS, paths) {
    const rels = Array.from(new Set(paths.map(function (p) { return p.replace(/^\/+/, ''); })));
    let chars = 0;
    let stages = 0;
    let storyboards = 0;
    rels.forEach(function (p) {
      if (!p.toLowerCase().endsWith('.def')) return;
      const kind = defKind(FS, p);
      if (kind === 'character') chars++;
      else if (kind === 'stage') stages++;
      else if (kind === 'storyboard') storyboards++;
    });
    if (chars > 0) return stages > 0 ? 'character_and_stage' : 'character';
    if (stages > 0) return 'stage';
    if (storyboards > 0) return 'storyboard';
    return 'unrecognized';
  }

  function findContent(FS, paths, relocation) {
    const rels = Array.from(new Set(paths.map(function (p) { return p.replace(/^\/+/, ''); })));
    const added = relocation ? relocation.added : new Set();
    const relocatedDefs = new Set();
    if (relocation) {
      relocation.charDefs.forEach(function (p) { relocatedDefs.add(p); });
      relocation.stageDefs.forEach(function (p) { relocatedDefs.add(p); });
    }
    const charCandidates = [];
    const stageCandidates = [];
    const storyboards = [];

    rels.forEach(function (p) {
      if (!p.toLowerCase().endsWith('.def')) return;
      if (added.has(p) && !relocatedDefs.has(p)) return;
      const kind = defKind(FS, p);
      if (kind === 'character') charCandidates.push(p);
      else if (kind === 'stage') stageCandidates.push(p);
      else if (kind === 'storyboard') storyboards.push(p);
    });

    const engineChars = charCandidates.filter(function (p) { return /(^|\/)chars\//i.test(p); });
    const engineStages = stageCandidates.filter(function (p) { return /(^|\/)stages\//i.test(p); });
    const charByFolder = new Map();
    (engineChars.length ? engineChars : charCandidates).forEach(function (p) {
      const folder = dirName(p);
      if (!charByFolder.has(folder)) charByFolder.set(folder, []);
      charByFolder.get(folder).push(p);
    });
    const charDefs = [];
    const seenChars = new Set();
    charByFolder.forEach(function (files, folder) {
      const folderName = baseName(folder);
      const main = files.find(function (f) {
        return baseName(f).toLowerCase() === folderName.toLowerCase() + '.def';
      }) || files[0];
      if (main && !seenChars.has(main.toLowerCase())) {
        seenChars.add(main.toLowerCase());
        charDefs.push(main);
      }
    });
    const stageDefs = [];
    const seenStages = new Set();
    (engineStages.length ? engineStages : stageCandidates).forEach(function (p) {
      if (!seenStages.has(p.toLowerCase())) {
        seenStages.add(p.toLowerCase());
        stageDefs.push(p);
      }
    });

    return {
      charDefs: charDefs,
      stageDefs: stageDefs,
      storyboards: storyboards
    };
  }

  function rosterCharacters(FS) {
    try {
      const text = readText(FS, '/data/select.def');
      const lines = text.split(/\r?\n/);
      const names = [];
      let inChars = false;
      for (const raw of lines) {
        const line = raw.trim();
        if (!line || line.startsWith(';')) continue;
        if (line.startsWith('[')) {
          inChars = /^\[characters\]/i.test(line);
          continue;
        }
        if (!inChars) continue;
        const name = line.split(',')[0].trim();
        if (name && name.toLowerCase() !== 'randomselect' && name.toLowerCase() !== 'random') {
          names.push(name);
        }
      }
      return names;
    } catch (e) {
      return [];
    }
  }

  function randomRosterCharacter(FS) {
    const names = rosterCharacters(FS);
    if (!names.length) return 'kfm';
    return names[Math.floor(Math.random() * names.length)];
  }

  async function unzipFile(file, FS, outPaths) {
    const buf = await file.arrayBuffer();
    const zip = await JSZip.loadAsync(buf);
    const prefix = normalizePath(file.webkitRelativePath || file.name)
      .replace(/\.zip$/i, '').replace(/^\/+/, '');
    const names = Object.keys(zip.files);
    for (const name of names) {
      const entry = zip.files[name];
      if (entry.dir) continue;
      const data = await entry.async('uint8array');
      const entryPath = normalizePath(name).replace(/^\/+/, '');
      outPaths.push(writeFile(FS, (prefix ? prefix + '/' : '') + entryPath, new Uint8Array(data)));
    }
  }

  async function addPlainFile(file, FS, outPaths) {
    const rel = file.webkitRelativePath || file.name;
    const buf = await file.arrayBuffer();
    outPaths.push(writeFile(FS, rel, new Uint8Array(buf)));
  }

  function launchStoryboard(path) {
    const M = window.ModuleReady;
    if (M && typeof M.ccall === 'function') {
      M.ccall('Web_TestPlayStoryboard', null, ['string'], [path.replace(/^\/+/, '')]);
      return true;
    }
    return false;
  }

  function launchQuickVs(characters, stage) {
    const M = window.ModuleReady;
    if (M && typeof M.ccall === 'function') {
      const players = [0, 1, 2, 3].map(function (i) {
        return (characters[i] || '').replace(/^\/+/, '');
      });
      const stageArg = (stage || '').replace(/^\/+/, '').replace(/^stages\//i, '');
      M.ccall('Web_TestPlayQuickVs4', null, ['string', 'string', 'string', 'string', 'string'],
        [players[0], players[1], players[2], players[3], stageArg]);
      return true;
    }
    return false;
  }

  function formatLineup(characters) {
    if (characters.length <= 2) return characters.join(' vs ');
    const lines = [[], []];
    characters.forEach(function (c, i) { lines[i % 2].push(c); });
    return lines[0].join(' + ') + ' vs ' + lines[1].join(' + ');
  }

  function addTestCharacters(charDefs) {
    charDefs.forEach(function (p) {
      const rel = p.replace(/^\/+/, '');
      if (testCharacters.some(function (c) { return c.toLowerCase() === rel.toLowerCase(); })) return;
      if (testCharacters.length < MAX_TEST_CHARACTERS) testCharacters.push(rel);
    });
  }

  function launchContent(FS, paths, kind, relocation) {
    const content = findContent(FS, paths, relocation);
    if (kind === 'storyboard') {
      if (content.storyboards.length) {
        setStatus('Playing storyboard: ' + content.storyboards[0]);
        launchStoryboard(content.storyboards[0]);
      } else {
        setStatus('No storyboard def found.');
      }
      return;
    }

    addTestCharacters(content.charDefs);
    if (content.stageDefs.length) {
      testStage = content.stageDefs[0].replace(/^\/+/, '');
    }

    if (testCharacters.length) {
      let lineup = testCharacters.slice(0, MAX_TEST_CHARACTERS);
      if (lineup.length === 1) {
        const p1 = lineup[0];
        let p2 = randomRosterCharacter(FS);
        if (p2.toLowerCase() === p1.toLowerCase()) p2 = randomRosterCharacter(FS);
        lineup = [p1, p2];
      }
      window.MugenTestMenuLastCharacter = lineup[0];
      setStatus('Starting quick VS (' + testCharacters.length + '/' + MAX_TEST_CHARACTERS + '): ' +
        formatLineup(lineup) + (testStage ? ' on ' + testStage : ''));
      launchQuickVs(lineup, testStage);
      return;
    }

    if (testStage) {
      const p1 = window.MugenTestMenuLastCharacter || randomRosterCharacter(FS);
      let p2 = randomRosterCharacter(FS);
      if (p2.toLowerCase() === p1.toLowerCase()) p2 = randomRosterCharacter(FS);
      setStatus('Starting quick VS: ' + p1 + ' vs ' + p2 + ' on ' + testStage);
      launchQuickVs([p1, p2], testStage);
      return;
    }

    const defs = paths.filter(function (p) { return /\.def$/i.test(p); });
    setStatus('Loaded files, but no character, stage, or storyboard was recognized.' +
      (defs.length ? ' Defs: ' + defs.slice(0, 3).join(', ') : ' No .def files.'));
  }

  async function handleFiles(files) {
    setStatus('Loading content...');
    try {
      files = Array.from(files);
      const FS = await waitFS();
      let paths = [];
      for (const file of files) {
        if (file.name.toLowerCase().endsWith('.zip')) {
          await unzipFile(file, FS, paths);
        } else {
          await addPlainFile(file, FS, paths);
        }
      }
      if (!paths.length) {
        setStatus('No files found in the selection.');
      } else {
        const relocation = relocateContent(FS, paths);
        paths = relocation.paths;
        const kind = classifyFiles(FS, paths);
        window.MugenTestMenuLastKind = kind;
        window.MugenTestMenuLastPaths = paths;
        setStatus('Loaded ' + paths.length + ' file(s): ' + kind);
        launchContent(FS, paths, kind, relocation);
      }
    } catch (err) {
      reportError(err);
    }
    refreshDebug();
  }

  function collectDroppedFiles(dataTransfer) {
    const items = Array.from(dataTransfer.items || []);
    const entries = [];
    for (const item of items) {
      if (item.webkitGetAsEntry) {
        const entry = item.webkitGetAsEntry();
        if (entry) entries.push(entry);
      }
    }
    if (!entries.length) {
      return Promise.resolve(Array.from(dataTransfer.files || []));
    }
    const out = [];

    function walk(entry, prefix) {
      if (entry.isFile) {
        return new Promise(function (resolve) {
          entry.file(function (file) {
            try {
              Object.defineProperty(file, 'webkitRelativePath', {
                value: prefix + entry.name
              });
            } catch (e) {}
            out.push(file);
            resolve();
          }, resolve);
        });
      }
      if (entry.isDirectory) {
        const reader = entry.createReader();
        return new Promise(function (resolve) {
          function read() {
            reader.readEntries(function (batch) {
              if (!batch.length) { resolve(); return; }
              batch.reduce(function (chain, child) {
                return chain.then(function () {
                  return walk(child, prefix + entry.name + '/');
                });
              }, Promise.resolve()).then(read, resolve);
            }, resolve);
          }
          read();
        });
      }
      return Promise.resolve();
    }

    return entries.reduce(function (chain, entry) {
      return chain.then(function () { return walk(entry, ''); });
    }, Promise.resolve()).then(function () { return out; });
  }

  refreshDebug();
})();
