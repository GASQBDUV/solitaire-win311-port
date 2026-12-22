/* Microsoft Solitaire 3.10 (Windows 3.1, Wes Cherry) as a native Win32 program.
 *
 * Reconstructed from the disassembly of SOL.EXE; "orig" gives the segment:offset
 * of the corresponding original routine.  See ..\DECOMP.md. */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <windowsx.h>
#include <shellapi.h>
#include <mmsystem.h>
#include <shlobj.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DX 71                   /* card size */
#define DY 96
#define GREEN RGB(0, 128, 0)

enum { ID_DEAL = 1000, ID_UNDO, ID_BACK, ID_OPTIONS, ID_EXIT, ID_ABOUT = 2000,
       ID_HELP = 65535, ID_SEARCH = 33, ID_HELPHELP = 65532 };
enum { BM_GHOST = 53, BM_BACK = 54, BM_BACKLAST = 65, BM_X = 67, BM_O = 68 };
enum { STANDARD = 302, VEGAS, NOSCORE };
enum { DECK, WASTE, FOUND, TABL = 6, PILES = 13 };
enum { C_DECK = 1, C_WASTE, C_FOUND, C_TABL };

typedef struct { int id, up, x, y; } Card;      /* id = rank * 4 + suit; x from the pile's left edge */
typedef struct { int cls; RECT rc; int n; Card c[52]; } Pile;

/* How the cards of a pile are spread: every "mod" cards by dx, dy (orig 1018:0000) */
static const struct { int upMod, upX, upY, dnMod, dnX, dnY; } CLS[5] = {
    { 1, 0, 0, 1, 0, 0 }, { 1, 0, 0, 10, 2, 1 }, { 1, DX / 5, 1, 10, 2, 1 },
    { 4, 2, 1, 1, 0, 0 }, { 1, 0, DY * 4 / 25, 1, 0, DY / 25 }
};
/* Points for each event (orig data 0xA2 and 0xB2) */
enum { E_TIME, E_PASS, E_HOME, E_TABL, E_FLIP, E_BACK, E_DEAL, E_BONUS };
static const int AWARD[2][8] = { { -2, -20, 10, 5, 5, -15, 0, 0 }, { 0, 0, 5, 0, 0, -5, -52, 0 } };

/* Animated backs (orig data 0xCC): position, size, frames */
static const struct { int back, x, y, w, h, n, bm[4]; } ANIM[4] = {
    { 65, 32, 32, 32, 22, 4, { 678, 679, 678, 65 } }, { 63, 42, 12, 36, 12, 2, { 680, 63 } },
    { 64, 47, 1, 14, 12, 4, { 681, 682, 681, 64 } }, { 56, 24, 40, 24, 7, 4, { 683, 684, 683, 56 } }
};

/* options, stored in SOL.INI with the original keys */
static struct { int status, timed, keep, scoring, draw, outline, back; } O = { 1, 1, 0, STANDARD, 3, 0, 54 };

static Pile P[PILES];
static int dealt, started, score, ticks, recycles, won;
static int gap = DX / 8 + 3;
static struct { int valid, score, recycles, a, b; Pile pa, pb; } U;
static struct { int src, dst, i, n, dx, dy, x, y, moved, tracking; } S = { -1, -1 };
static int kbPile, kbCard, animFrame = -1;
static wchar_t curSym[6] = L"$";
static int curFmt;
static unsigned int seed;

static HINSTANCE hInst;
static HWND hWnd, hStat;
static HBITMAP bmCard[52], bmMisc[700];
static wchar_t iniPath[MAX_PATH], message[128];
static int statH, busy;

static int rnd(void) { seed = seed * 0x343FD + 0x269EC3; return seed >> 16 & 0x7FFF; }
static int clamp(int v, int lo, int hi) { return v > hi ? hi : v < lo ? lo : v; }

static void repaint(void) { if (hWnd) InvalidateRect(hWnd, NULL, FALSE); }
static void showStatus(void) { if (hStat) InvalidateRect(hStat, NULL, FALSE); }
static void setMessage(const wchar_t *t) {
    wcsncpy(message, t, 127);
    showStatus();
}

/* ---------------- piles ---------------- */
/* orig 1018:01C8 */
static void layout(void) {
    int top = (DY * 5 + 50) / 100, step = gap + DX, bottom = top + DY + 5;
    SetRect(&P[DECK].rc, gap, top, gap + DX + 10, bottom);
    SetRect(&P[WASTE].rc, gap + step, top, gap + step + DX * 7 / 5 + 4, bottom);
    for (int i = 0; i < 4; i++) {
        int x = 3 * DX + 4 * gap + i * step;
        SetRect(&P[FOUND + i].rc, x, top, x + DX + 6, bottom);
    }
    for (int i = 0; i < 7; i++) {
        int x = gap + i * step;
        SetRect(&P[TABL + i].rc, x, bottom + 1, x + DX,
                bottom + 1 + (CLS[C_TABL].dnY + 2 * CLS[C_TABL].upY) * 6 + DY);
    }
}
static void clearPiles(void) {
    for (int i = 0; i < PILES; i++) {
        P[i].n = 0;
        P[i].cls = i == DECK ? C_DECK : i == WASTE ? C_WASTE : i < TABL ? C_FOUND : C_TABL;
    }
}
/* Positions of card i and those after it (orig 1020:0A81).  "pack" spreads all of
 * them like face-down cards; "hold" puts card i exactly where card i - 1 is. */
static void place(Pile *p, int i, int pack, int hold) {
    int x = 0, y = p->rc.top;
    if (i > 0) {
        x = p->c[i - 1].x; y = p->c[i - 1].y;
        if (!hold) i--;
    }
    for (; i < p->n; i++) {
        int up = p->c[i].up && !pack, mod = up ? CLS[p->cls].upMod : CLS[p->cls].dnMod;
        p->c[i].x = x; p->c[i].y = y;
        if (i % mod == mod - 1) {
            x += up ? CLS[p->cls].upX : CLS[p->cls].dnX;
            y += up ? CLS[p->cls].upY : CLS[p->cls].dnY;
        }
    }
}
/* Move the cards from index i to the end of another pile (orig 1020:056A, 1018:0CF0) */
static void moveCards(Pile *from, int i, Pile *to) {
    int n = from->n - i, at = to->n, waste = to->cls == C_WASTE;
    if (waste) place(to, max(at - 3, 0), 1, 0);
    memcpy(to->c + at, from->c + i, n * sizeof(Card));
    to->n += n;
    from->n = i;
    place(to, at, 0, waste);
}
static void turnUp(Pile *p, int i, int up) {
    for (; i < p->n; i++) p->c[i].up = up;
}
static void reverse(Pile *p, int i) {
    for (int j = p->n - 1; i < j; i++, j--) { Card t = p->c[i]; p->c[i] = p->c[j]; p->c[j] = t; }
}

