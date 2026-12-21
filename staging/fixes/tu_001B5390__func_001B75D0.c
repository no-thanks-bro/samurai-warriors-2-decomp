/* func_001B75D0 (0x1B75D0, 0x16E0): the font callback of the text in the windows of slots 0 / 1.
   func_001B8CB0 sets it as D_0047C0A0.cb; c->f00 points to the slot number i, so the window entry
   is W.e[*(int *)c->f00]. The glyph is a four-vertex strip as in func_001B97C0 (func_00105C70 /
   func_00105D10, colour col[0] at every vertex, the four UV corners); the four corners go through
   VU0 as in func_001B70C0 (T1B5_PT). e->st 2 and 4..6 draw the plain glyph; 7 squeezes it to its
   bottom edge (top y + h * (1 - time), height h * time); nothing is drawn in any other state.

   MATCH (batch 304, 2 runs, 1464 / 1464). What decided it:
   - `(f32)(1.1666666f * q.y)`: without the cast the multiply comes out as q.y * constant and
     the halved arm loads both constants first (first compile, this and the next point: 96.0%);
   - in state 7 c->x read into an int before y is computed (the original loads it in the delay
     slot of the h conversion's branch; read afterwards: 98.4%);
   - the point as a macro with a block-local copy q (twelve in the frame, 0x410 down to 0x360);
     as an inline around t1b5_scr the vftoi4 inline becomes a call (23.9%).
   The .rodata, linkage and prototypes stay as they are: no edit outside the function
   (static candidate: its address is taken only by func_001B8CB0 in this unit). */

/* d = the GS XYZ word of the text point pos (640 x 480): a copy, y * 7 / 6 (halved when
   D_0039C3C8 == 1), then t1b5_scr */
#define T1B5_PT(d)                                      \
    {                                                   \
        QVec q;                                         \
        u64 r;                                          \
        vu0CopyVector(&q, &pos);                        \
        if (D_0039C3C8 == 1) {                          \
            q.y = 0.5f * (f32)(1.1666666f * q.y);       \
            r = t1b5_scr(&q, 1936.0f);                  \
        } else {                                        \
            q.y = (f32)(1.1666666f * q.y);              \
            r = t1b5_scr(&q, 1824.0f);                  \
        }                                               \
        d = r;                                          \
    }

//@ func_001B75D0 0x1b75d0
//== fix
void func_001B75D0(void *cp, void *s)
{
    T1B5FSt *fs = (T1B5FSt *)D_0047C0A0;
    T1B5FCtx *c = cp;
    T1B5Ent *e = &W.e[*(int *)c->f00];
    u32 code = c->code;
    T1B5FRec *rec = c->rec;
    u32 u;
    u32 v;
    u32 n;
    u64 *p;
    f32 k;
    int x;
    int y;
    QVec pos;
    T1B5_GLYPH_UV(rec, code, u, v)
    n = rec->cols * rec->rows;
    p = func_00105C70(t1b5_gtex(rec, code, n), 0);
    p[4] = SCE_GS_SET_RGBAQ(c->col[0].r, c->col[0].g, c->col[0].b, c->col[0].a, 0x3F800000);
    p[7] = SCE_GS_SET_RGBAQ(c->col[0].r, c->col[0].g, c->col[0].b, c->col[0].a, 0x3F800000);
    p[10] = SCE_GS_SET_RGBAQ(c->col[0].r, c->col[0].g, c->col[0].b, c->col[0].a, 0x3F800000);
    p[13] = SCE_GS_SET_RGBAQ(c->col[0].r, c->col[0].g, c->col[0].b, c->col[0].a, 0x3F800000);
    p[5] = SCE_GS_SET_UV((u << 4) | 8, (v << 4) | 8);
    p[8] = SCE_GS_SET_UV(((c->rec->gw + u) << 4) | 8, (v << 4) | 8);
    p[11] = SCE_GS_SET_UV((u << 4) | 8, ((c->rec->f22 - 1 + v) << 4) | 8);
    p[14] = SCE_GS_SET_UV(((c->rec->gw + u) << 4) | 8, ((c->rec->f22 - 1 + v) << 4) | 8);
    if (e->st == 2) {
        pos.x = (f32)c->x;
        pos.y = (f32)c->y;
        pos.z = (f32)fs->f1C;
        pos.w = 0.0f;
        T1B5_PT(p[6])
        pos.x += (f32)(u32)c->w;
        T1B5_PT(p[9])
        pos.x -= (f32)(u32)c->w;
        pos.y += (f32)(u32)c->h;
        T1B5_PT(p[12])
        pos.x += (f32)(u32)c->w;
        T1B5_PT(p[15])
    } else if (e->st == 7) {
        k = (f32)(u32)e->time;
        x = c->x;
        y = c->y + (int)((f32)(u32)c->h * (1.0f - k));
        pos.x = (f32)x;
        pos.y = (f32)y;
        pos.z = (f32)fs->f1C;
        pos.w = 0.0f;
        T1B5_PT(p[6])
        pos.x += (f32)(u32)c->w;
        T1B5_PT(p[9])
        pos.x -= (f32)(u32)c->w;
        pos.y += (f32)(u32)c->h * k;
        T1B5_PT(p[12])
        pos.x += (f32)(u32)c->w;
        T1B5_PT(p[15])
    } else if ((u32)(e->st - 4) < 3) {
        pos.x = (f32)c->x;
        pos.y = (f32)c->y;
        pos.z = (f32)fs->f1C;
        pos.w = 0.0f;
        T1B5_PT(p[6])
        pos.x += (f32)(u32)c->w;
        T1B5_PT(p[9])
        pos.x -= (f32)(u32)c->w;
        pos.y += (f32)(u32)c->h;
        T1B5_PT(p[12])
        pos.x += (f32)(u32)c->w;
        T1B5_PT(p[15])
    } else {
        return;
    }
    func_00105D10(p, c->pri);
}
