/* func_001C9FE0 - fix for the real unit src/effect.c (alignment follow-up, docs/notes/align_followup.md).
 * First decompilation (was never attempted: it needed func_001C7E30 as static C). Needs the
 * func_001C7E30 fix applied first (staging/fixes/effect__func_001C7E30.c): v0 (the f270 word `f`)
 * stays live across the static callees func_001C7B10 / 1C7D40 / 1C7E30.
 * Score: MATCH, 0 bad, orig 358 / comp 358, 100.0% (3 runs). Whole-unit check on a copy of
 * src/effect.c with func_001C7E30 + func_001C9D30 + this function and the type edits below:
 * `--data -q` 150/150 match, exit 0, no data DIFF (copy: scratch_align/effect9.c, git-ignored).
 *
 * What to change in src/effect.c:
 *   1. Type edits (names only; sizes / offsets unchanged except FxTbl, which grows from 0x14 to
 *      0x20 - nothing indexes an array of it):
 *      - FxTbl:    `typedef struct { u8 pad0[8]; Vec *f8; Vec *fC; Vec *f10; int *f14; int *f18;
 *                  u32 *f1C; } FxTbl;`   (per-emitter tables indexed by FxSub.f26C: f14 -> f27C,
 *                  f18 -> f270, f1C -> f278)
 *      - FxNodeB:  `f32 f0; f32 f4; f32 f8; f32 fC; void *f10; struct FxNodeB *prev;
 *                  struct FxNodeB *next; u8 pad1C[8]; f32 f24; u8 pad28[8]; FxSub sub;`
 *                  (f10 = the FxBfeObj it came from; 0x1C/0x20 are the pool's used/idx words)
 *      - FxAnim:   `u8 pad0[4];` -> `int f0;`
 *      - FxBfeObj: `u8 pad0[4];` -> `int f0;` and `u8 pad14[8];` -> `f32 f14; f32 f18;`
 *   2. Replace `INCLUDE_ASM("asm/nonmatchings/effect", func_001C9FE0);` by everything below from
 *      the `extern const u8 D_00378060[];` line on (declarations, Fx50m, FX_VM, fx_rndh2, then the
 *      `//@` line and the function). The prototypes match the later definitions of
 *      func_001D1DB0 / func_001CB580; func_001CB770 is still asm. The later prototype
 *      `void func_001C9FE0(FxLists *, FxBfeObj *, int, u32, int *al);` stays as it is.
 *      effect.c has no rodata range: the three tables stay splat labels (also used by asm
 *      func_001C99C0 / 1D1480 / 1D2970).
 * Spelling notes (each one decided by the run-2 / run-3 variants):
 *   - the two random f24 values: `h = 0.5f * r` in a local, then `(f32)h - (f32)(step * k)`
 *     (fx_rndh2): mul.s + sub.s with 3.2 / 2.35 materialised first; FX_RND(0.0f, r) gives other
 *     registers, a plain `3.2f - (6.4f / 65535.0f) * k` fuses into adda/msub;
 *   - the f270 word: a local `f` stored in both arms (`s->f270 = f = ...`), which MWCC keeps in v0
 *     across the static calls and tests later (`f & 0x80`, `f & 0x1C00`);
 *   - FxLists.f60[k] row 3 through the typed element view `((Fx50m *)l->f60)[k].m.r[3].x`
 *     (`addu v1, idx, base`); the matrix itself through `(Mat *)&l->f60[k]` (base + idx, +0x60);
 *   - the m320 copy is vu0CopyMatrix + vu0CopyVector (a struct assignment folds the offsets). */
