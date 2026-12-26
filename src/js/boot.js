(function () {
  'use strict';

  var canvas   = document.getElementById('canvas');
  var traceKey = 'jsmugen.trace';
  var traceText = '';
  var traceEl  = document.getElementById('trace');
  var statusEl = document.getElementById('status');

  if (traceEl) {
    try {
      var previousTrace = window.localStorage.getItem(traceKey);
      if (previousTrace) {
        console.log('Previous run trace:\n' + previousTrace);
      }
    } catch (e) {
      // Local storage may be unavailable; tracing still works for this run.
    }
  }

  function postTrace(text) {
    try {
      var url = window.location.protocol + '//' + window.location.host + '/__pm__/log';
      fetch(url, {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify({ text: text })
      });
    } catch (e) {
      // Ignore post failures.
    }
  }

  function appendTrace(text) {
    traceText += text + '\n';
    if (traceText.length > 12000) {
      traceText = traceText.slice(-12000);
    }
    try {
      window.localStorage.setItem(traceKey, traceText);
    } catch (e) {
      // Ignore storage errors.
    }
    if (traceEl) {
      traceEl.textContent = traceText;
    }
  }

  function reportError(err) {
    var message = err && err.message ? err.message : String(err);
    if (statusEl) {
      statusEl.textContent = 'Error: ' + message;
    }
    if (window.JSMugenAssetFS) {
      window.JSMugenAssetFS.showStatus('Error: ' + message);
    }
    if (window.console && window.console.error) {
      window.console.error(err);
    }
  }

  function makeModuleConfig() {
    var Module = {
      canvas: canvas,
      thisProgram: 'mugen.exe',
      arguments: [],

      print: function (text) {
        appendTrace(text);
        postTrace(text);
        if (window.console && window.console.log) {
          window.console.log(text);
        }
      },

      printErr: function (text) {
        appendTrace(text);
        postTrace(text);
        if (window.console && window.console.error) {
          window.console.error(text);
        }
      },

      onAbort: function (reason) {
        reportError('Aborted: ' + reason);
      },

      preRun: [function (Module) {
        traceText = '';
        try {
          window.localStorage.removeItem(traceKey);
        } catch (e) {
          // Ignore storage errors.
        }
        if (!window.JSMugenAssetFS) {
          return;
        }
        Module.addRunDependency('assets');
        window.JSMugenAssetFS.load(Module).then(function () {
          Module.removeRunDependency('assets');
          // Emscripten will now call main() automatically (when
          // INVOKE_RUN is not set to 0 in build.sh).
        }, function (err) {
          reportError(err);
          Module.removeRunDependency('assets');
        });
      }],

      // NOTE: do NOT call Module.callMain() from preRun — that triggers
      // "native function __main_argc_argv called before runtime initialization".
      // With -sINVOKE_RUN=0 you would call it from onRuntimeInitialized
      // after the assets dependency is released (see commented block below).
    };
    return Module;
  }

  function start() {
    if (typeof window.MugenFactory !== 'function') {
      reportError(new Error('MugenFactory global not found — check EXPORT_NAME in build.sh'));
      return Promise.reject(new Error('missing factory'));
    }
    var Module = makeModuleConfig();
    window.JSMugenModule = Module;

    return window.MugenFactory(Module).then(function (instance) {
      window.JSMugenModule = instance;
      window.JSMugenModuleReady = instance;
      return instance;
    }, function (err) {
      reportError(err);
      throw err;
    });
  }

  window.JSMugenBoot = { start: start };
})();