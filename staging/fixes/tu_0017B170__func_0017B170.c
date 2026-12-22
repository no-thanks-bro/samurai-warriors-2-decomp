/* The font callback while a stream plays: a glyph as a textured strip of four vertices, sent through the stream's DMA chain.
 * func_0017B170 - MATCH (batch 332 Part G; 81.3% before). A --variants file against src/tu_0017B170.c:
 * the version below replaces the function's INCLUDE_ASM line there; no edit outside the function.
 * What closed it: the chain pointer q read after the last vertex word in the tail and its four
 * stores in the loop's order (all the order misses); u, v, k, x, y declared in this order; the
 * width / height added as u32 with the sum cast back, (int)(x + (u32)c->w), in the loop: the
 * conversion keeps x and y as declared locals, else they are numbered as temporaries.
 */
//@ func_0017B170 0x17B170
//== best
/* the font callbacks' glyph: texture handle of code in rec (tu_001B5390.c's t1b5_gtex) */
static inline u64 t17b_gtex(T17BFRec *rec, u32 code, u32 n) {
    if (code & 0x80000000) {
        if ((code & 0x7FFFFFFF) < 0x191) {
            return rec->tex;
        }
    } else if (rec->clut == -1) {
        return rec->tex;
    } else if (code < n) {
        return rec->tex;
    }
    return rec->clut;
}
/* ... and its u / v (tu_001B5390.c's T1B5_GLYPH_UV) */
#define T17B_GLYPH_UV(rec, code, u, v)                                  \
    if ((code) & 0x80000000) {                                          \
        u16 *g = (u16 *)((u8 *)(rec)->f10 + ((code) & 0x7FFFFFFF) * 4); \
        u = g[0];                                                       \
        v = g[1];                                                       \
    } else if ((rec)->clut == -1) {                                     \
        u = (rec)->gw * ((code) % (rec)->cols);                         \
        v = (rec)->f22 * ((code) / (rec)->cols);                        \
    } else {                                                            \
        u32 k = (code) % ((rec)->cols * (rec)->rows);                   \
        u = (rec)->gw * (k % (rec)->cols);                              \
        v = (rec)->f22 * (k / (rec)->cols);                             \
    }

/* size bytes from the packet buffer half D_0039C4DC (include/tu_00104290.h's t104_get with
   this unit's half); the start of the half when it is full */
static inline void *t17b_get(u32 size) {
    u32 used;
    u32 end;
    int h = D_0039C4DC;
    used = D_0046FC10.used;
    end = used + size;
    if (end >= 0x18000) {
        return D_0043FC10[h];
    }
    D_0046FC10.used = end;
    return &D_0043FC10[h][used];
}
/* the font's draw callback while a stream plays (func_0017BD10): the glyph as a textured strip
   of four vertices (GIF tag REGLIST: PRIM, TEX0, 4 x RGBAQ / UV / XYZ2) in a packet of its own,
   sent through a REF tag of the stream's DMA chain D_0039C4D8; with *c->f00 first four copies
   in col[1], two pixels out on each diagonal (the outline) */
