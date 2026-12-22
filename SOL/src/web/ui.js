/* Screen, mouse, touch, menus and dialogs. */
(() => {
const $ = s => document.querySelector(s);
const canvas = $('#c'), ctx = canvas.getContext('2d', { alpha: false }), board = $('#board'), shade = $('#shade');
const atlas = new Image(), store = {
  get: k => { try { return localStorage.getItem('sol.' + k); } catch (e) { return null; } },
  set: (k, v) => { try { localStorage.setItem('sol.' + k, v); } catch (e) {} }
};
const android = window.Android;
let W = 585, H = 402, zoom = 1, k = 1, message = '', pointer = null, drawing = false, show = null;

/* Currency of the user's region, as the original took it from Windows */
const REGION = { AT: 'EUR', BE: 'EUR', DE: 'EUR', ES: 'EUR', FI: 'EUR', FR: 'EUR', IE: 'EUR', IT: 'EUR', NL: 'EUR', PT: 'EUR',
  SE: 'SEK', NO: 'NOK', DK: 'DKK', GB: 'GBP', JP: 'JPY', CH: 'CHF', PL: 'PLN' };
function money(n) {
  let lang = navigator.language || 'en-US', cur = 'USD';
  try { cur = REGION[new Intl.Locale(lang).maximize().region] || 'USD'; } catch (e) {}
  try {
    return new Intl.NumberFormat(lang, { style: 'currency', currency: cur, currencyDisplay: 'narrowSymbol',
      maximumFractionDigits: 0, minimumFractionDigits: 0, useGrouping: false }).format(n);
  } catch (e) { return (n < 0 ? '-$' : '$') + Math.abs(n); }
}

const G = createGame(win), O = G.O, S = G.S, P = G.P;
const saved = store.get('options');
if (saved !== null) G.unpackOptions(+saved);
O.back = Math.min(Math.max(53 + (+store.get('back') || 1 + Math.floor(Math.random() * 12)), 54), 65);
const saveGame = () => { store.set('game', show ? '' : G.save()); store.set('gameBack', O.back); };

/* ---------------- drawing ---------------- */
function sprite(c, id, x, y) {
  const a = ATLAS_POS[id];
  c.drawImage(atlas, a[0], a[1], a[2], a[3], x, y, a[2], a[3]);
}
const drawCard = (x, y, c) => sprite(ctx, c.up ? (c.id & 3) * 13 + (c.id >> 2) + 1 : O.back, x, y);
function drawPile(i, n) {
  const p = P[i], l = p.rc.l;
  if (!n && i === DECK) sprite(ctx, O.scoring === VEGAS && G.recycles === O.draw - 1 ? 67 : 68, l, p.rc.t);
  if (!n && p.cls === C_FOUND) sprite(ctx, 53, l, p.rc.t);
  for (let j = 0; j < n; j++)
    if (j === n - 1 || p.c[j].x !== p.c[j + 1].x || p.c[j].y !== p.c[j + 1].y) drawCard(l + p.c[j].x, p.c[j].y, p.c[j]);
  if (i !== DECK || !n) return;
  const x = l + p.c[n - 1].x, y = p.c[n - 1].y, a = ANIM[O.back];
  ctx.fillStyle = '#008000';
  ctx.fillRect(x + DX - 1, y + DY - 2, 1, 2); ctx.fillRect(x + DX - 2, y + DY - 1, 1, 1);
  if (a && G.animFrame >= 0) {
    const id = a[4][G.animFrame], own = id === O.back, q = ATLAS_POS[id];
    const w = Math.min(a[2], q[2] - (own ? a[0] : 0));      /* the castle's area is wider than its picture; GDI clips it */
    ctx.drawImage(atlas, q[0] + (own ? a[0] : 0), q[1] + (own ? a[1] : 0), w, a[3], x + a[0], y + a[1], w, a[3]);
  }
}
function clear() { ctx.fillStyle = '#008000'; ctx.fillRect(0, 0, W + 1, H + 1); }
function invert(x, y, w, h) {
  ctx.globalCompositeOperation = 'difference'; ctx.fillStyle = '#fff';
  ctx.fillRect(x, y, w, h);
  ctx.globalCompositeOperation = 'source-over';
}
function draw() {
  drawing = false;
  if (show) return;
  clear();
  if (!G.dealt) return;
  for (let i = 0; i < PILES; i++) drawPile(i, i === S.src && !O.outline ? S.i : P[i].c.length);
  if (S.src >= 0) {
    const x = S.x + S.dx, y = S.y + S.dy, step = CLS[P[S.src].cls][2];
    if (!O.outline) for (let i = 0; i < S.n; i++) drawCard(x, y + i * step, P[S.src].c[S.i + i]);
    else {
      if (S.dst >= 0) {
        const p = P[S.dst], c = p.c[p.c.length - 1];
        invert(p.rc.l + (c ? c.x : 0), c ? c.y : p.rc.t, DX, DY);
      }
      if (S.moved) {
        const h = (S.n - 1) * step + DY;
        invert(x, y + 1, 1, h - 1); invert(x + DX, y + 1, 1, h - 1); invert(x, y + h, DX + 1, 1);
        for (let i = 0; i < S.n; i++) invert(x + (i ? 1 : 0), y + i * step, DX + (i ? -1 : 1), 1);
      }
    }
  }
  if (pointer) {                  /* the arrow that keyboard and gamepad move */
    ctx.beginPath();
    [[0, 0], [0, 17], [4, 13], [7, 19], [10, 18], [7, 12], [12, 12]].forEach(([a, b], i) => ctx[i ? 'lineTo' : 'moveTo'](pointer[0] + a, pointer[1] + b));
    ctx.closePath();
    ctx.fillStyle = '#fff'; ctx.fill(); ctx.strokeStyle = '#000'; ctx.lineWidth = 1.2; ctx.stroke();
  }
}
function status() {
  $('#status').hidden = !O.status;
  $('#msg').textContent = message;
  const s = $('#score');
  s.textContent = '';
  if (O.scoring !== NOSCORE) {
    const v = document.createElement('span');
    v.textContent = O.scoring === VEGAS ? money(G.score) : G.score;
    if (G.score < 0) v.className = 'neg';
    s.append('Score: ', v, ' ');
  }
  if (O.timed) s.append('Time: ' + (G.ticks >> 2));
}
function update() {
  if (!drawing) { drawing = true; requestAnimationFrame(draw); }
  status();
}
function resize() {
  status();
  const w = board.clientWidth, h = board.clientHeight;
  if (!w || !h) return;
  zoom = Math.min(w / 585, h / 402);
  k = Math.min(Math.max(Math.ceil(zoom * (window.devicePixelRatio || 1) - .01), 1), 6);
  W = Math.floor(w / zoom); H = Math.floor(h / zoom);
  canvas.width = Math.ceil(w / zoom * k); canvas.height = Math.ceil(h / zoom * k);
  canvas.style.width = canvas.width / k * zoom + 'px'; canvas.style.height = canvas.height / k * zoom + 'px';
  ctx.setTransform(k, 0, 0, k, 0, 0);
  ctx.imageSmoothingEnabled = false;
  if (S.src >= 0) G.endDrag(true);
  G.resize(W);
  pointer = null;
  if (show) clear();
  update();
}

/* ---------------- winning ---------------- */
function win(bonus) {
  message = (O.scoring === STANDARD ? 'Bonus: ' + bonus + '  ' : '') + 'Click or press Esc to stop...';
  pointer = null;
  G.dealt = 1; draw(); G.dealt = 0;
  store.set('game', '');
  show = { i: 12, f: FOUND, card: null, last: performance.now() };
  status();
  requestAnimationFrame(bounce);
}
function bounce(now) {
  if (!show) return;
  let steps = Math.min(Math.floor((now - show.last) / 10), 10);      /* 100 steps a second */
  if (steps > 0) show.last = steps === 10 ? now : show.last + steps * 10;
  while (steps-- > 0) {
    let c = show.card;
    if (!c) {
      if (show.i < 0) return stopShow();
      const p = P[show.f], q = p.c[show.i];
      let vx = G.rnd() % 110 - 65;
      if (Math.abs(vx) < 15) vx = -20;
      c = show.card = { q, x: p.rc.l + q.x, y: q.y, vx, vy: G.rnd() % 110 - 75 };
      if (++show.f === TABL) { show.f = FOUND; show.i--; }
    }
    drawCard(c.x, c.y, c.q);
    c.x += Math.trunc(c.vx / 10); c.y += Math.trunc(c.vy / 10);
    c.vy += 3;
    if (c.y > H - DY && c.vy > 0) c.vy = Math.trunc(c.vy * 8 / -10);
    if (c.x <= -DX || c.x >= W) show.card = null;
  }
  requestAnimationFrame(bounce);
}
function stopShow() {
  if (!show) return;
  show = null;
  message = '';
  update();
  dialog('Solitaire', 'Deal Again?', [['Yes', () => command('deal')], ['No']]);
}

/* ---------------- dialogs ---------------- */
let closeDialog = null;
function dialog(title, content, buttons) {
  const d = document.createElement('div'), inner = document.createElement('div'), row = document.createElement('div');
  const h = document.createElement('h1');
  d.className = 'dlg'; d.setAttribute('role', 'dialog'); d.setAttribute('aria-label', title);
  h.textContent = title; inner.className = 'in'; row.className = 'btns';
  inner.append(content);
  closeDialog = action => { closeDialog = null; shade.hidden = true; shade.textContent = ''; if (action) action(); update(); };
  for (const [name, action] of buttons) {
    const b = document.createElement('button');
    b.className = 'b'; b.textContent = name;
    b.onclick = () => closeDialog(action);
    row.append(b);
  }
  d.append(h, inner, row);
  shade.replaceChildren(d);
  shade.hidden = false;
  (d.querySelector('[aria-pressed=true], input:checked') || row.firstChild).focus();
}
function optionsDialog() {
  const e = document.createElement('div');
  e.className = 'opts';
  e.innerHTML = `<fieldset><legend>Draw</legend><label><input type="radio" name="d" value="1">Draw One</label>
    <label><input type="radio" name="d" value="3">Draw Three</label></fieldset>
    <fieldset><legend>Scoring</legend><label><input type="radio" name="s" value="0">Standard</label>
    <label><input type="radio" name="s" value="1">Vegas</label><label><input type="radio" name="s" value="2">None</label></fieldset>
    <div><label><input type="checkbox" name="timed">Timed game</label><label><input type="checkbox" name="status">Status bar</label>
    <label><input type="checkbox" name="outline">Outline dragging</label></div>
    <div><label><input type="checkbox" name="keep">Keep score</label></div>`;
  const f = n => e.querySelector(`[name=${n}]`), val = n => +e.querySelector(`[name=${n}]:checked`).value;
  e.querySelector(`[name=d][value="${O.draw}"]`).checked = true;
  e.querySelector(`[name=s][value="${O.scoring}"]`).checked = true;
  for (const n of ['timed', 'status', 'outline', 'keep']) f(n).checked = !!O[n];
  const vegas = () => { f('keep').disabled = val('s') !== VEGAS; f('keep').parentNode.classList.toggle('off', f('keep').disabled); };
  e.onchange = vegas; vegas();
  dialog('Options', e, [['OK', () => {
    const again = val('d') !== O.draw || val('s') !== O.scoring || f('timed').checked !== !!O.timed;
    O.draw = val('d'); O.scoring = val('s');
    for (const n of ['timed', 'status', 'outline', 'keep']) O[n] = f(n).checked ? 1 : 0;
    store.set('options', G.packOptions());
    if (again) G.newDeal(1);
    resize(); saveGame();
  }], ['Cancel']]);
}
function backDialog() {
  const e = document.createElement('div');
  let back = O.back;
  const ok = () => { O.back = back; G.animFrame = -1; store.set('back', back - 53); };
  e.className = 'backs';
  for (const id of [54, 55, 60, 61, 58, 59, 56, 57, 62, 63, 64, 65]) {
    const b = document.createElement('button'), c = document.createElement('canvas');
    c.width = DX; c.height = DY;
    sprite(c.getContext('2d'), id, 0, 0);
    b.append(c);
    b.setAttribute('aria-label', 'Card back ' + (id - 53));
    b.setAttribute('aria-pressed', id === back);
    b.onfocus = b.onclick = () => { back = id; for (const x of e.children) x.setAttribute('aria-pressed', x === b); };
    b.ondblclick = () => closeDialog(ok);
    e.append(b);
  }
  dialog('Select Card Back', e, [['OK', ok], ['Cancel']]);
}
function helpDialog() {
  const e = document.createElement('div'), list = document.createElement('div'), text = document.createElement('div');
  e.className = 'help'; list.className = 'list'; text.className = 'text'; text.tabIndex = 0;
  HELP.forEach((t, i) => {
    const b = document.createElement('button');
    b.textContent = t.slice(0, t.indexOf('\n'));
    b.onclick = b.onfocus = () => { text.textContent = t; text.scrollTop = 0; for (const x of list.children) x.setAttribute('aria-pressed', x === b); };
    list.append(b);
    if (!i) b.onclick();
  });
  e.append(list, text);
  dialog('Solitaire Help', e, [['Close']]);
}
function aboutDialog() {
  const e = document.createElement('div');
  e.style.textAlign = 'center';
  e.innerHTML = '<p>Microsoft Solitaire 3.10</p><p>Developed for Microsoft by Wes Cherry</p><p style="font-weight:normal">Unofficial port, 2026</p>';
  dialog('About Solitaire', e, [['OK']]);
}

/* ---------------- menus ---------------- */
const menus = [...document.querySelectorAll('.menu')];
if (!android) { $('[data-cmd=exit]').remove(); $('#exitLine').remove(); }
function openMenu(m) {
  for (const x of menus) x.classList.toggle('open', x === m);
  if (m) $('[data-cmd=undo]').disabled = !G.U;
  if (message && !show) message = '';
  status();
}
function command(cmd) {
  openMenu(null);
  if (document.activeElement) document.activeElement.blur();
  if (show || closeDialog || S.src >= 0) return;
  if (cmd === 'deal') { pointer = null; G.newDeal(0); }
  if (cmd === 'undo') G.undo();
  if (cmd === 'deck' && G.dealt) { G.started = 1; G.clickDeck(false); }
  if (cmd === 'back') backDialog();
  if (cmd === 'options') optionsDialog();
  if (cmd === 'help') helpDialog();
  if (cmd === 'about') aboutDialog();
  if (cmd === 'exit' && android) { saveGame(); android.exit(); }
  update(); saveGame();
}
for (const m of menus) {
  m.querySelector('[data-menu]').onclick = () => { if (show) return stopShow(); openMenu(m.classList.contains('open') ? null : m); };
  m.onpointerenter = e => { if (e.pointerType === 'mouse' && menus.some(x => x.classList.contains('open'))) openMenu(m); };
}
for (const b of document.querySelectorAll('[data-cmd]')) {
  b.onclick = () => command(b.dataset.cmd);
  b.onfocus = b.onpointerenter = () => { message = b.dataset.tip; status(); };
}

/* ---------------- mouse and touch ---------------- */
let active = null, lastDown = { t: 0, x: 0, y: 0 };
const at = e => { const r = canvas.getBoundingClientRect(); return [Math.floor((e.clientX - r.left) / zoom), Math.floor((e.clientY - r.top) / zoom)]; };
const cheat = e => e.altKey && e.ctrlKey && e.shiftKey;
canvas.addEventListener('pointerdown', e => {
  if (show) { stopShow(); return; }
  if (menus.some(m => m.classList.contains('open'))) { openMenu(null); return; }
  if (e.button || active !== null || !shade.hidden) return;
  if (S.src >= 0) G.endDrag(true);
  active = e.pointerId;
  canvas.setPointerCapture(active);
  pointer = null;
  const [x, y] = at(e), far = e.pointerType === 'mouse' ? 4 : 20;
  const twice = e.timeStamp - lastDown.t < 450 && Math.abs(x - lastDown.x) < far && Math.abs(y - lastDown.y) < far;
  lastDown = { t: twice ? 0 : e.timeStamp, x, y };
  if (twice) G.dbl(x, y, cheat(e)); else G.down(x, y, cheat(e));
  update();
});
canvas.addEventListener('pointermove', e => { if (e.pointerId === active) { G.move(...at(e)); update(); } });
function release(e, cancel) {
  if (e.pointerId !== active) return;
  active = null;
  if (cancel) G.endDrag(true); else G.up(...at(e));
  update(); saveGame();
}
canvas.addEventListener('pointerup', e => release(e, false));
canvas.addEventListener('pointercancel', e => release(e, true));
addEventListener('contextmenu', e => e.preventDefault());

/* ---------------- keyboard and gamepad ---------------- */
function key(name, shift, trick) {
  if (show) { stopShow(); return true; }
  const open = menus.findIndex(m => m.classList.contains('open')), arrows = { ArrowLeft: -1, ArrowUp: -1, ArrowRight: 1, ArrowDown: 1 };
  if (closeDialog || open >= 0) {
    const box = closeDialog ? shade : menus[open];
    if (name === 'Escape') { if (closeDialog) closeDialog(); else openMenu(null); return true; }
    if (open >= 0 && !closeDialog && (name === 'ArrowLeft' || name === 'ArrowRight')) {
      openMenu(menus[1 - open]); menus[1 - open].querySelector('.items button:enabled').focus();
      return true;
    }
    const all = [...box.querySelectorAll(closeDialog ? 'button, input, .text' : '.items button')].filter(b => !b.disabled);
    let i = all.indexOf(document.activeElement);
    const step = name === 'Tab' ? (shift ? -1 : 1) : arrows[name];
    if (step) {
      const el = all[i], row = el && el.closest('.backs') && /Up|Down/.test(name) ? 6 : 1;
      if (el && el.classList.contains('text') && /Up|Down/.test(name)) { el.scrollTop += step * 60; return true; }
      all[i < 0 ? 0 : Math.min(Math.max(i + step * row, 0), all.length - 1)].focus();
      return true;
    }
    if (name === 'Enter' || name === ' ') {
      const el = document.activeElement;
      if (el && el.closest('.backs')) shade.querySelector('.btns button').click();
      else if (el && all.includes(el)) el.click();
      else if (closeDialog) shade.querySelector('.btns button').click();
      return true;
    }
    return false;
  }
  if (active !== null) return false;
  const pt = G.key(name, shift, trick);
  if (!pt) return false;
  pointer = show ? null : pt;
  update(); saveGame();
  return true;
}
addEventListener('keydown', e => {
  if (['Shift', 'Control', 'Alt', 'Meta'].includes(e.key)) return;
  if ((e.ctrlKey || e.metaKey) && e.key.toLowerCase() === 'z') { e.preventDefault(); command('undo'); return; }
  if ((e.ctrlKey || e.altKey || e.metaKey) && !cheat(e)) return;
  if (key(e.key, e.shiftKey, cheat(e))) e.preventDefault();
});
/* called by the Android app */
window.solKey = (name, shift) => { key(name, !!shift, false); };
window.solCommand = cmd => {
  if (cmd !== 'menu') return command(cmd);
  if (show) return stopShow();
  if (closeDialog || S.src >= 0) return;
  const m = menus.some(x => x.classList.contains('open')) ? null : menus[0];
  openMenu(m);
  if (m) m.querySelector('.items button').focus();
};
window.solBack = () => {        /* true if there was something to close */
  if (show) { stopShow(); return true; }
  if (closeDialog) { closeDialog(); return true; }
  if (menus.some(m => m.classList.contains('open'))) { openMenu(null); return true; }
  if (S.src >= 0) { G.endDrag(true); update(); return true; }
  return false;
};

/* ---------------- start ---------------- */
setInterval(() => { if (!document.hidden && G.timer()) update(); }, 250);
document.addEventListener('visibilitychange', () => { if (document.hidden) saveGame(); });
addEventListener('pagehide', saveGame);
new ResizeObserver(resize).observe(board);
atlas.onload = () => {
  resize();
  const old = store.get('game');
  if (!old || !G.load(old)) G.newDeal(0);
  else O.back = Math.min(Math.max(+store.get('gameBack') || O.back, 54), 65);   /* same back as when it was left */
  resize();
  document.body.dataset.ready = 1;
};
atlas.src = ATLAS_SRC;
window.solGame = G;
})();