/* ---------------- score (orig 1018:161D, 1010:0B73) ---------------- */
static int addScore(int event) {
    int v;
    if (O.scoring == NOSCORE) return 0;
    v = AWARD[O.scoring == VEGAS][event];
    if (O.scoring == STANDARD) {
        if (event == E_BONUS && O.timed) v = ticks < 120 ? 0 : 20000 / (ticks >> 2) * 35;
        if (event == E_PASS) {
            if (O.draw == 1 && recycles > 0) v = -100;
            else if (O.draw != 3 || recycles <= 3) v = 0;
        }
    }
    score += v;
    if (O.scoring == STANDARD && score < 0) score = 0;
    showStatus();
    return v;
}
/* orig 1018:1590 */
static void scoreMove(int from, int to) {
    from = P[from].cls; to = P[to].cls;
    if (to == C_DECK && from == C_WASTE) addScore(E_PASS);
    if (to == C_FOUND && (from == C_WASTE || from == C_TABL)) addScore(E_HOME);
    if (to == C_TABL && from == C_WASTE) addScore(E_TABL);
    if (to == C_TABL && from == C_FOUND) addScore(E_BACK);
}

/* ---------------- undo (orig 1010:0742, 067A) ---------------- */
static void remember(int a, int b, int recycled) {
    U.valid = 1; U.a = a; U.b = b;
    U.pa = P[a]; U.pb = P[b];
    U.score = score; U.recycles = recycles - recycled;
}
static void undo(void) {
    if (!U.valid || S.src >= 0) return;
    score = U.score;
    recycles = U.recycles;
    addScore(E_TIME);               /* taking back a move costs as much as ten seconds */
    U.pa.rc = P[U.a].rc; U.pb.rc = P[U.b].rc;
    P[U.a] = U.pa; P[U.b] = U.pb;
    U.valid = 0;
    repaint();
}

/* ---------------- rules ---------------- */
/* May the cards from index i of a pile be put on another one? (orig 1018:03AB, 0769) */
static int canDrop(int src, int i, int dst) {
    const Pile *t = &P[dst];
    int id = P[src].c[i].id, top = t->n ? t->c[t->n - 1].id : -1;
    if (t->cls == C_FOUND) {
        if (P[src].n - i != 1) return 0;
        return t->n ? id == top + 4 : id < 4;
    }
    if (t->cls != C_TABL) return 0;
    if (id >= 48) return !t->n;
    if (!t->n || !t->c[t->n - 1].up || top >> 2 != (id >> 2) + 1) return 0;
    return ((id ^ top) & 3) != 0 && ((id ^ top) & 3) != 3;      /* clubs, diamonds, hearts, spades */
}
static void winGame(void);
static void checkWin(void) {
    for (int i = FOUND; i < TABL; i++) if (P[i].n != 13) return;
    winGame();
}
static void move(int src, int i, int dst) {
    remember(src, dst, 0);
    moveCards(&P[src], i, &P[dst]);
    scoreMove(src, dst);
    repaint();
}

/* orig 1000:09B4 and 1018:0F19; fresh = also forget a kept Vegas score */
static void deal(int fresh) {
    if (S.src >= 0) return;
    clearPiles();
    for (int i = 0; i < 52; i++) { Card c = { i, 0, 0, 0 }; P[DECK].c[i] = c; }
    P[DECK].n = 52;
    for (int k = 0; k < 5; k++)     /* orig 1020:0E89 */
        for (int i = 0; i < 52; i++) {
            int j = rnd() % 52;
            Card t = P[DECK].c[i]; P[DECK].c[i] = P[DECK].c[j]; P[DECK].c[j] = t;
        }
    place(&P[DECK], 0, 0, 0);
    U.valid = 0;
    if (fresh || O.scoring != VEGAS || !O.keep) score = 0;
    ticks = recycles = started = won = 0;
    S.dst = -1; S.tracking = 0;
    animFrame = -1;
    setMessage(L"");
    addScore(E_DEAL);
    for (int i = 0; i < 7; i++)
        for (int j = i; j < 7; j++) {
            if (i == j) turnUp(&P[DECK], P[DECK].n - 1, 1);
            moveCards(&P[DECK], P[DECK].n - 1, &P[TABL + j]);
        }
    dealt = 1;
    kbPile = DECK; kbCard = P[DECK].n - 1;
    repaint();
}
static void newDeal(int fresh) {
    seed = (unsigned int)time(NULL) & 0x7FFF;
    deal(fresh);
}

/* ---------------- mouse ---------------- */
static int inCard(const Pile *p, int i, int x, int y) {
    int cx = p->rc.left + (i < 0 ? 0 : p->c[i].x), cy = i < 0 ? p->rc.top : p->c[i].y;
    return x >= cx && x < cx + DX && y >= cy && y < cy + DY;
}
/* Turn over cards from the deck, or the deck itself (orig 1018:10EF, 08C3) */
static void clickDeck(void) {
    Pile *d = &P[DECK], *w = &P[WASTE];
    if (d->n) {
        int cheat = hWnd && GetKeyState(VK_MENU) < 0 && GetKeyState(VK_CONTROL) < 0 && GetKeyState(VK_SHIFT) < 0;
        int i = max(d->n - (cheat ? 1 : O.draw), 0);
        remember(DECK, WASTE, 0);
        turnUp(d, i, 1);
        reverse(d, i);
        moveCards(d, i, w);
    } else {
        if (!w->n || (O.scoring == VEGAS && recycles == O.draw - 1)) return;
        recycles++;
        remember(WASTE, DECK, 1);
        turnUp(w, 0, 0);
        reverse(w, 0);
        scoreMove(WASTE, DECK);
        moveCards(w, 0, d);
    }
    animFrame = -1;
    repaint();
}
/* Pick up cards or turn over a card in a row stack; 1 if something was picked up
 * (orig 1010:02C7, 1020:0188, 1018:044C) */
static int pickUp(int x, int y) {
    POINT pt = { x, y };
    S.tracking = 1;
    for (int k = WASTE; k < PILES; k++) {
        Pile *p = &P[k];
        int i = p->n - 1;
        if (i < 0) continue;
        if (!p->c[i].up) {
            if (!inCard(p, i, x, y)) continue;
            U.valid = 0;
            p->c[i].up = 1;
            addScore(E_FLIP);
            repaint();
            return 0;
        }
        if (!PtInRect(&p->rc, pt)) continue;
        for (; i >= 0 && p->c[i].up; i--) {
            if (inCard(p, i, x, y)) {
                S.src = k; S.dst = -1; S.i = i; S.n = p->n - i;
                S.dx = p->rc.left + p->c[i].x - x; S.dy = p->c[i].y - y;
                S.x = x; S.y = y; S.moved = 0;
                repaint();
                return 1;
            }
            if (p->cls != C_TABL) break;        /* only the top card of the other stacks */
        }
    }
    return 0;
}
static int onDown(int x, int y) {
    if (S.src >= 0 || !dealt) return 0;
    started = 1;
    if (inCard(&P[DECK], P[DECK].n - 1, x, y)) { clickDeck(); return 1; }
    return pickUp(x, y);
}
/* The first stack that the leading card touches and may be put on (orig 1010:04FD, 1020:0B99) */
static void onMove(int x, int y) {
    RECT a, b, r;
    if (S.src < 0) return;
    if (x != S.x || y != S.y) S.moved = 1;
    S.x = x; S.y = y;
    SetRect(&a, x + S.dx, y + S.dy, x + S.dx + DX, y + S.dy + DY);
    S.dst = -1;
    for (int k = FOUND; k < PILES && S.dst < 0; k++) {
        const Pile *p = &P[k];
        b = p->rc;
        if (p->n) {
            b.left += p->c[p->n - 1].x; b.top = p->c[p->n - 1].y;
            b.right = b.left + DX; b.bottom = b.top + DY;
        }
        if (k != S.src && IntersectRect(&r, &a, &b) && canDrop(S.src, S.i, k)) S.dst = k;
    }
    repaint();
}
/* orig 1010:0368 */
static void endDrag(int cancel) {
    int src = S.src, dst = S.dst;
    S.src = S.dst = -1;
    S.tracking = 0;
    if (src < 0) return;
    if (!cancel && dst >= 0) { move(src, S.i, dst); checkWin(); }
    repaint();
}
/* orig 1018:0535: send the card to a suit stack */
static void onDouble(int x, int y) {
    if (S.src >= 0 || !dealt) return;
    for (int k = WASTE; k < PILES; k++) {
        int i = P[k].n - 1;
        if (P[k].cls == C_FOUND || i < 0 || !P[k].c[i].up || !inCard(&P[k], i, x, y)) continue;
        for (int f = FOUND; f < TABL; f++)
            if (canDrop(k, i, f)) { started = 1; move(k, i, f); checkWin(); return; }
    }
    onDown(x, y);
}