//@ func_0017B170 0x17b170
void func_0017B170(T17BFCtx *c, void *s)
{
    u64 *p;
    u32 *q;
    int o;
    u32 code;
    T17BFRec *rec;
    u32 u;
    u32 v;
    int k;
    int x;
    int y;
    u32 n;
    u64 tex;
    T17BFSt *fs = (T17BFSt *)D_0047C0A0;

    if (c->f00 == NULL) {
        return;
    }
    o = *c->f00;
    code = c->code;
    rec = c->rec;
    T17B_GLYPH_UV(rec, code, u, v)
    n = rec->cols * rec->rows;
    tex = t17b_gtex(rec, code, n);
    if (o) {
        for (k = 0; k < 4; k++) {
            x = c->x - 2 + (k % 2) * 4;
            y = c->y - 2 + (k / 2) * 4;
            p = t17b_get(0x80);
            p[0] = 0xE400000000008001;
            p[1] = 0x0053153153153160;
            p[2] = 0x15C;
            p[3] = tex;
            p[4] = SCE_GS_SET_RGBAQ(c->col[1].r, c->col[1].g, c->col[1].b, c->col[1].a, 0x3F800000);
            p[7] = SCE_GS_SET_RGBAQ(c->col[1].r, c->col[1].g, c->col[1].b, c->col[1].a, 0x3F800000);
            p[10] = SCE_GS_SET_RGBAQ(c->col[1].r, c->col[1].g, c->col[1].b, c->col[1].a, 0x3F800000);
            p[13] = SCE_GS_SET_RGBAQ(c->col[1].r, c->col[1].g, c->col[1].b, c->col[1].a, 0x3F800000);
            p[5] = SCE_GS_SET_UV((u << 4) | 8, (v << 4) | 8);
            p[8] = SCE_GS_SET_UV(((c->rec->gw + u) << 4) | 8, (v << 4) | 8);
            p[11] = SCE_GS_SET_UV((u << 4) | 8, ((c->rec->f22 - 1 + v) << 4) | 8);
            p[14] = SCE_GS_SET_UV(((c->rec->gw + u) << 4) | 8, ((c->rec->f22 - 1 + v) << 4) | 8);
            p[6] = SCE_GS_SET_XYZ((x << 4) + 0x6C00, (y << 4) + 0x7200, fs->f1C);
            p[9] = SCE_GS_SET_XYZ(((int)(x + (u32)c->w) << 4) + 0x6C00, (y << 4) + 0x7200, fs->f1C);
            q = D_0039C4D8;
            p[12] = SCE_GS_SET_XYZ((x << 4) + 0x6C00, ((int)(y + (u32)c->h) << 4) + 0x7200, fs->f1C);
            p[15] = SCE_GS_SET_XYZ(((int)(x + (u32)c->w) << 4) + 0x6C00, ((int)(y + (u32)c->h) << 4) + 0x7200, fs->f1C);
            q[0] = 0x30000008;
            q[1] = (u32)p;
            D_0039C4D8 = q + 2;
            *D_0039C4D8 = 0x13000000;
            D_0039C4D8++;
            *D_0039C4D8 = 0x51000008;
            D_0039C4D8++;
        }
    }
    p = t17b_get(0x80);
    p[0] = 0xE400000000008001;
    p[1] = 0x0053153153153160;
    p[2] = 0x15C;
    p[3] = tex;
    p[4] = SCE_GS_SET_RGBAQ(c->col[0].r, c->col[0].g, c->col[0].b, c->col[0].a, 0x3F800000);
    p[7] = SCE_GS_SET_RGBAQ(c->col[0].r, c->col[0].g, c->col[0].b, c->col[0].a, 0x3F800000);
    p[10] = SCE_GS_SET_RGBAQ(c->col[0].r, c->col[0].g, c->col[0].b, c->col[0].a, 0x3F800000);
    p[13] = SCE_GS_SET_RGBAQ(c->col[0].r, c->col[0].g, c->col[0].b, c->col[0].a, 0x3F800000);
    p[5] = SCE_GS_SET_UV((u << 4) | 8, (v << 4) | 8);
    p[8] = SCE_GS_SET_UV(((c->rec->gw + u) << 4) | 8, (v << 4) | 8);
    p[11] = SCE_GS_SET_UV((u << 4) | 8, ((c->rec->f22 - 1 + v) << 4) | 8);
    p[14] = SCE_GS_SET_UV(((c->rec->gw + u) << 4) | 8, ((c->rec->f22 - 1 + v) << 4) | 8);
    p[6] = SCE_GS_SET_XYZ((c->x << 4) + 0x6C00, (c->y << 4) + 0x7200, fs->f1C);
    p[9] = SCE_GS_SET_XYZ(((c->x + c->w) << 4) + 0x6C00, (c->y << 4) + 0x7200, fs->f1C);
    p[12] = SCE_GS_SET_XYZ((c->x << 4) + 0x6C00, ((c->y + c->h) << 4) + 0x7200, fs->f1C);
    p[15] = SCE_GS_SET_XYZ(((c->x + c->w) << 4) + 0x6C00, ((c->y + c->h) << 4) + 0x7200, fs->f1C);
    q = D_0039C4D8;
    q[0] = 0x30000008;
    q[1] = (u32)p;
    D_0039C4D8 = q + 2;
    *D_0039C4D8 = 0x13000000;
    D_0039C4D8++;
    *D_0039C4D8 = 0x51000008;
    D_0039C4D8++;
}
