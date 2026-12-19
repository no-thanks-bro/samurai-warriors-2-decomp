/* tu_00278E50: written from scratch as a staging file (batch 220). The file map's row
   0x278E50-0x27B5C0 (14 functions); its .rodata 0x38C150-0x38C320 is six jump tables (four
   of the two large asm functions, two of this file's C), its .sbss the two step bytes
   D_0039C6F4 / D_0039C6F8. Boundary: docs/notes/batch220.md, "Unit boundary - tu_00278E50".

   Two game states of the state table at .rodata 0x374300 (tu_00100240's row; entries of
   0x24 bytes: the state number, then seven handlers): state 3 is 0x278E50 (start),
   0x278F30 (end), 0x278FD0 (step, large), 0x27A440, 0x27A450 (draw), 0x278F80 (restart),
   0x278FC0; state 4 is the same layout from 0x27A4B0 (0x27A620 is its large step). Both
   load SceneTitle's / SceneCharaSel's / SceneStageSel's parts when they come from mode 0x11
   or 0x12 (D_0039C894.prev) and free them at the end unless the next mode is 1; the step
   byte (D_0039C6F4 / D_0039C6F8) chooses which scene the draw handler draws (the character
   choice, or the stage choice). The table words are plain data (no relocation), so the
   handlers are static as in StateShop.c (batch 221: tools/static_scan.py, sha1 OK). */

#include "common.h"
#include "types.h"          /* D_0039C894, func_001BF590 */
#include "tu_0017BFE0.h"    /* func_0017C170 */
#include "SceneTitle.h"     /* func_002A6910 / 6A80 / 6CD0 / 6D50 / 6DE0 / 6E60 / 6F30 */
#include "SceneCharaSel.h"  /* func_002AF330 / F3A0 / F460 / F680 */
#include "SceneStageSel.h"  /* func_002B6AE0 / 6B50 / 6C40 / 6D50; func_002B4FB0 .. 6C90 (batch 229) */
#include "SeManager.h"      /* func_00244890 */
#include "StateShop.h"      /* func_002E60D0 */

/* ---- data (all extern) ---- */

extern u8 D_0039C6F4;               /* .sbss state 3's step */
extern u8 D_0039C6F8;               /* .sbss state 4's step */
/* SceneCharaSel's work block (the character choice; StateShop.c reads the same labels) */
extern u8 D_005C1CD5[];
extern u8 D_005C1CD6[];             /* cursor */
extern u8 D_005C1CDA[];             /* 1 / 2 = two players */
extern u8 D_005C1CDB[];
extern u8 D_005C1CDC[];             /* the characters under the cursors */
extern u8 D_005C1CF7[];
/* SceneStageSel's work block D_005C1D30 + 0x1C2 .. 0x1C6 (SceneStageSel.c's SsWork) */
extern u8 D_005C1EF2[];
extern u8 D_005C1EF4[];             /* grp: cursor in the group list */
extern u8 D_005C1EF5[];             /* cur: cursor in the stage list */
extern u8 D_005C1EF6[];

/* ---- helpers ---- */

#define GS  ((GameState *)&D_004DEAB0)
/* a menu sound (StateShop.c's SH_SND) */
#define T278_SND(k, b) func_00244890((k), (b), 0x2CDC, 0x2CDC, 0x1000)
/* request mode m unless one is pending; advance the mode block (StateShop.c's sh_mode_req /
   sh_mode_step) */
static inline void t278_mode_req(int m) {
    if (D_0039C894.next >= MODE_NONE && D_0039C894.req >= MODE_NONE) {
        D_0039C894.next = m;
    }
}
static inline void t278_mode_step(void) {
    if (D_0039C894.req < MODE_NONE && D_0039C894.cur != D_0039C894.req) {
        D_0039C894.prev = D_0039C894.cur;
        D_0039C894.cur = D_0039C894.req;
        D_0039C894.next = MODE_NONE;
    } else {
        D_0039C894.prev = D_0039C894.cur;
        D_0039C894.cur = D_0039C894.next;
        D_0039C894.next = D_0039C894.req;
    }
}
/* types.h's ready_4E5BCE() with the byte read twice (StateShop.c's sh_ready): its `u8 x`
   copy gets an `andi 0xFF` where the original reuses the loaded byte (case 11) */
