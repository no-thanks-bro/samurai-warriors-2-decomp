/* func_001AF1F0 (0x1AF1F0, 0x140) -- parked, batch 50: best 22 bad, 81.2% (orig 80 / comp 79), 4 runs.
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/cmnparts.c --variants nonmatching/cmnparts/func_001AF1F0.c --short
   Sets up the two packets of a CpObj for glyph c (u16: hi byte + lo byte -> image k of the
   0x1600-byte glyph buffer D_004E2FE0.tex.buf, k = hi + lo * 4 for lo < 0x1A, else lo + 0x4E).
   Residual (pattern: scheduling / base-register placement): the original computes &D_004E2FE0.tex
   into a3 at entry and reads buf with lw 0x1C(a3) after the join; every form here (plain or const
   local, the inline below) computes it late or folds it into %lo(D+0xAC). In both arms the
   original also stores the second call's first stack argument (sd t1, 0(sp)) before
   addiu a0, s0, 0x90; ours after - unchanged by every argument form tried (separate img + 0x1200
   local, (u8 *)o + 0x90, a pointer local for o->f90). The k register (a0, the lo byte reused)
   is right in the inline form. */
//@ func_001AF1F0 0x1af1f0
void func_00104640(void *p, void *img, int size, int a, int b, int c, int d, int e, int f, int g);
static inline u8 *cp_glyph(CpTex *w, u16 c) {
    int hi = (u8)(c >> 8);
    int k = (u8)c;
    if (k < 0x1A) {
        k = hi + k * 4;
    } else {
        k += 0x4E;
    }
    return w->buf + k * 0x1600;
}
static inline u8 *cp_glyph_i(CpTex *w, int c) {
    int hi = (u8)((u16)c >> 8);
    int k = (u8)c;
    if (k < 0x1A) {
        k = hi + k * 4;
    } else {
        k += 0x4E;
    }
    return w->buf + k * 0x1600;
}
//== inl
void func_001AF1F0(CpObj *o, u16 c, int sel) {
    u8 *img = cp_glyph(&D_004E2FE0.tex, c);
    if (sel) {
        func_00104640(o, img, 0x1200, 0x1324, 0x13, 2, 0, 0, 0x40, 0x48);
        func_00104640(o->f90, img + 0x1200, 0x400, 0x1320, 0, 0x10, 0, 0, 0x10, 0x10);
    } else {
        func_00104640(o, img, 0x1200, 0x1D04, 0x13, 2, 0, 0, 0x40, 0x48);
        func_00104640(o->f90, img + 0x1200, 0x400, 0x1D00, 0, 0x10, 0, 0, 0x10, 0x10);
    }
}
