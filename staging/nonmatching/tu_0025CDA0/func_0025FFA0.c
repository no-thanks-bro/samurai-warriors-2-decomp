/* func_0025FFA0 (0x25FFA0, 0x2B0, tu_0025CDA0) - PARKED, batch 176. 71.8% (63 bad, 170 / 170).
 * Check: tools/dk.sh python3 tools/mwcc_try.py staging/tu_0025CDA0.c --variants staging/nonmatching/tu_0025CDA0/func_0025FFA0.c
 * Mode 2 draw: the split screen, each half through func_0025FEB0. Instruction count now
 * right. Found: the hidden test `s->f20 == 5 || s->f20 == 6` materialised in $a1 = an inline
 * returning the `||` (a plain `if (...) return;` gives two direct branches); the 0 / 1 side
 * arguments with branches = an enum-typed local (T25K, guide "enum flag keeps if / else
 * arms"; `int` is if-converted to sltu; `opt_rebuildconditionals off` gives the same 71.8%);
 * D_0039C4C0 assigned before the first img block; e then cam in the first if-arm. Open:
 * (1) the original loads s->p28 into $a3 and copies it to $s1 - c lives in $a3 over the first
 * func_0025CDA0 call and in $t0 over the second (static callee keeps them), here c is in $a2
 * both times; (2) `if (hidden) return;` is `beqz a1, go; nop; b epilogue; ld ra` in the
 * original, a direct `bnez a1, end` here; (3) the img constants: the original loads 512 / 224
 * into $t1 / $t0 before the stores and stores img.f[0..7] in order with D_0039C4C0 between
 * f[6] and f[7]; (4) one `addiu a2, sp, 0x40` sits in a delay slot in the original. */
//@ func_0025FFA0 0x25ffa0
static inline int t25c_hidden(T25CScene *s) {
    return s->f20 == 5 || s->f20 == 6;
}
static inline int t25c_hidden2(T25CScene *s) {
    if (s->f20 == 5 || s->f20 == 6) {
        return 1;
    }
    return 0;
}
static inline int t25c_side(Chara *a, int n) {
    return a->f14E != n;
}
static inline int t25c_side2(Chara *a, int n) {
    if (a->f14E == n) {
        return 0;
    }
    return 1;
}
typedef enum { T25K_0, T25K_1 } T25K;
//== inl_ce_cec_et_et_ac_di_e
void func_0025FFA0(T25CScene *s) {
    Chara *a = s->p28;
    Chara *b = s->p2C;
    Chara *c = a;
    T25CEl *e;
    T25CCam *cam;
    T25CImg img;
    u32 *q;
    T25K k;
    if (s->step < 6) {
        if (t25c_hidden(s)) {
            return;
        }
        if (a->f14E == 0) {
            e = &s->e[0];
            cam = func_0025CDA0(0);
        } else {
            c = b;
            e = &s->e[1];
            cam = func_0025CDA0(1);
        }
        q = T25C_SPR_PKT;
        *q++ = 0x10000001;
        *q++ = 0;
        T25C_SPR_PKT = q;
        T25C_PKT32(0);
        T25C_PKT32(0x6C010001);
        D_00484300.w = 255.0f;
        vu0FTOI4Vector(T25C_SPR_PKT, &D_00484300);
        T25C_SPR_PKT += 4;
        D_0039C4C0 = &D_004C4130[0];
        img.f[0] = 0.0f;
        img.f[1] = 0.0f;
        img.f[2] = 512.0f;
        img.f[3] = 0.0f;
        img.f[4] = 0.0f;
        img.f[5] = 224.0f;
        img.f[6] = 512.0f;
        img.f[7] = 224.0f;
        if (b->f14E < 2) {
            k = (a->f14E == 0) ? T25K_0 : T25K_1;
            func_0025FEB0(c, e, &img, cam, 0, k);
        } else {
            func_0025FEB0(c, e, &img, cam, 0, 2);
        }
        if (a->f14E == 1) {
            c = a;
            e = &s->e[0];
            cam = func_0025CDA0(0);
        } else {
            c = b;
            e = &s->e[1];
            cam = func_0025CDA0(1);
        }
        img.f[0] = 0.0f;
        img.f[1] = 224.0f;
        img.f[2] = 512.0f;
        img.f[3] = 224.0f;
        img.f[4] = 0.0f;
        img.f[5] = 448.0f;
        img.f[6] = 512.0f;
        img.f[7] = 448.0f;
        if (b->f14E < 2) {
            D_0039C4C0 = &D_004C4130[1];
            k = (a->f14E == 1) ? T25K_0 : T25K_1;
            func_0025FEB0(c, e, &img, cam, 1, k);
        } else {
            D_0039C4C0 = &D_004C4130[0];
            func_0025FEB0(c, e, &img, cam, 1, 2);
        }
        if (b->f14E >= 2) {
            D_0039C4C0 = &D_004C4130[0];
            func_001CFDB0(0, 2);
            func_001CFDB0(1, 3);
        }
    }
}
