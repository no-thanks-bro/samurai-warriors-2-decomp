/* Fix file, batch 224 (harness only; study: //%%perm sweeps over register numbering).
   func_0034A040 (0x34A040, 0x660, tu_003498E0) -- MATCH (was parked at 98.3%, batches 186 / 187).
   Two ropes laid along a Hermite curve (see the parked file's header for the content).
   What closed it (docs/notes/batch224.md, member 9): in the FIRST loop's head, s = 0.0f as its
   own statement BEFORE ds = 1.0f / (b->f1C - 1), the loop's init only `i = 0`. The miss was in
   the SECOND loop (s / ds in f6 / f7 swapped): both are reused variables there, i.e. later
   webs, and later webs are numbered in the order of each variable's FIRST web - so the first
   loop's order of the two definitions decides the second loop's colours (guide §6 "Register
   numbering: declaration order and later webs", rule 3). The second loop's own head form does
   not matter (five forms, all MATCH). One gen_variants run of 50 versions.
   The parked file is a standalone file; this fix is a --variants file against the unit (its
   head carries the parked file's T349Mat, the two .rodata externs and T34A_MAX0; T349Obj and
   the includes are in src/tu_003498E0.c).
   Checked (batch 224) against a scratch copy of src/tu_003498E0.c and include/ (as on
   2026-12-15), and again against the live src/ and include/:
     tools/dk.sh python3 tools/mwcc_try.py src/tu_003498E0.c --variants staging/fixes/tu_003498E0__func_0034A040.c
     -> fix  MATCH  0 bad  comp 408  100.0%
   Apply: `tools/apply_variant.py src/tu_003498E0.c staging/fixes/tu_003498E0__func_0034A040.c
   fix` (the head's typedef / externs / macro go above the function, or to the unit's lists),
   delete nonmatching/tu_003498E0/func_0034A040.c and this file, update the unit's header
   comment (its "Data:" lines: D_003996F0 / D_00399700 then have a C user), `mwcc_try.py
   --data`, ninja. */
//@ func_0034A040 0x34a040
/* a 4x4 matrix */
typedef struct {
    QVec r[4];
} T349Mat;

extern const QVec D_003996F0;       /* .rodata: the second rope's end in m1 */
extern const QVec D_00399700;       /* .rodata: the first rope's end in m1 */

#define T34A_MAX0(x) (0.0f > (x) ? 0.0f : (x))

//== fix
void func_0034A040(T349Obj *a, T349Obj *b, T349Mat *m0, T349Mat *m1) {
    QVec p;
    QVec h;
    QVec v;
    QVec p1;
    QVec t1;
    QVec t0;
    QVec p0;
    f32 k;
    f32 mul;
    f32 lim;
    f32 t;
    f32 s;
    f32 ds;
    f32 s2;
    f32 s3;
    int i;

    vu0ApplyMatrix(&p, m1, (void *)&D_003996F0);
    k = -120.0f;
    mul = 1.8f;
    lim = 200.0f;
    vu0CopyVector(&p0, &p);
    vu0CopyVector(&p1, &m0->r[3]);
    t = T34A_MAX0(mul * (lim - vu0Distance(&p, &m0->r[3])));
    t0.x = 0.0f;
    t0.y = t;
    t0.z = 0.0f;
    t0.w = 0.0f;
    vu0SubVector(&t1, &p, &m0->r[3]);
    vu0OuterProduct(&t1, &t1, &D_00377170);
    vu0Normalize(&t1, &t1);
    vu0ScaleVector(&t1, &t1, k);
    t1.y = 0.5f * -t;
    s = 0.0f;
    ds = 1.0f / (b->f1C - 1);
    for (i = 0; i < b->f1C; i++, s += ds) {
        s2 = s * s;
        s3 = s * s2;
        h.x = 2.0f * s3 - 3.0f * s2 + 1.0f;
        h.y = s3 - 2.0f * s2 + s;
        h.z = s3 - s2;
        h.w = -2.0f * s3 + 3.0f * s2;
        vu0ScaleVector(&b->f10[i], &p0, h.x);
        vu0ScaleVector(&v, &t0, h.y);
        vu0AddVector(&b->f10[i], &b->f10[i], &v);
        vu0ScaleVector(&v, &t1, h.z);
        vu0AddVector(&b->f10[i], &b->f10[i], &v);
        vu0ScaleVector(&v, &p1, h.w);
        vu0AddVector(&b->f10[i], &b->f10[i], &v);
    }
    vu0ApplyMatrix(&p, m1, (void *)&D_00399700);
    k = 150.0f;
    vu0CopyVector(&p0, &p);
    vu0CopyVector(&p1, &m0->r[3]);
    t = T34A_MAX0(mul * (lim - vu0Distance(&p, &m0->r[3])));
    t0.x = 0.0f;
    t0.y = t;
    t0.z = 0.0f;
    t0.w = 0.0f;
    vu0SubVector(&t1, &p, &m0->r[3]);
    vu0OuterProduct(&t1, &t1, &D_00377170);
    vu0Normalize(&t1, &t1);
    vu0ScaleVector(&t1, &t1, k);
    t1.y = 0.5f * -t;
    ds = 1.0f / (a->f1C - 1);
    for (i = 0, s = 0.0f; i < a->f1C; i++, s += ds) {
        s2 = s * s;
        s3 = s * s2;
        h.x = 2.0f * s3 - 3.0f * s2 + 1.0f;
        h.y = s3 - 2.0f * s2 + s;
        h.z = s3 - s2;
        h.w = -2.0f * s3 + 3.0f * s2;
        vu0ScaleVector(&a->f10[i], &p0, h.x);
        vu0ScaleVector(&v, &t0, h.y);
        vu0AddVector(&a->f10[i], &a->f10[i], &v);
        vu0ScaleVector(&v, &t1, h.z);
        vu0AddVector(&a->f10[i], &a->f10[i], &v);
        vu0ScaleVector(&v, &p1, h.w);
        vu0AddVector(&a->f10[i], &a->f10[i], &v);
    }
}
