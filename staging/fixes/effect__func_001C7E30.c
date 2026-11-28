/* func_001C7E30 - fix for the real unit src/effect.c (alignment follow-up, docs/notes/align_followup.md).
 * Re-run (harness only):
 *   tools/dk.sh python3 tools/mwcc_try.py src/effect.c --variants staging/fixes/effect__func_001C7E30.c --short
 * Score: MATCH, 0 bad, orig 523 / comp 523, 100.0% (was 87.7%, 103 bad, comp 530: seven 8-alignment
 * padding nops before labels after the fx_rndn loops). Whole-unit check on a copy of src/effect.c
 * with this function (and func_001C9D30) applied: `--data -q` 149/149 match, exit 0, no data DIFF.
 *
 * What to change in src/effect.c:
 *   1. Replace `INCLUDE_ASM("asm/nonmatchings/effect", func_001C7E30);` (right after the inline
 *      fx_rndn) by the `//@` line, the `#pragma push` / `#pragma opt_returnloopdepthinstatementvalue on`
 *      lines, the function, and the `#pragma pop` line below (tag above the pragma lines is fine).
 *      The function stays `static` (func_001C9D30 / func_001C9FE0 keep t7-t9 / v0 across it).
 *   2. Delete nonmatching/effect/func_001C7E30.c (superseded).
 *   3. Then func_001C9D30 matches as it is (staging/fixes/effect__func_001C9D30.c) and
 *      func_001C9FE0 too (staging/fixes/effect__func_001C9FE0.c).
 * Why: by default MWCC 8-aligns (with nops) every label whose preceding code is inside a loop;
 * the original has no such padding anywhere in this function. The pragma turns that off for the
 * whole function (the state at the closing brace counts) and changes nothing else here. Loop
 * forms, counter types and the other loop pragmas do not help (align_followup.md, lever table). */
//@ func_001C7E30 0x1c7e30
//== rlds_on
#pragma push
#pragma opt_returnloopdepthinstatementvalue on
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
#pragma pop
