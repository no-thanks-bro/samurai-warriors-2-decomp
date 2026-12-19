/* func_00172DD0 (MotionManager, 0x5B0, FPU): best 74.4% (103 bad, orig 361 / comp 363).
   PARKED by batch 243 after 5 runs + the pragma sweep (58 settings).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/MotionManager.c --variants nonmatching/MotionManager/func_00172DD0.c
   The hit pass of the characters (MotionManager's func_00177CB0 calls it): for each of the 143
   characters with b198_1 / f11C and an attack record (c->m.f30->f14), the characters near it
   (func_0017D2C0 into a ChList, box 500 + its body radius) of the other side: both b19C_1 ->
   func_00152DA0 clash (clear both b19C_1); else unless func_0016ABA0 says immune, the two
   weapons' blades (func_0016A820) and then the ten body points (func_0016A910, radius * 2 when
   the attack has flag 0x1000) - a hit calls func_00169C30 / func_00169A70 / func_002DCFC0 and
   func_0015FB90 for a player side. Then for the two players: func_001FB080 on each lit blade
   record and func_001FAEF0 (a SecHit on the stack) on each body point.
   Exact: control flow, every call, the frame 0x3C0, the bit clear `andi v0, zero, 1; sll`
   (two separate `= 0` stores; a chained `o->b = c->b = 0` gives other code), the ChList / box
   / v / t stack slots (needs ChList above the function and func_00169C30 returning int -
   src/MotionManager.c has both since batch 243).
   Diff class: (1) LICM - ours hoists the body-point loop's start c + 0x450 out of the list loop
   and spills it to 0xB0 (the original computes `addiu s0, s5, 0x450` in the loop and spills
   the outer counter i to 0xB0 instead); (2) registers - the original keeps the attack record
   a in s1, the near character o in s4, the weapon counter k in s2 (ours s4 / s2 / s1), and
   in the players' pass c s2 / k s1 / j s0 (ours c s0 / k s4 / j s3); (3) the rider select of
   the body-point hit (`b join` after `beqz s0`, ours one `bnez`).
   Tried: the body-point loop as an index (&MM_FX(c)[k]: no hoist, but the base becomes a copy
   of c + 0x450 per access, 67.0%), the pointer set in the for-init / before it / with the
   counter first, a dead `f = NULL` per list entry, f shared by both passes, all 24
   declaration orders of the players' pass (no change), the rider select as an inline /
   empty-if / if-else (inline 72.1%). Pragma sweep: `opt_loop_invariants off` stops the hoist
   and the spill (frame 0x3B0) but leaves the registers (72.3%); nothing better than 74.4%.
   Untried: the attack record as a value numbered later (the register rule says the value the
   original gives s1 is numbered late - a reused variable or a compiler temp); the list loop
   over an index instead of the pointer; the body points through an inline that takes c. */
/* a blade record of a weapon (tu_00167600.c T167Rec): lit = bit 1 of 0x60 */
typedef struct {
    u8 pad00[0x60];
    s8 b60_0 : 1;
    s8 b60_1 : 1;
} MmBlade;
/* a weapon (Chara + 0x290, 0x70 each; tu_00167600.c T167Wpn) */
typedef struct {
    u8 pad00[0x4C];
    s8 b4C_0 : 1;
    s8 b4C_1 : 1;       /* lit */
    u8 pad4D[3];
    MmBlade *r50[2];    /* 0x50 */
    MmBlade *r58[2];    /* 0x58 */
    u8 pad60[0x10];
} MmWpn;
/* a body point (Chara + 0x450, 0x30 each; tu_00167600.c T167Fx) */
typedef struct {
    Vec f00;            /* 0x00 */
    Vec f10;            /* 0x10 the previous frame's */
    f32 f20;            /* 0x20 radius */
    s8 b24_0 : 1;       /* 0x24 on */
    u8 pad25[0xB];
} MmFx;
typedef struct {
    u8 pad000[0x290];
    MmWpn w[4];         /* 0x290 */
    MmFx fx[10];        /* 0x450 */
} MmChW;
#define MM_W(c) (((MmChW *)(c))->w)
#define MM_FX(c) (((MmChW *)(c))->fx)

int func_00152DA0(Chara *o, Chara *p, int a);           /* tu_00151020.c */
void func_00152080(Chara *o, int f);                    /* tu_00151020.c */
void func_00153420(Chara *o, Chara *p);                 /* tu_00151020.c */
int func_0016A820(MmWpn *w, Chara *o, Vec *out);        /* tu_00167600.c */
int func_0016A910(Chara *o, Vec *p, Vec *out, f32 r);   /* tu_00167600.c */
void func_00169A70(Chara *o, Chara *p, int a, int on, Vec *v);  /* tu_00167600.c */
void func_0015FB90(Chara *o, Chara *p);                 /* tu_0015FB70 */
int func_001FB080(MmBlade *r, Chara *c, int a);         /* StgTexture.c */
int func_001FAEF0(SecHit *h, int a);                    /* StgTexture.c */

