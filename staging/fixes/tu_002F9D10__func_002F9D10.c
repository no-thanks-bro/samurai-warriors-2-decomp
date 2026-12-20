/* Fix file (study 298 Part C): func_002F9D10 (tu_002F9D10, 0x2F9D10, 0xEB0, 940 insns) MATCHES.
 * Unit: src/tu_002F9D10.c; function: func_002F9D10 (replaces its INCLUDE_ASM line). Written fresh
 * from the asm in the form of its twin func_0034D1E0 (src/tu_0034D1E0.c); matched at the first
 * compile (a 32-version template of the from / at + to choice per record).
 * Edits outside the function: ONE - the unit's row in config/units.csv needs the .rodata range of
 * the switch's jump table jtbl_0038F960 (29 words, tools/rodata_range.py tu_002F9D10 --also
 * func_002F9D10): `tu_002F9D10,c,0x2F9D10-0x300360,0x38F960-0x38F9E0,,` - the build refuses a C
 * jump table without it. The head below (T2F9Bk, T2F9_BK, t2f9_at / t2f9_to / t2f9_from) goes
 * above the function; the unit has none of it. Linkage: global (StateConfig.c, StateTreasures.c,
 * PartsSugo6.c, tu_0034D1E0.c call it; include/tu_002F9D10.h's "asm" comment goes).
 * What it is: the UI set-up of step k (frame counter, the interpolators of the work block's
 * windows, the two cursor blinks, the pre-battle sounds func_002CDBF0).
 * Forms: the records that are all zero (a[1] at the top, a[0] of cases 8 / 14 / 15 / 16 / 18) as
 * one `from` command (cur, tgt, time, a0, a1, len); every other record as at + to (case 20's a[1]
 * and c[1] too); the cursor records through a TbfBlink-layout view (u8 a / lo at +4 / +6; the
 * unit's T2F9Cur has s16 there); the cases in the code order of the blocks.
 * Check: tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_002F9D10__func_002F9D10.c
 */
/* the blink object of tu_0030BFF0.c (TbfBlink) over a cursor record */
typedef struct {
    f32 t;          /* 0x00 */
    u8 a;           /* 0x04 the alpha */
    u8 hi;          /* 0x05 */
    u8 lo;          /* 0x06 */
    u8 pad7;
    int dir;        /* 0x08 1 = up */
    int hold;       /* 0x0C nonzero = stopped */
    u8 pad10[8];
} T2F9Bk;           /* 0x18 */
#define T2F9_BK(i) ((T2F9Bk *)&D_005E7100.cur[i])

static inline void t2f9_at(T2F9Lerp *l, s16 x, s16 y, s16 w, s16 h, u8 a)
{
    l->cur[0] = x;
    l->cur[1] = y;
    l->cur[2] = w;
    l->cur[3] = h;
    l->time = 0;
    l->a0 = a;
}

static inline void t2f9_to(T2F9Lerp *l, s16 x, s16 y, s16 w, s16 h, u8 a, u8 n)
{
    l->tgt[0] = x;
    l->tgt[1] = y;
    l->tgt[2] = w;
    l->tgt[3] = h;
    l->a1 = a;
    l->len = n;
}

static inline void t2f9_from(T2F9Lerp *l, s16 x0, s16 y0, s16 w0, s16 h0, s16 x1, s16 y1, s16 w1,
                             s16 h1, u8 a0, u8 a1, u8 n)
{
    l->cur[0] = x0;
    l->cur[1] = y0;
    l->cur[2] = w0;
    l->cur[3] = h0;
    l->tgt[0] = x1;
    l->tgt[1] = y1;
    l->tgt[2] = w1;
    l->tgt[3] = h1;
    l->time = 0;
    l->a0 = a0;
    l->a1 = a1;
    l->len = n;
}

