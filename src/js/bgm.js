(function () {
  'use strict';

  var assetBase = './assets/';
  var silentWav = 'data:audio/wav;base64,UklGRiQAAABXQVZFZm10IBAAAAABAAEARKwAAIhYAQACABAAZGF0YQAAAAA=';
  var sharedAudio = null;
  var state = {
    audio: null,
    objectUrl: null,
    logicalPath: '',
    candidates: [],
    candidateIndex: 0,
    loop: false,
    volume: 1,
    muted: false,
    paused: false,
    playing: false,
    ended: false,
    failed: false,
    pendingPlay: false,
    gestureBound: false
  };

  function encodePath(path) {
    return path.split('/').map(encodeURIComponent).join('/');
  }

  function mimeType(path) {
    var dot = path.lastIndexOf('.');
    var ext = dot >= 0 ? path.slice(dot + 1).toLowerCase() : '';
    switch (ext) {
    case 'mp3': return 'audio/mpeg';
    case 'ogg':
    case 'oga':
    case 'opus': return 'audio/ogg';
    case 'wav': return 'audio/wav';
    case 'm4a':
    case 'aac': return 'audio/mp4';
    case 'flac': return 'audio/flac';
    case 'webm': return 'audio/webm';
    default: return 'application/octet-stream';
    }
  }

  function memfsUrl(path) {
    var Module = window.ModuleReady;
    var FS = Module && Module.FS;
    var bytes;
    var blob;
    if (!FS) {
      return null;
    }
    try {
      bytes = FS.readFile('/' + path.replace(/^\/+/, ''));
      blob = new Blob([bytes], { type: mimeType(path) });
      return URL.createObjectURL(blob);
    } catch (e) {
      return null;
    }
  }

  function normalizePath(path) {
    return String(path).replace(/\\/g, '/').replace(/^\.?\//, '').replace(/\/+/g, '/');
  }

  function assetUrl(path) {
    return assetBase + encodePath(path);
  }

  function bindGesture() {
    if (state.gestureBound) {
      return;
    }
    state.gestureBound = true;
    var handler = function () {
      if (state.audio && !state.paused && !state.ended &&
          (state.pendingPlay || !state.playing || state.audio.paused)) {
        tryPlay();
      } else if (!state.audio && !state.logicalPath) {
        unlockAudio();
      }
    };
    var events = ['pointerdown', 'touchstart', 'keydown', 'click'];
    var i;
    for (i = 0; i < events.length; i++) {
      window.addEventListener(events[i], handler, { passive: true, capture: true });
    }
  }

  function unlockAudio() {
    var audio = ensureAudio();
    if (!audio) {
      return;
    }
    try {
      audio.src = silentWav;
      var result = audio.play();
      if (result && typeof result.catch === 'function') {
        result.catch(function () {});
      }
    } catch (e) {}
  }

  function testAudio() {
    var audio = new Audio();
    try {
      audio.src = 'assets/sound/00_select.ogg';
      var result = audio.play();
      if (result && typeof result.catch === 'function') {
        result.catch(function () {});
      }
    } catch (e) {}
  }

  function tryPlay() {
    var audio = state.audio;
    var result = null;
    if (!audio) {
      return false;
    }
    state.pendingPlay = true;
    state.paused = false;
    try {
      result = audio.play();
    } catch (e) {
      result = null;
    }
    if (result && typeof result.then === 'function') {
      result.then(function () {
        if (state.audio === audio) {
          state.pendingPlay = false;
          state.playing = true;
          state.ended = false;
        }
      }).catch(function (e) {
        if (state.audio === audio) {
          state.pendingPlay = true;
          bindGesture();
          if (window.console && window.console.warn) {
            window.console.warn('JSMugenBgm: play blocked for ' + state.logicalPath +
              ' (' + (e && e.name ? e.name : 'error') + ': ' + (e && e.message ? e.message : '') +
              ') volume=' + audio.volume + ' muted=' + audio.muted +
              ' paused=' + audio.paused + ' readyState=' + audio.readyState);
          }
        }
      });
    } else {
      state.pendingPlay = false;
      state.playing = true;
      state.ended = false;
    }
    return true;
  }

  function loadNextSource(audio) {
    while (state.candidateIndex < state.candidates.length) {
      var kind = state.candidates[state.candidateIndex++];
      var url = kind === 'memfs' ? memfsUrl(state.logicalPath) : assetUrl(state.logicalPath);
      if (!url) {
        continue;
      }
      if (kind === 'memfs') {
        if (state.objectUrl) {
          try { URL.revokeObjectURL(state.objectUrl); } catch (e) {}
        }
        state.objectUrl = url;
      }
      try {
        audio.src = url;
        audio.load();
      } catch (e) {
        continue;
      }
      return true;
    }
    return false;
  }

  function ensureAudio() {
    if (!sharedAudio && typeof Audio !== 'undefined') {
      sharedAudio = new Audio();
      sharedAudio.preload = 'auto';
      sharedAudio.addEventListener('ended', function () {
        if (state.audio === sharedAudio && !state.loop) {
          state.ended = true;
          state.playing = false;
        }
      });
      sharedAudio.addEventListener('error', function () {
        if (state.audio !== sharedAudio || !state.logicalPath) {
          return;
        }
        if (loadNextSource(sharedAudio)) {
          if (state.pendingPlay) {
            tryPlay();
          }
          return;
        }
        state.failed = true;
        state.ended = true;
        state.playing = false;
        if (window.console && window.console.warn) {
          window.console.warn('JSMugenBgm: unable to load ' + state.logicalPath);
        }
      });
    }
    return sharedAudio;
  }

  function cleanupAudio() {
    state.audio = null;
    if (sharedAudio) {
      try {
        sharedAudio.pause();
        sharedAudio.removeAttribute('src');
        sharedAudio.load();
      } catch (e) {}
    }
    if (state.objectUrl) {
      try { URL.revokeObjectURL(state.objectUrl); } catch (e) {}
      state.objectUrl = null;
    }
    state.logicalPath = '';
    state.candidates = [];
    state.candidateIndex = 0;
    state.ended = false;
    state.failed = false;
    state.pendingPlay = false;
    state.playing = false;
    state.paused = false;
  }

  function load(path, preferMemfs, loop) {
    var audio;
    cleanupAudio();
    audio = ensureAudio();
    if (!audio) {
      return false;
    }
    state.audio = audio;
    state.logicalPath = normalizePath(path);
    bindGesture();
    state.loop = !!loop;
    state.candidates = preferMemfs ? ['memfs', 'assets'] : ['assets', 'memfs'];
    state.candidateIndex = 0;
    audio.loop = state.loop;
    audio.volume = state.volume;
    audio.muted = state.muted;
    if (!loadNextSource(audio)) {
      state.failed = true;
      state.ended = true;
      return false;
    }
    tryPlay();
    return true;
  }

  function play() {
    return tryPlay();
  }

  function pause() {
    state.pendingPlay = false;
    state.paused = true;
    if (state.audio) {
      try { state.audio.pause(); } catch (e) {}
    }
    return true;
  }

  function resume() {
    state.paused = false;
    if (state.audio && (state.ended || state.audio.ended)) {
      state.ended = false;
      try { state.audio.currentTime = 0; } catch (e) {}
    }
    return tryPlay();
  }

  function stop() {
    state.pendingPlay = false;
    state.paused = false;
    state.playing = false;
    state.ended = false;
    if (state.audio) {
      try {
        state.audio.pause();
        state.audio.currentTime = 0;
      } catch (e) {}
    }
    return true;
  }

  function rewind() {
    state.ended = false;
    if (state.audio) {
      try { state.audio.currentTime = 0; } catch (e) {}
    }
    return true;
  }

  function seek(seconds) {
    if (state.audio && typeof seconds === 'number' && isFinite(seconds)) {
      try { state.audio.currentTime = Math.max(0, seconds); } catch (e) {}
    }
    return true;
  }

  function setLoop(loop) {
    state.loop = !!loop;
    if (state.audio) {
      state.audio.loop = state.loop;
    }
  }

  function setVolume(percent) {
    if (!(percent >= 0)) {
      percent = 0;
    } else if (percent > 100) {
      percent = 100;
    }
    state.volume = percent / 100;
    if (state.audio) {
      state.audio.volume = state.volume;
    }
  }

  function setMute(muted) {
    state.muted = !!muted;
    if (state.audio) {
      state.audio.muted = state.muted;
    }
  }

  function isEnded() {
    return !!(state.ended || (state.audio && state.audio.ended));
  }

  function isPlaying() {
    return !!(state.audio && state.playing && !state.ended);
  }

  function isPaused() {
    return !!(state.audio && state.paused);
  }

  function close() {
    cleanupAudio();
  }

  window.JSMugenBgm = {
    load: load,
    play: play,
    pause: pause,
    resume: resume,
    stop: stop,
    rewind: rewind,
    seek: seek,
    setLoop: setLoop,
    setVolume: setVolume,
    setMute: setMute,
    isEnded: isEnded,
    isPlaying: isPlaying,
    isPaused: isPaused,
    close: close,
    testAudio: testAudio
  };
})();