/* the rider of a horse (kind 0x3C, its link 0x28C), else the character itself */
static inline Chara *mm_rider(Chara *c) {
    Chara *p;
    if (c->f118 == 0x3C && (p = c->m.fAC) != NULL) {
        return p;
    }
    return c;
}

//@ func_00172DD0 0x172dd0
//== best
void func_00172DD0(void) {
    s16 t;
    Vec v;
    ChList l;
    f32 box[4];
    SecHit h;
    int i;
    Chara *c;
    
    for (i = 0, c = D_00484350; i < 143; i++, c++) {
        int a;
        f32 sc;
        f32 e;
        u32 n;
        if (!c->b198_1 || !c->f11C) {
            continue;
        }
        a = (int)c->m.f30->f14;
        if (!a) {
            continue;
        }
        if (((Atk *)a)->f28 & 0x1000) {
            sc = 2.0f;
        } else {
            sc = 1.0f;
        }
        e = 500.0f + c->f114->f80.z;
        box[0] = c->f40.x - e;
        box[1] = c->f40.x + e;
        box[2] = c->f40.z - e;
        box[3] = c->f40.z + e;
        l.n = 0;
        func_0017D2C0((T17Grid *)D_004C2120, (T17List *)&l, box);
        for (n = 0; n < l.n; n++) {
            Chara *o = l.e[n];
            int done = 0;
            int k;
                        MmFx *f;
            
            if (!o->b198_1 || o == c || o->f154 == c->f154) {
                continue;
            }
            if (c->b19C_1 && o->b19C_1) {
                if (func_00152DA0(o, c, a) == 1) {
                    func_00152080(o, 1);
                    func_00152080(c, 1);
                                        o->b19C_1 = 0;
                                        c->b19C_1 = 0;
                    func_00153420(o, c);
                }
                continue;
            }
            if (func_0016ABA0(o, c, a, -1)) {
                continue;
            }
            for (k = 0; k < 2; k++) {
                MmWpn *w = &MM_W(c)[k];
                if (!done && w->b4C_1 && func_0016A820(w, o, &v)) {
                    Chara *p;
                    if (o->f118 == 0x3C) {
                        p = o->m.fAC;
                    } else {
                        p = o;
                    }
                    if (p) {
                        func_00169A70(c, p, a, func_00169C30(p, c, a, &v, &t, -1), &v);
                        func_002DCFC0(p, c, (Atk *)a, -1);
                        if (c->f14E < 2) {
                            func_0015FB90(c, p);
                        }
                    }
                    done = 1;
                }
            }
            if (!o->b198_1) {
                continue;
            }
                        for (k = 0, f = MM_FX(c); k < 10; k++, f++) {
                if (!done && f->b24_0 && func_0016A910(o, &f->f00, &v, f->f20 * sc)) {
                    Chara *p;
                                        if (c->f118 == 0x3C && (p = c->m.fAC) != NULL) {
                                        } else {
                                            p = c;
                                        }
                    if (o->f118 == 0x3C) {
                        o = o->m.fAC;
                    }
                    if (o) {
                        func_00169A70(p, o, a, func_00169C30(o, p, a, &v, &t, -1), &v);
                        func_002DCFC0(o, p, (Atk *)a, -1);
                        if (p->f14E < 2) {
                            func_0015FB90(p, o);
                        }
                    }
                    break;
                }
            }
        }
    }
    for (i = 0, c = D_00484350; i < 2; i++, c++) {
                int a;
                int k;
                int j;
                MmFx *f;
        if (!c->b198_1 || !c->f11C) {
            continue;
        }
        a = (int)c->m.f30->f14;
        if (!a) {
            continue;
        }
        for (k = 0; k < 2; k++) {
            MmWpn *w = &MM_W(c)[k];
            if (w->b4C_1) {
                for (j = 0; j < 2; j++) {
                    if (w->r50[j] && w->r50[j]->b60_1) {
                        func_001FB080(w->r50[j], c, a);
                    }
                }
                for (j = 0; j < 2; j++) {
                    if (w->r58[j] && w->r58[j]->b60_1) {
                        func_001FB080(w->r58[j], c, a);
                    }
                }
            }
        }
                for (k = 0, f = MM_FX(c); k < 10; k++, f++) {
            if (f->b24_0) {
                h.f0 = &f->f10;
                h.f4 = &f->f00;
                h.f8 = c;
                h.fC = f->f20;
                h.f10 = 0.0f;
                func_001FAEF0(&h, a);
            }
        }
    }
}
