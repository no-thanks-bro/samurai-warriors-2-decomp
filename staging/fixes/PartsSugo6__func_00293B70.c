/* func_00293B70 (0x293B70, 0xA20): draws the board game's animated background: the current
   frame of the animated picture, image 1 of the pack at x, y, three images that drift with the vsync counter, and a
   strip along the top.

   MATCH (batch 312, 647 / 647) in the first run. Its forms:
   - the drifting images' corners through ps_scr, the helper MiniMap.c has as mn_scr (a copy,
     + (1792, 1936), z = 65534 - z, vftoi4, z >>= 4);
   - each coordinate in two statements: the whole step, then += the fraction;
   - v.x -= before v.y -= for image 3 (the other order: 99.4%).
   Edits outside the function: linkage only - static (its one caller, func_0029C7A0, is in this
   unit). No data range, prototype or #include. */

/* screen position -> GS XYZ (MiniMap.c's mn_scr) */
static inline u64 ps_scr(QVec *s) {
    PsIVec i;
    QVec b;
    vu0CopyVector(&b, s);
    b.x += 1792.0f;
    b.y += 1936.0f;
    b.z = 65534.0f - b.z;
    vu0FTOI4Vector(&i, &b);
    i.z >>= 4;
    return SCE_GS_SET_XYZ(i.x, i.y, i.z);
}
/* the part of the vsync counter below n, as a fraction of n */
#define PS_CNT_F(n) ((f32)((u32)func_00102090() % n) / n##.0f)

//@ func_00293B70 0x293B70
//== fix
static void func_00293B70(int x, int y) {
    PsAnimHdr *t = ((PsAnim *)D_005C1290.f6C)->f8;
    QVec v;
    u64 *p;
    func_00143F80(D_005C1290.f6C, ((u32)func_00102090() >> 1) % t->fC);
    p = func_00105980(func_00107080((void *)0x1320, 0, 0, 0, t->f8, 0xA0), 0);
    p[6] = SCE_GS_SET_XYZ(0x7000, 0x7900, 0);
    p[8] = SCE_GS_SET_XYZ(0x9000, 0x8700, 0);
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    p[5] = SCE_GS_SET_UV(PS_UV(0), PS_UV(0));
    p[7] = SCE_GS_SET_UV(PS_UV(t->f8), PS_UV(0x98));
    func_00105AE0(p);
    /* image 1: 800 x 480 at x, y */
    p = func_00105980(func_0028D0F0(1), 0);
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    p[5] = SCE_GS_SET_UV(PS_UV(0), PS_UV(0));
    p[7] = SCE_GS_SET_UV(PS_UV(0x18F), PS_UV(0xEF));
    p[6] = SCE_GS_SET_XYZ(x * 16 + 0x7000, PS_SY(y) * 8 + 0x7900, 0xFFFE);
    p[8] = SCE_GS_SET_XYZ((x + 0x320) * 16 + 0x7000, (PS_SY(y) + PS_SY(0x1E0)) * 8 + 0x7900, 0xFFFE);
    func_00105AE0(p);
    v.z = 0.0f;
    /* images 2, 3, 4 drift with the counter: v is the lower right corner, then the upper left */
    p = func_00105980(func_0028D0F0(2), 0);
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    p[5] = SCE_GS_SET_UV(PS_UV(0), PS_UV(0));
    p[7] = SCE_GS_SET_UV(PS_UV(0x87), PS_UV(0x77));
    v.x = func_00102090() / 16 % 648;
    v.x += PS_CNT_F(16);
    v.y = func_00102090() / 18 % 344;
    v.y += PS_CNT_F(18);
    p[8] = ps_scr(&v);
    v.x -= 136.0f;
    v.y -= 120.0f;
    p[6] = ps_scr(&v);
    func_00105AE0(p);
    p = func_00105980(func_0028D0F0(3), 0);
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    p[5] = SCE_GS_SET_UV(PS_UV(0), PS_UV(0));
    p[7] = SCE_GS_SET_UV(PS_UV(0x77), PS_UV(0x6F));
    v.x = (func_00102090() / 32 + 200) % 632;
    v.x += PS_CNT_F(32);
    v.y = (func_00102090() / 20 + 200) % 336;
    v.y += PS_CNT_F(20);
    p[8] = ps_scr(&v);
    v.x -= 120.0f;
    v.y -= 112.0f;
    p[6] = ps_scr(&v);
    func_00105AE0(p);
    p = func_00105980(func_0028D0F0(4), 0);
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    p[5] = SCE_GS_SET_UV(PS_UV(0), PS_UV(0));
    p[7] = SCE_GS_SET_UV(PS_UV(0xBF), PS_UV(0x77));
    v.x = func_00102090() / 30 % 704;
    v.x += PS_CNT_F(30);
    v.y = (func_00102090() / 48 + 200) % 344;
    v.y += PS_CNT_F(48);
    p[8] = ps_scr(&v);
    v.x -= 192.0f;
    v.y -= 120.0f;
    p[6] = ps_scr(&v);
    func_00105AE0(p);
    /* image 0: a 512 x 128 strip along the top */
    p = func_00105980(func_0028D0F0(0), 0);
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    p[5] = SCE_GS_SET_UV(PS_UV(0), PS_UV(0));
    p[7] = SCE_GS_SET_UV(PS_UV(0x200), PS_UV(0x80));
    p[6] = SCE_GS_SET_XYZ(0x7000, 0x7900, 0xFFFE);
    p[8] = SCE_GS_SET_XYZ(0x9000, 0x7DA0, 0xFFFE);
    func_00105AE0(p);
    p = func_00106170();
    func_00106210(p, 0);
    func_001062E0(p);
}
