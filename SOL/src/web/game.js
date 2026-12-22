/* Game logic of Microsoft Solitaire 3.10; a line-by-line port of ..\sol.c, without any drawing. */
'use strict';
const DX = 71, DY = 96;
const DECK = 0, WASTE = 1, FOUND = 2, TABL = 6, PILES = 13;
const C_DECK = 1, C_WASTE = 2, C_FOUND = 3, C_TABL = 4;
const STANDARD = 0, VEGAS = 1, NOSCORE = 2;
const E_TIME = 0, E_PASS = 1, E_HOME = 2, E_TABL = 3, E_FLIP = 4, E_BACK = 5, E_DEAL = 6, E_BONUS = 7;
const AWARD = [[-2, -20, 10, 5, 5, -15, 0, 0], [0, 0, 5, 0, 0, -5, -52, 0]];
/* upMod, upX, upY, downMod, downX, downY */
const CLS = [null, [1, 0, 0, 10, 2, 1], [1, 14, 1, 10, 2, 1], [4, 2, 1, 1, 0, 0], [1, 0, 15, 1, 0, 3]];
/* animated backs: x, y, w, h, frames */
const ANIM = {
  65: [32, 32, 32, 22, [678, 679, 678, 65]], 63: [42, 12, 36, 12, [680, 63]],
  64: [47, 1, 14, 12, [681, 682, 681, 64]], 56: [24, 40, 24, 7, [683, 684, 683, 56]]
};

