/* Fix file, batch 200 (study: the order of two loads after a loop / a load kept after a store).
   func_00330620 (0x330620, 0x4B0, VU0) -- MATCH. Replaces the parked attempt
   nonmatching/tu_00329680/func_00330620.c (batch 191: 96.7%, 14 bad: the board size of the
   second home lookup scheduled above the stores pl[j].last = 0x50 / pl[j].sq = h, `sb sq` in
   the size test's delay slot; the original keeps the load below both stores and a nop there).
   The change: after the stores the size is read through the board-game block the stores go
   into - `s = T329_GX->turn.size;` (D_005BE140 + 0x313F, the same byte as D_005C127A.size) -
   and passed to the second and third home lookups and the two cells; the stores are direct
   (`T329_GAME->pl[j].last = 0x50;`, no pointer local).
   The rule (docs/notes/batch200.md, "Rule 2"): MWCC's scheduler moves a load above a store
   when it can tell their objects apart (D_005C127A against D_005BE140); a load through the
   same base symbol as the store stays below it. `D_005BE140[0x313F]` passed directly to the
   four inlines matches too; T329_GX->turn.size passed directly does not (82.1%: read again
   after the store to D_005C1570), hence the local s. With D_005C127A.size in the same places
   (local or direct): 95.0%.
   Checked (batch 200), the unit and include/ as on 2026-12-13 (the function still its
   INCLUDE_ASM line in the unit):
     tools/dk.sh python3 tools/mwcc_try.py src/tu_00329680.c --variants staging/fixes/tu_00329680__func_00330620.c
     -> fix  MATCH  0 bad  comp 300  100.0%
   All six batch 200 fix files applied together to a scratch copy of the unit (one copy of the
   shared helpers), `mwcc_try.py <copy> --data`: 23/23 functions MATCH, data OK.
   Apply: tools/dk.sh python3 tools/apply_variant.py src/tu_00329680.c staging/fixes/tu_00329680__func_00330620.c fix
   (the helpers t329_cells / t329_cellsu are in every fix file of the unit: keep one copy, above
   the first function that uses them), delete this file and nonmatching/tu_00329680/func_00330620.c,
   check with --data. */
//@ func_00330620 0x330620
/* the board-game block D_005BE140 seen up to its turn bytes at 0x313A (sugoroku.h's SgGame
   has them as ord[4]; T329Turn = D_005C127A, so turn.size is the byte at 0x5C127F) */
typedef struct {
    u8 pad[0x2E48];
    T329Pl pl[4];       /* 0x2E48 */
    T329Sq sq[0x50];    /* 0x2F08 */
    u8 pad30E8[0x313A - 0x30E8];
    T329Turn turn;      /* 0x313A = D_005C127A */
} T329GameX;
#define T329_GX ((T329GameX *)D_005BE140)
/* player j's home square on the current board (the size read inside: the first lookup) */
static inline int t329_homeu(u32 j) {
    if (D_005C127A.size == 1) {
        return T329_HT->h[T329_GAME->pl[j].kind].big;
    }
    return T329_HT->h[T329_GAME->pl[j].kind].small;
}
/* the same with the size passed in, an int and an enum index (two lookups of one index type
   share the address) */
typedef enum { T329_E0 } T329E;
static inline int t329_homes(int s, int j) {
    if (s == 1) {
        return T329_HT->h[T329_GAME->pl[j].kind].big;
    }
    return T329_HT->h[T329_GAME->pl[j].kind].small;
}
static inline int t329_homese(int s, T329E j) {
    if (s == 1) {
        return T329_HT->h[T329_GAME->pl[j].kind].big;
    }
    return T329_HT->h[T329_GAME->pl[j].kind].small;
}
/* the board table's square sq, the board size passed in by the caller (an int and a u32 square
   number: with two int ones MWCC shares the address; tu_0033BE60.c's t33_cellb / t33_cellbu) */
static inline T329Cell *t329_cells(int s, int sq) {
    if (s == 1) {
        return (T329Cell *)(D_0038C9F0 + sq * 14);
    }
    return (T329Cell *)(D_0038C9F0 + sq * 14 + 0x460);
}
static inline T329Cell *t329_cellsu(int s, u32 sq) {
    if (s == 1) {
        return (T329Cell *)(D_0038C9F0 + sq * 14);
    }
    return (T329Cell *)(D_0038C9F0 + sq * 14 + 0x460);
}
//== fix
int func_00330620(int j) {
    char buf[0x100];
    QVec v;
    QVec d;
    int h;
    int s;
    switch (D_005BE131[0]) {
    case 0:
        T329_MSG(buf, 70);
        D_005BE131[0]++;
        break;
    case 1:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005C1815[0].b5 = 0;
                h = t329_homeu(j);
                T329_GAME->pl[j].last = 0x50;
                T329_GAME->pl[j].sq = h;
                s = T329_GX->turn.size;
                h = t329_homes(s, j);
                if (h < 0x50) {
                    D_005C1570[0] = h;
                }
                h = t329_homese(s, (T329E)j);
                v.x = 330.0f * t329_cells(s, h)->x;
                v.y = 0.0f;
                v.z = 330.0f * t329_cellsu(s, h)->z;
                v.w = 1.0f;
                vu0CopyVector(&D_005C1550, &v);
                func_002E8010(j, 0x47, 0);
                func_00244890(0x239, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_005BE131[0]++;
            }
        }
        break;
    case 2:
        {
            QVec *pb = &D_005C14E0;
            QVec *pa = &D_005C1550;
            QVec *pd = &d;
            vu0SubVector(pd, pa, pb);
        }
        if (!(3600.0f < vu0Distance2(&d, (void *)0x700000C0))) {
            D_005BE12E[0] = func_00280D60(D_005C1570[0], j);
            D_005BE131[0]++;
            if (D_005BE12E[0] != 9) {
                            D_005BE122[0] = 7;
                        } else {
                            D_005BE122[0] = 0xD;
                        }
        }
        break;
    }
    if (D_005BE131[0] >= 3) {
        D_005BE131[0] = 0;
        return 1;
    }
    return 0;
}
