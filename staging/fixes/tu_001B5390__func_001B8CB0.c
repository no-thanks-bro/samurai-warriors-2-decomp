/* func_001B8CB0 (tu_001B5390, 0xB10): the window of slots 0 / 1 (and of the other slots' packet
   by i): the nine-sprite frame of func_001A9210 (alpha 0x80) at w x h - st 1 scales it by
   (1 - time) (full size when f126 == 1), st 8 by time, at least 0x20 x 0x10, centred on the
   record's box - the packet sent, then in st 2 / 4..7 the text with the font callback
   func_001B75D0 (colour e->col, mode 5; the slot index by address), and for slot 1 in st 5 / 6
   two arrow sprites (quads 9 / 10, textures 0x3F3A / 0x3F39, swapped in st 6) under the box.
   Study 300 Part B: MATCH at the third compile run - the twin func_001BABD0's switch and font
   state, func_001A9210's sprite words (T1A9_PX / T1A9_PY), the call's result in a local before
   the quad pointer (`t = ..; p = &pk->q[k]; p[3] = t`), the range test as `(u32)(st - 4) < 4`,
   and the locals declared w, h, pk (pk numbered after h: regwhatif "number r33 after r35").

   Edits outside the function:
   - none in config/ (no data of its own; the unit's row stays as it is).
   - head: func_001A9210's prototype (tu_001A9210.c's definition; the unit had none) and
     func_001B75D0's (the asm font callback above, the form of the unit's other callbacks), the
     sprite macros T1B5_PX / T1B5_PY / T1B5_QUAD above the function. */
void func_001A9210(u64 *p, int x, int y, int z, int w, int h, int a);   /* tu_001A9210 */
void func_001B75D0(void *c, void *s);           /* font callback (asm) */

/* the corner words of a sprite (tu_001A9210.c's T1A9_PX / T1A9_PY) and one sprite of quad k of
   the window packet pk: texture tex of the pack D_004E3070, grey 0x80, texel corners u0 / v0 -
   u1 / v1, screen corners xa / ya - xb / yb at depth 0xFFFE - e->z */
#define T1B5_PX(v) (((v) << 4) + 0x7000)
#define T1B5_PY(v) (((v) * 16 - 0xE00) / *(int *)0x70000154 + 0x8000)
#define T1B5_QUAD(k, tex, u0, v0, u1, v1, xa, ya, xb, yb)                 \
    t = func_00107040(D_004E3070[0], tex);                                 \
    p = (u64 *)&pk->q[k];                                                  \
    p[3] = t;                                                              \
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);           \
    p[5] = SCE_GS_SET_UV(u0, v0);                                          \
    p[7] = SCE_GS_SET_UV(u1, v1);                                          \
    p[6] = SCE_GS_SET_XYZ(T1B5_PX(xa), T1B5_PY(ya), 0xFFFE - e->z);        \
    p[8] = SCE_GS_SET_XYZ(T1B5_PX(xb), T1B5_PY(yb), 0xFFFE - e->z);

//@ func_001B8CB0 0x1b8cb0
//== fix
void func_001B8CB0(T1B5Ent *e, int i) {
    int w;
    int h;
    T1B5Win *pk;
    int mode;
    int col;
    u64 t;
    u64 *p;
    pk = NULL;
    switch (i) {
    case 0:
    case 1:
        pk = &W.a[SPR(int, 0x150)];
        break;
    case 3:
        pk = (T1B5Win *)&W.b[SPR(int, 0x150)];
        break;
    case 2:
        pk = (T1B5Win *)&W.c[SPR(int, 0x150)];
        break;
    case 4:
        pk = (T1B5Win *)&W.d[SPR(int, 0x150)];
        break;
    }
    if (e->st == 1) {
        w = e->w * (1 - e->time);
        h = e->h * (1 - e->time);
        if (e->f126 == 1) {
            w = e->w;
            h = e->h;
        }
    } else if (e->st == 8) {
        w = e->w * e->time;
        h = e->h * e->time;
    } else {
        w = e->w;
        h = e->h;
    }
    if (w < 0x20) {
        w = 0x20;
    }
    if (h < 0x10) {
        h = 0x10;
    }
    func_001A9210((u64 *)pk, e->x + (e->w - w) / 2, e->y + (e->h - h) / 2, e->z, w, h, 0x80);
    func_00105040(pk, 0x370, e->pri);
    if (e->st == 2 || (u32)(e->st - 4) < 4) {
        D_0047C0A0[0] = (void *)func_001B75D0;
        mode = D_0047C0B8[0];
        D_0047C0B8[0] = 5;
        col = D_0047C0A4[0];
        D_0047C0A4[0] = e->col;
        D_0047C0A8[0] = e->col;
        D_0047C0AC[0] = e->col;
        D_0047C0B0[0] = e->col;
        if (i == 1) {
            func_00146630(e->text, e->x + e->ml, e->y + e->mt, e->pri, &i);
            if (e->st == 5) {
                T1B5_QUAD(9, 0x3F3A, 0x1B48, 8, 0x1FC8, 0x1B8,
                          e->x + w / 2 - 0x4C, T1B5_SY(e->y + h - 0x28),
                          e->x + w / 2 - 4, T1B5_SY(e->y + h - 0x28) + 0x20)
                T1B5_QUAD(10, 0x3F39, 0x1B48, 0x1C8, 0x1FC8, 0x378,
                          e->x + w / 2 + 4, T1B5_SY(e->y + h - 0x28),
                          e->x + w / 2 + 0x4C, T1B5_SY(e->y + h - 0x28) + 0x20)
            } else if (e->st == 6) {
                T1B5_QUAD(9, 0x3F39, 0x1B48, 8, 0x1FC8, 0x1B8,
                          e->x + w / 2 - 0x4C, T1B5_SY(e->y + h - 0x28),
                          e->x + w / 2 - 4, T1B5_SY(e->y + h - 0x28) + 0x20)
                T1B5_QUAD(10, 0x3F3A, 0x1B48, 0x1C8, 0x1FC8, 0x378,
                          e->x + w / 2 + 4, T1B5_SY(e->y + h - 0x28),
                          e->x + w / 2 + 0x4C, T1B5_SY(e->y + h - 0x28) + 0x20)
            }
        } else {
            func_00146630(e->text, e->x + e->ml, e->y + e->mt, e->pri, &i);
        }
        D_0047C0A4[0] = col;
        D_0047C0A8[0] = col;
        D_0047C0AC[0] = col;
        D_0047C0B0[0] = col;
        D_0047C0B8[0] = mode;
    }
}