static inline int t278_ready(void) {
    if (D_004E5BCE[0] == 0 || D_004E5BCE[0] == 0xFF) {
        return 0;
    }
    return 1;
}
/* the chosen group / stage list is empty (game modes 0 / 1) */
static inline int t278_none(void) {
    if (D_004E2DC0[0] == 0) {
        return D_005C1EF5[0] == 0;
    }
    if (D_004E2DC0[0] == 1) {
        return D_005C1EF4[0] == 0;
    }
    return 0;
}

/* ---- functions ---- */

/* state 3: start */
//@ func_00278E50 0x278E50
static void func_00278E50(void) {
    func_0017C170(0x18);
    if (D_0039C894.prev == 0x11) {
        func_002A6CD0();
        func_002A6DE0();
        func_002A6E60();
        func_002A6910();
        func_002AF330();
        func_002AF3A0();
        func_002B6AE0();
        func_002B6B50();
        D_0039C6F4 = 0xB;
    } else if (D_0039C894.prev == 0x12) {
        func_002A6CD0();
        func_002A6DE0();
        func_002A6E60();
        func_002A6910();
        func_002AF330();
        func_002AF3A0();
        func_002B6AE0();
        func_002B6B50();
        D_0039C6F4 = 0xB;
    } else {
        func_002AF3A0();
        D_0039C6F4 = 0;
    }
}

/* state 3: end */
//@ func_00278F30 0x278F30
static void func_00278F30(void) {
    if (D_0039C894.cur != 1) {
        func_002B6C40();
        func_002AF460();
        func_002A6A80();
        func_002A6F30();
        func_002A6D50();
    }
}

/* state 3: restart */
//@ func_00278F80 0x278F80
static void func_00278F80(void) {
    func_0017C170(0x18);
    D_0039C6F4 = 0xB;
    func_001BF590(1, 6, 8);
}

//@ func_00278FC0 0x278FC0
static void func_00278FC0(void) {
}

/* func_00278FD0 (tu_00278E50, 0x1470) - MATCH, batch 288 (study): the parked file's best version with case 3's store index reloaded into id (`id = T278_TBL->st[k].last; G278->r2150[id].f8 = 2;`, a second definition of id): the load is then numbered before the constant 2 (tools/regwhatif.py: r204 after r210). Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_00278E50.c --variants staging/fixes/tu_00278E50__func_00278FD0.c. To make it C: tu_00278E50's .rodata row must start at 0x38C150 (its three jump tables; see the parked file's header below). */
/* func_00278FD0 (tu_00278E50, 0x1470, state 3's step): best 99.4% (8 bad of 1306). PARKED by batch
   229 after 12 runs (11 template runs of tools/gen_variants.py + one pragma_variants run, --set
   core: no gain). A --variants file against src/tu_00278E50.c, stamped from the MATCH twin
   func_0027A620 (cases 0-2, 6, 7, 12 are its cases 0-2, 4, 5, 11; the same spellings).

   The residue: case 3 only - in `G278->r2150[T278_TBL->st[k].last].f8 = 2` the original puts k * 14
   (and then the loaded id) in a2 and the constant 2 in a1 (case 2 of the following character
   switch copies that a1); ours swaps them. Everything else is exact.
   What made it: (86% -> 89%) the stage-row search as t1bf_find, the character / stage maps as
   SHOP_CAT-style switches, `k = (u8)k` after the stage switch of case 6 (the andi); (-> 90.4%)
   case 3's `int id = T278_TBL->st[k].last;` read FIRST in the loop body (it decides the three
   induction registers: t3 = row for id, t2 = the GameState records, t1 = row for the search);
   (-> 98.7%) case 11's stg_cur() through the member D_004DEAB0.f4310 (t278_stg: the store to the
   GameState record before it may alias, so the load stays after it) and its mode test through
   D_004E2DC0 (a second symbol: reloaded); case 13's search as an inline t278_pos(D_004E2DC4[0])
   that calls stg_cur() itself (DC4 then sits in v1 across the loop); (-> 99.1%) case 13's row
   pointer assigned before the id; (-> 99.4%) case 6's `t = 0;` assigned before the load of k (a
   switch macro without its own `t = 0`).
   Tried for the residue without a change: the store through an inline with the value first or
   last (int / u8), through a pointer to the byte or to the record, a flat byte index, the id
   local for the store (reload lost: 95.8%), `(T278_TBL->st + k)->last`, the f1 update through a
   pointer, `c = 0` before the store / at the declaration (94%), four declaration orders of c / id /
   n, D_0039C6F4 = 4 after the f1 update (96.0%).
   To make it C once it matches: tu_00278E50's .rodata row in config/units.csv must start at
   0x38C150 (its three jump tables 0x38C150 case 6's stage switch, 0x38C1C0 case 3's character
   switch, 0x38C220 the main switch).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_00278E50.c --variants
   nonmatching/tu_00278E50/func_00278FD0.c */
