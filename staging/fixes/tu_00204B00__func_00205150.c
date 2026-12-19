/* func_00205150 (tu_00204B00, 0x7E0) - MATCH, batch 288 (study): the parked file's best version with the 0.0 of the loop test as a declared local (`f32 zero;` after lim), assigned as the first statement of the outer loop body (`zero = 0.0f; if (zero < *fp)`; the loop-invariant assignment is hoisted to the preheader after the guard like the other constants) and passed to the clamp (`t204_clamp(col, zero, lim)`): the 0.0 is numbered among the declared locals, before vu0InterVector's 0.5 (tools/regwhatif.py: number r43 after r32 and before r37). Declared after lim, d or col all match; `if ((zero = 0.0f) < *fp)` matches too; zero assigned before the loop or in the for-init puts its mtc1 before the n == 0 guard ([order], 96.2%); the clamp with a literal 0.0f keeps the old registers. Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_00204B00.c --variants staging/fixes/tu_00204B00__func_00205150.c */
/* func_00205150 (0x205150, 0x7E0, tu_00204B00) - PARKED, batch 171. 96.2% (19 bad, 503 / 503).
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_00204B00.c --variants nonmatching/tu_00204B00/func_00205150.c
 * 8 runs. Every instruction and the whole stack frame are exact; the only miss is the
 * numbering of three float registers: the original has d (the xz length) in $f27, 0.5 in
 * $f28 and 0.0 in $f29, this C gives 0.0 $f27, d $f28, 0.5 $f29. Tried without effect: the
 * place / scope of d's declaration (top, after col, block-local), `*fp > 0.0f`, a `zero`
 * local, the clamp as two inlines or with 0.0f inside, the order of the v.y and colour
 * statements; the shadow as a static inline function (70%: worse).
 * What made the rest exact: the packet block of ItemModel.c func_002558C0 (twin) as a macro
 * T204_SHADOW for the two branches (ground normal g.nrm for kind 0x36, the scratchpad's up
 * vector 0x70000130 otherwise); fp / i / j / op declared in that order (op gets s1); the
 * colour as `col = t.z - cam.y; col = col * cam.x; col = 255.0f - clamp(col, 0.0f, lim);`
 * (one expression gives the swapped mul.s); `tp = &t;` for the camera ApplyMatrix (with `&t`
 * MWCC forms the matrix pointer in a0 and &t in v1, swapped); max.s + min.s in one asm.
 * Batch 177 (3 runs, 168 forms, none better than 96.2%): the two-definition local of batch 165
 * for d (`d = cam.z - cam.w; lim = cam.x * d;`, also through col), a `zero` / `half` local
 * assigned once, twice or three times in a row (declared first / after lim / last; used in the
 * loop test, the clamp and InterVector), the declaration orders of lim / d / col / zero. What
 * the diff says: the original numbers 0.0 first (its loop-test use), then 0.5, then d (d $f27,
 * 0.5 $f28, 0.0 $f29); this C numbers 0.0 after d (0.0 $f27, d $f28, 0.5 $f29) - the open point
 * is why the loop-invariant 0.0 is numbered at a late use here.
 * To promote: the block below the `//== best` line up to the function goes to file scope. */
