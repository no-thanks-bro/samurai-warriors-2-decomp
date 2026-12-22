/* func_0029E680 (SceneTitle, 0x630): MATCH, batch 316 (study).
   What it is: draws the chosen menu entry's image while it slides from its place on the menu's
   curve to x 256 (phase 0xE, f5 counts 15 frames down).

   Edit outside the function, needed before tools/check_fixes.py --apply (src/SceneTitle.c): the
   typedef StV3 with its comment and the extern line of D_0038D3D0 / D_0038D430 (now above the
   macro ST_V3, below func_002A0170) move up, to any place above func_0029E680.
   No data range, linkage, prototype or #include. Global: its caller is func_002A6BF0 (this unit).
   Details and the check: docs/notes/batch316.md, Part A. */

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

//@ func_0029E680 0x29e680
//== fix
void func_0029E680(void)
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
    f32 s = (f32)w->f5 / 15.0f;
    int n = st_is1() ? 3 : 2;
    f32 t = (st_is1() ? &D_0038D3D0[n] : &D_0038D430[n])->x;
    f32 u;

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
    r[0] = x;
    r[1] = y;
    /* read back from r[0]: with x in the expression two registers and the li order differ */
    r[0] = r[0] * s + 256.0f * (1.0f - s);
    r[2] = -1;
    r[3] = -1;
    func_002A7550(k + 3, r, 0x80, 1, 2);
}