/* ---------------- keyboard (orig 1010:07CD, 0841, 08F0, 0997) ---------------- */
static int mayStop(int k) { return S.src < 0 || k >= FOUND; }
static void goPile(int k) {
    if (mayStop(k)) { kbPile = k; kbCard = max(P[k].n - 1, 0); }
}
static void nextPile(int dir, int byKind) {
    int k = kbPile;
    if (dir) do k = (k + dir + PILES) % PILES;
    while (k != kbPile && (!mayStop(k) || (byKind && P[k].cls == P[kbPile].cls)));
    goPile(k);
}
static void nextCard(int delta) {
    const Pile *p = &P[kbPile];
    int up = 0, i;
    while (up < p->n && p->c[p->n - 1 - up].up) up++;
    i = !p->n ? 0 : up ? clamp(kbCard + delta, p->n - up, p->n - 1) : p->n - 1;
    if (p->cls == C_TABL || !p->n || i == p->n - 1) kbCard = i;
}
static POINT kbPoint(void) {
    const Pile *p = &P[kbPile];
    int i = kbCard < p->n ? kbCard : p->n - 1;
    POINT pt = { p->rc.left + DX / 2 + (i > 0 ? p->c[i].x : 0), i > 0 ? p->c[i].y : p->rc.top };
    return pt;
}
static void onKey(int key) {
    int shift = hWnd && GetKeyState(VK_SHIFT) < 0;
    POINT pt;
    if (!dealt) return;
    switch (key) {
    case VK_TAB:   nextPile(shift ? -1 : 1, 1); break;
    case VK_LEFT:  nextPile(-1, shift); break;
    case VK_RIGHT: nextPile(1, shift); break;
    case VK_UP:    nextCard(-1); break;
    case VK_DOWN:  nextCard(1); break;
    case VK_HOME:  goPile(0); break;
    case VK_END:   goPile(PILES - 1); break;
    case VK_ESCAPE: endDrag(1); return;
    case VK_RETURN:
    case VK_SPACE:
        if (S.src >= 0) { endDrag(0); if (dealt) goPile(kbPile); return; }
        nextCard(0);
        pt = kbPoint();
        if (!onDown(pt.x, pt.y)) { S.tracking = 0; return; }
        goPile(kbPile);
        break;
    default: return;
    }
    pt = kbPoint();
    if (S.src >= 0 && P[kbPile].n) pt.y += CLS[P[kbPile].cls].upY;
    if (!hWnd) { onMove(pt.x, pt.y); return; }
    ClientToScreen(hWnd, &pt);
    SetCursorPos(pt.x, pt.y);
}

/* ---------------- clock (orig 1018:16FF, 0B11), every 250 ms ---------------- */
static void onTimer(void) {
    if (!O.timed || !dealt || !started || (hWnd && IsIconic(hWnd))) return;
    if (ticks < 0x7FFE) ticks++;
    if (S.src < 0 && P[DECK].n) {
        int f = -1, t;
        if (O.back == 56) f = ticks % 4;
        if (O.back == 63) f = ticks % 2;
        if (O.back == 64 || O.back == 65) {
            t = (ticks + 4) % (O.back == 64 ? 200 : 60);
            f = t < 4 ? t : t % 6 ? animFrame : 3;
        }
        if (f != animFrame) { animFrame = f; repaint(); }
    }
    if (ticks % 40 == 0) addScore(E_TIME);
    showStatus();
}

