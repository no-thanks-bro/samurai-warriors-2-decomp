/* func_0027EBA0 (tu_0027C110, 0x27EBA0, 0xBE0, 759 insns) - NON-MATCHING (study 300 Part D).
 * best 93.5% (63 bad, ours 759 insns = the original's count) against src/tu_0027C110.c as it
 * is now. Class: [order] - the same instructions everywhere; left are two scheduling blocks
 * (the path store of both pop arms) and two callee-saved registers swapped (s0 / s1).
 * Never tried before; written fresh from the asm (twin func_0032D360 of tu_00329680.c, 0.40, and
 * the unit's own func_0027F780 for the yes / no box arms).
 * Re-run:
 *   tools/dk.sh python3 tools/mwcc_try.py src/tu_0027C110.c --variants staging/improved/tu_0027C110__func_0027EBA0.c --brief
 *
 * What it is: the "go back" box of the board game (func_00285E50 calls it with T27_CUR; 1 =
 * done). Step D_005BE12C: 0 - func_0027DF30(j) until it returns nonzero, then func_002E8770 and
 * step 1; 1 - the yes / no box of player j's pad (trig 0x8000 / 0x2000 move the cursor bit b4 of
 * D_005C1815, 0x40 with "yes" (b4 = 0) or 0x10: take back the last square of the walked path
 * (T27Walk.path[D_005BE12A], 0x50 = empty, 0xA0 past the end): the cursor square D_005C1570 and
 * the camera target D_005C1550 go there, die 0 (D_005C5C30.a[0]) is put next to it at
 * (+100, -100) and stopped, D_005BE12A + 1, back to step 0; 0x40 with "no": D_005BE128 = 6 and
 * step 2); 2 - wait D_005BE128 frames, then (once the path is empty and the cursor is on the
 * player's square) state 10; at 0 the last square of the path is cleared and becomes the
 * player's square (f18 = the old one), func_002890D0 takes its side piece and, when all three
 * pieces are hidden (f24.b4..b6) and it is not the player's home, func_002879C0(3, 1, j). State
 * 10 hides both dice and returns 1.
 *
 * What made it (10 runs, 4-32 versions each; 77.7% / 737 insns -> 93.5% / 759 insns):
 * - the head: `t27_trigi(j)` (an int index: the bit test of f24.b1 is shared with the second
 *   read and gets the original's `andi 0xFF`), then a pointer to the GAME BLOCK OFFSET BY THE
 *   PLAYER, `u8 *gb = D_005BE140 + (u32)j * 0x30;`, and a dead `rep` read through it
 *   (t27_repg): the original computes D_005BE140 + j * 0x30 once into s1 before the second
 *   human test and reads 0x2E4C / 0x2E5F / 0x2E60 off it (a T27Pl pointer gives Y + 0x2E48 and
 *   0x4(...); the record through another index type is computed inside the test, 71-77%);
 *   the dead rep read keeps the original's empty padn_ok branches (77.7% -> 83.5% -> 90.5%);
 * - the pop arms read the path through an inline that RETURNS the record pointer
 *   (t27_walke(j)->path[n]): the original's (n + 0x1E) + (Y + 0x2E48), lbu 0 (an inline pointer
 *   parameter or a local is folded into 0x1E(...) / 0x2E66(...));
 * - in step 2 the reads through an inline with a u32 square index (t27_pathd, the clear through
 *   t27_pathclr(T27E, u32)): an int index makes MWCC walk a pointer IV (90.5% -> 93.4%);
 * - the stored 0x50 of the pop as a local `int v = 0x50;` set before the ++ (93.4 -> 93.5%).
 *
 * Residual:
 * (1) the pop store (both arms, 0x27EDFC / 0x27F118): the original issues n + 0x1E, the reload
 *     of D_005BE12A, 0x50, the record address, then the ++ and its store, then the path store;
 *     ours puts the base `la` and the ++ store before the record address is done. Tried: ++
 *     after the store (the stores swap), `path[D_005BE12A[0]++]` (folded 0x2E66, andi), the
 *     pointer as a local (folded), `+= 1`, `= x + 1`, a setter inline (folded).
 * (2) step 2's "no" branch: the original loads the board size (D_005C127F) after the two stores
 *     to the player record, ours hoists it above them (gb is known to point into D_005BE140).
 *     The size through the label D_005C127F[0], a u8 * store, the size before the square: no
 *     change; the size through the game block (D_005BE140 + 0x313F) breaks the rest (78%).
 * (3) registers: gb s0 / the square k s1, the original s1 / s0 (j is s2 in both). regwhatif
 *     stops at "the interference graph differs" because of (1).
 * Leads: (1) first - keep the stages (regwhatif --keep) and compare before_scheduling of the
 *     pop block; then regwhatif for (3). The pragma sweep (57 settings) changed nothing.
 * Linkage: global (declared in the unit's list; func_00285E50 calls it). Data: none of its own
 * (the .data pair table D_0036C9F0 that Part C's notes gave it is func_0027DF30's).
 * func_0027DF30 (asm) needs the prototype below.
 */
