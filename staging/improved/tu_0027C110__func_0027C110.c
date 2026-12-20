/* func_0027C110 (tu_0027C110, 0x27C110, 0xAA0, 677 insns) - NON-MATCHING (study 300 Part C).
 * best 66.8% (293 bad, ours 677 insns = the original's count) against src/tu_0027C110.c as it
 * is now. Class: [order] / [regs] - the same instructions everywhere; the low score is the
 * callee-saved registers (every use of five values differs) plus one scheduling pair.
 * Never tried before; written fresh from the asm (twin func_00330AD0 of tu_00329680.c, 0.41:
 * its cell / camera blocks; the unit's own func_0027FCE0 / func_00285940 for the pad inlines).
 * Re-run:
 *   tools/dk.sh python3 tools/mwcc_try.py src/tu_0027C110.c --variants staging/improved/tu_0027C110__func_0027C110.c --brief
 *
 * What it is: the board-game square cursor of the current player (func_0027FCE0, func_00285670
 * and four events of tu_00329680.c call it with 0; a0 != 0 also draws the arrows). For a human
 * player whose input is not taken by func_00299650: trig 0x10 (the pad's trig) puts the cursor
 * on the player's own square and D_005BE129 = the turn slot; rep 8 / 4 (auto-repeat) step
 * D_005BE129 to the next / previous slot ((x + 1) % 4, (x + 3) % 4 - the second indexes the
 * player records with the slot itself, not ord[slot]); the square goes to D_005C1570 (< 0x50)
 * and the camera target D_005C1550 to the square's cell (x 330 * cell.x, z 330 * cell.z).
 * Then the eight neighbours of the cursor square (func_00288190 into list[8]), out[i] = list[i]
 * without the player's last square, with a0 and the cursor on the player's square the arrows
 * (func_0029A280(&pos, out)) else func_002E8770(); a direction pad press (rep & 0xF000) with the
 * held buttons (btn) moves the cursor to list[i] by the .data table D_0036C9B0 (eight
 * {rep mask, btn mask} pairs: the local array tbl, its template is the unit's .data 0x36C9B0..
 * 0x36C9F0); last the camera target follows the cursor square.
 *
 * What made it (10 runs, 2-128 versions each; 63.2% -> 66.8%, 649 -> 677 insns):
 * - the three pad values (trig D_0043FA4C, rep D_0043FA4E, btn D_0043FA48) with
 *   `int j = T27_CUR;` and three inlines whose player parameter has three types - t27_trig (u8),
 *   an int one (rep) and an enum one (T27E, btn): each computes the player record again from j
 *   (one type twice lets MWCC keep the record address; u16 / s16 / s64 add an andi / dsll32);
 * - the human test before func_00299650 as `SG_GAME->pl[(u32)j].f24.b1` (a fourth index type:
 *   the record again, no andi; `T27_CUR` there adds `andi 0xFF`);
 * - the camera block pointer `T27Ps *ps = &D_005C1310;` (reads of f260 through s3), the stores
 *   to the label D_005C1570[0];
 * - in the trig arm, the square read again after the store to D_005C1570 with the turn byte
 *   through the incomplete label D_005C127E[] (or through the board block, T27_GX - equal): the
 *   struct D_005C127A.turn is kept across the store (12 insns short);
 * - `k = list[i]; if (k < 0x50) D_005C1570[0] = k;` (the 0x110 folded into the lw);
 * - the locals in the original's stack order: list 0x110, out 0xF0, q 0xE0, tbl 0xA0, the four
 *   camera vectors 0x90 / 0x80 / 0x70 / 0x60 (declaration order = descending addresses).
 *
 * Residual:
 * (1) registers: original param s2, ps s3, trig s4, rep s1, btn s0, loop i s2; ours param s3,
 *     ps s0, trig s4, rep s2, btn s1, i s3 (regwhatif: r32 param, r42 rep, r43 btn, r260 ps -
 *     ps is the compiler's temporary of `&D_005C1310`, numbered in code order; the declaration
 *     order of trig / rep / btn / ps changes nothing: 24 perms, all 293 bad). regwhatif stops at
 *     "the interference graph differs" because of (2).
 * (2) the trig arm after the store: the original loads ord[turn] before the size byte
 *     (`addu a1, a1, a2; lui v0; lbu a2, 0(a1); lbu v0, size`) and needs one register less;
 *     ours loads the size first. Tried: size passed directly / as a local before / after k,
 *     k through the T27 or the SG player view, size through D_005C127F[] or the board block.
 * Leads: (2) first - once regwhatif sees the same graph it can name the renumbering for (1).
 *     For (1): ps must be numbered before param / rep / btn (pushed second, after trig): a
 *     pointer the compiler does not propagate (a declared local that keeps its web - e.g. set
 *     from an inline returning the PsWork sub-block, or a `PsSub *` view of D_005C1290 + 0x80);
 *     reading D_005C1310.f260 directly gives no s3 at all (74.6% but a 0x120 frame and lui / lw
 *     at every read - wrong).
 * Linkage: global (callers in tu_0027C110 and tu_00329680). Data: the template D_0036C9B0 of
 * tbl is emitted by this function - the unit's row needs the .data column 0x36C9B0-0x36C9F0
 * when it is promoted (func_0027EBA0's D_0036C9F0 follows it).
 */