/* ---------------- drawing ---------------- */
static HBITMAP bitmap(int id) {
    HBITMAP *b = id <= 52 ? &bmCard[id - 1] : &bmMisc[id];
    if (!*b) *b = LoadBitmapW(hInst, MAKEINTRESOURCEW(id));
    return *b;
}
/* orig 1048:00A8.  The corners keep the background (orig 1048:03F4, 0671). */
static void drawBitmap(HDC dc, int x, int y, int w, int h, int id, DWORD rop) {
    static const int cx[12] = { 0, 0, 1, 0, 0, 1, DX - 1, DX - 2, DX - 1, DX - 1, DX - 1, DX - 2 };
    static const int cy[12] = { 0, 1, 0, DY - 1, DY - 2, DY - 1, DY - 1, DY - 1, DY - 2, 0, 1, 0 };
    COLORREF c[12];
    HDC mem = CreateCompatibleDC(dc);
    HGDIOBJ old = SelectObject(mem, bitmap(id));
    int full = w == DX && h == DY;
    if (full) for (int i = 0; i < 12; i++) c[i] = GetPixel(dc, x + cx[i], y + cy[i]);
    if (full) BitBlt(dc, x, y, w, h, mem, 0, 0, rop);
    else StretchBlt(dc, x, y, w, h, mem, 0, 0, DX, DY, rop);
    if (id <= 52 && (id - 1) % 13 < 10 && (id - 1) / 13 % 3) {      /* red cards get a black outline */
        PatBlt(dc, x + 2, y, w - 4, 1, BLACKNESS);
        PatBlt(dc, x + w - 1, y + 2, 1, h - 4, BLACKNESS);
        PatBlt(dc, x + 2, y + h - 1, w - 4, 1, BLACKNESS);
        PatBlt(dc, x, y + 2, 1, h - 4, BLACKNESS);
        SetPixel(dc, x + 1, y + 1, 0); SetPixel(dc, x + w - 2, y + 1, 0);
        SetPixel(dc, x + 1, y + h - 2, 0); SetPixel(dc, x + w - 2, y + h - 2, 0);
    }
    if (full) for (int i = 0; i < 12; i++) if (c[i] != CLR_INVALID) SetPixel(dc, x + cx[i], y + cy[i], c[i]);
    SelectObject(mem, old);
    DeleteDC(mem);
}
static void drawCard(HDC dc, int x, int y, const Card *c) {
    drawBitmap(dc, x, y, DX, DY, c->up ? (c->id & 3) * 13 + (c->id >> 2) + 1 : O.back, SRCCOPY);
}
static void drawPile(HDC dc, int k, int n) {
    const Pile *p = &P[k];
    int left = p->rc.left;
    if (!n && k == DECK)
        drawBitmap(dc, left, p->rc.top, DX, DY, O.scoring == VEGAS && recycles == O.draw - 1 ? BM_X : BM_O, SRCCOPY);
    if (!n && p->cls == C_FOUND) drawBitmap(dc, left, p->rc.top, DX, DY, BM_GHOST, SRCAND);
    for (int i = 0; i < n; i++)     /* cards right under another one need not be drawn */
        if (i == n - 1 || p->c[i].x != p->c[i + 1].x || p->c[i].y != p->c[i + 1].y)
            drawCard(dc, left + p->c[i].x, p->c[i].y, &p->c[i]);
    if (k == DECK && n) {
        int x = left + p->c[n - 1].x, y = p->c[n - 1].y;
        SetPixel(dc, x + DX - 1, y + DY - 1, GREEN);
        SetPixel(dc, x + DX - 1, y + DY - 2, GREEN);
        SetPixel(dc, x + DX - 2, y + DY - 1, GREEN);
        for (int a = 0; a < 4; a++) if (ANIM[a].back == O.back && animFrame >= 0) {
            int id = ANIM[a].bm[animFrame], own = id == O.back;
            HDC mem = CreateCompatibleDC(dc);
            HGDIOBJ old = SelectObject(mem, bitmap(id));
            BitBlt(dc, x + ANIM[a].x, y + ANIM[a].y, ANIM[a].w, ANIM[a].h, mem,
                   own ? ANIM[a].x : 0, own ? ANIM[a].y : 0, SRCCOPY);
            SelectObject(mem, old);
            DeleteDC(mem);
        }
    }
}
static void drawBoard(HDC dc, const RECT *rc) {
    HBRUSH g = CreateSolidBrush(GREEN);
    FillRect(dc, rc, g);
    DeleteObject(g);
    if (!dealt) return;
    for (int k = 0; k < PILES; k++) drawPile(dc, k, k == S.src && !O.outline ? S.i : P[k].n);
    if (S.src < 0) return;
    int x = S.x + S.dx, y = S.y + S.dy, step = CLS[P[S.src].cls].upY;
    if (!O.outline) {
        for (int i = 0; i < S.n; i++) drawCard(dc, x, y + i * step, &P[S.src].c[S.i + i]);
        return;
    }
    if (S.dst >= 0) {               /* orig 1020:0D8F */
        const Pile *p = &P[S.dst];
        RECT r = { p->rc.left + (p->n ? p->c[p->n - 1].x : 0), p->n ? p->c[p->n - 1].y : p->rc.top };
        r.right = r.left + DX; r.bottom = r.top + DY;
        InvertRect(dc, &r);
    }
    if (S.moved) {                  /* orig 1008:00C7 */
        int end = y + (S.n - 1) * step + DY;
        SetROP2(dc, R2_NOT);
        MoveToEx(dc, x, y, NULL);
        LineTo(dc, x + DX, y); LineTo(dc, x + DX, end); LineTo(dc, x, end); LineTo(dc, x, y);
        for (int i = 1; i < S.n; i++) { MoveToEx(dc, x, y + i * step, NULL); LineTo(dc, x + DX, y + i * step); }
    }
}
typedef void (*DrawFn)(HDC, const RECT *);
static void paintBuffered(HWND h, DrawFn draw) {
    PAINTSTRUCT ps;
    RECT rc;
    HDC dc = BeginPaint(h, &ps);
    GetClientRect(h, &rc);
    if (rc.right > 0 && rc.bottom > 0) {
        HDC buf = CreateCompatibleDC(dc);
        HBITMAP bm = CreateCompatibleBitmap(dc, rc.right, rc.bottom);
        HGDIOBJ old = SelectObject(buf, bm);
        draw(buf, &rc);
        BitBlt(dc, 0, 0, rc.right, rc.bottom, buf, 0, 0, SRCCOPY);
        SelectObject(buf, old);
        DeleteObject(bm);
        DeleteDC(buf);
    }
    EndPaint(h, &ps);
}

/* ---------------- status bar (orig segment 1040, text 1018:1790) ---------------- */
static void scoreText(wchar_t *t, int size) {
    int v = abs(score), money = O.scoring == VEGAS;
    swprintf(t, size, L"%ls%ls%ls%d%ls%ls ", score < 0 ? L"-" : L"",
             money && !(curFmt & 1) ? curSym : L"", money && curFmt == 2 ? L" " : L"", v,
             money && curFmt == 3 ? L" " : L"", money && (curFmt & 1) ? curSym : L"");
}
static void rightText(HDC dc, RECT *r, const wchar_t *t) {
    SIZE z;
    int n = (int)wcslen(t);
    DrawTextW(dc, t, n, r, DT_RIGHT | DT_SINGLELINE | DT_NOCLIP | DT_NOPREFIX);
    GetTextExtentPoint32W(dc, t, n, &z);
    r->right -= z.cx;
}
static void drawStatus(HDC dc, const RECT *rc) {
    wchar_t t[64];
    RECT r = *rc;
    FillRect(dc, rc, GetStockObject(WHITE_BRUSH));
    SelectObject(dc, GetStockObject(SYSTEM_FONT));
    TextOutW(dc, 4, 0, message, (int)wcslen(message));
    r.right -= 4;
    if (O.timed) {
        swprintf(t, 64, L"Time: %d", ticks >> 2);
        rightText(dc, &r, t);
    }
    if (O.scoring != NOSCORE) {
        scoreText(t, 64);
        SetTextColor(dc, score < 0 ? RGB(255, 0, 0) : 0);
        rightText(dc, &r, t);
        SetTextColor(dc, 0);
        rightText(dc, &r, L"Score: ");
    }
}
static LRESULT CALLBACK StatProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_PAINT) { paintBuffered(h, drawStatus); return 0; }
    if (msg == WM_ERASEBKGND) return 1;
    return DefWindowProcW(h, msg, wp, lp);
}
static void sizeStatus(void) {
    RECT rc;
    if (!hStat) return;
    GetClientRect(hWnd, &rc);
    MoveWindow(hStat, -1, rc.bottom - statH + 1, rc.right + 2, statH, TRUE);
}
static void statusBar(int on) {
    if (!on) { if (hStat) DestroyWindow(hStat); hStat = NULL; return; }
    hStat = CreateWindowExW(0, L"Stat", L"", WS_CHILD | WS_BORDER, 0, 0, 1, 1, hWnd, NULL, hInst, NULL);
    sizeStatus();
    ShowWindow(hStat, SW_SHOWNOACTIVATE);
}

