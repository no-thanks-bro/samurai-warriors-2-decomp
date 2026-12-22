/* func_002952B0 (0x2952B0, 0x9F0): draws the board game's small map at x, y: the frame for the
   board size, a mark in the owner's colour on every owned square, the four players' pieces and the
   side pieces of player k.

   MATCH (batch 312, 636 / 636). What decided it:
   - the square's owner as D_005BE140[0x2F0A + i * 6] (through a struct view the member's address
     is hoisted into an s-register: draft 93.9% -> 97.8%);
   - an enum local in the inlines for the board's square count and the home square, and the count
     on the left of the loop test (`ps_mapcount() > i`);
   - the home mark's cx - 3 / cy - 3 in locals (draft 88.7% -> 93.9%);
   - the second loop with a counter of its own (97.8% with one counter for the three loops -> MATCH).
   Edits outside the function: linkage only - static (its one caller, func_0029C7A0, is in this
   unit). No data range, prototype or #include. PsCell / ps_cell stand in the fix file of
   func_0029C7A0 too, in the same words: they are needed once, above this function. */

/* a square of the board tables (14 bytes; the small board's from 0x460), as tu_0027C110.c's T27Cell */
typedef struct {
    s16 x;
    s16 z;
    u8 pad4[10];
} PsCell;
static inline PsCell *ps_cell(int sq) {
    if (D_005C127A.size == 1) {
        return (PsCell *)(D_0038C9F0 + sq * 14);
    }
    return (PsCell *)(D_0038C9F0 + sq * 14 + 0x460);
}
/* the home squares: 3 bytes per player kind at D_0038C9F0 + 0x77E (tu_0027C110.c's T27HomeTbl) */
typedef struct {
    u8 big;
    u8 small;
    u8 f2;
} PsHome;
typedef struct {
    u8 pad[0x77E];
    PsHome h[1];
} PsHomeTbl;
#define PS_HT ((PsHomeTbl *)D_0038C9F0)
typedef enum { PS_CNT_SMALL = 0x39, PS_CNT_BIG = 0x50 } PsCnt;
/* the number of squares (ModelSugo6.c's sg_sq_count) */
static inline int ps_mapcount(void) {
    PsCnt n;
    if (D_005C127A.size == 1) {
        n = PS_CNT_BIG;
    } else {
        n = PS_CNT_SMALL;
    }
    return n;
}
/* the colour of player k's marks, 4 = nobody */
static inline int ps_col(int k) {
    if (k >= 4) {
        return 4;
    }
    return SG_GAME->pl[k].f23;
}
static inline int ps_home(int j) {
    PsSq n;
    if (D_005C127A.size == 1) {
        n = PS_HT->h[SG_GAME->pl[j].fD].big;
    } else {
        n = PS_HT->h[SG_GAME->pl[j].fD].small;
    }
    return n;
}
/* 1 = side piece i of player j is hidden */
static inline int ps_hid(int j, int i) {
    if (i == 0) {
        return SG_GAME->pl[j].f24.b4 != 0;
    }
    if (i == 1) {
        return SG_GAME->pl[j].f24.b5 != 0;
    }
    return SG_GAME->pl[j].f24.b6 != 0;
}
#define PS_BM_COL(p) p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000)
#define PS_BM_XYZ(p, X, Y, W, H)                                                        \
    p[6] = SCE_GS_SET_XYZ((X) * 16 + 0x7000, PS_SY(Y) * 8 + 0x7900, 0xFFFE);              \
    p[8] = SCE_GS_SET_XYZ(((X) + (W)) * 16 + 0x7000, (PS_SY(Y) + PS_SY(H)) * 8 + 0x7900, 0xFFFE);

//@ func_002952B0 0x2952B0
//== fix
static void func_002952B0(int x, int y, int k) {
    f32 v[4];
    u64 tex;
    u64 *p;
    int i;
    int j;          /* the second loop's own counter (one i for all three: 97.8%) */
    int cx;
    int cy;
    v[0] = x;
    v[1] = y;
    v[2] = 0;
    v[3] = 0;
    if (D_005C127A.size == 0) {
        func_0028CD50(0x68, v, 0x80, 0, 1.0f, 1.0f, 0);
    } else {
        func_0028CD50(0x67, v, 0x80, 0, 1.0f, 1.0f, 0);
    }
    /* the owned squares: 14 x 14 for a home square, else 8 x 8 */
    tex = func_0028D1C0(9, 0);
    for (i = 0; ps_mapcount() > i; i++) {
        if (D_005BE140[0x2F0A + i * 6] < 4) {
            cx = ps_cell(i)->x * 7 + 8;
            cy = 0x5B - ps_cell(i)->z * 7;
            p = func_00105980(tex, 0);
            p[5] = SCE_GS_SET_UV(PS_UV(0), PS_UV(ps_col(D_005BE140[0x2F0A + i * 6]) * 8));
            p[7] = SCE_GS_SET_UV(PS_UV(8), PS_UV(ps_col(D_005BE140[0x2F0A + i * 6]) * 8 + 8));
            PS_BM_COL(p);
            if (i == ps_home(D_005BE140[0x2F0A + i * 6])) {
                int bx = cx - 3;    /* locals: the original has x + (cx - 3) */
                int by = cy - 3;
                PS_BM_XYZ(p, x + bx, y + by, 0xE, 0xE)
            } else {
                PS_BM_XYZ(p, x + cx, y + cy, 8, 8)
            }
            func_00105A20(p, 0);
        }
    }
    /* the four players' pieces, player k's larger */
    tex = func_0028D1C0(0xA, 0);
    for (j = 0; j < 4; j++) {
        cx = ps_cell(SG_GAME->pl[j].fF)->x * 7 + 8;
        cy = 0x5B - ps_cell(SG_GAME->pl[j].fF)->z * 7;
        if (k == j) {
            cx -= 2;
            cy -= 2;
        }
        p = func_00105980(tex, 0);
        PS_BM_COL(p);
        p[5] = SCE_GS_SET_UV(PS_UV(0), PS_UV(ps_col(j) * 8));
        p[7] = SCE_GS_SET_UV(PS_UV(8), PS_UV(ps_col(j) * 8 + 8));
        if (k == j) {
            PS_BM_XYZ(p, x + cx, y + cy, 0xC, 0xC)
        } else {
            PS_BM_XYZ(p, x + cx, y + cy, 8, 8)
        }
        func_00105A20(p, 0);
    }
    /* player k's side pieces that are not hidden */
    tex = func_0028D1C0(8, 0);
    for (i = 0; i < 3; i++) {
        if (!ps_hid(k, i)) {
            cx = ps_cell(SG_GAME->pl[k].f11[i])->x * 7 + 8;
            cy = 0x5B - ps_cell(SG_GAME->pl[k].f11[i])->z * 7;
            p = func_00105980(tex, 0);
            PS_BM_COL(p);
            p[5] = SCE_GS_SET_UV(PS_UV(0), PS_UV(8));
            p[7] = SCE_GS_SET_UV(PS_UV(8), PS_UV(16));
            PS_BM_XYZ(p, x + cx, y + cy, 8, 8)
            func_00105A20(p, 0);
        }
    }
}
