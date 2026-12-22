/* func_002D1A40 (0x2D1A40, 0x4B0) -- MATCH against src/ScenePreBattle.c (batch 324 Part F; was 33.9%).
   What it is: draws the twelve background tiles: their packets, the corners of each (a flipped one mirrored), the hand-over.
   What made it match: the tile's inline takes the texel rectangle before the screen rectangle.
   Outside the function: nothing; it stays global (tu_002BBF00). */
/* a tile's sprite words: texels (u, v), uw x vh, to the screen at (x, y), w x h. The parameter order (texels first)
   sets the order of the loads */
static inline void pb_tile(u64 *p, int u, int v, int uw, int vh, int x, int y, int w, int h)
{
    p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    p[5] = SCE_GS_SET_UV(u << 4 | 8, v << 4 | 8);
    p[7] = SCE_GS_SET_UV((uw - 1 + u) << 4 | 8, (vh - 1 + v) << 4 | 8);
    p[6] = SCE_GS_SET_XYZ(PB_X(x), PB_Y(PB_SY(y)), 0xFFFE);
    p[8] = SCE_GS_SET_XYZ(PB_X(w + x), PB_Y(PB_SY(h + y)), 0xFFFE);
}
//@ func_002D1A40 0x2d1a40
//== fix
void func_002D1A40(void)
{
    u64 *pk[12];
    int i;
    for (i = 0; i < 12; i++) {
        u64 *p = func_001051D0();
        p[2] = 0x44 | ((u64)0x80 << 32);    /* ALPHA (0, 1, 0, 1, 0x80) */
        p[3] = 0x43;                        /* ALPHA_2 */
        func_00105490(p);
        pk[i] = func_00105980(func_00107040(D_004E3078[0], 0x3F55), 0);
        pk[i][3] = func_00107040(D_004E3078[0], 0x3F55);
    }
    for (i = 0; i < 12; i++) {
        PbTile *t = &D_0036D230[i];
        if (t->flip == 0) {
            pb_tile(pk[i], t->u, t->v + 0x48, t->uw, t->vh, t->x, t->y, t->w, t->h);
        } else {
            pb_tile(pk[i], t->u, t->v + 0x48, t->uw, t->vh, t->x + t->w, t->y, -t->w, t->h);
        }
    }
    for (i = 0; i < 12; i++) {
        func_00105AE0(pk[i]);
    }
}