/* ---------------- winning (orig 1018:13B2) ---------------- */
/* Any click, key or menu stops the show (orig 1018:1323) */
static int interrupted(void) {
    MSG m;
    while (PeekMessageW(&m, NULL, 0, 0, PM_REMOVE)) {
        if (m.message == WM_QUIT) { PostQuitMessage((int)m.wParam); return 1; }
        if (m.hwnd == hWnd || m.hwnd == hStat) switch (m.message) {
        case WM_KEYDOWN: case WM_LBUTTONDOWN: case WM_RBUTTONDOWN: case WM_MBUTTONDOWN: return 1;
        case WM_SYSKEYDOWN: case WM_NCLBUTTONDOWN: case WM_NCRBUTTONDOWN: case WM_NCMBUTTONDOWN:
            PostMessageW(m.hwnd, m.message, m.wParam, m.lParam);
            return 1;
        }
        TranslateMessage(&m);
        DispatchMessageW(&m);
        if (!hWnd) return 1;
    }
    return 0;
}
static void bounceCards(void) {
    LARGE_INTEGER f, t, next;
    RECT rc;
    HDC dc = GetDC(hWnd);
    GetClientRect(hWnd, &rc);
    UpdateWindow(hWnd);
    QueryPerformanceFrequency(&f);
    QueryPerformanceCounter(&next);
    timeBeginPeriod(1);
    for (int i = 12; i >= 0; i--)
        for (int k = FOUND; k < TABL; k++) {
            int vx = rnd() % 110 - 65, vy;
            if (abs(vx) < 15) vx = -20;
            vy = rnd() % 110 - 75;
            int x = P[k].rc.left + P[k].c[i].x, y = P[k].c[i].y;
            while (x > -DX && x < rc.right) {
                drawCard(dc, x, y, &P[k].c[i]);
                x += vx / 10;
                y += vy / 10;
                vy += 3;
                if (y > rc.bottom - DY && vy > 0) vy = vy * 8 / -10;
                if (interrupted()) goto done;
                /* The original ran as fast as a 1992 PC could draw. */
                next.QuadPart += f.QuadPart / 100;
                QueryPerformanceCounter(&t);
                if (t.QuadPart < next.QuadPart) Sleep((DWORD)((next.QuadPart - t.QuadPart) * 1000 / f.QuadPart));
                else if (t.QuadPart > next.QuadPart + f.QuadPart / 10) next = t;
            }
        }
done:
    timeEndPeriod(1);
    if (hWnd) ReleaseDC(hWnd, dc);
}
static void winGame(void) {
    int bonus = addScore(E_BONUS);
    wchar_t t[100];
    won = 1;
    U.valid = 0;
    if (!hWnd) { dealt = 0; return; }
    if (O.scoring == STANDARD) swprintf(t, 100, L"Bonus: %d  Click or press Esc to stop...", bonus);
    else wcscpy(t, L"Click or press Esc to stop...");
    setMessage(t);
    repaint();
    UpdateWindow(hWnd);
    if (hStat) UpdateWindow(hStat);
    dealt = 0;
    busy = 1;
    if (GetCapture() == hWnd) ReleaseCapture();
    bounceCards();
    busy = 0;
    if (!hWnd) return;
    setMessage(L"");
    repaint();
    if (MessageBoxW(hWnd, L"Deal Again?", L"Solitaire", MB_YESNO | MB_ICONEXCLAMATION) == IDYES)
        PostMessageW(hWnd, WM_COMMAND, ID_DEAL, 0);
}

/* ---------------- options (orig 1000:0A78, 0BC7) ---------------- */
static int readInt(const wchar_t *key, int def) { return GetPrivateProfileIntW(L"Solitaire", key, def, iniPath); }
static void writeInt(const wchar_t *key, int v) {
    wchar_t t[16];
    swprintf(t, 16, L"%d", v);
    WritePrivateProfileStringW(L"Solitaire", key, t, iniPath);
}
static int packOptions(void) {
    return (O.status ? 1 : 0) | (O.timed ? 2 : 0) | (O.outline ? 4 : 0) | (O.draw == 3 ? 8 : 0)
         | (O.scoring == VEGAS ? 16 : O.scoring == NOSCORE ? 32 : 0) | (O.keep ? 64 : 0);
}
static void unpackOptions(int v) {
    O.status = v & 1; O.timed = v >> 1 & 1; O.outline = v >> 2 & 1; O.draw = v & 8 ? 3 : 1;
    O.scoring = (v >> 4 & 3) == 1 ? VEGAS : (v >> 4 & 3) == 2 ? NOSCORE : STANDARD;
    O.keep = v >> 6 & 1;
}
static void loadOptions(void) {
    unpackOptions(readInt(L"Options", packOptions()));
    O.back = clamp(readInt(L"Back", rnd() % 12 + 1) + BM_GHOST, BM_BACK, BM_BACKLAST);
}
static void saveOptions(void) { writeInt(L"Options", packOptions()); }

static INT_PTR dialogColor(UINT msg, WPARAM wp) {       /* dialogs were white in Windows 3.1 */
    if (msg != WM_CTLCOLORDLG && msg != WM_CTLCOLORSTATIC && msg != WM_CTLCOLORBTN) return 0;
    SetBkColor((HDC)wp, GetSysColor(COLOR_WINDOW));
    return (INT_PTR)GetSysColorBrush(COLOR_WINDOW);
}
/* orig 1030:0000 */
static INT_PTR CALLBACK OptionsDlg(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    static int draw, scoring;
    int id = LOWORD(wp), again = 0;
    (void)lp;
    if (msg == WM_INITDIALOG) {
        draw = O.draw; scoring = O.scoring;
        CheckRadioButton(h, 300, 301, draw == 1 ? 300 : 301);
        CheckRadioButton(h, STANDARD, NOSCORE, scoring);
        CheckDlgButton(h, 305, O.timed); CheckDlgButton(h, 306, O.status);
        CheckDlgButton(h, 307, O.outline); CheckDlgButton(h, 308, O.keep);
        EnableWindow(GetDlgItem(h, 308), scoring == VEGAS);
        return TRUE;
    }
    if (msg != WM_COMMAND) return dialogColor(msg, wp);
    if (id == 300 || id == 301) { draw = id == 300 ? 1 : 3; CheckRadioButton(h, 300, 301, id); return TRUE; }
    if (id >= STANDARD && id <= NOSCORE) {
        scoring = id;
        CheckRadioButton(h, STANDARD, NOSCORE, id);
        EnableWindow(GetDlgItem(h, 308), id == VEGAS);
        return TRUE;
    }
    if (id == IDOK) {
        int timed = IsDlgButtonChecked(h, 305) != 0, status = IsDlgButtonChecked(h, 306) != 0;
        again = draw != O.draw || scoring != O.scoring || timed != O.timed;
        O.draw = draw; O.scoring = scoring; O.timed = timed;
        O.outline = IsDlgButtonChecked(h, 307) != 0;
        O.keep = IsDlgButtonChecked(h, 308) != 0;
        if (status != O.status) { O.status = status; statusBar(status); }
        saveOptions();
    } else if (id != IDCANCEL) return FALSE;
    EndDialog(h, again);
    return TRUE;
}
/* orig 1030:02FD */
static INT_PTR CALLBACK BackDlg(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    static int back;
    int id = LOWORD(wp);
    if (msg == WM_INITDIALOG) { back = O.back; SetFocus(GetDlgItem(h, back)); return FALSE; }
    if (msg == WM_DRAWITEM) {
        const DRAWITEMSTRUCT *d = (const DRAWITEMSTRUCT *)lp;
        RECT r = d->rcItem;
        HBRUSH b = GetSysColorBrush(d->itemState & ODS_FOCUS ? COLOR_HIGHLIGHT : COLOR_WINDOW);
        InflateRect(&r, -3, -3);
        if (d->itemAction & ODA_DRAWENTIRE)
            drawBitmap(d->hDC, r.left, r.top, r.right - r.left, r.bottom - r.top, d->CtlID, SRCCOPY);
        else if (d->itemAction & ODA_SELECT) InvertRect(d->hDC, &r);
        if (d->itemAction & (ODA_DRAWENTIRE | ODA_FOCUS)) {
            if (d->itemState & ODS_FOCUS) back = d->CtlID;
            r = d->rcItem;
            FrameRect(d->hDC, &r, b);
            InflateRect(&r, -1, -1);
            FrameRect(d->hDC, &r, b);
        }
        return TRUE;
    }
    if (msg != WM_COMMAND) return dialogColor(msg, wp);
    if (id >= BM_BACK && id <= BM_BACKLAST) {
        back = id;
        if (HIWORD(wp) != BN_DOUBLECLICKED) return TRUE;
        id = IDOK;
    }
    if (id == IDOK) {
        O.back = back;
        animFrame = -1;
        writeInt(L"Back", back - BM_GHOST);
        repaint();
    } else if (id != IDCANCEL) return FALSE;
    EndDialog(h, 0);
    return TRUE;
}
/* The text of SOL.HLP, one topic per form feed */
static INT_PTR CALLBACK HelpDlg(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    static char *text;
    char *p, *e;
    int n = -1;
    (void)lp;
    if (msg == WM_INITDIALOG) {
        HRSRC r = FindResourceW(hInst, MAKEINTRESOURCEW(1), (LPCWSTR)RT_RCDATA);
        text = _strdup(r ? (const char *)LockResource(LoadResource(hInst, r)) : "");
        for (p = strtok(text, "\f"); p; p = strtok(NULL, "\f")) {
            e = strchr(p, '\r');
            if (!e) continue;
            *e = 0;
            n = (int)SendDlgItemMessageA(h, 201, LB_ADDSTRING, 0, (LPARAM)p);
            *e = '\r';
            SendDlgItemMessageA(h, 201, LB_SETITEMDATA, n, (LPARAM)p);
        }
        n = 0;
        SendDlgItemMessageA(h, 201, LB_SETCURSEL, 0, 0);
        SetFocus(GetDlgItem(h, 201));
    } else if (msg == WM_DESTROY) { free(text); text = NULL; return FALSE; }
    else if (msg == WM_COMMAND) {
        if (LOWORD(wp) == IDCANCEL) { EndDialog(h, 0); return TRUE; }
        if (LOWORD(wp) == 201 && HIWORD(wp) == LBN_SELCHANGE) n = (int)SendDlgItemMessageA(h, 201, LB_GETCURSEL, 0, 0);
    } else return dialogColor(msg, wp);
    if (n >= 0) SetDlgItemTextA(h, 202, (const char *)SendDlgItemMessageA(h, 201, LB_GETITEMDATA, n, 0));
    return FALSE;
}
static INT_PTR dialog(int id, DLGPROC proc) { return DialogBoxParamW(hInst, MAKEINTRESOURCEW(id), hWnd, proc, 0); }