//@ func_002F9D10 0x2f9d10
//== fix
void func_002F9D10(int k) {
    D_005E7100.frame = 0;
    t2f9_from(&D_005E7100.a[1], 0, 0, 0, 0, 0, 0, 0, 0, 0x80, 0x80, 0x28);
    switch (k) {
    case 21:
        func_0030C160((TbfBlink *)T2F9_BK(0));
        break;
    case 23:
        func_0030C190((TbfBlink *)T2F9_BK(0), 1.0f, 0, 0x40, 0, 1);
        break;
    case 22:
        func_0030C190((TbfBlink *)T2F9_BK(0), 1.0f, 0, 0x40, 0, 1);
        break;
    case 24:
        T2F9_BK(0)->a = T2F9_BK(0)->lo;
        T2F9_BK(0)->dir = 0;
        T2F9_BK(0)->hold = 1;
        break;
    case 25:
        T2F9_BK(0)->a = T2F9_BK(0)->lo;
        T2F9_BK(0)->dir = 1;
        T2F9_BK(0)->hold = 0;
        break;
    case 26:
        func_0030C160((TbfBlink *)T2F9_BK(1));
        func_0030C190((TbfBlink *)T2F9_BK(1), 1.0f, 0, 0x20, 0, 1);
        break;
    case 27:
        T2F9_BK(1)->a = T2F9_BK(1)->lo;
        T2F9_BK(1)->dir = 0;
        T2F9_BK(1)->hold = 1;
        break;
    case 28:
        T2F9_BK(1)->a = T2F9_BK(1)->lo;
        T2F9_BK(1)->dir = 1;
        T2F9_BK(1)->hold = 0;
        break;
    case 20:
        t2f9_at(&D_005E7100.a[1], 0, 0, 0, 0, 0x80);
        t2f9_to(&D_005E7100.a[1], 0, 0, 0, 0, 0, 0xF);
        break;
    case 19:
        t2f9_at(&D_005E7100.a[3], -0x20, 0x30, 0x20, 0x18, 0x80);
        t2f9_to(&D_005E7100.a[3], 0x10, 0x30, 0x20, 0x18, 0, 0xF);
        break;
    case 0:
        t2f9_at(&D_005E7100.a[4], 0, -0x28, 0x130, 0x38, 0);
        t2f9_to(&D_005E7100.a[4], 0, 0, 0x130, 0x38, 0x80, 0xF);
        t2f9_at(&D_005E7100.a[5], 0, -0x10, 0x168, 0x28, 0);
        t2f9_to(&D_005E7100.a[5], 0, 0, 0x168, 0x28, 0x80, 0xF);
        t2f9_at(&D_005E7100.a[6], 0xD0, 0x170, 0x130, 0x38, 0);
        t2f9_to(&D_005E7100.a[6], 0xD0, 0x148, 0x130, 0x38, 0x80, 0xF);
        t2f9_at(&D_005E7100.a[7], 0x98, 0x168, 0x168, 0x28, 0);
        t2f9_to(&D_005E7100.a[7], 0x98, 0x158, 0x168, 0x28, 0x80, 0xF);
        break;
    case 5:
        func_002CDBF0(8);
        break;
    case 6:
        func_002CDBF0(10);
        break;
    case 9:
        t2f9_at(&D_005E7100.a[13], 0x200, 0x5C, 0xA4, 0x4E, 0);
        t2f9_to(&D_005E7100.a[13], 0x154, 0x5C, 0xA4, 0x4E, 0x80, 10);
        t2f9_at(&D_005E7100.a[14], 0x200, 0xAC, 0xDC, 0x9E, 0);
        t2f9_to(&D_005E7100.a[14], 0x11C, 0xAC, 0xDC, 0x9E, 0x80, 10);
        t2f9_at(&D_005E7100.a[17], 0xE8, 0x14C, -1, -1, 0);
        t2f9_to(&D_005E7100.a[17], 0xE8, 0x14C, -1, -1, 0x70, 0x28);
        t2f9_at(&D_005E7100.a[16], -0x2C, 0x20, 0x100, 0x138, 0);
        t2f9_to(&D_005E7100.a[16], -0x2C, 0x20, 0x100, 0x138, 0x53, 0x28);
        t2f9_at(&D_005E7100.a[18], -0x2C, 0x20, 0x100, 0x138, 0);
        t2f9_to(&D_005E7100.a[18], -0x2C, 0x20, 0x100, 0x138, 0x70, 0x28);
        break;
    case 10:
        t2f9_at(&D_005E7100.a[17], 0xE8, 0x14C, -1, -1, 0);
        t2f9_to(&D_005E7100.a[17], 0xE8, 0x14C, -1, -1, 0x80, 0x28);
        t2f9_at(&D_005E7100.a[16], -0x2C, 0x20, 0x100, 0x138, 0);
        t2f9_to(&D_005E7100.a[16], -0x2C, 0x20, 0x100, 0x138, 0x53, 0x28);
        t2f9_at(&D_005E7100.a[18], -0x2C, 0x20, 0x100, 0x138, 0);
        t2f9_to(&D_005E7100.a[18], -0x2C, 0x20, 0x100, 0x138, 0x80, 0x28);
        break;
    case 8:
        t2f9_from(&D_005E7100.a[0], 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x80, 0x28);
        break;
    case 11:
        t2f9_at(&D_005E7100.a[2], 0x338, 0x12, 0x138, 0x44, 0);
        t2f9_to(&D_005E7100.a[2], 0xCC, 0x12, 0x138, 0x44, 0x80, 10);
        break;
    case 13:
        t2f9_at(&D_005E7100.pl[0], -0xB0, 0xAB, 0xB0, 0x80, 0x80);
        t2f9_to(&D_005E7100.pl[0], 0x3D, 0xAB, 0xB0, 0x80, 0x80, 10);
        t2f9_at(&D_005E7100.pl[1], 0x200, 0xAB, 0xB0, 0x80, 0x80);
        t2f9_to(&D_005E7100.pl[1], 0x111, 0xAB, 0xB0, 0x80, 0x80, 10);
        t2f9_at(&D_005E7100.plk[0], -0x8C, 0, 0, 0, 0x80);
        t2f9_to(&D_005E7100.plk[0], 0x4B, 0, 0, 0, 0x80, 10);
        t2f9_at(&D_005E7100.plk[1], 0x200, 0, 0, 0, 0x80);
        t2f9_to(&D_005E7100.plk[1], 0x11E, 0, 0, 0, 0x80, 10);
        break;
    case 14:
        t2f9_from(&D_005E7100.a[0], 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x80, 0x28);
        t2f9_at(&D_005E7100.c[0], 0xA8, 0xAB, 0xB0, 0x80, 0x80);
        t2f9_to(&D_005E7100.c[0], 0xA8, 0xAB, 0xB0, 0x80, 0x80, 10);
        t2f9_at(&D_005E7100.c[1], 0, 0, 0, 0, 0);
        t2f9_to(&D_005E7100.c[1], 0, 0, 0, 0, 0x80, 10);
        break;
    case 15:
        t2f9_from(&D_005E7100.a[0], 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x80, 0x28);
        t2f9_at(&D_005E7100.c[0], 0xA8, 0xAB, 0xB0, 0x80, 0x80);
        t2f9_to(&D_005E7100.c[0], 0xA8, 0xAB, 0xB0, 0x80, 0x80, 10);
        t2f9_at(&D_005E7100.c[1], 0, 0, 0, 0, 0);
        t2f9_to(&D_005E7100.c[1], 0, 0, 0, 0, 0x80, 10);
        break;
    case 16:
        t2f9_from(&D_005E7100.a[0], 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x80, 0x28);
        t2f9_at(&D_005E7100.c[0], 0xA8, 0xAB, 0xB0, 0x80, 0x80);
        t2f9_to(&D_005E7100.c[0], 0xA8, 0xAB, 0xB0, 0x80, 0x80, 10);
        t2f9_at(&D_005E7100.c[1], 0, 0, 0, 0, 0x80);
        t2f9_to(&D_005E7100.c[1], 0, 0, 0, 0, 0x80, 0);
        break;
    case 17:
        D_005E7100.frame = 10000000;
        break;
    case 18:
        t2f9_from(&D_005E7100.a[0], 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x80, 0x28);
        break;
    }
}
