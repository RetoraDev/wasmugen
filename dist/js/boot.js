(function () {
  'use strict';

  var canvas   = document.getElementById('canvas');
  var statusEl = document.getElementById('status');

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
        if (window.console && window.console.log) {
          window.console.log(text);
        }
      },

      printErr: function (text) {
        if (window.console && window.console.error) {
          window.console.error(text);
        }
      },

      onAbort: function (reason) {
        reportError('Aborted: ' + reason);
      },

      preRun: [function (Module) {
        if (!window.JSMugenAssetFS) {
          return;
        }
        Module.addRunDependency('assets');
        window.JSMugenAssetFS.load(Module).then(function () {
          Module.removeRunDependency('assets');
        }, function (err) {
          reportError(err);
          Module.removeRunDependency('assets');
        });
      }],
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
      window.Module = instance;
      window.ModuleReady = instance;
      instance.callMain();
      return instance;
    }, function (err) {
      reportError(err);
      throw err;
    });
  }
  
  window.onbeforeunload = function () {
    var Module = window.ModuleReady;
    if (Module) {
      console.log('Exiting now');
      Module._shutdown();
    }
  };

  window.JSMugenBoot = { start: start };
})();