/* ---------------- main window (orig 1000:0462) ---------------- */
static void onCommand(HWND h, int id) {
    if (busy || S.src >= 0) return;
    switch (id) {
    case ID_DEAL:    newDeal(0); break;
    case ID_UNDO:    undo(); break;
    case ID_BACK:    dialog(101, BackDlg); break;
    case ID_OPTIONS: if (dialog(103, OptionsDlg)) newDeal(1); repaint(); showStatus(); break;
    case ID_EXIT:    PostMessageW(h, WM_CLOSE, 0, 0); break;
    case ID_HELP:
    case ID_SEARCH:  dialog(200, HelpDlg); break;
    case ID_ABOUT:   ShellAboutW(h, L"Solitaire", L"Developed for Microsoft by Wes Cherry",
                                 LoadIconW(hInst, MAKEINTRESOURCEW(1))); break;
    }
}
static const wchar_t *menuHelp(int id) {
    switch (id) {
    case ID_DEAL:     return L"Deal a new game";
    case ID_UNDO:     return L"Undo last action";
    case ID_BACK:     return L"Choose new deck back";
    case ID_OPTIONS:  return L"Change Solitaire options";
    case ID_EXIT:     return L"Exit Solitaire";
    case ID_HELP:     return L"Index of Solitaire help topics";
    case ID_SEARCH:   return L"Search the Help Engine for a specific topic";
    case ID_HELPHELP: return L"Help using help";
    case ID_ABOUT:    return L"About Solitaire";
    }
    return L"";
}
static void onSize(int w) {
    int least = DX / 8 + 3;
    gap = max((w - 7 * DX) / 8, least);
    layout();
    sizeStatus();
    repaint();
}
static LRESULT CALLBACK WndProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    int x = GET_X_LPARAM(lp), y = GET_Y_LPARAM(lp);
    switch (msg) {
    case WM_CREATE:      hWnd = h; return 0;
    case WM_SIZE:        if (wp != SIZE_MINIMIZED) onSize(LOWORD(lp)); return 0;
    case WM_PAINT:       paintBuffered(h, drawBoard); return 0;
    case WM_ERASEBKGND:  return 1;
    case WM_TIMER:       onTimer(); return 0;
    case WM_KEYDOWN:     if (!busy) onKey((int)wp); return 0;
    case WM_LBUTTONDOWN:
    case WM_LBUTTONDBLCLK:
        if (busy || S.tracking) return 0;
        if (h) SetCapture(h);
        if (msg == WM_LBUTTONDOWN) onDown(x, y); else onDouble(x, y);
        return 0;
    case WM_MOUSEMOVE:   onMove(x, y); return 0;
    case WM_LBUTTONUP:
        if (S.src >= 0) onMove(x, y);
        endDrag(0);
        if (h && GetCapture() == h) ReleaseCapture();
        return 0;
    case WM_CAPTURECHANGED:
    case WM_KILLFOCUS:   if (S.tracking) endDrag(1); return 0;
    case WM_COMMAND:     onCommand(h, LOWORD(wp)); return 0;
    case WM_INITMENU: {
        UINT on = S.src < 0 && !busy ? MF_ENABLED : MF_GRAYED;
        EnableMenuItem((HMENU)wp, ID_UNDO, U.valid ? on : MF_GRAYED);
        EnableMenuItem((HMENU)wp, ID_DEAL, on);
        EnableMenuItem((HMENU)wp, ID_BACK, on);
        EnableMenuItem((HMENU)wp, ID_ABOUT, on);
        return 0;
    }
    case WM_MENUSELECT:
        setMessage(HIWORD(wp) == 0xFFFF || (HIWORD(wp) & (MF_SYSMENU | MF_SEPARATOR | MF_POPUP))
                   ? L"" : menuHelp(LOWORD(wp)));
        return 0;
    case WM_DESTROY:     KillTimer(h, 1); hWnd = hStat = NULL; PostQuitMessage(0); return 0;
    }
    return DefWindowProcW(h, msg, wp, lp);
}

/* ---------------- self-test (--selftest) ----------------
 * Drives WndProc with mouse messages, without a window. */
