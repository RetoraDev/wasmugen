(function() {
  const KEY = {
    up: 273, down: 274, left: 276, right: 275,
    A: 44, B: 46, C: 47, X: 108, Y: 59, Z: 39,
    START: 19,
    SELECT: 115,
    BACK: 27
  };
  function sendKey(code, down) {
    const M = window.JSMugenModule;
    if (M && typeof M._Keyboard_HandleKey === 'function') {
      M._Keyboard_HandleKey(code, down ? 1 : 0);
    }
  }
  const controls = document.querySelector('.controls');
  let touchActive = false;
  window.addEventListener('pointerdown', function() {
    if (!touchActive) {
      touchActive = true;
      controls.classList.add('visible');
    }
  });
  window.addEventListener('keydown', function() {
    touchActive = false;
    controls.classList.remove('visible');
  });

  // D-Pad
  const dpad = document.getElementById('dpad');
  const thumb = dpad.querySelector('.dpad-thumb');
  const DPAD_DEADZONE = 0.22;
  let dpadPointerId = null;
  let dpadCenter = { x: 0, y: 0 };
  let dpadRadius = 0;
  let dpadState = { up: false, down: false, left: false, right: false };
  function dpadSetDirection(dx, dy, active) {
    const len = Math.hypot(dx, dy);
    let u = false, d = false, l = false, r = false;
    if (active && len > DPAD_DEADZONE * dpadRadius) {
      const nx = dx / len, ny = dy / len;
      if (nx >  0.38) r = true;
      if (nx < -0.38) l = true;
      if (ny >  0.38) d = true;
      if (ny < -0.38) u = true;
    }
    if (u !== dpadState.up)    { dpadState.up = u;    sendKey(KEY.up, u); }
    if (d !== dpadState.down)  { dpadState.down = d;  sendKey(KEY.down, d); }
    if (l !== dpadState.left)  { dpadState.left = l;  sendKey(KEY.left, l); }
    if (r !== dpadState.right) { dpadState.right = r; sendKey(KEY.right, r); }
  }
  function dpadHandleMove(clientX, clientY) {
    const dx = clientX - dpadCenter.x;
    const dy = clientY - dpadCenter.y;
    const len = Math.hypot(dx, dy);
    const max = dpadRadius * 0.6;
    const clamped = Math.min(len, max);
    const angle = Math.atan2(dy, dx);
    const tx = Math.cos(angle) * clamped;
    const ty = Math.sin(angle) * clamped;
    thumb.style.transform = 'translate(calc(-50% + ' + tx + 'px), calc(-50% + ' + ty + 'px))';
    dpadSetDirection(dx, dy, true);
  }
  function dpadReset() {
    thumb.style.transform = 'translate(-50%, -50%)';
    dpadSetDirection(0, 0, false);
    dpad.classList.remove('active');
    dpadPointerId = null;
  }
  dpad.addEventListener('pointerdown', function(e) {
    if (dpadPointerId !== null) return;
    e.preventDefault();
    dpadPointerId = e.pointerId;
    dpad.setPointerCapture(e.pointerId);
    const rect = dpad.getBoundingClientRect();
    dpadCenter = { x: rect.left + rect.width / 2, y: rect.top + rect.height / 2 };
    dpadRadius = rect.width / 2;
    dpad.classList.add('active');
    dpadHandleMove(e.clientX, e.clientY);
  });
  dpad.addEventListener('pointermove', function(e) {
    if (e.pointerId !== dpadPointerId) return;
    e.preventDefault();
    dpadHandleMove(e.clientX, e.clientY);
  });
  function dpadEnd(e) {
    if (e.pointerId !== dpadPointerId) return;
    e.preventDefault();
    dpadReset();
  }
  dpad.addEventListener('pointerup', dpadEnd);
  dpad.addEventListener('pointercancel', dpadEnd);
  dpad.addEventListener('lostpointercapture', function(e) {
    if (e.pointerId === dpadPointerId) dpadReset();
  });

  // Buttons
  const pointerToBtn = new Map();
  document.querySelectorAll('[data-btn]').forEach(function(el) {
    const name = el.dataset.btn;
    if (!(name in KEY)) return;
    function setButton(pressed) {
      el.classList.toggle('active', pressed);
      sendKey(KEY[name], pressed);
    }
    el.addEventListener('pointerdown', function(e) {
      e.preventDefault();
      el.setPointerCapture(e.pointerId);
      pointerToBtn.set(e.pointerId, name);
      setButton(true);
    });
    function release(e) {
      if (pointerToBtn.get(e.pointerId) === name) {
        pointerToBtn.delete(e.pointerId);
        setButton(false);
      }
    }
    el.addEventListener('pointerup', release);
    el.addEventListener('pointercancel', release);
    el.addEventListener('lostpointercapture', release);
  });
})();