u8 func_002B5120(void);
extern u8 D_005C1CD8[];
void func_0022AF20(int k);
typedef struct {
    u8 pad0[8];
    u8 f8;
    u8 pad9[3];
} T278Rec12;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} T278Rec4;
typedef struct {
    u8 pad0000[0x2150];
    T278Rec12 r2150[0x54];
    u8 pad2540[0x254A - 0x2540];
    T278Rec4 r254A[0x18];
} T278Gs;
#define G278 ((T278Gs *)&D_004DEAB0)
typedef struct {
    u8 l[6];
    u8 last;
    u8 f7[7];
} T278Stg;
typedef struct {
    u8 pad[0x1400];
    T278Stg st[0x18];
} T278Tbl;
#define T278_TBL ((T278Tbl *)D_00378680)
static inline int t278_find(int k, int s) {
    u8 *tb = D_00378680 + s * 14 + 0x1400;
    int i;

    for (i = 0; i < 6; i++) {
        if (tb[i] >= 0x54) {
            break;
        }
        if (tb[i] == k) {
            return i;
        }
    }
    if (tb[6] == k) {
        return i;
    }
    return -1;
}
#define T278_CHR(t, j)                                                          \
    t = 0;                                                                      \
    switch (j) {                                                                \
    case 0: t = 0; break;                                                       \
    case 1: t = 1; break;                                                       \
    case 2: t = 2; break;                                                       \
    case 3: t = 3; break;                                                       \
    case 4: t = 4; break;                                                       \
    case 5: t = 5; break;                                                       \
    case 6: t = 7; break;                                                       \
    case 7: t = 8; break;                                                       \
    case 8: t = 9; break;                                                       \
    case 9: t = 0xA; break;                                                     \
    case 10: t = 0xB; break;                                                    \
    case 11: t = 0xD; break;                                                    \
    case 12: t = 0xE; break;                                                    \
    case 13: t = 0xF; break;                                                    \
    case 14: t = 0x10; break;                                                   \
    case 15: t = 0x11; break;                                                   \
    case 16: t = 0x12; break;                                                   \
    case 17: t = 0x13; break;                                                   \
    case 18: t = 0x14; break;                                                   \
    case 19: t = 0x15; break;                                                   \
    case 20: t = 0x16; break;                                                   \
    case 21: t = 0x17; break;                                                   \
    case 22: t = 0x18; break;                                                   \
    case 23: t = 0x19; break;                                                   \
    }
static inline int t278_stg(void) {
    if (D_004DEAB0.f4310 == 2) {
        return D_004E2DC8[D_004E2FA8[0] % 5];
    }
    return D_004E2DC8[0];
}
static inline int t278_pos(int s) {
    int k = stg_cur();
    u8 *tb = D_00378680 + s * 14 + 0x1400;
    int i;

    for (i = 0; i < 6; i++) {
        if (tb[i] >= 0x54) {
            break;
        }
        if (tb[i] == k) {
            return i;
        }
    }
    if (tb[6] == k) {
        return i;
    }
    return -1;
}
#define T278_STG0(t, j)                                                          \
    switch (j) {                                                                \
    case 0: t = 0; break;                                                       \
    case 1: t = 1; break;                                                       \
    case 2: t = 2; break;                                                       \
    case 3: t = 3; break;                                                       \
    case 4: t = 4; break;                                                       \
    case 5: t = 5; break;                                                       \
    case 6: t = 0x18; break;                                                    \
    case 7: t = 6; break;                                                       \
    case 8: t = 7; break;                                                       \
    case 9: t = 8; break;                                                       \
    case 10: t = 9; break;                                                      \
    case 11: t = 0xA; break;                                                    \
    case 12: t = 0x18; break;                                                   \
    case 13: t = 0xB; break;                                                    \
    case 14: t = 0xC; break;                                                    \
    case 15: t = 0xD; break;                                                    \
    case 16: t = 0xE; break;                                                    \
    case 17: t = 0xF; break;                                                    \
    case 18: t = 0x10; break;                                                   \
    case 19: t = 0x11; break;                                                   \
    case 20: t = 0x12; break;                                                   \
    case 21: t = 0x13; break;                                                   \
    case 22: t = 0x14; break;                                                   \
    case 23: t = 0x15; break;                                                   \
    case 24: t = 0x16; break;                                                   \
    case 25: t = 0x17; break;                                                   \
    }
