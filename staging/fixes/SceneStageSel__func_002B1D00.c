/* Draws the ring of the group pictures: every entry of glist on a closed Bezier path (dir 1 / 2, 4:
   the ring turns by one entry with the timer, 3 / 5: the entries' distance from the first point is
   scaled by it), drawn in the order of their y, the chosen entry last, larger and bright; in phases
   2 / 3 a pulsing image on the chosen entry and the images 0x4D / 0x4E left and right of the path's
   first point.
   func_002B1D00 (SceneStageSel, 0x2B1D00, 0x1290, VU0 + FPU) -- MATCH, batch 320 Part A.
   Check: tools/dk.sh python3 tools/check_fixes.py staging/fixes/SceneStageSel__func_002B1D00.c
   Edits outside the function: the prototype above becomes static (check_fixes.py does it; the only
   caller is func_002B6D50 of this unit); the head below brings the types, the extern D_0038DC10
   (.rodata, stays in asm), the prototype of func_00118670, an inline and two macros. No data range,
   no include. */
/* a point of the group carousel's path (SceneTitle.c StPt) */
typedef struct {
    s16 x, y;
} SsPt;
typedef struct {
    QVec r[4];
} SsMat;
/* a record of the draw order: tu_00118670's T118Rec, the key first */
typedef struct {
    f32 key;            /* 0x0 */
    int k;              /* 0x4 the entry */
    int f8, fC;
} SsKey;
extern const SsPt D_0038DC10[]; /* .rodata the path: four cubic Bezier segments, closed */
void func_00118670(int n, SsKey *a);    /* tu_00118670: sorts by the key */

/* the point as ints; the NULL tests stay in the code for the caller's locals (SceneTitle.c st_out) */
static inline void ss_out(int *x, int *y, QVec *o)
{
    if (x != NULL) {
        *x = (int)o->x;
    }
    if (y != NULL) {
        *y = (int)o->y;
    }
}

/* the four control points from point n on into the matrix M */
#define SS_CSEG(M, n)                                                                   \
    for (j = 0; j < 4; j++) {                                                           \
        M.r[j].x = D_0038DC10[n + j].x;                                                 \
        M.r[j].y = D_0038DC10[n + j].y;                                                 \
        M.r[j].z = 0.0f;                                                                \
        M.r[j].w = 0.0f;                                                                \
    }
/* the point of the path at t (a variable, 0..4, wrapped round) into xN, yN (SceneTitle.c ST_CURVE);
   N = the number of the function's locals q, out, m, mc */