//@ func_0027EBA0 0x27eba0
/* a player record seen from 0x2E48 with the squares it walked (SgPl.pad16, 0x2E66 + 0x30 * j):
   twelve squares, 0x50 = empty */
typedef struct {
    u8 pad[0x1E];
    u8 path[12];        /* 0x1E */
    u8 pad2A[6];
} T27Walk;
typedef struct {
    u8 pad[0x2E48];
    T27Walk pl[4];      /* 0x2E48 */
} T27WGame;
#define T27_WG ((T27WGame *)D_005BE140)
typedef enum { T27_E0 } T27E;
int func_0027DF30(int j);                   /* tu_0027C110, asm */
//== best
/* the pad trig of player j with an int index (t27_trig has a u8 one) */
static inline int t27_trigi(int j) {
    if (!SG_GAME->pl[j].f24.b1) {
        return 0;
    }
    return padn_trig(T27_GAME->pl[j].f04);
}
/* the auto-repeat buttons of player j read through the game block offset by the player */
static inline int t27_repg(T27Game *g, int j) {
    if (!SG_GAME->pl[j].f24.b1) {
        return 0;
    }
    return padn_rep(g->pl[0].f04);
}
/* square i of player j's path, 0xA0 past its end; the clear of one; the record as a pointer */
static inline int t27_pathd(int j, u32 i) {
    if (i < 12) {
        return T27_WG->pl[j].path[i];
    }
    return 0xA0;
}
static inline void t27_pathclr(T27E j, u32 i) {
    T27_WG->pl[j].path[i] = 0x50;
}
static inline T27Walk *t27_walke(T27E j) {
    return &T27_WG->pl[j];
}
int func_0027EBA0(int j) {
    QVec b1;
    QVec b2;
    QVec c;
    QVec a1;
    QVec a2;
    int i;
    int k;
    int trig = t27_trigi(j);
    u8 *gb = D_005BE140 + (u32)j * 0x30;
    int rep = t27_repg((T27Game *)gb, j);
    switch (D_005BE12C[0]) {
    case 0:
        if (func_0027DF30(j)) {
            func_002E8770();
            D_005BE12C[0]++;
        }
        break;
    case 1:
        if (trig & 0x40) {
            D_005C1815[0].b3 = 0;
            if (!D_005C1815[0].b4) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                {
                    T27ObjA *o;
                    int n = D_005BE12A[0];
                    k = (u32)n < 12 ? t27_walke(j)->path[n] : 0xA0;
                    if (k < 0x50) {
                        D_005C1570[0] = k;
                    }
                    {
                        int v = 0x50;
                        D_005BE12A[0]++;
                        t27_walke(j)->path[n] = v;
                    }
                    k = D_005C1570[0];
                    a1.x = 330.0f * t27_cells(D_005C127A.size, k)->x;
                    a1.y = 0.0f;
                    a1.z = 330.0f * t27_cellsu(D_005C127A.size, k)->z;
                    a1.w = 1.0f;
                    vu0CopyVector(&D_005C1550, &a1);
                    b1.x = 330.0f * t27_cells(D_005C127A.size, k)->x;
                    b1.y = 0.0f;
                    b1.z = 330.0f * t27_cellsu(D_005C127A.size, k)->z;
                    b1.w = 1.0f;
                    b1.x += 100.0f;
                    b1.y -= 100.0f;
                    o = D_005C5C30.a[0];
                    vu0CopyVector(&o->pos, &b1);
                    o->f180.x = 0.0f;
                    o->f180.y = 0.0f;
                    o->f180.z = 0.0f;
                    o->f180.w = 0.0f;
                    o->f1D0 = 0;
                    D_005BE12C[0] = 0;
                }
            } else {
                func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_005BE128[0] = 6;
                D_005BE12C[0]++;
            }
        } else if (trig & 0x10) {
            func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_005C1815[0].b3 = 0;
            {
                T27ObjA *o;
                int n = D_005BE12A[0];
                k = (u32)n < 12 ? t27_walke(j)->path[n] : 0xA0;
                if (k < 0x50) {
                    D_005C1570[0] = k;
                }
                {
                    int v = 0x50;
                    D_005BE12A[0]++;
                    t27_walke(j)->path[n] = v;
                }
                k = D_005C1570[0];
                a2.x = 330.0f * t27_cells(D_005C127A.size, k)->x;
                a2.y = 0.0f;
                a2.z = 330.0f * t27_cellsu(D_005C127A.size, k)->z;
                a2.w = 1.0f;
                vu0CopyVector(&D_005C1550, &a2);
                b2.x = 330.0f * t27_cells(D_005C127A.size, k)->x;
                b2.y = 0.0f;
                b2.z = 330.0f * t27_cellsu(D_005C127A.size, k)->z;
                b2.w = 1.0f;
                b2.x += 100.0f;
                b2.y -= 100.0f;
                o = D_005C5C30.a[0];
                vu0CopyVector(&o->pos, &b2);
                o->f180.x = 0.0f;
                o->f180.y = 0.0f;
                o->f180.z = 0.0f;
                o->f180.w = 0.0f;
                o->f1D0 = 0;
                D_005BE12C[0] = 0;
            }
        } else if (trig & 0x8000) {
            if (!D_005C1815[0].b4) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
            D_005C1815[0].b4 = 1;
        } else if (trig & 0x2000) {
            if (D_005C1815[0].b4) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
            D_005C1815[0].b4 = 0;
        }
        break;
    case 2:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                for (i = 11; i >= 0; i--) {
                    if (t27_pathd(j, i) != 0x50) {
                        break;
                    }
                }
                if (i < 0 && D_005C1570[0] == T27_GAME->pl[j].f17) {
                    D_005BE12C[0] = 10;
                }
            }
        } else {
            for (i = 11; i >= 0; i--) {
                k = t27_pathd(j, i);
                if (k != 0x50) {
                    t27_pathclr(j, i);
                    break;
                }
            }
            if (k == 0x50) {
                k = D_005C1570[0];
            }
            func_00244890(3, 0, 0x2CDC, 0x2CDC, 0x1000);
            ((T27Game *)gb)->pl[0].f18 = ((T27Game *)gb)->pl[0].f17;
            ((T27Game *)gb)->pl[0].f17 = k;
            {
                int m = ((T27Game *)gb)->pl[0].f17;
                c.x = 330.0f * t27_cells(D_005C127A.size, m)->x;
                c.y = 0.0f;
                c.z = 330.0f * t27_cellsu(D_005C127A.size, m)->z;
            }
            c.w = 1.0f;
            vu0CopyVector(&D_005C1550, &c);
            D_005BE128[0] = 6;
            if (func_002890D0(k, j, 1)) {
                if (SG_GAME->pl[(T27E)j].f24.b4 && SG_GAME->pl[(T27E)j].f24.b5 && SG_GAME->pl[(T27E)j].f24.b6) {
                    if (k != (D_005C127A.size == 1 ? (int)T27_HT->h[T27_GAME->pl[(T27E)j].f15].big
                                                   : (int)T27_HT->h[T27_GAME->pl[(T27E)j].f15].small)) {
                        func_002879C0(3, 1, j);
                    }
                }
            }
        }
        break;
    }
    if (D_005BE12C[0] >= 10) {
        D_005C5C30.a[0]->f1D4 = 0;
        D_005C5C30.a[1]->f1D4 = 0;
        D_005BE12C[0] = 0;
        return 1;
    }
    return 0;
}
