/* One battle frame: refills the two search grids, runs the effects and every character (dt = the frame step).
   func_00177CB0 (MotionManager, 0x590, FPU): MATCH (355/355), study 318 Part D; was parked at 69.6%.
   Check: tools/dk.sh python3 tools/check_fixes.py staging/fixes/MotionManager__func_00177CB0.c
   What made it match: vu0CopyVector for the rider's f1D0 (a struct copy keeps
   the loop's constants from being hoisted), the plain b198_4, the link in a local, the kind
   tests as `int k; int r = k == X; return r || k == Y;`. */
void func_0025CD50(void);
void func_0015EE50(Chara *c, f32 dt, f32 s);
void func_00165DC0(Chara *c, f32 dt);
void func_001B3A90(Eff *e, f32 dt);
void func_002550A0(f32 dt);
void func_002AF860(void);
/* a character's kind: byte 0x1C of its f110, 0x3E without one */
#define MM_KIND(c) ((c)->f110 ? ((u8 *)(c)->f110)[0x1C] : 0x3E)
static inline int mm_kind_a(Chara *c) {
    int k = (u8)MM_KIND(c);
    int r = k == 0x2C;
    return r || k == 0x1F;
}
static inline int mm_kind_b(Chara *c) {
    int k = (u8)MM_KIND(c);
    int r = k == 0x2D;
    return r || k == 0x1E;
}
static inline int mm_act(Act *a) { return a->f00 == 0x4E || a->f00 == 0x4F; }
/* every sixth frame, by the character's index (never while D_0039C4A0 counts) */
static inline int mm_turn(int i) {
    if (D_0039C4A0) {
        return 0;
    }
    return (u32)D_0039C4C8 % 6 == (u32)i % 6;
}
#define MM_UPDATE(c, dt, s) \
    func_0015EE50(c, dt, s); \
    func_00165DC0(c, (s) * dt); \
    c->b198_4 = 1

//@ func_00177CB0 0x177cb0
//== fix
void func_00177CB0(f32 dt) {
    Chara *c;
    int i;
    Eff *e;
    Chara *l;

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
        c->b198_4 = 0;
        if (c->f11C) {
            MM_UPDATE(c, dt, 1.0f);
        } else if (c->m.f30->f18 & 0x40020) {
            MM_UPDATE(c, dt, 1.0f);
        } else if ((mm_kind_a(c) || mm_kind_b(c)) && ((c->f13C & 0x783F) || mm_act(c->m.f30))) {
            MM_UPDATE(c, dt, 1.0f);
        } else if (mm_turn(i)) {
            MM_UPDATE(c, dt, 6.0f);
        } else {
            c->b198_4 = 0;
        }
        l = c->m.fA8;
        if (l && (c->m.f30->f18 & 0x8000000)) {
            l->f13C = c->f13C;
            vu0CopyVector(&l->f1D0, &c->f1D0);
        }
        if (c->b198_4) {
            c->f13C &= 0x3FFF8000;
        }
        c->b199_3 = 0;
    }
    func_002AF860();
    D_0039C4C8++;
}
