/* func_0029F470 (SceneTitle, 0x690): MATCH, batch 316 (study).
   What it is: draws the chosen menu entry's image at x 256 while it fades out, three times as
   wide and squashed to no height at the end (phase 0x10, f5 counts 30 frames down).

   Edits outside the function, needed before tools/check_fixes.py --apply (src/SceneTitle.c):
   - the typedef StV3 with its comment and the extern line of D_0038D3D0 / D_0038D430 (now above
     the macro ST_V3) move up, to any place above func_0029E680 (the same move as Part A's file);
   - the inline st_fmax (now below ST_V3) moves up with them;
   - func_002A7610 (below in the unit; no other C caller) takes its floats before the two trailing
     ints, in its definition and in a prototype above this function (func_0029ECB0 needs the order,
     Part C):
     static void func_002A7610(int i, s16 *pt, int a, f32 sx, f32 sy, int c, int b);
   No data range, linkage or #include. Global: its caller is func_002A6BF0 (this unit).
   The types, st_is1, ST_SEG and st_out are those of func_0029E680's fix file (one copy stays).
   Details and the check: docs/notes/batch316.md, Part B. */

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

//@ func_0029F470 0x29f470
//== fix
void func_0029F470(void)
{
    int x;
    int y;
    s16 r[4];
    QVec q;
    QVec out;
    StMat m;
    StMat m2;
    StWork *const w = &D_005C1860;
    int k = D_005C1860.f7 >= 5 ? w->f7 + 1 : w->f7;
    f32 v;
    f32 s;
    int n;
    f32 t;
    f32 u;

    s = (f32)w->f5 / 30.0f;
    v = 3.0f - (f32)w->f5 / 10.0f;
    n = st_is1() ? 3 : 2;
    t = (st_is1() ? &D_0038D3D0[n] : &D_0038D430[n])->x;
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
    r[1] = y;    /* before r[0]: the other orders shift the scheduling of the tail */
    r[0] = 0x100;
    r[2] = -1;
    r[3] = -1;
    func_002A7610(k + 3, r, (int)(128.0f * s), 1.0f + 2.0f * (1.0f - s * s),
                  st_fmax(0.0f, 2.0f + -1.0f * (v - 1.0f) * (v - 1.0f)), 1, 2);
}
