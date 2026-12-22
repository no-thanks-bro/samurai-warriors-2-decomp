/* func_00177CB0 (MotionManager, 0x590, FPU): best 69.6%. PARKED by batch 237 after 4 runs.
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/MotionManager.c --variants nonmatching/MotionManager/func_00177CB0.c
   The per-frame character update (dt): the D_0039C4A0 / D_0039C4A8 counters (dt * 0.25 and
   func_0025CD50 when the slow-down ends), D_0039C4A4 = any character with b198_1 and b19C_1
   (else D_0039BF7C = 1.0f), the two grids (func_00118BC0 / func_0017CFA0), func_00172DD0 /
   func_00173380 unless D_004E2F70 & 0x280000, the effects (func_001B3A90), func_002550A0, then
   per character b198 bit 4 = "updated": func_0015EE50 + func_00165DC0 with scale 1 when f11C,
   or the action's f18 & 0x40020, or the kinds 0x2C / 0x1F / 0x2D / 0x1E with f13C & 0x783F or
   action 0x4E / 0x4F; with scale 6 every sixth frame by index (D_0039C4C8 % 6 == i % 6, unsigned);
   then the rider copy (m.fA8: f13C, f1D0), f13C &= 0x3FFF8000 when updated, b199_3 = 0.
   The flow and the calls are right (347 of 355 insns). Left: (1) the original hoists 1.0f /
   6.0f (f21 / f20), 0x40020 (s1) and 0x3FFF8000 (s0) before the last loop and keeps dt in f22;
   ours hoists 6.0f * dt and keeps c + 0x198 in s0 for the bit-4 stores after the calls (a
   cast view of the byte, a direct-bitfield view and a named b198_4 in types.h all do that);
   (2) the loop registers (i / c in a0 / a1, s0 / s1, s2 / s3 differ per loop: perhaps several
   loop variables). What helped: the float parameter of func_0017CFA0 before the int flag (the
   f114 load first), the "any" flag as the global itself (D_0039C4A4 kept in v0, the dsll32 /
   dsra32 at the test), the kind tests as `int r = k == X; if (!r) r = k == Y; return r;`
   inlines (xori / sltiu value form), the action test as `||` (beq form).
   Next: the update arms through one inline (c, dt, scale) and a scale variable.
   Lead from its callee func_00172DD0 (batch 314, not tried here), for (2): the loop counters and
   pointers at function level, shared by the loops, other values local to each loop. */
extern int D_0039C4A0;
void func_0025CD50(void);
//@ func_00177CB0 0x177cb0
//== best
extern int D_0039C4A0;
void func_0025CD50(void);
void func_00172DD0(void);
void func_00173380(void);
/* func_0017CFA0: include/tu_0017CEA0.h (batch 253; the float before the int there too) */
void func_0015EE50(Chara *c, f32 dt, f32 s);
void func_00165DC0(Chara *c, f32 dt);
void func_001B3A90(Eff *e, f32 dt);
void func_002550A0(f32 dt);
void func_002AF860(void);
typedef struct { u8 pad[0x198]; s8 b0 : 1; s8 b1 : 1; s8 b2 : 1; s8 b3 : 1; s8 b4 : 1; } MmChB;
#define B198W(c) (*(MmChB *)(c))
#define MM_KIND(c) ((c)->f110 ? ((u8 *)(c)->f110)[0x1C] : 0x3E)
static inline int mm_kind_a(Chara *c) { u8 k = MM_KIND(c); int r = k == 0x2C; if (!r) { r = k == 0x1F; } return r; }
static inline int mm_kind_b(Chara *c) { u8 k = MM_KIND(c); int r = k == 0x2D; if (!r) { r = k == 0x1E; } return r; }
static inline int mm_act(Act *a) {
    if (a->f00 == 0x4E || a->f00 == 0x4F) {
        return 1;
    }
    return 0;
}
static inline int mm_turn(int i) {
    if (D_0039C4A0) {
        return 0;
    }
    return (u32)D_0039C4C8 % 6 == (u32)i % 6;
}

void func_00177CB0(f32 dt) {
    Chara *c;
    int i;
    Eff *e;

    *(volatile int *)0x10000000;
    if (D_004E2F70[0] & 0x100000) {
        return;
    }
    if (D_0039C4A0) {
        D_0039C4A0--;
    }
    if (SPR(int, 0x174)) {
        D_0039C4A0 = 0x14;
    }
    if (D_0039C4A8) {
        dt *= 0.25f;
                if (--D_0039C4A8 == 0) {
                    func_0025CD50();
                }
    }
    D_0039C4A4 = 0;
        for (i = 0, c = D_00484350; i < 143; i++, c++) {
            if (c->b198_1 && c->b19C_1) {
                D_0039C4A4 = 1;
            }
        }
        if (!D_0039C4A4) {
            D_0039BF7C = 1.0f;
        }
    func_00118BC0(D_004C2120, 0x1E30);
    if (D_0039C4A0 == 0) {
        func_00118BC0(D_004C02F0, 0x1E30);
    }
    for (i = 0, c = D_00484350; i < 143; i++, c++) {
        if (!c->b198_1) {
            continue;
        }
        if (c->b19C_7) {
            continue;
        }
        if (D_0039C4A0 == 0) {
            func_0017CFA0((T17Grid *)D_004C02F0, &c->f40, c, c->f114->f80.z, 0);
        }
        if (c->f11C) {
            func_0017CFA0((T17Grid *)D_004C2120, &c->f40, c, c->f114->f80.z, (u32)(c->f118 - 0x3D) < 3);
        }
    }
    if (!(D_004E2F70[0] & 0x280000)) {
        func_00172DD0();
        func_00173380();
    }
    for (i = 0, e = D_004BD2F0; i < 0x40; i++, e++) {
        if (e->b8C_0) {
            func_001B3A90(e, dt);
        }
    }
    func_002550A0(dt);
    for (i = 0, c = D_00484350; i < 143; i++, c++) {
        if (!c->b198_1) {
            continue;
        }
        B198W(c).b4 = 0;
        if (c->f11C) {
            func_0015EE50(c, dt, 1.0f);
            func_00165DC0(c, dt);
            B198W(c).b4 = 1;
        } else if (c->m.f30->f18 & 0x40020) {
            func_0015EE50(c, dt, 1.0f);
            func_00165DC0(c, dt);
            B198W(c).b4 = 1;
        } else if ((mm_kind_a(c) || mm_kind_b(c)) && ((c->f13C & 0x783F) || mm_act(c->m.f30))) {
            func_0015EE50(c, dt, 1.0f);
            func_00165DC0(c, dt);
            B198W(c).b4 = 1;
        } else if (mm_turn(i)) {
            func_0015EE50(c, dt, 6.0f);
            func_00165DC0(c, 6.0f * dt);
            B198W(c).b4 = 1;
        } else {
            B198W(c).b4 = 0;
        }
        if (c->m.fA8 && (c->m.f30->f18 & 0x8000000)) {
            c->m.fA8->f13C = c->f13C;
            c->m.fA8->f1D0 = c->f1D0;
        }
        if (B198W(c).b4) {
            c->f13C &= 0x3FFF8000;
        }
        c->b199_3 = 0;
    }
    func_002AF860();
    D_0039C4C8++;
}