//@ func_0027C110 0x27c110
/* the camera work block of PartsSugo6.c (PsSub at D_005C1310 = PsWork + 0x80): its f260 is
   D_005C1570, the square the camera follows */
typedef struct {
    u8 pad[0x260];
    int f260;           /* 0x260 = D_005C1570 */
} T27Ps;
extern T27Ps D_005C1310;
extern u8 D_005BE129[];             /* the turn slot the cursor shows */
extern u8 D_005C127E[];             /* = D_005C127A.turn as its own label */
int func_00299650(void);                                    /* PartsSugo6, asm */
void func_00288190(int sq, int *out, int prev, int more);   /* tu_0027C110 (parked) */
void func_0029A280(QVec *pos, int *d);                      /* PartsSugo6.c */
typedef enum { T27_E0 } T27E;
//== best
/* t27_rep with an int player index (the record address computed again after t27_trig's) */
static inline int t27_repx(int j) {
    if (!SG_GAME->pl[j].f24.b1) {
        return 0;
    }
    return padn_rep(T27_GAME->pl[j].f04);
}
/* the held buttons of pad k, and of player j with an enum index (a third index type) */
static inline u16 t27_padbtn(int k) {
    if (padn_ok(k)) {
        return D_0043FA00[k].btn;
    }
    return 0;
}
static inline int t27_btn(T27E j) {
    if (!SG_GAME->pl[j].f24.b1) {
        return 0;
    }
    return t27_padbtn(T27_GAME->pl[j].f04);
}
void func_0027C110(int a0) {
    int j = T27_CUR;
    int trig = t27_trig(j);
    int rep = t27_repx(j);
    int btn = t27_btn(j);
    int list[8];
    int out[8];
    QVec q;
    T27Ps *ps = &D_005C1310;
    int tbl[8][2] = {
        {0x1000, 0x1000}, {0x2000, 0x1000}, {0x2000, 0x2000}, {0x2000, 0x4000},
        {0x4000, 0x4000}, {0x8000, 0x4000}, {0x8000, 0x8000}, {0x8000, 0x1000},
    };
    QVec a;
    QVec b;
    QVec c;
    QVec d;
    int sq;
    int k;
    int i;
    if (SG_GAME->pl[(u32)j].f24.b1 && !func_00299650()) {
        if (trig & 0x10) {
            func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_005BE129[0] = D_005C127A.turn;
            sq = T27_GAME->pl[T27_CUR].f17;
            if (sq < 0x50) {
                D_005C1570[0] = sq;
            }
            k = T27_GAME->pl[D_005C127A.ord[D_005C127E[0]]].f17;
            a.x = 330.0f * t27_cells(D_005C127A.size, k)->x;
            a.y = 0.0f;
            a.z = 330.0f * t27_cellsu(D_005C127A.size, k)->z;
            a.w = 1.0f;
            vu0CopyVector(&D_005C1550, &a);
        } else if (rep & 8) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_005BE129[0] = (D_005BE129[0] + 1) % 4;
            sq = T27_GAME->pl[D_005C127A.ord[D_005BE129[0]]].f17;
            if (sq < 0x50) {
                D_005C1570[0] = sq;
            }
            k = ps->f260;
            b.x = 330.0f * t27_cells(D_005C127A.size, k)->x;
            b.y = 0.0f;
            b.z = 330.0f * t27_cellsu(D_005C127A.size, k)->z;
            b.w = 1.0f;
            vu0CopyVector(&D_005C1550, &b);
        } else if (rep & 4) {
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_005BE129[0] = (D_005BE129[0] + 3) % 4;
            sq = T27_GAME->pl[D_005BE129[0]].f17;
            if (sq < 0x50) {
                D_005C1570[0] = sq;
            }
            k = ps->f260;
            c.x = 330.0f * t27_cells(D_005C127A.size, k)->x;
            c.y = 0.0f;
            c.z = 330.0f * t27_cellsu(D_005C127A.size, k)->z;
            c.w = 1.0f;
            vu0CopyVector(&D_005C1550, &c);
        }
        func_00288190(ps->f260, list, 0x50, 1);
        for (i = 0; i < 8; i++) {
            if (list[i] == T27_GAME->pl[T27_CUR].f18) {
                out[i] = 0x50;
            } else {
                out[i] = list[i];
            }
        }
        if (a0 != 0 && ps->f260 == T27_GAME->pl[T27_CUR].f17) {
            k = ps->f260;
            q.x = 330.0f * t27_cells(D_005C127A.size, k)->x;
            q.y = 0.0f;
            q.z = 330.0f * t27_cellsu(D_005C127A.size, k)->z;
            q.w = 1.0f;
            func_0029A280(&q, out);
        } else {
            func_002E8770();
        }
        if (rep & 0xF000) {
            for (i = 0; i < 8; i++) {
                if ((rep & tbl[i][0]) && (btn & tbl[i][1]) && list[i] != 0x50) {
                    func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                    k = list[i];
                    if (k < 0x50) {
                        D_005C1570[0] = k;
                    }
                    break;
                }
            }
        }
        k = ps->f260;
        d.x = 330.0f * t27_cells(D_005C127A.size, k)->x;
        d.y = 0.0f;
        d.z = 330.0f * t27_cellsu(D_005C127A.size, k)->z;
        d.w = 1.0f;
        vu0CopyVector(&D_005C1550, &d);
    }
}
