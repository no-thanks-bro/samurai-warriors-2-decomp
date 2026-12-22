/* func_002A11B0 (SceneTitle, 0x7C0): MATCH, batch 316 (study).
   What it is: draws pack image 0x3F centred on x, y at twice its size; over t 0..1 it fades in,
   then grows to double that size while it fades out.

   No edit outside the function is needed; no data range, prototype or #include. Static, like the
   other functions only func_002A1970 (this unit, asm) calls.
   Details and the check: docs/notes/batch316.md, Part D. */

extern int D_0039C3C8;      /* .sbss: the screen mode (tu_00100DE0.c); 1 = half height */
typedef struct { int x, y, z, w; } __attribute__((aligned(16))) StIVec;

/* a screen point as the GS XYZ word (tu_001B5390.c's t1b5_scr) */
static inline u64 st_scr(QVec *s, f32 yo)
{
    StIVec i;
    QVec b;

    vu0CopyVector(&b, s);
    b.x += 1792.0f;
    b.y += yo;
    b.z = 65534.0f - b.z;
    vu0FTOI4Vector(&i, &b);
    i.z >>= 4;
    return SCE_GS_SET_XYZ(i.x, i.y, i.z);
}
/* d = the XYZ word of the point v, y scaled by 7 / 6 (tu_001B5390.c's T1B5_PT) */
#define ST_PT(d)                                        \
    {                                                   \
        QVec q;                                         \
        u64 r;                                          \
        vu0CopyVector(&q, &v);                          \
        if (D_0039C3C8 == 1) {                          \
            q.y = 0.5f * (f32)(1.1666666f * q.y);       \
            r = st_scr(&q, 1936.0f);                    \
        } else {                                        \
            q.y = (f32)(1.1666666f * q.y);              \
            r = st_scr(&q, 1824.0f);                    \
        }                                               \
        d = r;                                          \
    }

//@ func_002A11B0 0x2a11b0
//== fix
static void func_002A11B0(int x, int y, f32 t)
{
    u64 *p;
    u64 tex;
    int w;
    int h;
    QVec v;
    u64 c;
    int al;
    f32 s;
    f32 a;

    p = func_001051D0();
    p[2] = 0x48;
    p[3] = 0x43;
    func_00105310(p, 2);
    tex = func_002A7740(0x3F, 2);
    func_001B1AF0(D_005C1830.buf, 0x3F, &w, &h);
    w--;
    h--;
    p = func_00105C70(tex, 0);
    s = 2.0f * t;
    a = s;
    if (1.0f < s) {
        a = 2.0f - s;
    }
    /* al before the UV words, c after them: any other place moves the registers or the order */
    al = (int)(128.0f * a);
    p[5] = SCE_GS_SET_UV(8, 8);
    p[8] = SCE_GS_SET_UV(w << 4 | 8, 8);
    p[11] = SCE_GS_SET_UV(8, h << 4 | 8);
    p[14] = SCE_GS_SET_UV(w << 4 | 8, h << 4 | 8);
    c = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, al, 0x3F800000);
    p[4] = c;
    p[7] = c;
    p[10] = c;
    p[13] = c;
    if (1.0f > s) {
        s = 1.0f;
    }
    w *= 2.0f;
    h *= 2.0f;
    v.x = (f32)x - 0.5f * ((f32)w * s);
    v.y = (f32)y - 0.5f * ((f32)h * s);
    v.z = 0.0f;
    v.w = 0.0f;
    ST_PT(p[6])
    v.x += (f32)w * s;
    ST_PT(p[9])
    v.x -= (f32)w * s;
    v.y += (f32)h * s;
    ST_PT(p[12])
    v.x += (f32)w * s;
    ST_PT(p[15])
    func_00105D10(p, 2);
    p = func_001051D0();
    p[2] = (u64)0x80 << 32 | 0x44;
    p[3] = 0x43;
    func_00105310(p, 2);
}