static int passed, failed;
static void check(int ok, const char *name) {
    printf("%s %s\n", ok ? "PASS" : "FAIL", name);
    if (ok) passed++; else failed++;
}
enum { CL, DI, HE, SP };
static void tMouse(UINT m, int x, int y) { WndProc(NULL, m, 0, MAKELPARAM(x, y)); }
static void tDrag(int x, int y, int x2, int y2) {
    tMouse(WM_LBUTTONDOWN, x, y); tMouse(WM_MOUSEMOVE, (x + x2) / 2, (y + y2) / 2); tMouse(WM_LBUTTONUP, x2, y2);
}
static int tX(int k) { return P[k].rc.left + (P[k].n ? P[k].c[P[k].n - 1].x : 0) + 40; }
static int tY(int k) { return (P[k].n ? P[k].c[P[k].n - 1].y : P[k].rc.top) + 60; }
static void tTo(int a, int b) { tDrag(tX(a), tY(a), tX(b), tY(b)); }
static void tClick(int k) { tMouse(WM_LBUTTONDOWN, tX(k), tY(k)); tMouse(WM_LBUTTONUP, tX(k), tY(k)); }
static void tCmd(int id) { WndProc(NULL, WM_COMMAND, (WPARAM)id, 0); }
static void tKey(int k) { WndProc(NULL, WM_KEYDOWN, (WPARAM)k, 0); }
static void tClear(int scoring, int draw) {
    O.scoring = scoring; O.draw = draw; O.timed = 1; O.keep = 0;
    seed = 1; deal(1); clearPiles(); score = 0;
}
static void tPut(int k, int suit, int rank, int up) {
    Card c = { (rank - 1) * 4 + suit, up, 0, 0 };
    P[k].c[P[k].n++] = c;
    place(&P[k], 0, 0, 0);
}
static void tSuits(int upTo) {
    for (int f = 0; f < 4; f++) for (int r = 1; r <= upTo; r++) tPut(FOUND + f, f, r, 1);
}
/* 52 different cards, suit stacks in order, no face-down card on a face-up one */
static int tSound(void) {
    char seen[52] = { 0 };
    int n = 0;
    for (int k = 0; k < PILES; k++) for (int i = 0; i < P[k].n; i++) {
        const Card *c = &P[k].c[i];
        if (c->id < 0 || c->id > 51 || seen[c->id]++) return 0;
        if (k >= TABL && i && !c->up && P[k].c[i - 1].up) return 0;
        if (P[k].cls == C_FOUND && c->id >> 2 != i) return 0;
        n++;
    }
    return n == 52;
}
static int tSame(const Pile *q) {
    for (int k = 0; k < PILES; k++) {
        if (P[k].n != q[k].n) return 0;
        for (int i = 0; i < P[k].n; i++)
            if (P[k].c[i].id != q[k].c[i].id || P[k].c[i].up != q[k].c[i].up) return 0;
    }
    return 1;
}
static int selftest(void) {
    static const int ref[10] = { 17,23,37,1,25,13,46,47,14,41 };
    static Pile old[PILES];
    wchar_t t[64];
    int ok, n, top;
    hWnd = NULL;
    onSize(585);
    check(gap == 11 && P[TABL + 6].rc.right == 574 && P[TABL].rc.top == 107 && P[TABL].rc.bottom == 401, "layout: original window");
    O.scoring = STANDARD; O.draw = 3; O.timed = 1;
    seed = 1; deal(1);
    ok = tSound() && P[DECK].n == 24;
    for (int i = 0; i < 7; i++) ok &= P[TABL + i].n == i + 1 && P[TABL + i].c[i].up && P[TABL + i].c[i].id == ref[i];
    for (int i = 0; i < 3; i++) ok &= P[DECK].c[23 - i].id == ref[7 + i];
    check(ok, "deal: shuffled and dealt like the original");
    onTimer(); check(ticks == 0, "clock: waits for the first click");
    tClick(DECK);
    check(P[DECK].n == 21 && P[WASTE].n == 3 && P[WASTE].c[2].id == ref[9] && P[WASTE].c[0].id == ref[7], "deck: turns over three cards, the third on top");
    check(P[WASTE].c[2].x == 28 && P[WASTE].c[2].y == 7, "deck: the three cards are spread");
    tClick(DECK); check(P[WASTE].c[2].x == 0 && P[WASTE].c[5].x == 28, "deck: earlier cards are gathered");
    onTimer(); check(ticks == 1, "clock: runs after the first click");
    tCmd(ID_UNDO); check(P[WASTE].n == 3 && P[DECK].n == 21, "undo: last card drawn");
    tCmd(ID_UNDO); check(P[WASTE].n == 3, "undo: one step only");

    tClear(STANDARD, 3); tPut(TABL, HE, 7, 1); tPut(TABL + 1, SP, 8, 1); tPut(TABL + 2, DI, 8, 1);
    tTo(TABL, TABL + 2); check(P[TABL].n == 1, "row stack: refuses the same color");
    tTo(TABL, TABL + 1); check(P[TABL + 1].n == 2 && score == 0, "row stack: takes the other color, no points");
    tTo(TABL + 1, TABL + 3); check(P[TABL + 1].n == 2, "row stack: only a king on an empty space");
    tClear(STANDARD, 3); tPut(TABL, CL, 2, 0); tPut(TABL, SP, 13, 1); tPut(TABL, HE, 12, 1); tPut(TABL, CL, 11, 1);
    top = P[TABL].c[1].y + 5;
    tDrag(P[TABL].rc.left + 30, top, tX(TABL + 4), top);
    check(P[TABL].n == 1 && P[TABL + 4].n == 3, "row stack: several cards at once, king to an empty space");
    tClick(TABL); check(P[TABL].c[0].up && score == 5 && !U.valid, "row stack: turning over a card gives 5 points and ends undo");
    tMouse(WM_LBUTTONDOWN, tX(TABL), tY(TABL)); tKey(VK_ESCAPE); check(S.src < 0 && P[TABL].n == 1, "Esc: puts the card back");

    tClear(STANDARD, 3); tPut(WASTE, HE, 1, 1); tPut(WASTE, DI, 1, 1); tPut(TABL, SP, 2, 1); tPut(TABL + 1, DI, 2, 1);
    tMouse(WM_LBUTTONDBLCLK, tX(WASTE), tY(WASTE)); tMouse(WM_LBUTTONUP, 0, 0);
    check(P[FOUND].n == 1 && score == 10, "double-click: sends a card to a suit stack, 10 points");
    tTo(WASTE, TABL); check(P[TABL].n == 2 && score == 15, "deck to row stack: 5 points");
    tTo(TABL + 1, FOUND); check(P[FOUND].n == 2 && score == 25, "row stack to suit stack: 10 points");
    tPut(TABL + 2, CL, 3, 1);
    tTo(FOUND, TABL + 2); check(P[TABL + 2].n == 2 && score == 10, "suit stack to row stack: -15 points");
    tCmd(ID_UNDO); check(P[FOUND].n == 2 && score == 23, "undo: costs 2 points");
    tMouse(WM_LBUTTONDOWN, 5, 380); tMouse(WM_LBUTTONUP, 5, 380);
    for (ticks = 39, n = score; ticks < 80;) onTimer();
    check(score == n - 4, "clock: -2 points every ten seconds");

    tClear(STANDARD, 1); tPut(WASTE, HE, 5, 1); score = 150; started = 1;
    tClick(DECK); check(P[DECK].n == 1 && !P[DECK].c[0].up && score == 50, "Draw One: a new pass costs 100 points");
    tClear(STANDARD, 3); tPut(WASTE, HE, 5, 1); score = 100;
    for (int i = 0; i < 7; i++) tClick(DECK);
    check(recycles == 4 && score == 80, "Draw Three: the fourth new pass costs 20 points");
    tClear(VEGAS, 3); tPut(WASTE, HE, 5, 1);
    for (int i = 0; i < 9; i++) tClick(DECK);
    check(recycles == 2 && P[WASTE].n == 1, "Vegas: three passes");
    tClear(VEGAS, 1); tPut(WASTE, HE, 1, 1);
    tClick(DECK); check(P[WASTE].n == 1 && !recycles, "Vegas, Draw One: one pass");
    tMouse(WM_LBUTTONDBLCLK, tX(WASTE), tY(WASTE)); check(score == 5, "Vegas: 5 dollars a card");
    deal(0); check(score == -52, "Vegas: a game costs 52 dollars");
    scoreText(t, 64); check(!wcscmp(t, L"-$52 "), "Vegas: score text");
    curFmt = 3; wcscpy(curSym, L"kr"); scoreText(t, 64); check(!wcscmp(t, L"-52 kr "), "Vegas: currency of the computer");
    O.keep = 1; deal(0); check(score == -104, "Vegas: Keep Score");
    deal(1); check(score == -52, "Vegas: changed options start over");

    tClear(STANDARD, 3); tSuits(12);
    for (int f = 0; f < 4; f++) tPut(TABL + f, f, 13, 1);
    ticks = 400;
    for (int f = 0; f < 4; f++) tTo(TABL + f, FOUND + f);
    check(won && !dealt && score == 40 + 200 * 35 && !U.valid, "win: noticed, bonus 20000 / seconds * 35");

    tClear(STANDARD, 3); tPut(WASTE, HE, 7, 1); tPut(TABL + 2, SP, 8, 1); tPut(DECK, CL, 4, 0);
    tKey(VK_HOME); tKey(VK_RETURN); check(!P[DECK].n && P[WASTE].n == 2, "keyboard: Enter turns over the deck");
    tCmd(ID_UNDO); goPile(DECK);
    tKey(VK_TAB); tKey(VK_RETURN); check(S.src == WASTE, "keyboard: Tab to the next stack, Enter picks up");
    tKey(VK_TAB); tKey(VK_TAB); tKey(VK_RIGHT); tKey(VK_RIGHT); tKey(VK_SPACE);
    check(P[TABL + 2].n == 2, "keyboard: Space puts the card down");

    n = 0;
    for (int v = 0; v < 128; v++) { unpackOptions(v); n += packOptions() == ((v & 48) == 48 ? v & ~48 : v); }
    check(n == 128, "options: saved in the original format");
    n = 0;
    for (int i = 1; i < 700; i++) if (i <= 52 || (i >= 53 && i <= 68 && i != 66) || i >= 678 && i <= 684) {
        BITMAP b;
        n += GetObjectW(bitmap(i), sizeof b, &b) && (i > 68 || (b.bmWidth == DX && b.bmHeight == DY));
    }
    check(n == 74, "pictures: all 74 load");

    ok = 1; n = 0;
    unsigned int r = 7;
#define R(m) ((int)((r = r * 1664525u + 1013904223u) >> 16) % (m))
    for (unsigned int g = 1; g <= 400 && ok; g++) {
        O.scoring = STANDARD + R(3); O.draw = R(2) ? 1 : 3; O.timed = R(2);
        onSize(400 + R(1500));
        seed = g; deal(1);
        for (int i = 0; i < 500 && ok && dealt; i++) {
            int k = R(20), a = WASTE + R(12), b = FOUND + R(11);
            static const int keys[] = { VK_TAB, VK_LEFT, VK_RIGHT, VK_UP, VK_DOWN, VK_HOME, VK_END, VK_RETURN, VK_SPACE, VK_ESCAPE };
            memcpy(old, P, sizeof P);
            U.valid = 0;
            if (k < 7) tTo(a, b);
            else if (k < 11) { int x = R(1900), y = R(420); tDrag(x, y, R(1900), R(420)); }
            else if (k < 14) tClick(DECK);
            else if (k < 16) tMouse(WM_LBUTTONDBLCLK, tX(a), tY(a)), tMouse(WM_LBUTTONUP, tX(a), tY(a));
            else if (k < 18) tClick(a);
            else { for (int j = 0; j < 6; j++) tKey(keys[R(10)]); tKey(VK_ESCAPE); }
            ok = tSound();
            if (U.valid) n++;
            if (U.valid && k < 7) { tCmd(ID_UNDO); ok &= tSame(old) && tSound(); }
        }
    }
#undef R
    printf("  random play: %d moves\n", n);
    check(ok && n > 5000, "random play: 400 games, no card lost, undo restores");
    printf("selftest: %d passed, %d failed\n", passed, failed);
    fflush(stdout);
    return failed;
}

