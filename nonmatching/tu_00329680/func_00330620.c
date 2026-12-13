/* func_00330620 (0x330620, 0x4B0, VU0) -- PARKED, batch 191: best 96.7% (14 bad, 300 insns vs 300).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_00329680.c --variants nonmatching/tu_00329680/func_00330620.c --short
   Event 22 (message 70): after 180 frames player j goes back to his home square (the home
   table at D_0038C9F0 + 0x77E, big / small board): last = 0x50, sq = home, the camera square
   D_005C1570 = home when it is < 0x50, the camera target D_005C1550 = 330 * the square's x / z;
   model 0x47, sound 0x239; step 2 waits until the camera is within 60 of the target (the
   VU0 distance of the parked siblings), then D_005BE12E = func_00280D60(square, j) and the
   machine's next state D_005BE122 = 7 (or 0xD when the square kind is 9).
   Diff class: one load scheduled above two stores. After the stores `pl[j].last = 0x50;
   pl[j].sq = h;` the original loads the board size (lbu 0x127F) and keeps a nop in the
   size test's `bne` slot; here the size load is hoisted above the stores (MWCC sees two
   different objects) and `sb sq` fills the slot; with p a pointer local the base + 0x2E48
   is also kept in a register (the plain form: 95.0%).
   What made the rest exact (11 runs): the three home lookups of j as three inlines with
   three index types - `u32` (first), `int` (second, shares &pl[j] with the stores), an
   enum (third): two of one type share the address (77-89%); `long` adds dsll32 / dsra32.
   Tried without effect: the stores through SG_GAME / a byte pointer / a T329Game *g local
   (worse), the size through a T329Turn * local or a volatile read (worse), the pragma sweep
   (57 settings). Next: the same question as func_0032B210 ("which load stays after a
   store"); maybe the original's stores went through a pointer MWCC cannot follow. */
//@ func_00330620 0x330620
static inline T329Cell *t329_cellu(u32 sq) {
    if (D_005C127A.size == 1) {
        return (T329Cell *)(D_0038C9F0 + sq * 14);
    }
    return (T329Cell *)(D_0038C9F0 + sq * 14 + 0x460);
}
static inline int t329_home(int j) {
    if (D_005C127A.size == 1) {
        return T329_HT->h[T329_GAME->pl[j].kind].big;
    }
    return T329_HT->h[T329_GAME->pl[j].kind].small;
}
static inline int t329_homeu(u32 j) {
    if (D_005C127A.size == 1) {
        return T329_HT->h[T329_GAME->pl[j].kind].big;
    }
    return T329_HT->h[T329_GAME->pl[j].kind].small;
}
static inline int t329_homepl(T329Pl *p) {
    if (D_005C127A.size == 1) {
        return T329_HT->h[p->kind].big;
    }
    return T329_HT->h[p->kind].small;
}
typedef enum { T329_E0 } T329E;
static inline int t329_homee(T329E j) {
    if (D_005C127A.size == 1) {
        return T329_HT->h[T329_GAME->pl[j].kind].big;
    }
    return T329_HT->h[T329_GAME->pl[j].kind].small;
}
//== best
int func_00330620(int j) {
    char buf[0x100];
    QVec v;
    QVec d;
    int h;
    T329Pl *p;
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
                p = &T329_GAME->pl[j];
                p->last = 0x50;
                p->sq = h;
                h = t329_homepl(p);
                if (h < 0x50) {
                    D_005C1570[0] = h;
                }
                h = t329_homee((T329E)j);
                v.x = 330.0f * t329_cell(h)->x;
                v.y = 0.0f;
                v.z = 330.0f * t329_cellu(h)->z;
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
