/* func_003542E0 (0x3542E0, 0x840) -- MATCH against src/SceneLoading.c (batch 334 Part H; was 91.8%).
   What it is: draws one layer as a rotated textured quad (XYZ, ST and RGBAQ words of its packet; pass 1 = the second copy, one width to the right and mirrored); 0 while the layer has not started.
   What made it match: the XYZ word as the inline of im_manager.c (im_xyz2: it reads the point through pointers
   and returns the GS word); the ST words written out at each store, no locals.
   Outside the function: nothing needed (it matches global, as declared). Its only caller is func_00354DE0:
   static is right for it and the unit stays 13/13 with it - after the fix is in:
     sed -i -e 's/^int func_003542E0(/static int func_003542E0(/' src/SceneLoading.c */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) SlVec;
typedef struct { int x, y, z, w; } __attribute__((aligned(16))) SlIVec;
#define SL_MIN(a, b) ((a) > (b) ? (b) : (a))
#define SL_LERP(a, b, t) ((a) + (t) * ((b) - (a)))
/* GS ST word from two floats' bits (as im_manager.c) */
#define SL_ST(s, t) ((u64)*(u32 *)&(s) | ((u64)*(u32 *)&(t) << 32))
/* GS XYZ of the screen point (*x, *y), as im_xyz2 of im_manager.c; v / iv are the caller's */
static inline u64 sl_xyz(SlVec *v, SlIVec *iv, f32 *x, f32 *y)
{
    v->x = *x;
    v->y = *y;
    v->z = 0.0f;
    v->w = 0.0f;
    vu0FTOI4Vector(iv, v);
    return SCE_GS_SET_XYZ(iv->x + 0x7000, (iv->y * 640 / 480 * 448 / 512 - 0xE00) / SPR(int, 0x154) + 0x8000, 0xFFFE);
}
//@ func_003542E0 0x3542E0
//== fix
int func_003542E0(u64 *p, Layer *l, int pass)
{
    f32 s0;
    f32 t0;
    f32 s1;
    f32 t1;
    f32 x;
    f32 y;
    SlIVec iv;
    SlVec v;
    TexInfo *tex;
    f32 rot = 0.0f;
    f32 t;
    int a;
    u32 flags;
    f32 sc, px, py, w, h, cx, cy, fw, fh;
    u64 c;

    tex = func_001072C0(l->tim);
    s0 = 1.0f / (u32)tex->w;
    t0 = 1.0f / (u32)tex->h;
    s1 = (f32)(tex->w - 1) / func_00354200(tex->w);
    t1 = (f32)(tex->h - 1) / func_00354200(tex->h);
    t = SL_MIN(1.0f, (l->time - l->f28) / (l->end - l->f28));
    if (t < 0.0f) {
        return 0;
    }
    flags = l->flags;
    if (flags & 0x80) {
        t = SL_MIN(1.0f, vu0Sqrt((l->time - l->f28) / (l->end - l->f28)));
    }
    sc = SL_LERP(l->f1C, l->f20, t);
    a = SL_LERP(l->f4, l->f8, t);
    if (a > 0x80) {
        a = 0x80;
    }
    if ((flags & 0x20) && 0.5f < t) {
        a = SL_LERP(l->f4, l->f8, 1.0f - t);
    }
    fw = (int)tex->w;
    fh = (int)tex->h;
    px = SL_LERP(l->fC, l->f10, t);
    w = fw * sc;
    h = fh * sc;
    py = SL_LERP(l->f14, l->f18, t);
    if (flags & 8) {
        w = 512.0f;
    } else if (flags & 4) {
        w = 256.0f;
    } else {
        px -= 0.5f * (w - fw);
        py -= 0.5f * (h - fh);
    }
    if (pass) {
        px += w;
    }
    cx = px + 0.5f * w;
    cy = py + 0.5f * h;
    if (flags & 2) {
        rot = -0.06f * l->time;
        if (rot < -3.1415927f) {
            rot += 6.2831855f;
        }
    }
    x = px;
    y = py;
    func_00354240(&x, &y, cx, cy, rot);
    p[6] = sl_xyz(&v, &iv, &x, &y);
    x = px + w;
    y = py;
    func_00354240(&x, &y, cx, cy, rot);
    p[9] = sl_xyz(&v, &iv, &x, &y);
    x = px;
    y = py + h;
    func_00354240(&x, &y, cx, cy, rot);
    p[12] = sl_xyz(&v, &iv, &x, &y);
    x = px + w;
    y = py + h;
    func_00354240(&x, &y, cx, cy, rot);
    p[15] = sl_xyz(&v, &iv, &x, &y);
    p[5] = SL_ST(s0, t0);
    p[8] = SL_ST(s1, t0);
    p[11] = SL_ST(s0, t1);
    p[14] = SL_ST(s1, t1);
    if (pass) {
        p[8] = SL_ST(s0, t0);
        p[5] = SL_ST(s1, t0);
        p[14] = SL_ST(s0, t1);
        p[11] = SL_ST(s1, t1);
    }
    c = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, a, 0x3F800000);
    p[4] = c;
    p[7] = c;
    p[10] = c;
    p[13] = c;
    return 1;
}
