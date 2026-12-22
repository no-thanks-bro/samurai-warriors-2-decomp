/* Draws the ring of the stage pictures: every entry of list on the closed Bezier path of
   func_002B1D00, its place read from a table by its distance from the cursor (dir 1 / 2, 4: between
   two table places with the timer, 3 / 5: capped by it), drawn in the order of their y, the
   cursor's entry last, larger and bright; entry 0 and stage tb[6] get a second image; in phases
   2 / 3 a pulsing image on the cursor's entry and the images 0x4D / 0x4E beside it while there
   is an entry on that side.
   func_002B2F90 (SceneStageSel, 0x2B2F90, 0x14D0, VU0 + FPU) -- MATCH, batch 320 Part B.
   Check, together with the fix file of func_002B05B0, which it needs (alone 98.1%: the
   arguments of its three calls):
   tools/dk.sh python3 tools/check_fixes.py staging/fixes/SceneStageSel__func_002B*.c
   Edits outside the function: func_002B05B0's parameters in the order (..., sx, sy, c, b) - its
   own fix file, no other caller; the prototype above becomes static (check_fixes.py does it; the
   only caller is func_002B6D50 of this unit). The head below is func_002B1D00's (left out where the
   unit has it) plus the extern D_0038DD1C (.rodata, 17 floats, stays in asm) and the inline ss_min.
   No data range, no include. */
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

extern const f32 D_0038DD1C[];  /* .rodata places on the path by distance from the cursor ([8] = on it) */
/* EE min.s through one-instruction inline asm (cmnparts.c cp_min) */
static inline f32 ss_min(f32 a, f32 b)
{
    f32 r;

    __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

//@ func_002B2F90 0x2b2f90
//== fix
static void func_002B2F90(void)
{
    u8 col[4];
    u8 col2[4];
    int x1, y1;
    int x2, y2;
    int x3, y3;
    SsRect r;
    SsRect pt[9];       /* each entry's place on the path (w, h -1: the image's own size) */
    SsKey key[8];       /* the draw order, by y */
    QVec q1, out1;
    SsMat m1;
    QVec q2, out2;
    SsMat m2;
    QVec q3, out3;
    SsMat m3;
    SsMat mc1, mc2, mc3;
    SsWork *const w = &W;
    u8 *tb;     /* the character's stage ids (as in func_002B1360); [6] = its fallback there */
    int i;
    int k;      /* the table index - 1; later the entry drawn */
    f32 sc;     /* the entry's scale */
    f32 s;      /* the step's timer as 0..1; later the glow's random phase */
    f32 t;      /* the entry's place on the path (SS_CURVE wraps it into 0..4) */
    u64 *p;

    tb = D_00378680 + D_004E2DC4[0] * 14 + 0x1400;
    s = (f32)w->timer / 15.0f;
    for (i = 0; w->n > i; i++) {
        k = i + 7 - w->cur;
        t = D_0038DD1C[k + 1];
        if (w->dir == 1) {
            t = (1.0f - s) * D_0038DD1C[k + 1] + s * D_0038DD1C[k + 2];
        } else if (w->dir == 2) {
            t = (1.0f - s) * D_0038DD1C[k + 1] + s * D_0038DD1C[k];
        } else if (w->dir == 3) {
            s = (f32)w->timer / 30.0f;
            t = ss_min(4.0f * (1.0f - s) - 2.0f, D_0038DD1C[k + 1]);
        } else if (w->dir == 5) {
            s = (f32)w->timer / 30.0f;
            t = ss_min(4.0f * s - 2.0f, D_0038DD1C[k + 1]);
        } else if (w->dir == 4) {
            s = (f32)w->timer / 15.0f;
            t = (1.0f - s) * D_0038DD1C[k + 1] + s * D_0038DD1C[k];
        }
        pt[i].v[2] = -1;
        pt[i].v[3] = -1;
        SS_CURVE(1, t)
        pt[i].v[0] = x1;
        pt[i].v[1] = y1;
        if (w->cur == i) {
            key[i].key = 448.0f;
        } else {
            key[i].key = pt[i].v[1];
        }
        key[i].k = i;
    }
    func_00118670(w->n, key);
    for (i = 0; w->n > i; i++) {
        k = key[i].k;
        sc = 0.5f + 0.2f * ((f32)i / (f32)w->n);
        if (w->cur == k) {
            if (w->dir == 3 || w->dir == 5) {
                sc = 1.0f;
            } else {
                sc = 0.7f + 0.3f * (1.0f - s);
            }
        }
        pt[k].v[0] -= (s16)(64.0f * sc);
        pt[k].v[1] -= (s16)(100.0f * sc);
        r = pt[k];
        if (w->cur != k) {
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
        if (w->list[k] < 0x54) {
            int g = func_002B06D0(w->list[k]);

            if (w->list[k] == tb[6]) {
                if (func_002B06D0(w->list[k]) == 0x13) {
                    if (w->list[k] == 0x4E) {
                        func_002B05B0(0xD5, 0xED, r.v, col, sc, sc, 0, 3);
                    } else {
                        func_002B05B0(0xD8, 0xF0, r.v, col, sc, sc, 0, 3);
                    }
                } else {
                    func_002B05B0(g + 0xC2, g + 0xDA, r.v, col, sc, sc, 0, 3);
                }
            } else if (func_002B06D0(w->list[k]) == 0x13) {
                if (w->list[k] == 0x4E) {
                    func_002B0550(0xD5, r.v, col, sc, sc, 0, 3);
                } else {
                    func_002B0550(0xD8, r.v, col, sc, sc, 0, 3);
                }
            } else if (func_002B06D0(w->list[k]) == 0xD) {
                if (w->list[k] == 0x37 || w->list[k] == 0x38) {
                    func_002B0550(0xD7, r.v, col, sc, sc, 0, 3);
                } else {
                    func_002B0550(0xCF, r.v, col, sc, sc, 0, 3);
                }
            } else {
                func_002B0550(g + 0xC2, r.v, col, sc, sc, 0, 3);
            }
        } else if (k == 0) {
            func_002B0550(0xD9, r.v, col, sc, sc, 0, 3);
        } else {
            func_002B0550(0xF1, r.v, col, sc, sc, 0, 3);
        }
        r = pt[k];
        r.v[0] += (s16)(32.0f * sc);
        r.v[1] += (s16)(-28.0f * sc);
        if (k == 0) {
            func_002B0550(0xFE, r.v, col, sc, sc, 0, 3);
        } else if (w->list[k] == tb[6]) {
            func_002B0550(0xFD, r.v, col, sc, sc, 0, 3);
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
        e = D_0038DD1C[8];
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
        if (w->cur != 0) {
            func_002A76E0(0x4D, r.v, col2, 1.0f, 1.0f, 0, 3);
        }
        e = 0.0f;
        SS_CURVE(3, e)
        r.v[0] = x3;
        r.v[1] = y3;
        r.v[0] += 0x41;
        r.v[1] -= 0x41;
        if (w->cur != w->n - 1) {
            func_002A76E0(0x4E, r.v, col2, 1.0f, 1.0f, 0, 3);
        }
    }
}