/* ---------------- start (orig 1000:0000, 00F0) ---------------- */
int WINAPI wWinMain(HINSTANCE inst, HINSTANCE prev, LPWSTR cmd, int show) {
    WNDCLASSW wc = { 0 };
    TEXTMETRICW tm;
    HDC dc;
    MSG m;
    RECT rc = { 0, 0, DX * 7 + (DX / 8 + 3) * 8, DY * 4 };
    DWORD style = WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN;
    (void)prev;
    hInst = inst;
    if (wcsstr(cmd, L"--selftest")) return selftest();
    seed = (unsigned int)time(NULL);
    if (SHGetFolderPathW(NULL, CSIDL_APPDATA, NULL, 0, iniPath) != S_OK || wcslen(iniPath) > MAX_PATH - 24) return 1;
    wchar_t env[MAX_PATH];
    DWORD len = GetEnvironmentVariableW(L"APPDATA", env, MAX_PATH - 24);
    if (len && len < MAX_PATH - 24) wcscpy(iniPath, env);
    wcscat(iniPath, L"\\Solitaire");
    CreateDirectoryW(iniPath, NULL);
    wcscat(iniPath, L"\\SOL.INI");
    loadOptions();
    GetLocaleInfoW(LOCALE_USER_DEFAULT, LOCALE_SCURRENCY, curSym, 6);
    GetLocaleInfoW(LOCALE_USER_DEFAULT, LOCALE_ICURRENCY | LOCALE_RETURN_NUMBER, (LPWSTR)&curFmt, sizeof curFmt / sizeof(WCHAR));
    dc = GetDC(NULL);
    SelectObject(dc, GetStockObject(SYSTEM_FONT));
    GetTextMetricsW(dc, &tm);
    ReleaseDC(NULL, dc);
    statH = tm.tmHeight + 2;

    wc.hInstance = inst;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.lpfnWndProc = StatProc;
    wc.lpszClassName = L"Stat";
    if (!RegisterClassW(&wc)) return 1;
    wc.style = CS_DBLCLKS;
    wc.lpfnWndProc = WndProc;
    wc.hIcon = LoadIconW(inst, MAKEINTRESOURCEW(1));
    wc.lpszMenuName = MAKEINTRESOURCEW(1);
    wc.lpszClassName = L"Solitaire";
    if (!RegisterClassW(&wc)) return 1;
    AdjustWindowRect(&rc, style, TRUE);
    if (!CreateWindowExW(0, L"Solitaire", L"Solitaire", style, CW_USEDEFAULT, CW_USEDEFAULT,
                         rc.right - rc.left, rc.bottom - rc.top, NULL, NULL, inst, NULL)) return 1;
    if (O.status) statusBar(1);
    SetTimer(hWnd, 1, 250, NULL);
    ShowWindow(hWnd, show);
    PostMessageW(hWnd, WM_COMMAND, ID_DEAL, 0);
    while (GetMessageW(&m, NULL, 0, 0) > 0) { TranslateMessage(&m); DispatchMessageW(&m); }
    return (int)m.wParam;
}