static inline void t278_mark(int j) {
    G278->r2150[j].f8 = 2;
}
static inline void t278_marku(u8 j) {
    G278->r2150[j].f8 = 2;
}
static inline void t278_markp(T278Rec12 *r) {
    r->f8 = 2;
}

//@ func_00278FD0 0x278fd0
static int func_00278FD0(void) {
    int rep;
    int trig;
    int rep1;
    int trig1;

    rep = pad_rep();
    trig = pad_trig();
    rep1 = pad1_rep();
    trig1 = pad1_trig();
    if (ready_4E5BCE()) {
        return 1;
    }
    if (D_004E5723[0]) {
        return 1;
    }
    switch (D_0039C6F4) {
    case 0:
        D_005C1CDA[0] = 0;
        D_005C1CDB[0] = 0;
        D_0039C6F4 = 1;
        func_002B6AE0();
        break;
    case 1:
        if (D_005C1CD5[0] == 0) {
            int i;
            D_0039C6F4 = 3;
            for (i = 0; i < 0x1A; i++) {
                if (GS->chara[i + 1].pad0[2] == 1) {
                    D_0039C6F4 = 2;
                    GS->chara[i + 1].pad0[2] = 0;
                    D_005C1CF7[0] = i;
                    func_002ADEE0(2);
                    break;
                }
            }
        }
        break;
    case 2:
        if (D_005C1CD5[0] == 0 && (trig & 0x40)) {
            D_0039C6F4 = 1;
            func_002ADEE0(3);
        }
        break;
    case 3:
        if (D_005C1CD5[0] == 0) {
            int k;
            D_0039C6F4 = 6;
            for (k = 0; k < 0x18; k++) {
                int id = T278_TBL->st[k].last;
                if (G278->r254A[k].f1 == 3) {
                    int n = G278->r254A[k].f0;
                    if (n >= t278_find(id, k)) {
                        int c;
                        D_0039C6F4 = 4;
                        if (G278->r254A[k].f1 < 4) {
                            G278->r254A[k].f1 = 4;
                        }
                        id = T278_TBL->st[k].last;
                        G278->r2150[id].f8 = 2;
                        T278_CHR(c, k);
                        D_005C1CF7[0] = c;
                        func_002ADEE0(4);
                        break;
                    }
                }
            }
            if (D_0039C6F4 == 6) {
                func_002ADEE0(6);
            }
        }
        break;
    case 4:
        if (D_005C1CD5[0] == 0 && (trig & 0x40)) {
            D_0039C6F4 = 3;
            func_002ADEE0(5);
        }
        break;
    case 5:
        if (func_002AF320() == 1) {
            D_0039C890[0] = 1;
            t278_mode_step();
        }
        break;
    case 6:
        if (func_002AF320() >= 9) {
            if (rep & 0x8000) {
                u8 s = D_005C1CDC[D_005C1CD6[0]];
                func_002AD730();
                if (s != D_005C1CDC[D_005C1CD6[0]]) {
                    T278_SND(0, 0);
                }
            } else if (rep & 0x2000) {
                u8 s = D_005C1CDC[D_005C1CD6[0]];
                func_002AD520();
                if (s != D_005C1CDC[D_005C1CD6[0]]) {
                    T278_SND(0, 0);
                }
            } else if (trig & 0x40) {
                int k;
                int t;
                T278_SND(1, 0);
                T278_SND(D_005C1CDC[D_005C1CD6[0]] + 0x305, 1);
                t = 0;
                k = D_005C1CDC[D_005C1CD6[0]];
                T278_STG0(t, k);
                D_004E2DC4[0] = t;
                k = (u8)k;
                D_004E2DF0[0] = k;
                func_002AD940(k);
                if (D_005C1CDA[0] == 1 || *(u8 *)D_005C1CDA == 2) {
                    D_0039C6F4 = 7;
                    D_005C1CDA[0] = 3;
                    D_005C1CDB[0] = 0;
                    func_002ADEE0(0xB);
                } else {
                    D_0039C6F4 = 8;
                    D_005C1CDA[0] = 3;
                    D_005C1CDB[0] = 0;
                    func_002ADEE0(0xF);
                }
                func_002E60D0(0);
            } else if (trig & 0x20) {
                T278_SND(1, 0);
                if (func_002AF320() == 9) {
                    func_002ADEE0(0xA);
                } else {
                    func_002ADEE0(9);
                }
            } else if (trig & 0x10) {
                T278_SND(2, 0);
                D_0039C6F4 = 5;
                func_002ADEE0(0x14);
                t278_mode_req(1);
            } else if (trig1 & 0x800) {
                T278_SND(1, 0);
                D_004E2F70[0] = (D_004E2F70[0] | 2) & ~1;
                D_005C1CDA[0] = 1;
                D_005C1CDB[0] = 0;
            }
        }
        break;
    case 7:
        if (func_002AF320() >= 0xD) {
            if (rep1 & 0x8000) {
                u8 s = D_005C1CDC[D_005C1CD6[0]];
                func_002AD730();
                if (s != D_005C1CDC[D_005C1CD6[0]]) {
                    T278_SND(0, 0);
                }
            } else if (rep1 & 0x2000) {
                u8 s = D_005C1CDC[D_005C1CD6[0]];
                func_002AD520();
                if (s != D_005C1CDC[D_005C1CD6[0]]) {
                    T278_SND(0, 0);
                }
            } else if (trig1 & 0x40) {
                int k;
                T278_SND(1, 0);
                T278_SND(D_005C1CDC[D_005C1CD6[0]] + 0x305, 1);
                k = D_005C1CDC[D_005C1CD6[0]];
                D_004E2E38[0] = k;
                func_002AD950(k);
                D_0039C6F4 = 8;
                D_005C1CDA[0] = 3;
                D_005C1CDB[0] = 0;
                func_002ADEE0(0xF);
                func_002E60D0(1);
            } else if (trig1 & 0x20) {
                T278_SND(1, 0);
                if (func_002AF320() == 0xD) {
                    func_002ADEE0(0xE);
                } else {
                    func_002ADEE0(0xD);
                }
            } else if (trig1 & 0x10) {
                T278_SND(2, 0);
                D_0039C6F4 = 6;
                D_005C1CDA[0] = 0;
                D_005C1CDB[0] = 0;
                func_002ADEE0(8);
            }
        }
        break;
    case 8:
        if (rep & 0x8000) {
            u8 s = D_005C1CD8[0];
            func_002AD730();
            if (s != D_005C1CD8[0]) {
                T278_SND(0, 0);
            }
        } else if (rep & 0x2000) {
            u8 s = D_005C1CD8[0];
            func_002AD520();
            if (s != D_005C1CD8[0]) {
                T278_SND(0, 0);
            }
        } else if (trig & 0x40) {
            T278_SND(1, 0);
            D_004E18C5[0] = D_005C1CD8[0];
            D_0039C6F4 = 9;
            func_002ADEE0(0x13);
        } else if (trig & 0x10) {
            T278_SND(2, 0);
            if (D_004E2E38[0] < 0x1A) {
                D_0039C6F4 = 7;
                D_005C1CDA[0] = 3;
                D_005C1CDB[0] = 0;
                func_002ADEE0(0xC);
            } else {
                D_0039C6F4 = 6;
                D_005C1CDA[0] = 0;
                D_005C1CDB[0] = 0;
                func_002ADEE0(7);
            }
        }
        break;
    case 9:
        if (func_002AF320() == 1) {
            D_0039C6F4 = 0xB;
            func_002B6B50();
        }
        break;
    case 10:
        if (func_002B6AD0() == 8) {
            D_0039C6F4 = 6;
            func_002ADEE0(7);
            D_005C1CDA[0] = 0;
            D_005C1CDB[0] = 0;
        }
        break;
    case 11:
        if (func_002B6AD0() >= 2) {
            if (rep & 0x8000) {
                u8 s = D_005C1EF5[0];
                func_002B5730();
                if (s != D_005C1EF5[0]) {
                    T278_SND(0, 0);
                }
            } else if (rep & 0x2000) {
                u8 s = D_005C1EF5[0];
                func_002B5500();
                if (s != D_005C1EF5[0]) {
                    T278_SND(0, 0);
                }
            } else if (trig & 0x40) {
                if (func_002B5100() < 0x54) {
                    int k;
                    int id;
                    int id2;
                    T278_SND(1, 0);
                    D_004E2DC8[0] = func_002B5100();
                    id = func_002B5100();
                    G278->r2150[id].f8 = 3;
                    k = t278_stg();
                    if (D_004E2DC0[0] == 2) {
                        k = 0x54;
                    } else if (D_004E2DC0[0] == 3) {
                        k = 0x55;
                    }
                    D_004E2DDC[0] = D_004C7844[0][k].f0;
                    id2 = func_002B5100();
                    G278->r2150[id2].f8 = 2;
                    G278->r254A[D_004E2DC4[0]].f2 = func_002B5120();
                    D_0039C6F4 = 0xD;
                    func_002B5D10(6);
                } else if (t278_none()) {
                    T278_SND(1, 0);
                    func_0017C150();
                    func_001BF590(0, 6, 8);
                    D_0039C894.next = 0x18;
                    D_0039C894.req = D_0039C894.cur;
                    D_0039C6F4 = 0xC;
                } else {
                    T278_SND(4, 0);
                }
            } else if (trig & 0x10) {
                T278_SND(2, 0);
                D_0039C6F4 = 0xA;
                func_002B5D10(7);
            } else if ((trig & 0x20) && func_002B4FD0()) {
                T278_SND(0, 0);
            }
        }
        break;
    case 12:
        if (!t278_ready() && !func_0017C020()) {
            D_005C1EF2[0] = 0;
            t278_mode_step();
        }
        break;
    case 13:
        if (func_0017C020()) {
            func_0017C150();
        }
        if (func_002B6AD0() == 8) {
            int j;
            u8 *tb;
            u8 id;
            j = t278_pos(D_004E2DC4[0]);
            tb = T278_TBL->st[D_004E2DC4[0]].l;
            id = T278_TBL->st[D_004E2DC4[0]].last;
            if (id == stg_cur()) {
                func_0022AF20(tb[0xD]);
            } else {
                func_0022AF20(tb[j + 7]);
            }
            if (j == 0) {
                t278_mode_req(0x1A);
            } else {
                t278_mode_req(0x10);
            }
            t278_mode_step();
        }
        break;
    }
    func_002AF4B0();
    func_002B6C90();
    return 1;
}

