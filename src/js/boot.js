(async function () {
  'use strict';

  var canvas = document.getElementById('canvas');
  var traceKey = 'jsmugen.trace';
  var traceText = '';
  var traceEl = document.getElementById('trace');
  var showTrace = false;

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
    const url = `${window.location.protocol}//${window.location.host}/__pm__/log`;
    
    fetch(url, {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ text })
    });
  }

  function appendTrace(text) {
    traceText += text + '\n';
    if (traceText.length > 12000) {
      traceText = traceText.slice(-12000);
    }
    try {
      window.localStorage.setItem(traceKey, traceText);
    } catch (e) {
      // Ignore storage quota/availability errors while tracing.
    }
  }

  function reportError(err) {
    var message = err && err.message ? err.message : String(err);
    if (window.JSMugenAssetFS) {
      window.JSMugenAssetFS.showStatus('Error: ' + message);
    }
    if (window.console && window.console.error) {
      window.console.error(err);
    }
  }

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
    }
  };
  
  Module.preRun = [function () {
    traceText = '';
    try {
      window.localStorage.removeItem(traceKey);
    } catch (e) {
      // Ignore storage errors.
    }
    Module.addRunDependency('assets');
    window.JSMugenAssetFS.load(Module).then(function () {
      Module.removeRunDependency('assets');
    }, function (err) {
      reportError(err);
      Module.removeRunDependency('assets');
    });
  }];

  window.Module = Module;
  window.JSMugenModule = Module;
})();