#define SS_CURVE(N, t)                                                                  \
    {                                                                                   \
        f32 u;                                                                          \
        int j;                                                                          \
                                                                                        \
        if (0.0f > t) {                                                                 \
            t += 4.0f;                                                                  \
        }                                                                               \
        if (4.0f <= t) {                                                                \
            t -= 4.0f;                                                                  \
        }                                                                               \
        if (1.0f >= t) {                                                                \
            SS_CSEG(m##N, 0)                                                            \
        } else if (2.0f >= t) {                                                         \
            t -= 1.0f;                                                                  \
            SS_CSEG(m##N, 3)                                                            \
        } else if (3.0f >= t) {                                                         \
            t -= 2.0f;                                                                  \
            SS_CSEG(m##N, 6)                                                            \
        } else if (4.0f >= t) {                                                         \
            t -= 3.0f;                                                                  \
            SS_CSEG(m##N, 9)                                                            \
        }                                                                               \
        u = 1.0f - t;                                                                   \
        q##N.x = u * u * u;                                                             \
        q##N.y = 3.0f * t * u * u;                                                      \
        q##N.z = 3.0f * t * t * u;                                                      \
        q##N.w = t * t * t;                                                             \
        vu0CopyMatrix(&mc##N, &m##N);                                                   \
        vu0ApplyMatrix(&out##N, &mc##N, &q##N);                                         \
        ss_out(&x##N, &y##N, &out##N);                                                  \
    }

//@ func_002B1D00 0x2b1d00
//== fix
static void func_002B1D00(void)
{
    u8 col[4];
    u8 col2[4];
    int x1, y1;
    int x2, y2;
    int x3, y3;
    SsRect r;
    SsRect pt[22];      /* each entry's place on the path (w, h -1: the image's own size) */
    SsKey key[22];      /* the draw order, by y */
    QVec q1, out1;
    SsMat m1;
    QVec q2, out2;
    SsMat m2;
    QVec q3, out3;
    SsMat m3;
    SsMat mc1, mc2, mc3;
    SsWork *const w = &W;
    int i;
    int k;
    f32 sc;     /* the entry's scale */
    f32 s;      /* the step's timer as 0..1; later the glow's random phase */
    f32 t;      /* the entry's place on the path, 0..4; declared before step (their registers) */
    f32 step;
    u64 *p;

    s = (f32)w->timer / 15.0f;
    step = 4.0f / (f32)w->gn;
    for (i = 0; w->gn > i; i++) {
        t = step * (f32)i;
        if (w->dir == 1) {
            t = step * ((f32)i + s);
        } else if (w->dir == 2) {
            t = step * ((f32)i - s);
        } else if (w->dir == 3) {
            s = (f32)w->timer / 30.0f;
            t = t * (1.0f - s);
        } else if (w->dir == 5) {
            s = (f32)w->timer / 30.0f;
            t = t * s;
        } else if (w->dir == 4) {
            s = (f32)w->timer / 15.0f;
            t = step * ((f32)i + s);
        }
        pt[i].v[2] = -1;
        pt[i].v[3] = -1;
        SS_CURVE(1, t)
        pt[i].v[0] = x1;
        pt[i].v[1] = y1;
        if (i == 0) {
            key[i].key = 448.0f;
        } else {
            key[i].key = pt[i].v[1];
        }
        key[i].k = i;
    }
    func_00118670(w->gn, key);
    for (i = 0; w->gn > i; i++) {
        int g;

        k = key[i].k;
        sc = 0.4f + 0.3f * ((f32)i / (f32)w->gn);
        if (k == 0) {
            if (w->dir == 3 || w->dir == 5) {
                sc = 1.0f;
            } else {
                sc = 0.7f + 0.3f * (1.0f - s);
            }
        }
        g = w->glist[(w->grp + k) % w->gn];
        pt[k].v[0] -= (s16)(64.0f * sc);
        pt[k].v[1] -= (s16)(100.0f * sc);
        if (k != 0) {
            col[0] = 0x30;
            col[1] = 0x30;
            col[2] = 0x30;
            col[3] = 0x80;
        } else {
            col[0] = 0x80;
            col[1] = 0x80;
            col[2] = 0x80;
            col[3] = 0x80;
        }
        if (g < 0x15) {
            func_002B0550(g + 0xC2, pt[k].v, col, sc, sc, 0, w->gn / 2 <= i ? 3 : 1);
        } else {
            r = pt[k];
            r.v[0] += (s16)(32.0f * sc);
            r.v[1] += (s16)(-28.0f * sc);
            func_002B0550(0xFE, r.v, col, sc, sc, 0, w->gn / 2 <= i ? 3 : 1);
            func_002B0550(0xD9, pt[k].v, col, sc, sc, 0, w->gn / 2 <= i ? 3 : 1);
        }
    }
    if (w->phase == 2 || w->phase == 3) {
        u8 a;
        f32 e;      /* not the loop's t: a variable of its own */

        r = pt[k];
        r.v[0] -= (s16)(12.0f * sc);
        r.v[1] -= (s16)(12.0f * sc);
        s = (f32)((u32)func_00102090() % 60) / 60.0f;
        a = 128.0f * vu0Micro00(3.1415927f * s);
        p = func_001051D0();
        p[2] = 0x48;
        p[3] = 0x43;
        func_00105310(p, 3);
        func_002B0480(0xF2, r.v, a, sc, sc, 0, 3);
        p = func_001051D0();
        p[2] = 0x44 | ((u64)0x80 << 32);
        p[3] = 0x43;
        func_00105310(p, 3);
        e = 0.0f;
        SS_CURVE(2, e)
        r.v[0] = x2;
        r.v[1] = y2;
        r.v[2] = -1;
        r.v[3] = -1;
        r.v[0] -= 0x59;
        r.v[1] -= 0x41;
        a = 64.0f + 128.0f * vu0Micro00(3.1415927f * s);
        col2[0] = a;
        col2[1] = a;
        col2[2] = a;
        col2[3] = 0x80;
        func_002A76E0(0x4D, r.v, col2, 1.0f, 1.0f, 0, 3);
        e = 0.0f;
        SS_CURVE(3, e)
        r.v[0] = x3;
        r.v[1] = y3;
        r.v[0] += 0x41;
        r.v[1] -= 0x41;
        func_002A76E0(0x4E, r.v, col2, 1.0f, 1.0f, 0, 3);
    }
}