//@ func_0027A440 0x27A440
static void func_0027A440(void) {
}

/* state 3: draw */
//@ func_0027A450 0x27A450
static void func_0027A450(void) {
    switch (D_0039C6F4) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        func_002AF680();
        break;
    case 10:
    case 11:
    case 12:
    case 13:
        func_002B6D50();
        break;
    }
}

/* state 4: start */
//@ func_0027A4B0 0x27A4B0
static void func_0027A4B0(void) {
    func_0017C170(0x18);
    if (D_0039C894.prev == 0x11) {
        func_002A6CD0();
        func_002A6DE0();
        func_002A6E60();
        func_002A6910();
        func_002AF330();
        func_002AF3A0();
        func_002B6AE0();
        func_002B6B50();
        D_0039C6F8 = 8;
    } else if (D_0039C894.prev == 0x12) {
        func_002A6CD0();
        func_002A6DE0();
        func_002A6E60();
        func_002A6910();
        func_002AF330();
        func_002AF3A0();
        func_002B6AE0();
        func_002B6B50();
        D_0039C6F8 = 8;
    } else {
        func_002AF3A0();
        D_0039C6F8 = 0;
    }
}

/* state 4: end */
//@ func_0027A590 0x27A590
static void func_0027A590(void) {
    if (D_0039C894.cur != 1) {
        func_002B6C40();
        func_002AF460();
        func_002A6A80();
        func_002A6F30();
        func_002A6D50();
    }
}

