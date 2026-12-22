/* func_00183F40 - NON-MATCHING (batch 231).
 * 240 bad of 516 (70.2%, orig 516 / comp 512; 4 runs). The players' unit setup: f[i] = "has an own
 * item" (mode 4 / mode 8 cases), the unit's stats f4C..f56 from its UBaseRec record (clamps to
 * 1000 / 10000, sc_lt16, MAX 0 / 1), for f[i] the partner unit i + 2 (func_0019C590(i), the same
 * stats, f7D from the record's f09), with no mode bits the l2E12 mark into the record's f08; then
 * func_00183D70's two loops (written as there).
 * Residual: register numbering of the stat block (the original computes the record address first,
 * keeps the stat in a1 and the clamps in v1; ours a2 / a0, unit address scheduled first) and the
 * spill choice (the original spills `two` to 0xB0 and keeps `show` in fp; ours the reverse).
 * Tried: r / u / stat order (r then u, u then r, the stat read between), the stats as a macro or
 * an inline, `two` / `show` declaration orders and a u32 `two`, `!(fl & 0xC)` (2 bad less than
 * `== 0`), f7D through an s8 local or direct stores (the local: -7 bad), the l2E12 test as a
 * ternary or an if / else, `&= 0x7FFFFFFF` or `<< 1 >> 1` for the bit clear (same code).
 * Own views ScUb / ScU88 (UBaseRec and Unit88 lack the fields; Unit88's pad48 is used by
 * func_00188A20 in src/sc_ctrl.c) and sc_lt16x = sc_lt16, which src/sc_ctrl.c defines further down
 * (move it up when this becomes C). Template: scratch_b231/t3f40.c of batch 231 (not kept). */
//@ func_00183F40 0x183f40
void func_0019C590(int i);      /* tu_0019BA20 (asm) */
extern s16 D_004E2FD0[];
/* a UBaseRec seen with the fields this function uses */
typedef struct {
    u8 pad00[8];
    u8 f08;
    u8 f09;
    u8 pad0A[2];
    s16 fC;
    u8 pad0E[2];
    s16 f10;
    s16 f12;
    u8 pad14[0x28 - 0x14];
    u32 f28;
} ScUb;
/* a Unit88 seen with its stat words */
typedef struct {
    u8 pad00[0x4C];
    s16 f4C, f4E, f50, f52, f54, f56;
    u8 pad58[0x7D - 0x58];
    u8 f7D;
    u8 pad7E[2];
    u32 flags;
    u8 pad84[4];
} ScU88;
static inline s16 sc_lt16x(s16 a, s16 b) {
    return a < b ? a : b;
}
#define SC_LIM10000(v) ((v) > 10000 ? 10000 : (v))
#define SC_STATS(u, r) \
    { \
        s16 c = (r)->fC; \
        (u)->f4C = MAX(SC_LIM1000(c), 0); \
        (u)->f4E = MAX(sc_lt16x((u)->f4C, c), 0); \
        (u)->f50 = MAX(SC_LIM10000(c), 0); \
        (u)->f52 = MAX(sc_lt16x((u)->f50, c), 0); \
        (u)->f54 = MAX(SC_LIM1000((r)->f10), 1); \
        (u)->f56 = MAX(SC_LIM1000((r)->f12), 1); \
    }
static inline void sc_stats(ScU88 *u, ScUb *r) {
    s16 c = r->fC;
    u->f4C = MAX(SC_LIM1000(c), 0);
    u->f4E = MAX(sc_lt16x(u->f4C, c), 0);
    u->f50 = MAX(SC_LIM10000(c), 0);
    u->f52 = MAX(sc_lt16x(u->f50, c), 0);
    u->f54 = MAX(SC_LIM1000(r->f10), 1);
    u->f56 = MAX(SC_LIM1000(r->f12), 1);
}
void func_00183F40(void) {
    int f[2];
    int show;
    int nb;
    int i;
    int two;
    int n;
    int fl = D_004E2F70[0];
    two = fl & 2;
    n = two ? 2 : 1;    if (fl & 4) {
        show = D_004E2FA8[0] % 5 == 0;
    } else if (fl & 8) {
        show = 0;
    } else {
        show = 1;
    }
    nb = !(fl & 0xC);    for (i = 0; i < n; i++) {
        ScUb *r;
        ScU88 *u;
        if (D_004E2F70[0] & 8) {
            f[i] = 0;
        } else if (D_004E2F70[0] & 4) {
            f[i] = D_004DEAB0.f43D0[i].f0 != 0x36;
            if (f[i] && D_004E2FA8[0] % 5 > 0 && D_004E2FD0[0] == 0) {
                f[i] = 0;
            }
        } else {
            f[i] = D_004DEAB0.f43D0[i].f0 != 0x36;
        }
        r = (ScUb *)&D_004C7850[0][(u32)(i + 0x24E)];
        u = (ScU88 *)&D_004E5BE0.unit[(u32)i];
        sc_stats(u, r);        if (f[i]) {
            ScUb *r2 = (ScUb *)&D_004C7850[0][(u32)(i + 0x250)];
            ScU88 *u2 = (ScU88 *)&D_004E5BE0.unit[(u32)(i + 2)];
            func_0019C590(i);
            SC_STATS(u2, r2);
            {
                s8 m;
                switch (r2->f09) {
                case 0x7D:
                    m = 2;
                    break;
                case 0x7E:
                    m = 3;
                    break;
                default:
                    m = 4;
                    break;
                }
                u2->f7D = m;
            }
        }
        if (nb) {
            u8 v = 0x10;
            int k;
            for (k = 0; k < 3; k++) {
                int t;
                if (i == 1) {
                    t = (D_004DEAB0.l2E12[k] & 0x40) != 0;
                } else {
                    t = (D_004DEAB0.l2E12[k] & 0x80) != 0;
                }
                if (t) {
                    v = ((u8 *)&D_004DEAB0)[0x2E12 + k] & ~0xC0;
                    break;
                }
            }
            if (v < 0x10) {
                r->f28 |= 0x80000000;
                if (r->f28 & 0x80000000) {
                    r->f08 = v;
                }
                r->f28 &= 0x7FFFFFFF;
                u->flags |= 0x80000;
            }
        }
    }
    if (show) {
        func_002A8790();
        for (i = 0; i < n; i++) {
            func_002A8A20(D_004C7850[0][(u32)(i + 0x24E)].f09);
            if (f[i]) {
                UBaseRec *q = &D_004C7850[0][(u32)(i + 0x250)];
                func_002A8900(q->f06);
                func_002A8980(q->f07, 0);
                func_002A8A20(q->f09);
            }
        }
        func_002A8B20(two);
    }
    for (i = 0; i < n; i++) {
        func_001C1C00(&D_004E5BE0.unit[(u32)i], &D_004E5BE0.e[(u32)i]);
        if (f[i]) {
            func_001C19E0(&D_004E5BE0.unit[(u32)(i + 2)], &D_004E5BE0.e[(u32)(i + 2)]);
        }
    }
}
