/* func_00168AD0 (tu_00167600, 0x168AD0, 0x7E0) - PARKED (batch 187): 77 bad of 504, 84.8%
 * (comp 506), 7 runs (a gen_variants template; the chosen parts are written out below).
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_00167600.c --variants nonmatching/tu_00167600/func_00168AD0.c --diff
 * The character's model draw set-up: its alpha (0x80 for a player, else f14D; dimmed for the
 * troops of D_004C3F70 / D_004C3F74's battle and while D_0039C4A8 counts), the per-side type
 * bits D_005BD9C0, the GS packets (TEST_1, ALPHA_1, the colour in D_00484300), the weapon
 * slots (Chara + 0x290, four of 0x70) and the closing packet.
 * What made it rise (71.6% -> 84.8%): D_004C3F70 / 74 as `[]` externs (not gp-relative);
 * `e0 != o->m.fAC` operand order; the GIF words as `*g++` (the pointer g + 3 is then formed
 * in both arms, as the original); the byte 0x186 read once into a u8 local, its dead early
 * float conversion `f = (f32)nb;` (the original's empty `bltz a3`) and the late
 * `D_00484300.w = (f32)nb`; the weapon slot as `&((T167ChW *)o)->w[i]` at each use (no slot
 * pointer: the IV is o + i * 0x70, displacements 0x2D8 / 0x2DC); func_0016F0D0 with a u8
 * parameter (an int one hoists `andi`); the side test an inline with a u8 parameter and
 * unsigned constants (`c >= 2u && c < 4u`; 84.1% -> 84.8%).
 * Left: (1) registers o / i / the slot IV: the original o s3, i s2, IV s0; ours o s2, i s0,
 * IV s3 - every declaration order of a / n / i / fl (24) gives the same, so it looks like the
 * open class "a loop counter against a compiler-made pointer IV" (guide §8); (2) the side
 * inline: the original masks c again (`andi v1, a0, 0xFF; sltiu ...2; xori; sltiu ...4`, a
 * value); ours `sltiu` without the mask and with branches (signed constants: the earlier
 * `slti c < 2` reused) - an int c, a u32 parameter or an enum did not help;
 * (3) the clamp of the countdown factor: the original `c.le.s 1.0, g; bc1t` (g in f0) -
 * MIN/MAX, `1.0f <= f ? 1.0f : f`, `f >= 1.0f ? ...` and if-forms all give c.lt.s / other
 * registers; (4) `else if (a > 0x20)`: the original compares s1 without an `andi`;
 * (5) a padding nop after the first func_0016F330 branch (0x1690D4).
 * Batch 223 (1 run, study 224's idiom 2 does not fit: here the ORIGINAL has the counter above
 * the IV): the counter as a reuse of n (76.9%), i declared first (81.4%), i taking n's job
 * before the loop (82.2%), a do-while (84.8%) - nothing above 84.8%.
 */
//@ func_00168AD0 0x168AD0
//== fnu_s8_plain_u8_minmax_ix_plain_mask_nvar_nvar_u8_0123_u8
/* a weapon slot of a character (Chara + 0x290, four of 0x70): the unit's T167Wpn, and the
   unit's T167ChW view of the slots (both in src/tu_00167600.c since batch 201) */
typedef T167Wpn T167Slot;
typedef struct { u8 pad00[0x2F]; u8 f2F; } T167M1E8;
typedef struct { u8 pad000[0x1E8]; T167M1E8 *f1E8; } T167Mi;

extern Chara *D_004C3F70[];   /* .bss (tu_00161620's records; not gp-relative) */
extern Chara *D_004C3F74[];
extern u32 D_005BD9C0[];    /* .bss, per side (tu_00151020.c) */
extern int D_0039C4A8;      /* .sbss */
extern QVec D_00484300;     /* .bss (types.h) */

void func_0025C5E0(u8 ch, u8 v);                     /* tu_0025CDA0.c */
void func_002AF950(Chara *o);
void func_0014F4B0(void *m, u8 a);                   /* tu_00147B30.c (T147Inst2 *) */
void func_0016F0D0(void *w, u8 a);                  /* tu_0016E9E0 (asm) */
void func_0016F330(void *w, void *a, void *b, void *c);  /* tu_0016E9E0 (asm) */
void func_0016F6D0(void *w, void *a, void *b);       /* tu_0016E9E0.c */
void func_0014FD40(void *m);                         /* tu_00147B30.c (T147Inst *) */
void func_002F3BC0(void *m);                         /* (ModelInst **) */
void *func_00169350(Chara *o, u8 k);                 /* below */

#define T8_PKT SPR(u32 *, 0x158)
#define T8_PKT32(v) (*T8_PKT++ = (v))
#define T8_W (&((T167ChW *)o)->w[i])

static inline int T8_P34(u8 c) {
    return c >= 2u && c < 4u;
}