/* state 4: restart */
//@ func_0027A5E0 0x27A5E0
static void func_0027A5E0(void) {
    func_0017C170(0x18);
    D_0039C6F8 = 8;
    func_001BF590(1, 6, 8);
}

//@ func_0027A610 0x27A610
static void func_0027A610(void) {
}

/* state 4: step - the phase switch on D_0039C6F8 (StateShop.c's func_002DD770 is its twin):
   the character choice (phases 0-7, SceneCharaSel) and the stage choice (8-12, SceneStageSel).
   Batch 229, 3 runs: the second test of `CDA == 1 || CDA == 2` is spelled through a cast (one
   spelling for both is fused into a range test `addiu -1; sltiu 2`); the flag word D_004E2F70
   is updated before the two stores (its `lw` comes first); the mode word is read back through
   the member D_004DEAB0.f4310 after stg_cur() (a second symbol: MWCC loads it again). */
//@ func_0027A620 0x27A620
static int func_0027A620(void) {
    int rep;
    int trig;
    int rep1;
    int trig1;

    rep = pad_rep();
    trig = pad_trig();
    rep1 = pad1_rep();
    trig1 = pad1_trig();
    if (ready_4E5BCE()) {
        return 1;
    }
    if (D_004E5723[0]) {
        return 1;
    }
    switch (D_0039C6F8) {
    case 0:
        D_005C1CDA[0] = 0;
        D_005C1CDB[0] = 0;
        D_0039C6F8 = 1;
        func_002B6AE0();
        break;
    case 1:
        if (D_005C1CD5[0] == 0) {
            int i;
            D_0039C6F8 = 4;
            for (i = 0; i < 0x1A; i++) {
                if (GS->chara[i + 1].pad0[2] == 1) {
                    D_0039C6F8 = 2;
                    GS->chara[i + 1].pad0[2] = 0;
                    D_005C1CF7[0] = i;
                    func_002ADEE0(2);
                    break;
                }
            }
            if (D_0039C6F8 == 4) {
                func_002ADEE0(6);
            }
        }
        break;
    case 2:
        if (D_005C1CD5[0] == 0 && (trig & 0x40)) {
            D_0039C6F8 = 1;
            func_002ADEE0(3);
        }
        break;
    case 3:
        if (func_002AF320() == 1) {
            D_0039C890[0] = 1;
            t278_mode_step();
        }
        break;
    case 4:
        if (func_002AF320() >= 9) {
            if (rep & 0x8000) {
                u8 s = D_005C1CDC[D_005C1CD6[0]];
                func_002AD730();
                if (s != D_005C1CDC[D_005C1CD6[0]]) {
                    T278_SND(0, 0);
                }
            } else if (rep & 0x2000) {
                u8 s = D_005C1CDC[D_005C1CD6[0]];
                func_002AD520();
                if (s != D_005C1CDC[D_005C1CD6[0]]) {
                    T278_SND(0, 0);
                }
            } else if (trig & 0x40) {
                int k;
                T278_SND(1, 0);
                T278_SND(D_005C1CDC[D_005C1CD6[0]] + 0x305, 1);
                k = D_005C1CDC[D_005C1CD6[0]];
                D_004E2DF0[0] = k;
                func_002AD940(k);
                if (D_005C1CDA[0] == 1 || *(u8 *)D_005C1CDA == 2) {
                    D_0039C6F8 = 5;
                    D_005C1CDA[0] = 3;
                    D_005C1CDB[0] = 0;
                    func_002ADEE0(0xB);
                } else {
                    D_0039C6F8 = 6;
                    func_002ADEE0(0x13);
                }
                func_002E60D0(0);
            } else if (trig & 0x20) {
                T278_SND(1, 0);
                if (func_002AF320() == 9) {
                    func_002ADEE0(0xA);
                } else {
                    func_002ADEE0(9);
                }
            } else if (trig & 0x10) {
                T278_SND(2, 0);
                D_0039C6F8 = 3;
                func_002ADEE0(0x14);
                t278_mode_req(1);
            } else if (trig1 & 0x800) {
                T278_SND(1, 0);
                D_004E2F70[0] = (D_004E2F70[0] | 2) & ~1;
                D_005C1CDA[0] = 1;
                D_005C1CDB[0] = 0;
            }
        }
        break;
    case 5:
        if (func_002AF320() >= 0xD) {
            if (rep1 & 0x8000) {
                u8 s = D_005C1CDC[D_005C1CD6[0]];
                func_002AD730();
                if (s != D_005C1CDC[D_005C1CD6[0]]) {
                    T278_SND(0, 0);
                }
            } else if (rep1 & 0x2000) {
                u8 s = D_005C1CDC[D_005C1CD6[0]];
                func_002AD520();
                if (s != D_005C1CDC[D_005C1CD6[0]]) {
                    T278_SND(0, 0);
                }
            } else if (trig1 & 0x40) {
                int k;
                T278_SND(1, 0);
                T278_SND(D_005C1CDC[D_005C1CD6[0]] + 0x305, 1);
                k = D_005C1CDC[D_005C1CD6[0]];
                D_004E2E38[0] = k;
                func_002AD950(k);
                D_0039C6F8 = 6;
                func_002ADEE0(0x13);
                func_002E60D0(1);
            } else if (trig1 & 0x20) {
                T278_SND(1, 0);
                if (func_002AF320() == 0xD) {
                    func_002ADEE0(0xE);
                } else {
                    func_002ADEE0(0xD);
                }
            } else if (trig1 & 0x10) {
                T278_SND(2, 0);
                D_0039C6F8 = 4;
                D_005C1CDA[0] = 0;
                D_005C1CDB[0] = 0;
                func_002ADEE0(8);
            }
        }
        break;
    case 6:
        if (func_002AF320() == 1) {
            D_0039C6F8 = 8;
            func_002B6B50();
        }
        break;
    case 7:
        if (func_002B6AD0() == 8) {
            D_0039C6F8 = 4;
            func_002ADEE0(7);
            D_005C1CDA[0] = 0;
            D_005C1CDB[0] = 0;
        }
        break;
    case 8:
        if (func_002B6AD0() >= 3) {
            if (rep & 0x8000) {
                T278_SND(0, 0);
                func_002B5730();
            } else if (rep & 0x2000) {
                T278_SND(0, 0);
                func_002B5500();
            } else if (trig & 0x40) {
                T278_SND(1, 0);
                if (!t278_none()) {
                    func_002B4FB0(func_002B5090());
                    func_002B5D10(4);
                    D_0039C6F8 = 9;
                } else {
                    D_0039C6F8 = 0xB;
                    func_0017C150();
                    func_001BF590(0, 6, 8);
                    D_0039C894.next = 0x18;
                    D_0039C894.req = D_0039C894.cur;
                }
            } else if (trig & 0x10) {
                T278_SND(2, 0);
                D_0039C6F8 = 7;
                func_002B5D10(7);
            } else if ((trig & 0x20) && func_002B4FD0()) {
                T278_SND(0, 0);
            }
        }
        break;
    case 9:
        if (rep & 0x1000) {
            u8 s = func_002B5100();
            func_002B5730();
            if (s != func_002B5100()) {
                T278_SND(0, 0);
            }
        } else if (rep & 0x4000) {
            u8 s = func_002B5100();
            func_002B5500();
            if (s != func_002B5100()) {
                T278_SND(0, 0);
            }
        } else if (trig & 0x40) {
            int k;
            T278_SND(1, 0);
            D_004E2DC8[0] = func_002B5100();
            k = stg_cur();
            if (D_004DEAB0.f4310 == 2) {
                k = 0x54;
            } else if (D_004DEAB0.f4310 == 3) {
                k = 0x55;
            }
            D_004E2DDC[0] = D_004C7844[0][k].f0;
            D_0039C6F8 = 0xA;
            func_002B5D10(5);
        } else if (trig & 0x10) {
            T278_SND(2, 0);
            D_0039C6F8 = 8;
            func_002B5D10(3);
        }
        break;
    case 10:
        if (rep & 0x8000) {
            u8 s = D_005C1EF6[0];
            func_002B5730();
            if (s != D_005C1EF6[0]) {
                T278_SND(0, 0);
            }
        } else if (rep & 0x2000) {
            u8 s = D_005C1EF6[0];
            func_002B5500();
            if (s != D_005C1EF6[0]) {
                T278_SND(0, 0);
            }
        } else if (trig & 0x40) {
            T278_SND(1, 0);
            D_004E18C5[0] = D_005C1EF6[0];
            D_0039C6F8 = 0xC;
            func_002B5D10(6);
        } else if (trig & 0x10) {
            T278_SND(2, 0);
            D_0039C6F8 = 9;
            func_002B5D10(4);
        }
        break;
    case 11:
        if (!t278_ready() && !func_0017C020()) {
            D_005C1EF2[0] = 0;
            t278_mode_step();
        }
        break;
    case 12:
        if (func_0017C020()) {
            func_0017C150();
        }
        if (func_002B6AD0() == 8) {
            t278_mode_req(0x11);
            t278_mode_step();
        }
        break;
    }
    func_002AF4B0();
    func_002B6C90();
    return 1;
}

//@ func_0027B550 0x27B550
static void func_0027B550(void) {
}

/* state 4: draw */
//@ func_0027B560 0x27B560
static void func_0027B560(void) {
    switch (D_0039C6F8) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        func_002AF680();
        break;
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
        func_002B6D50();
        break;
    }
}