//@ func_00205150 0x205150
//== fix
typedef struct {
    QVec *pos;          /* 0x00 the point to probe */
    u8 pad04[0xC];
    QVec hit;           /* 0x10 .x = the ground height */
    QVec f20;           /* 0x20 */
    QVec nrm;           /* 0x30 the ground normal */
} T204Gnd;              /* 0x40 */
void func_001FA780(T204Gnd *g);                 /* SecretsScene.c: ground probe */
QVec *func_002106B0(u16 id);                    /* tu_00210220 (asm): a vector pair */
static inline int t204_clip_out(QVec *v)
{
    if (v->x < -v->w || v->x > v->w) {
        return 1;
    }
    if (v->y < -v->w || v->y > v->w) {
        return 1;
    }
    if (v->z < -v->w || v->z > v->w) {
        return 1;
    }
    return 0;
}
static inline f32 t204_clamp0(f32 x, f32 hi)
{
    f32 r;
    __asm__("max.s %0, %1, %2
"
            "min.s %0, %0, %3
" : "=f"(r) : "f"(x), "f"(0.0f), "f"(hi));
    return r;
}
static inline f32 t204_fmax(f32 a, f32 b)
{
    f32 r;
    __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
static inline int t204_out(QVec *v)
{
    QVec t;
    vu0ApplyMatrix(&t, (u8 *)D_0039C4C0 + 0x140, v);
    return t204_clip_out(&t);
}
static inline f32 t204_clamp(f32 x, f32 lo, f32 hi)
{
    f32 r;
    __asm__("max.s %0, %1, %2\n"
            "min.s %0, %0, %3\n" : "=f"(r) : "f"(x), "f"(lo), "f"(hi));
    return r;
}
static inline void t204_shadow(QVec *pos, QVec *nrm, f32 d, f32 c, f32 col)
{
    f32 a;
    QVec x;
    QVec z;
    QVec s[4];
    QVec m[4];
    u32 *q;
    u32 *nx;
    vu0UnitMatrix(s);
    s[0].x = s[1].y = s[2].z = 0.75f * (0.35355338f * d);
    vu0OuterProduct(&x, nrm, (void *)0x70000000);
    vu0OuterProduct(&z, &x, nrm);
    z.w = 0.0f;
    x.w = 0.0f;
    vu0CopyVector(&m[0], &x);
    vu0CopyVector(&m[1], nrm);
    vu0CopyVector(&m[2], &z);
    m[3].x = 0.0f;
    m[3].y = 0.0f;
    m[3].z = 0.0f;
    m[3].w = 1.0f;
    vu0MulMatrix(m, s, m);
    vu0TransMatrix(m, m, pos);
    q = PKT_SP;
    *q++ = 0x10000005;
    *q++ = 0;
    PKT_SP = q;
    PKT32(0x13000000);
    PKT32(0x6C058000);
    q = PKT_SP;
    nx = q + 16;
    vu0CopyMatrix(q, m);
    PKT_SP = nx;
    D_00484300.w = col;
    vu0FTOI4Vector(PKT_SP, &D_00484300);
    a = c / 128.0f;
    PKT_SP[2] = *(u32 *)&a;
    PKT_SP += 4;
    q = PKT_SP;
    *q++ = 0x10000000;
    *q++ = 0;
    PKT_SP = q;
    PKT32(0);
    PKT32(0x14000000);
}
#define T204_SHADOW(NRM)                                        \
    {                                                           \
        f32 a;                                                  \
        f32 c;                                                  \
        QVec x;                                                 \
        QVec z;                                                 \
        QVec s[4];                                              \
        QVec m[4];                                              \
        u32 *q;                                                 \
        u32 *nx;                                                \
        c = *fp;                                                \
        vu0UnitMatrix(s);                                       \
        s[0].x = s[1].y = s[2].z = 0.75f * (0.35355338f * d);   \
        vu0OuterProduct(&x, NRM, (void *)0x70000000);           \
        vu0OuterProduct(&z, &x, NRM);                           \
        z.w = 0.0f;                                             \
        x.w = 0.0f;                                             \
        vu0CopyVector(&m[0], &x);                               \
        vu0CopyVector(&m[1], NRM);                              \
        vu0CopyVector(&m[2], &z);                               \
        m[3].x = 0.0f;                                          \
        m[3].y = 0.0f;                                          \
        m[3].z = 0.0f;                                          \
        m[3].w = 1.0f;                                          \
        vu0MulMatrix(m, s, m);                                  \
        vu0TransMatrix(m, m, &v);                               \
        q = PKT_SP;                                             \
        *q++ = 0x10000005;                                      \
        *q++ = 0;                                               \
        PKT_SP = q;                                             \
        PKT32(0x13000000);                                      \
        PKT32(0x6C058000);                                      \
        q = PKT_SP;                                             \
        nx = q + 16;                                            \
        vu0CopyMatrix(q, m);                                    \
        PKT_SP = nx;                                            \
        D_00484300.w = col;                                     \
        vu0FTOI4Vector(PKT_SP, &D_00484300);                    \
        a = c / 128.0f;                                         \
        PKT_SP[2] = *(u32 *)&a;                                 \
        PKT_SP += 4;                                            \
        q = PKT_SP;                                             \
        *q++ = 0x10000000;                                      \
        *q++ = 0;                                               \
        PKT_SP = q;                                             \
        PKT32(0);                                               \
        PKT32(0x14000000);                                      \
    }
/* the second list (o2 / f2): a shadow under each record entry of each object, turned to the
   ground normal (records of kind 0x36) or to the scratchpad's up vector */
void func_00205150(void)
{
    T204List *l = &D_00583570[SPR(int, 0x88C)];
    u32 n = l->n2;
    f32 *fp;
    u32 i;
    u32 j;
    Obj70 **op;
    u16 *e;
    Rec2081F0 *r;
    QVec *b;
    f32 lim;
    f32 zero;
    f32 d;
    f32 col;
    T204Gnd g;
    QVec v;
    QVec cam;
    QVec t;
    QVec *tp;
    func_00208D60(&cam);
    lim = cam.x * (cam.z - cam.w);
    op = l->o2;
    fp = l->f2;
    for (i = 0; i < n; i++, op++, fp++) {
        zero = 0.0f;
        if (zero < *fp) {
            r = func_002081F0((*op)->f54);
            for (j = 0, e = r->e; j < r->f4; j++, e = func_002082B0(e)) {
                b = func_002106B0(*e);
                if (b != NULL) {
                    vu0InterVector(&v, b, &b[1], 0.5f);
                    vu0ApplyMatrix(&v, *op, &v);
                    g.pos = &v;
                    func_001FA780(&g);
                    v.y = g.hit.x;
                    tp = &t;
                    vu0ApplyMatrix(tp, (u8 *)D_0039C4C0 + 0x140, &v);
                    if (!t204_clip_out(tp)) {
                        d = vu0DistanceXZ(b, &b[1]);
                        v.y = v.y - d / 20.0f;
                        col = t.z - cam.y;
                        col = col * cam.x;
                        col = 255.0f - t204_clamp(col, zero, lim);
                        if ((u8)func_002081B0((*op)->f54, 10) == 0x36) {
                            T204_SHADOW(&g.nrm)
                        } else {
                            T204_SHADOW((QVec *)0x70000130)
                        }
                    }
                }
            }
        }
    }
}
