/* func_0029ECB0 (SceneTitle, 0x7C0): MATCH, batch 316 (study).
   What it is: draws the chosen menu entry at x 256 and three glow copies of it that grow from
   nothing to 10, 5 and 3 times its size while they fade out (phase 0xF, f5 counts 60 frames down).

   Edits outside the function, needed before tools/check_fixes.py --apply (src/SceneTitle.c):
   - the typedef StV3 with its comment and the extern line of D_0038D3D0 / D_0038D430 (now above
     the macro ST_V3) move up, to any place above func_0029E680 (the same move as Part A's file);
   - the inline st_fmax (now below ST_V3) moves up with them;
   - func_002A7610 (below in the unit) takes its floats before the two trailing ints, in its
     definition and in a prototype above this function:
     static void func_002A7610(int i, s16 *pt, int a, f32 sx, f32 sy, int c, int b);
   No data range, linkage or #include. Global: its caller is func_002A6BF0 (this unit).
   The types, st_is1, ST_SEG and st_out are those of func_0029E680's fix file (one copy stays).
   Details and the check: docs/notes/batch316.md, Part C. */

/* the curve the menu entries run on: four cubic Bezier segments of points {x, y}, the end point
   of a segment is the first of the next */
typedef struct {
    s16 x, y;
} StPt;
typedef struct {
    QVec r[4];
} StMat;
extern const StPt D_0038D390[];

/* the menu has 7 entries (else 6); u8: as an int the test folds to a bne */
static inline u8 st_is1(void) { return D_005C1860.f170 == 1; }
/* the four control points from point k on into the matrix m */
#define ST_SEG(k)                                                                       \
    m.r[0].x = D_0038D390[k].x;                                                         \
    m.r[0].y = D_0038D390[k].y;                                                         \
    m.r[0].z = 0.0f;                                                                    \
    m.r[0].w = 0.0f;                                                                    \
    m.r[1].x = D_0038D390[k + 1].x;                                                     \
    m.r[1].y = D_0038D390[k + 1].y;                                                     \
    m.r[1].z = 0.0f;                                                                    \
    m.r[1].w = 0.0f;                                                                    \
    m.r[2].x = D_0038D390[k + 2].x;                                                     \
    m.r[2].y = D_0038D390[k + 2].y;                                                     \
    m.r[2].z = 0.0f;                                                                    \
    m.r[2].w = 0.0f;                                                                    \
    m.r[3].x = D_0038D390[k + 3].x;                                                     \
    m.r[3].y = D_0038D390[k + 3].y;                                                     \
    m.r[3].z = 0.0f;                                                                    \
    m.r[3].w = 0.0f;

/* the point as ints; the NULL tests stay in the code for the caller's locals */
static inline void st_out(int *x, int *y, QVec *o)
{
    if (x != NULL) {
        *x = (int)o->x;
    }
    if (y != NULL) {
        *y = (int)o->y;
    }
}

//@ func_0029ECB0 0x29ecb0
//== fix
void func_0029ECB0(void)
{
    u8 c[4];
    int x;
    int y;
    s16 r[4];
    QVec q;
    QVec out;
    StMat m;
    StMat m2;
    StWork *const w = &D_005C1860;
    int k = D_005C1860.f7 >= 5 ? w->f7 + 1 : w->f7;
    f32 s = 1.0f - (f32)w->f5 / 60.0f;
    int n = st_is1() ? 3 : 2;
    f32 t = (st_is1() ? &D_0038D3D0[n] : &D_0038D430[n])->x;
    f32 u;
    f32 v;

    if (0.0f > t) {
        t += 4.0f;
    }
    if (4.0f <= t) {
        t -= 4.0f;
    }
    if (1.0f >= t) {
        ST_SEG(0)
    } else if (2.0f >= t) {
        t -= 1.0f;
        ST_SEG(3)
    } else if (3.0f >= t) {
        t -= 2.0f;
        ST_SEG(6)
    } else if (4.0f >= t) {
        t -= 3.0f;
        ST_SEG(9)
    }
    u = 1.0f - t;
    q.x = u * u * u;
    q.y = 3.0f * t * u * u;
    q.z = 3.0f * t * t * u;
    q.w = t * t * t;
    vu0CopyMatrix(&m2, &m);
    vu0ApplyMatrix(&out, &m2, &q);
    st_out(&x, &y, &out);
    r[0] = 0x100;
    r[1] = y;
    r[2] = -1;
    r[3] = -1;
    v = 64.0f - 64.0f * s * s;
    c[0] = v;
    c[1] = v;
    c[2] = v;
    c[3] = v;
    v = 10.0f * s * s;
    func_002A76E0(k + 3, r, c, v, v, 1, 2);
    v = 5.0f * s * s;
    func_002A76E0(k + 3, r, c, v, v, 1, 2);
    v = st_fmax(0.0f, -2.0f + v);
    func_002A76E0(k + 3, r, c, v, v, 1, 2);
    func_002A7610(k + 3, r, 0x80, 1.0f, 1.0f, 1, 2);
}