function createGame(onWin) {
  const O = { status: 1, timed: 1, keep: 0, scoring: STANDARD, draw: 3, outline: 0, back: 54 };
  const G = { P: [], dealt: 0, started: 0, score: 0, ticks: 0, recycles: 0, won: 0, gap: 11, U: null,
              S: { src: -1, dst: -1, i: 0, n: 0, dx: 0, dy: 0, x: 0, y: 0, moved: 0, tracking: 0 },
              kbPile: 0, kbCard: 0, animFrame: -1, seed: 1, O };
  const S = G.S;
  let P = G.P;
  for (let i = 0; i < PILES; i++)
    P.push({ cls: i === DECK ? C_DECK : i === WASTE ? C_WASTE : i < TABL ? C_FOUND : C_TABL, rc: null, c: [] });

  const rnd = G.rnd = () => { G.seed = (Math.imul(G.seed, 0x343FD) + 0x269EC3) >>> 0; return G.seed >>> 16 & 0x7FFF; };
  const clamp = (v, lo, hi) => v > hi ? hi : v < lo ? lo : v;
  const copy = c => c.map(k => ({ ...k }));

  G.resize = width => {
    G.gap = Math.max(Math.trunc((width - 7 * DX) / 8), 11);
    const g = G.gap, step = g + DX, r = (l, t, w, h) => ({ l, t, r: l + w, b: t + h });
    P[DECK].rc = r(g, 5, DX + 10, DY + 5);
    P[WASTE].rc = r(g + step, 5, 103, DY + 5);
    for (let i = 0; i < 4; i++) P[FOUND + i].rc = r(3 * DX + 4 * g + i * step, 5, DX + 6, DY + 5);
    for (let i = 0; i < 7; i++) P[TABL + i].rc = r(g + i * step, 107, DX, 294);
  };

  function place(p, i, pack, hold) {
    let x = 0, y = p.rc.t;
    if (i > 0) {
      x = p.c[i - 1].x; y = p.c[i - 1].y;
      if (!hold) i--;
    }
    for (; i < p.c.length; i++) {
      const k = CLS[p.cls], o = p.c[i].up && !pack ? 0 : 3;
      p.c[i].x = x; p.c[i].y = y;
      if (i % k[o] === k[o] - 1) { x += k[o + 1]; y += k[o + 2]; }
    }
  }
  function moveCards(from, i, to) {
    const at = to.c.length, waste = to.cls === C_WASTE;
    if (waste) place(to, Math.max(at - 3, 0), 1, 0);
    to.c.push(...from.c.splice(i));
    place(to, at, 0, waste);
  }
  const turn = (p, i, up) => { for (; i < p.c.length; i++) p.c[i].up = up; };
  const reverse = (p, i) => { p.c.push(...p.c.splice(i).reverse()); };

  function addScore(event) {
    if (O.scoring === NOSCORE) return 0;
    let v = AWARD[O.scoring][event];
    if (O.scoring === STANDARD) {
      if (event === E_BONUS && O.timed) v = G.ticks < 120 ? 0 : Math.trunc(20000 / (G.ticks >> 2)) * 35;
      if (event === E_PASS) {
        if (O.draw === 1 && G.recycles > 0) v = -100;
        else if (O.draw !== 3 || G.recycles <= 3) v = 0;
      }
    }
    G.score += v;
    if (O.scoring === STANDARD && G.score < 0) G.score = 0;
    return v;
  }
  function scoreMove(from, to) {
    from = P[from].cls; to = P[to].cls;
    if (to === C_DECK && from === C_WASTE) addScore(E_PASS);
    if (to === C_FOUND && (from === C_WASTE || from === C_TABL)) addScore(E_HOME);
    if (to === C_TABL && from === C_WASTE) addScore(E_TABL);
    if (to === C_TABL && from === C_FOUND) addScore(E_BACK);
  }
  function remember(a, b, recycled) {
    G.U = { a, b, pa: copy(P[a].c), pb: copy(P[b].c), score: G.score, recycles: G.recycles - recycled };
  }
  G.undo = () => {
    const u = G.U;
    if (!u || S.src >= 0) return;
    G.score = u.score; G.recycles = u.recycles;
    addScore(E_TIME);
    P[u.a].c = u.pa; P[u.b].c = u.pb;
    G.U = null;
  };

  function canDrop(src, i, dst) {
    const t = P[dst], id = P[src].c[i].id, last = t.c[t.c.length - 1];
    if (t.cls === C_FOUND) {
      if (P[src].c.length - i !== 1) return false;
      return last ? id === last.id + 4 : id < 4;
    }
    if (t.cls !== C_TABL) return false;
    if (id >= 48) return !last;
    if (!last || !last.up || last.id >> 2 !== (id >> 2) + 1) return false;
    const d = (id ^ last.id) & 3;
    return d !== 0 && d !== 3;
  }
  function checkWin() {
    for (let i = FOUND; i < TABL; i++) if (P[i].c.length !== 13) return;
    const bonus = addScore(E_BONUS);
    G.won = 1; G.U = null; G.dealt = 0;
    if (onWin) onWin(bonus);
  }
  function move(src, i, dst) {
    remember(src, dst, 0);
    moveCards(P[src], i, P[dst]);
    scoreMove(src, dst);
  }

  G.deal = fresh => {
    if (S.src >= 0) return;
    for (const p of P) p.c = [];
    const d = P[DECK];
    for (let i = 0; i < 52; i++) d.c.push({ id: i, up: 0, x: 0, y: 0 });
    for (let k = 0; k < 5; k++) for (let i = 0; i < 52; i++) {
      const j = rnd() % 52, t = d.c[i];
      d.c[i] = d.c[j]; d.c[j] = t;
    }
    place(d, 0, 0, 0);
    G.U = null;
    if (fresh || O.scoring !== VEGAS || !O.keep) G.score = 0;
    G.ticks = G.recycles = G.started = G.won = 0;
    S.dst = -1; S.tracking = 0;
    G.animFrame = -1;
    addScore(E_DEAL);
    for (let i = 0; i < 7; i++) for (let j = i; j < 7; j++) {
      if (i === j) turn(d, d.c.length - 1, 1);
      moveCards(d, d.c.length - 1, P[TABL + j]);
    }
    G.dealt = 1;
    G.kbPile = DECK; G.kbCard = d.c.length - 1;
  };
  G.newDeal = fresh => { G.seed = Math.floor(Date.now() / 1000) & 0x7FFF; G.deal(fresh); };

  function inCard(p, i, x, y) {
    const cx = p.rc.l + (i < 0 ? 0 : p.c[i].x), cy = i < 0 ? p.rc.t : p.c[i].y;
    return x >= cx && x < cx + DX && y >= cy && y < cy + DY;
  }
  G.clickDeck = cheat => {
    const d = P[DECK], w = P[WASTE];
    if (d.c.length) {
      const i = Math.max(d.c.length - (cheat ? 1 : O.draw), 0);
      remember(DECK, WASTE, 0);
      turn(d, i, 1);
      reverse(d, i);
      moveCards(d, i, w);
    } else {
      if (!w.c.length || (O.scoring === VEGAS && G.recycles === O.draw - 1)) return;
      G.recycles++;
      remember(WASTE, DECK, 1);
      turn(w, 0, 0);
      reverse(w, 0);
      scoreMove(WASTE, DECK);
      moveCards(w, 0, d);
    }
    G.animFrame = -1;
  };
  function pickUp(x, y) {
    S.tracking = 1;
    for (let k = WASTE; k < PILES; k++) {
      const p = P[k], r = p.rc;
      let i = p.c.length - 1;
      if (i < 0) continue;
      if (!p.c[i].up) {
        if (!inCard(p, i, x, y)) continue;
        G.U = null;
        p.c[i].up = 1;
        addScore(E_FLIP);
        return false;
      }
      if (x < r.l || x >= r.r || y < r.t || y >= r.b) continue;
      for (; i >= 0 && p.c[i].up; i--) {
        if (inCard(p, i, x, y)) {
          Object.assign(S, { src: k, dst: -1, i, n: p.c.length - i, dx: r.l + p.c[i].x - x, dy: p.c[i].y - y, x, y, moved: 0 });
          return true;
        }
        if (p.cls !== C_TABL) break;
      }
    }
    return false;
  }
  function onDown(x, y, cheat) {
    if (S.src >= 0 || !G.dealt) return false;
    G.started = 1;
    if (inCard(P[DECK], P[DECK].c.length - 1, x, y)) { G.clickDeck(cheat); return true; }
    return pickUp(x, y);
  }
  G.down = (x, y, cheat) => { if (!S.tracking) onDown(x, y, cheat); };
  G.move = (x, y) => {
    if (S.src < 0) return;
    if (x !== S.x || y !== S.y) S.moved = 1;
    S.x = x; S.y = y; S.dst = -1;
    const l = x + S.dx, t = y + S.dy;
    for (let k = FOUND; k < PILES && S.dst < 0; k++) {
      const p = P[k], c = p.c[p.c.length - 1];
      const b = c ? { l: p.rc.l + c.x, t: c.y, r: p.rc.l + c.x + DX, b: c.y + DY } : p.rc;
      if (k !== S.src && l < b.r && b.l < l + DX && t < b.b && b.t < t + DY && canDrop(S.src, S.i, k)) S.dst = k;
    }
  };
  const endDrag = G.endDrag = cancel => {
    const src = S.src, dst = S.dst;
    S.src = S.dst = -1;
    S.tracking = 0;
    if (src < 0) return;
    if (!cancel && dst >= 0) { move(src, S.i, dst); checkWin(); }
  };
  G.up = (x, y) => { G.move(x, y); endDrag(false); };
  G.dbl = (x, y, cheat) => {
    if (S.tracking || S.src >= 0 || !G.dealt) return;
    for (let k = WASTE; k < PILES; k++) {
      const i = P[k].c.length - 1;
      if (P[k].cls === C_FOUND || i < 0 || !P[k].c[i].up || !inCard(P[k], i, x, y)) continue;
      for (let f = FOUND; f < TABL; f++)
        if (canDrop(k, i, f)) { G.started = 1; move(k, i, f); checkWin(); return; }
    }
    onDown(x, y, cheat);
  };

  const mayStop = k => S.src < 0 || k >= FOUND;
  const goPile = k => { if (mayStop(k)) { G.kbPile = k; G.kbCard = Math.max(P[k].c.length - 1, 0); } };
  function nextPile(dir, byKind) {
    let k = G.kbPile;
    do k = (k + dir + PILES) % PILES;
    while (k !== G.kbPile && (!mayStop(k) || (byKind && P[k].cls === P[G.kbPile].cls)));
    goPile(k);
  }
  function nextCard(delta) {
    const p = P[G.kbPile], n = p.c.length;
    let up = 0;
    while (up < n && p.c[n - 1 - up].up) up++;
    const i = !n ? 0 : up ? clamp(G.kbCard + delta, n - up, n - 1) : n - 1;
    if (p.cls === C_TABL || !n || i === n - 1) G.kbCard = i;
  }
  function kbPoint() {
    const p = P[G.kbPile], i = Math.min(G.kbCard, p.c.length - 1);
    return [p.rc.l + 35 + (i > 0 ? p.c[i].x : 0), i > 0 ? p.c[i].y : p.rc.t];
  }
  /* Returns where the pointer should go, or null if the key is not used. */
  G.key = (key, shift, cheat) => {
    if (!G.dealt) return null;
    let pt;
    switch (key) {
    case 'Tab': nextPile(shift ? -1 : 1, true); break;
    case 'ArrowLeft': nextPile(-1, shift); break;
    case 'ArrowRight': nextPile(1, shift); break;
    case 'ArrowUp': nextCard(-1); break;
    case 'ArrowDown': nextCard(1); break;
    case 'Home': goPile(0); break;
    case 'End': goPile(PILES - 1); break;
    case 'Escape': endDrag(true); return kbPoint();
    case 'Enter': case ' ':
      if (S.src >= 0) { endDrag(false); if (G.dealt) goPile(G.kbPile); return kbPoint(); }
      nextCard(0);
      pt = kbPoint();
      if (!onDown(pt[0], pt[1], cheat)) { S.tracking = 0; return pt; }
      goPile(G.kbPile);
      break;
    default: return null;
    }
    pt = kbPoint();
    if (S.src >= 0 && P[G.kbPile].c.length) pt[1] += CLS[P[G.kbPile].cls][2];
    G.move(pt[0], pt[1]);
    return pt;
  };

  G.timer = () => {               /* every 250 ms */
    if (!O.timed || !G.dealt || !G.started) return false;
    if (G.ticks < 0x7FFE) G.ticks++;
    if (S.src < 0 && P[DECK].c.length) {
      const a = O.back, t = (G.ticks + 4) % (a === 64 ? 200 : 60);
      if (a === 56) G.animFrame = G.ticks % 4;
      else if (a === 63) G.animFrame = G.ticks % 2;
      else if (a === 64 || a === 65) { if (t < 4) G.animFrame = t; else if (t % 6 === 0) G.animFrame = 3; }
      else G.animFrame = -1;
    }
    if (G.ticks % 40 === 0) addScore(E_TIME);
    return true;
  };

  G.packOptions = () => (O.status ? 1 : 0) | (O.timed ? 2 : 0) | (O.outline ? 4 : 0) | (O.draw === 3 ? 8 : 0)
    | O.scoring << 4 | (O.keep ? 64 : 0);
  G.unpackOptions = v => {
    O.status = v & 1; O.timed = v >> 1 & 1; O.outline = v >> 2 & 1; O.draw = v & 8 ? 3 : 1;
    O.scoring = (v >> 4 & 3) % 3; O.keep = v >> 6 & 1;
  };
  /* A running game as text, so that it survives closing the page or the app */
  G.save = () => G.dealt ? JSON.stringify({ v: 1, p: P.map(p => p.c.map(c => [c.id, c.up, c.x, c.y])),
    s: [G.started, G.score, G.ticks, G.recycles], d: O.draw, m: O.scoring }) : '';
  G.load = text => {
    let g;
    try { g = JSON.parse(text); } catch (e) { return false; }
    if (!g || g.v !== 1 || g.d !== O.draw || g.m !== O.scoring || !Array.isArray(g.p) || g.p.length !== PILES) return false;
    const ids = g.p.flat().map(c => c[0]);
    if (ids.length !== 52 || new Set(ids).size !== 52 || ids.some(i => !(i >= 0 && i < 52))) return false;
    g.p.forEach((c, k) => { P[k].c = c.map(([id, up, x, y]) => ({ id, up, x, y })); });
    [G.started, G.score, G.ticks, G.recycles] = g.s;
    G.dealt = 1; G.U = null; G.won = 0; G.animFrame = -1;
    goPile(DECK);
    return true;
  };
  G.resize(585);
  return G;
}
if (typeof module !== 'undefined') module.exports = { createGame, PILES, DECK, WASTE, FOUND, TABL };
