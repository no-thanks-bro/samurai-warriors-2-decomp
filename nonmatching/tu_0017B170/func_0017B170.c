/* func_0017B170 - NON-MATCHING (batch 276): best 81.3% (batch 311; 74.4% before; orig 567 / compiled 567 insns)
 * against src/tu_0017B170.c (a --variants file: the version below replaces the function's
 * INCLUDE_ASM line there; the font types T17BFRec / T17BFCtx / T17BFSt stay in the unit;
 * promoted in batch 267). Diff class: scheduling / register allocation. The control flow, the
 * packet layout (GIF tag REGLIST 0xE400000000008001 / 0x0053153153153160, PRIM 0x15C, TEX0,
 * 4 x RGBAQ / UV / XYZ2 grouped by register), the 128-bit spills of the loop constants and
 * the DMA tags (REF 0x30000008, 0x13000000, DIRECT 0x51000008) are the original's; the
 * difference is the interleaving of the four RGBAQ byte loads with the first XYZ (the
 * original computes xyz0 into t9 early and loads g, r, b, a; this version loads g, b, a, r)
 * and one register shift (tex t3 / the loop counter t6 where the original has t0 / t3).
 * Tried (5 runs + the full pragma sweep, none better): the outline flag *c->f00 read first
 * (as the original, 66.6% -> 67.1%); the half index D_0039C4DC read into a local BEFORE
 * the used / end loads (one load for both paths as the original: 67.1% -> 74.4%, the length
 * right); three declaration orders; the DMA tag through D_0039C4D8 itself instead of a local
 * q (73.4% / 70.3%).
 * Twin: src/tu_001B5390.c func_001B70C0 (the help line's font callback: the same glyph u / v
 * and texture select, but through func_00105980 / VU0).
 * Lead: the RGBAQ words as one local per vertex group, or the four RGBAQ / UV / XYZ stores
 * per vertex in a loop of 4 unrolled by hand in a different order.
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_0017B170.c --variants nonmatching/tu_0017B170/func_0017B170.c --short
 * Batch 290 Part B (the GS-word form, 1 run of 9): no gain - the XYZ words with the y terms as s64
 * / u64 shifted locals y0 / y1 and x in int locals or in place: 60.3-61.2% in place ([flow] 42
 * blocks / 41), 32.8-33.0% above the RGBAQ words, the macros moved above them 25.4%. The or swaps
 * there are in the RGBAQ byte packing (dsll 8 / 16 / 24); the miss stays the byte-load interleave
 * (the lead above stands).
 * Batch 311 Part C (tools/sweep_parked.py, one seed, then a climb of 15 seeds): 74.4 -> 81.3% by the places of q in both
 * blocks: loop: `q = D_0039C4D8;` after p[9], q[0] unchanged; tail: q before `p = t17b_get(0x80);`, `q[0] = 0x30000008;`
 * after the 0x13000000 store. The last nine seeds gave nothing more: the rest is not statement order.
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
   in col[1], one pixel up / down / left / right (the outline) */
//@ func_0017B170 0x17b170
void func_0017B170(T17BFCtx *c, void *s)
{
    u64 *p;
    u32 *q;
    int k;
    int x;
    int y;
    int o;
    u32 code;
    T17BFRec *rec;
    u32 u;
    u32 v;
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
            p[9] = SCE_GS_SET_XYZ(((x + c->w) << 4) + 0x6C00, (y << 4) + 0x7200, fs->f1C);
            q = D_0039C4D8;
            p[12] = SCE_GS_SET_XYZ((x << 4) + 0x6C00, ((y + c->h) << 4) + 0x7200, fs->f1C);
            p[15] = SCE_GS_SET_XYZ(((x + c->w) << 4) + 0x6C00, ((y + c->h) << 4) + 0x7200, fs->f1C);
            q[0] = 0x30000008;
            q[1] = (u32)p;
            D_0039C4D8 = q + 2;
            *D_0039C4D8 = 0x13000000;
            D_0039C4D8++;
            *D_0039C4D8 = 0x51000008;
            D_0039C4D8++;
        }
    }
    q = D_0039C4D8;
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
    q[1] = (u32)p;
    D_0039C4D8 = q + 2;
    *D_0039C4D8 = 0x13000000;
    q[0] = 0x30000008;
    D_0039C4D8++;
    *D_0039C4D8 = 0x51000008;
    D_0039C4D8++;
}
