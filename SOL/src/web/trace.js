/* Plays 2000 random games; prints a checksum per game to compare with sol.c. */
const { createGame, PILES, DECK, WASTE, FOUND, TABL } = require('./game.js');
const G = createGame(), O = G.O, P = G.P;
let r = 7, wins = 0;
const R = m => { r = (Math.imul(r, 1664525) + 1013904223) >>> 0; return (r >>> 16) % m; };
const last = k => P[k].c[P[k].c.length - 1];
const tX = k => P[k].rc.l + (last(k) ? last(k).x : 0) + 40, tY = k => (last(k) ? last(k).y : P[k].rc.t) + 60;
const drag = (x, y, x2, y2) => { G.down(x, y); G.move(x + x2 >> 1, y + y2 >> 1); G.up(x2, y2); };
const click = k => { G.down(tX(k), tY(k)); G.up(tX(k), tY(k)); };
const put = (k, suit, rank) => { G.P[k].c.push({ id: (rank - 1) * 4 + suit, up: 1, x: 0, y: 0 }); };
const keys = ['Tab', 'ArrowLeft', 'ArrowRight', 'ArrowUp', 'ArrowDown', 'Home', 'End', 'Enter', ' ', 'Escape'];
for (let g = 1; g <= 2000; g++) {
  O.scoring = R(3); O.draw = R(2) ? 1 : 3; O.timed = R(2); O.keep = R(2); O.back = 54 + R(12);
  G.resize(400 + R(1500)); G.seed = g; G.deal(R(2));
  if (g % 10 === 0) {
    for (const p of P) p.c = [];
    for (let f = 0; f < 4; f++) for (let k = 1; k <= 12; k++) { put(FOUND + f, f, k); const c = last(FOUND + f), q = k - 1 >> 2; c.x = 2 * q; c.y = 5 + q; }
    for (let f = 0; f < 4; f++) { put(TABL + f, f, 13); last(TABL + f).y = 107; }
  }
  let h = 2166136261;
  const H = v => { h = Math.imul(h ^ v, 16777619) >>> 0; };
  for (let i = 0; i < 300 && G.dealt; i++) {
    const k = R(22), a = WASTE + R(12), b = FOUND + R(11);
    if (k < 7) drag(tX(a), tY(a), tX(b), tY(b));
    else if (k < 11) { const x = R(1900), y = R(420), x2 = R(1900), y2 = R(420); drag(x, y, x2, y2); }
    else if (k < 14) click(DECK);
    else if (k < 16) { const x = tX(a), y = tY(a); G.dbl(x, y); G.up(x, y); }
    else if (k < 18) click(a);
    else if (k < 20) { for (let j = 0; j < 6; j++) G.key(keys[R(10)]); G.key('Escape'); }
    else if (k < 21) G.undo();
    else for (let j = 0; j < 30; j++) G.timer();
    for (const p of P) { H(p.c.length); for (const c of p.c) { H(c.id); H(c.up); H(c.x); H(c.y); } }
    H(G.score); H(G.ticks); H(G.recycles); H(G.dealt); H(G.started); H(G.U ? 1 : 0); H(G.kbPile); H(G.kbCard); H(G.animFrame);
  }
  wins += G.won;
  console.log(`${g} ${h.toString(16).padStart(8, '0')} ${G.score}`);
}
console.log('wins ' + wins);