void func_00168AD0(Chara *o, int k)
{
    int sh = 0;
    s8 boss;
    u8 c;
    u8 a;
    int n;
    int i;
    int fl;
    u32 *q;
    u64 *g;
    T167Slot *w;
    f32 f;
    f32 h;
    u8 nb;

    boss = o->b19C_7;
    if (boss && o->f15A == 3) {
        sh = 1;
    }
    if (o->b19D_3) {
        return;
    }
    c = o->f14E;
    a = c < 2 ? 0x80 : o->f14D;
    if (k) {
        if (!(c < 2) && o->b198_3 && !(c < 2) && !T8_P34(c)) {
            a = 0;
        }
        if (boss) {
            a = 0;
        }
    } else if (D_0039C4A8 != 0) {
        Chara *e0 = D_004C3F70[0];
        Chara *e1 = D_004C3F74[0];
        if (o != e0 && o != e1) {
            int sp = o->f118 == 0x3C;
            if (!sp || (e0 != o->m.fAC && e1 != o->m.fAC)) {
                if (o->b198_3) {
                    u8 v = sp ? 0x40 : 0x20;
                    if (v < a) {
                        a = v;
                    }
                } else if (o->b19F_2) {
                    f = 1.0f - (u32)D_0039C4A8 / 120.0f;
                    if (f < 0.75f) {
                        h = 0.0f;
                    } else {
                        f = (f - 0.75f) / 0.25f;
                        f = MIN(f, 1.0f);
                        h = MAX(f, 0.0f);
                    }
                    a = (u8)(a * h);
                }
            }
        }
    } else if (o->b198_3) {
        if (c < 2) {
            a = 0;
        } else if (a > 0x20) {
            a = 0x20;
        }
    }
    if (k) {
        if (D_005BD9C0[(u8)c] & 0x3E640) {
            func_0025C5E0(c, a);
        }
        if (!(a & 0xFF) || o->f14E < 2) {
            func_001CF6C0(o->f14E);
        }
    }
    func_002AF950(o);
    n = sh ? 2 : 1;
    q = T8_PKT;
    q[0] = (n + 1) | 0x10000000;
    q[1] = 0;
    T8_PKT = q + 2;
    T8_PKT32(0);
    T8_PKT32((n + 1) | 0x50000000);
    g = (u64 *)T8_PKT;
    *g++ = (u64)(u32)n | 0x1000000000008000;
    *g++ = 0xE;
    if (a < 0x80) {
        *g++ = 0x5001B;
    } else {
        *g++ = (u64)((T167Mi *)o->f11C)->f1E8->f2F << 4 | 0x5000B;
    }
    *g++ = 0x47;
    if (sh) {
        if (o->pad186[0] < 0x80) {
            *g++ = 0x44;
        } else {
            *g++ = 0x48;
        }
        *g++ = 0x42;
    }
    T8_PKT = (u32 *)g;
    nb = o->pad186[0];
    f = (f32)nb;
    q = T8_PKT;
    *q++ = 0x10000001;
    *q++ = 0;
    T8_PKT = q;
    T8_PKT32(0);
    T8_PKT32(0x6C010001);
    D_00484300.w = (f32)nb;
    vu0FTOI4Vector(T8_PKT, &D_00484300);
    T8_PKT += 4;
    func_0014F4B0((void *)o->f11C, a);
    for (i = 0; i < 4; i++) {
        if (!(o->m.f30->f1C & (1 << (i + 0x15))) && T8_W->b4C_0) {
            func_0016F0D0(T8_W, a);
            if (T167_IN(T8_W->f48, 0x30, 8)) {
                fl = o->m.f30->f1C;
                if (fl & 0x2000) {
                    void *p0 = func_00169350(o, 0x12);
                    void *p1 = func_00169350(o, 0x15);
                    func_0016F330(T8_W, p0, p1, func_00169350(o, 0x14));
                } else if (fl & 0x1000) {
                    void *p0 = func_00169350(o, 0x13);
                    void *p1 = func_00169350(o, 0x15);
                    func_0016F330(T8_W, p0, p1, func_00169350(o, 0x14));
                }
            }
            if (T167_IN(T8_W->f48, 0x14, 8) && (o->m.f30->f1C & 0x3000)) {
                void *p1 = func_00169350(o, 0x15);
                func_0016F6D0(T8_W, p1, func_00169350(o, 0x14));
            }
        }
    }
    if (*(void **)o->pad134 != NULL) {
        func_0014FD40(*(void **)o->pad134);
    }
    if (o->f118 == 0x3C && o->f180 < 0x10) {
        func_002F3BC0(o->pad1A0);
    }
    if (sh) {
        q = T8_PKT;
        q[0] = 0x10000002;
        q[1] = 0;
        T8_PKT = q + 2;
        T8_PKT32(0);
        T8_PKT32(0x50000002);
        g = (u64 *)T8_PKT;
        g[0] = 0x1000000000008001;
        g[1] = 0xE;
        g[2] = 0x44;
        g[3] = 0x42;
        T8_PKT = (u32 *)(g + 4);
    }
    q = T8_PKT;
    q[0] = 0x10000000;
    q[1] = 0;
    T8_PKT = q + 2;
    T8_PKT32(0x13000000);
    T8_PKT32(0);
}
