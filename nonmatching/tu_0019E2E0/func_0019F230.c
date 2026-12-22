/* func_0019F230 - NON-MATCHING: best 98.6% (22 differing rows, 1108 / 1108 insns; batch 295 Part C)
 * against src/tu_0019E2E0.c as it is now (a --variants file: "best" replaces the INCLUDE_ASM line).
 * What it is: character c reaches level lv - his eight stats grow (level 0x31: they take their
 * limits) and, with f, he gets the items of the level; returns 1 when he got one.
 * Left (three independent spots, everything between 0x19F2B4 and 0x1A0288 is exact):
 *  1. head, 0x19F2A4: `lw v0, D_004E2DC0; li v1, 3; beq v0, v1` with `addiu s7, s1, 0x1550` in the
 *     delay slot; ours has v0 / v1 swapped and the addiu before the li.
 *  2. 0x1A030C: the item byte is read once (`lbu a0`, through h in a2) and the store goes through a
 *     second address (`addu v1, a1, v0; sb 4(v1)`); ours reads it again through v0. Every spelling
 *     without the second read lets v0's address start one block late or uses s2 (68-70%).
 *  3. 0x1A0334: the byte of item kind 0x28 is `daddiu a0, zero, 1; or v1, a0, v1`, ours `ori v1, 1`.
 * What fixed the rest, what was tried: docs/notes/batch295.md, Part C.
 * Data when it matches: the rate / pct templates are the unit's `.data` 0x3632A0-0x363320 and
 * `.sdata` 0x39BFA8-0x39BFE8 (config/units.csv columns data and sdata).
 * Next step: spots 1 and 3 one at a time (spot 3 smells of a 64-bit `1`: a u64 / long local or a
 *     bit-field store, only `u64 n = 1` was tried); 2 needs one read whose store keeps v0 alive.
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_0019E2E0.c --variants nonmatching/tu_0019E2E0/func_0019F230.c --short
 */
f32 func_001829C0(void);    /* sc_ctrl.c */
extern f32 D_004E2FA4[];    /* .bss (sc_ctrl.c) */

/* a draw 0..0xFFFF (tu_001A1EB0.c's T1A_RAND) */
#define T19E_RAND() (SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 0x3039, (SPR(u32, 0x15C) >> 16) & 0xFFFF)

/* raises an item byte to count n, the off switch kept */
static inline void t19e_give(u8 *b, u8 n) {
    *b = n | (u8)(*b & 0x80);
}

/* the steps of 1 / d a stat lacks to its curve (the early return keeps the result a late temp) */
static inline int t19e_step(int base, int lv, f32 rate, int cur, f32 d) {
    int x = ((f32)base + (lv - 1) * rate - (f32)cur) / d;
    if (x < 0) {
        return 0;
    }
    return x;
}

/* 0..2 by a pair of cumulated percentages */
static inline int t19e_pick(u8 *p) {
    u32 r = T19E_RAND() % 100;
    int j;
    for (j = 0; j < 2; j++) {
        if (r < p[j]) {
            break;
        }
    }
    return j;
}

/* one more point by the luck of item kind k */
static inline int t19e_luck(T19EChr *h, int k) {
    u8 b = h->bon[k];
    if (!t19e_on(b)) {
        return 0;
    }
    if (T19E_RAND() % 100 < (u8)(b & ~0x80) * T19E_TBL->kind[k][7]) {
        return 1;
    }
    return 0;
}

/* stat i: d and a = the step and the fixed part, r0..r2 the rate and p0..p5 the percentages per
   growth type; pre = a statement after the tables (stat 0 sets h there) */