extern const u8 D_00378060[];
extern const u8 D_003780D0[];
extern void *D_0057E17C[];
Fx526730 *func_001D1DB0(void);
void func_001CB580(FxHdr *h, FxSub *s);
void func_001CB770(FxSub *s);
/* FxLists.f60[SPR 0x150] as a matrix (its row 3 = position) */
#define FX_VM(l) ((Mat *)&(l)->f60[SPR(int, 0x150)])
typedef struct { Mat m; u8 pad40[0x10]; } Fx50m;   /* FxLists.f60[] element viewed as a matrix + 0x10 */
/* fx_rnd with the half range in a local and no base: "h - (step * k)" (func_001C9FE0) */
static inline f32 fx_rndh2(f32 r) {
    f32 h = 0.5f * r;
    int k = RAND_SP() % 0xFFFF;
    return (f32)h - (f32)((r / 65535.0f) * k);
}
//@ func_001C9FE0 0x1c9fe0
//== first
void func_001C9FE0(FxLists *l, FxBfeObj *o, int i, u32 e, int *al) {
    FxTbl *t = (FxTbl *)al;
    FxAnim *a = &o->anim;
    u32 lf = l->f34;
    u32 f1 = o->f4;
    FxFrc *fr = (FxFrc *)((u8 *)o + 0x190);
    u32 f2;
    FxNodeB *n;

    if (t != NULL && t->f1C != NULL) {
        f2 = t->f1C[e];
    } else {
        f2 = o->f8;
    }
    n = (FxNodeB *)func_001D1DB0();
    if (n != NULL) {
        FxSub *s;
        int f;
        n->prev = NULL;
        n->next = NULL;
        if (l->btail != NULL) {
            l->btail->next = n;
            n->prev = l->btail;
        } else {
            l->b = n;
        }
        l->btail = n;
        s = &n->sub;
        if (t != NULL && t->f14 != NULL) {
            s->f27C = t->f14[e];
        } else {
            s->f27C = o->anim.f0;
        }
        if (lf & 0x80) {
            s->f27C = D_00378060[s->f27C];
        }
        {
            u8 c = D_003780D0[s->f27C];
            if (c != 0x11) {
                void *p = NULL;
                if (c >= 0xD && c <= 0x10) {
                    p = D_0057E17C[c];
                }
                if (p == NULL) {
                    s->f27C = 0;
                }
            }
        }
        if (l->f34 & 0x800000) {
            n->f24 = fx_rndh2(6.4f);
        } else if (l->f34 & 0x400000) {
            n->f24 = fx_rndh2(4.7f);
        }
        if (t != NULL && t->f18 != NULL) {
            f = t->f18[e];
            s->f270 = f;
        } else {
            f = o->f0;
            s->f270 = f;
        }
        s->f278 = f2;
        s->f274 = f1;
        s->f2AC_0 = 0;
        s->f2A0 = 1.0f;
        n->f10 = o;
        s->f26C = e;
        s->f268 = t;
        func_001C7B10(s, a, f);
        func_001C7D40(s, a);
        func_001C7E30(s, a, (FxPrm *)o, f1, f2, i);
        n->f0 = 0.0f;
        n->f4 = a->f14;
        n->f8 = 0.0f;
        if (f & 0x80) {
            n->fC = fx_rndc(o->f14, o->f18);
        } else {
            n->fC = o->f14;
            if (n->f4 < 1.0f && (f & 0x1C00)) {
                s->v2F0.w = 0.0f;
            }
        }
        if (f2 & 0x1000) {
            func_001C8660(s, fr, f1);
        }
        if (lf & 0x10) {
            if (lf & 0x2000) {
                s->v2B0.x += ((Fx50m *)l->f60)[SPR(int, 0x150)].m.r[3].x;
                s->v2B0.z += ((Fx50m *)l->f60)[SPR(int, 0x150)].m.r[3].z;
                s->v2B0.y += func_001FA700(&s->v2B0);
            } else {
                vu0ApplyMatrix(&s->v2B0, FX_VM(l), &s->v2B0);
            }
            vu0CopyMatrix(&s->m320, FX_VM(l));
            vu0CopyVector(&s->m320.r[3], (void *)0x70000030);
            vu0ApplyMatrix(&s->v2C0, &s->m320, &s->v2C0);
            s->f2AC_1 = 1;
        } else {
            s->f2AC_1 = 0;
        }
        func_001CB580((FxHdr *)l, &n->sub);
        func_001CB770(s);
        s->f2A4 = 0x30;
    }
}
