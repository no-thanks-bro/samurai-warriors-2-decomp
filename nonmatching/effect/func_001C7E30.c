/* func_001C7E30 - NON-MATCHING (moved out of staging/effect.c in batch 35).
 * Score: 87.7% (103 bad, orig 523 / comp 530), re-scored batch 35 and batch 40 (unchanged) in src/effect.c.
 * Residual: loop-exit label padding: one extra nop per rolled loop (7 loops); must stay static (func_001C9D30 keeps t7-t9 across it, func_001C9FE0 keeps v0).
 * Uses the types / prototypes / inlines of src/effect.c: paste the function over its
 * INCLUDE_ASM line there, or run
 *   tools/dk.sh python3 tools/mwcc_try.py src/effect.c --variants scratch_x/v.c
 * with this file's text after a `//== try` line. */
/* PARKED 87.7% (best of 25 runs): every instruction of the 523 is exact except ONE extra nop
 * per rolled loop (7): before the loop-1 test label and after the bnez delay slot of loops
 * 2-7 (my labels land 8-aligned, the original's do not) - loop-exit label padding; tried
 * for/while/goto loops, block-local / inline-local counters, opt_unroll_loops off,
 * non-static, 8 other pragmas. Must stay static (func_001C9D30 keeps t7-t9 across it). */
//@ func_001C7E30 0x1c7e30
static void func_001C7E30(FxSub *s, FxAnim *a, FxPrm *q, int f1, int f2, int k) {
    Vec c;
    Vec r;
    Vec v;
    Mat m;
    f32 d;
    int n;

    if (f1 & 0xF000) {
        if (f1 & 0x2000) {
            c.x = 0.0f; c.y = 0.0f; c.z = 0.0f; c.w = 0.0f;
            r.x = 500.0f; r.z = 500.0f; r.y = 0.0f; r.w = 0.0f;
        } else if (f1 & 0x4000) {
            c.x = 0.0f; c.y = 0.0f; c.z = 0.0f; c.w = 0.0f;
            r.x = 500.0f; r.y = 500.0f; r.z = 0.0f; r.w = 0.0f;
        } else if (f1 & 0x8000) {
            c.x = 0.0f; c.y = -250.0f; c.z = 0.0f; c.w = 0.0f;
            r.x = 500.0f; r.y = 500.0f; r.z = 0.0f; r.w = 0.0f;
        } else {
            c.x = 0.0f; c.y = 0.0f; c.z = 0.0f; c.w = 0.0f;
            r.x = 500.0f; r.y = 500.0f; r.z = 500.0f; r.w = 0.0f;
        }
        fx_rndn(VF(c), VF(r), 3);
        d = vu0Distance(&c, (void *)0x700000C0);
        vu0ScaleVector(&c, &c, q->f20 / d);
        vu0AddVector(&s->v2B0, &s->v2B0, &c);
    } else if (f1 & 0x30000) {
        if (f1 & 0x10000) {
            c.x = 0.0f; c.y = 0.0f; c.z = q->f20; c.w = 0.0f;
        } else {
            c.x = 0.0f; c.y = -1.0f * q->f20; c.z = 0.0f; c.w = 0.0f;
        }
        n = q->f1C;
        d = (q->f2C - q->f28) / n;
        if (!(f1 & 0x100000)) {
            k = n ? RAND_SP() % n : 0;
        }
        s->f29C = q->f28 + d * k;
        if (f1 & 0x10000) {
            vu0Micro70(&m, (void *)0x70000000, s->f29C);
        } else {
            vu0Micro80(&m, (void *)0x70000000, s->f29C);
        }
        vu0ApplyMatrix(&c, &m, &c);
        vu0AddVector(&s->v2B0, &s->v2B0, &c);
    } else if (f2 & 4) {
        fx_rndn(VF(s->v2B0), VF(a->v80), 3);
    }
    if (q != NULL) {
        if (f2 & 0x2000) {
            vu0SubVector(&v, &s->v2B0, &q->v30);
            vu0Micro40(&m, &q->v40);
            vu0ApplyMatrix(&v, &m, &v);
            vu0AddVector(&s->v2B0, &v, &q->v30);
        }
        if (f1 & 0x2C0000) {
            vu0CopyVector(&s->v310, &q->v30);
        }
    }
    if (f2 & 0xCC8) {
        if (f2 & 8) {
            fx_rndn(VF(s->v2C0), VF(a->v90), 3);
        }
        if (f2 & 0x40) {
            fx_rndn(VF(s->v2D0), VF(a->vD0), 3);
        }
        if (f2 & 0x80) {
            fx_rndn(VF(s->v2E0), VF(a->vE0), 3);
        }
        if (f2 & 0x400) {
            fx_rndn(VF(s->v2F0), VF(a->v120), 4);
        }
        if (f2 & 0x800) {
            fx_rndn(VF(s->v300), VF(a->v130), 4);
        }
    }
}