#define T19E_UP(pre, i, d, a, r0, r1, r2, p0, p1, p2, p3, p4, p5)                               \
    {                                                                                          \
        f32 rate[3] = {r0, r1, r2};                                                            \
        u8 pct[3][2] = {{p0, p1}, {p2, p3}, {p4, p5}};                                         \
        int x;                                                                                 \
        u64 m;                                                                                 \
        u64 s;                                                                                 \
        pre                                                                                    \
        x = t19e_step(T19E_TBL->base[c][i], lv, rate[t], T19E_GS->chr[c].st[i], d);            \
        x += t19e_pick(pct[t]);                                                                \
        x += t19e_luck(h, 0xA + i);                                                            \
        x += a;                                                                                \
        m = T19E_TBL->cap[c][i];                                                               \
        s = (u64)T19E_GS->chr[c].st[i] + (u32)x;                                               \
        T19E_GS->chr[c].st[i] = m < s ? m : s;                                                 \
    }

//@ func_0019F230 0x19F230
//== best
int func_0019F230(int c, u8 lv, int f)
{
    int got = 0;
    u8 *row = T19E_TBL->crow[c];
    u8 t = row[T19E_ROW_TYPE];
    GameChara *g = &D_004DEAB0.chara[c];
    T19EChr *h;
    int i;

    T19E_GS->chr[c].lv = lv;
    if (D_004E2DC0[0] != 3) {
        D_004E2FA4[0] = func_001829C0();
    }
    if (lv == 0x31) {
        for (i = 0; i < 8; i++) {
            T19E_GS->chr[c].st[i] = ((u32 *)(D_00378680 + 0x340 + c * 32))[i];
        }
        if (f) {
            for (i = 0; i < 10; i++) {
                int k = (D_00378680 + 0x1550 + c * 32)[i + T19E_ROW_ITEM];
                if (k < 0x28) {
                    u8 n = (D_00378680 + 0x1550 + c * 32)[i + T19E_ROW_N];
                    if ((u8)(T19E_GS->chr[c].bon[k] & ~0x80) < n) {
                        t19e_give(&T19E_GS->chr[c].bon[k], n);
                        got = 1;
                    }
                }
            }
        }
        return got;
    }
    T19E_UP(h = (T19EChr *)&g->f04;, 0, 5.0f, 3, 3.7f, 4.0f, 3.4f, 40, 90, 30, 70, 60, 100)
    T19E_UP(, 1, 5.0f, 3, 4.0f, 3.6f, 4.4f, 30, 70, 40, 100, 0, 60)
    T19E_UP(, 2, 4.0f, 1, 2.0f, 2.2f, 1.8f, 30, 70, 20, 60, 40, 80)
    T19E_UP(, 3, 4.0f, 1, 2.0f, 2.2f, 1.8f, 30, 70, 20, 60, 40, 80)
    T19E_UP(, 4, 4.0f, 1, 2.0f, 2.0f, 2.0f, 30, 70, 30, 70, 30, 70)
    T19E_UP(, 5, 4.0f, 1, 1.4f, 1.3f, 1.5f, 60, 100, 70, 100, 50, 100)
    T19E_UP(, 6, 4.0f, 1, 1.4f, 1.3f, 1.5f, 60, 100, 70, 100, 50, 100)
    T19E_UP(, 7, 4.0f, 1, 2.0f, 2.0f, 2.0f, 30, 70, 30, 70, 30, 70)
    if (f) {
        if ((lv + 1) % 5 == 0) {
            int k;
            i = (lv + 1) / 5 - 1;
            k = ((u8 (*)[1])row)[i + T19E_ROW_ITEM][0];
            if (k < 0x28) {
                u8 n = ((u8 (*)[1])row)[i + T19E_ROW_N][0];
                if ((u8)(((u8 *)h)[k + 0xC1] & ~0x80) < n) {
                    t19e_give(&((u8 *)&T19E_GS->chr[c])[k + 0xC1], n);
                    got = 1;
                }
            }
        }
        if (lv == T19E_TBL->crow[c][T19E_ROW_LV]) {
            t19e_give(&T19E_GS->chr[c].bon[0x28], 1);
            got = 1;
        }
    }
    return got;
}
