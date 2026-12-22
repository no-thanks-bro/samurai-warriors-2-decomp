/* Points the two uploads of a parts object at the image and the palette of glyph c.
 * func_001AF1F0 - MATCH (batch 332 Part J, study; was 81.2%). Replaces
 * nonmatching/cmnparts/func_001AF1F0.c. No edit outside the function but the prototype of
 * func_00104640 below (tu_00104290.c's; tu_00143B80.c has the same local one).
 * What made it match: the pointer to the texture block as the function's first local, the low byte
 * before the high byte, and the palette's address added as an int.
 * Image index: high byte + low byte * 4 for low < 0x1A, else low + 0x4E. */
void func_00104640(void *p, void *img, u32 size, int dbp, int dpsm, int dbw, int x, int y, int w, int h);

//@ func_001AF1F0 0x1af1f0
//== fix
void func_001AF1F0(CpObj *o, u16 c, int sel) {
    CpTex *w = &D_004E2FE0.tex;
    int k = (u8)c;
    int hi = (u8)(c >> 8);
    u8 *img;

    if (k < 0x1A) {
        k = hi + k * 4;
    } else {
        k += 0x4E;
    }
    img = w->buf + k * 0x1600;
    if (sel) {
        func_00104640(o, img, 0x1200, 0x1324, 0x13, 2, 0, 0, 0x40, 0x48);
        func_00104640(o->f90, (void *)((int)img + 0x1200), 0x400, 0x1320, 0, 0x10, 0, 0, 0x10, 0x10);
    } else {
        func_00104640(o, img, 0x1200, 0x1D04, 0x13, 2, 0, 0, 0x40, 0x48);
        func_00104640(o->f90, (void *)((int)img + 0x1200), 0x400, 0x1D00, 0, 0x10, 0, 0, 0x10, 0x10);
    }
}
