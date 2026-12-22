/* Poses the bones of character o for this frame.
   func_00166280 (tu_001652F0, 0x166280, 0x9C0, VU0 + FPU) -- MATCH, batch 316 Part F.
   Check: tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_001652F0__func_00166280.c
   Its jump table jtbl_00376ED0 (0x376ED0-0x376EF0) comes from C: the unit's row in
   config/units.csv needs that .rodata range (docs/notes/batch316.md, Part F). */
/* the model a T165Inst2 points to (tu_00147B30.c T147Mdl) and the words T165Inst2 has in pads */
typedef struct {
    u8 pad00[0x24];
    u16 f24;            /* 0x24 the last bone a motion sets */
    u8 pad26[3];
    u8 f29;             /* 0x29 number of bones of group 0 */
} T165Mdl;
typedef struct {
    u8 pad000[0x1E8];
    T165Mdl *f1E8;      /* 0x1E8 */
    T165Mdl *f1EC;      /* 0x1EC the second model */
    T165Bone *f1F0;     /* 0x1F0 */
    T165Bone *f1F4;     /* 0x1F4 */
    u8 pad1F8[0x204 - 0x1F8];
    u32 f204;           /* 0x204 number of bones */
    T165Bone *f208;     /* 0x208 */
    s8 used : 1;        /* 0x20C */
    s8 b1 : 1;
    u8 pad20D[3];
    f32 f210;           /* 0x210 */
    f32 f214;           /* 0x214 > 0: a pose blend runs */
} T165InstV;
#define T165_IV(o) ((T165InstV *)(o)->f11C)
#define T165_IV_MDL(p) ((p)->b1 ? (p)->f1EC : (p)->f1E8)
extern u8 D_004C45B0[];     /* .bss MotionManager.c's MdlObj20: an animation of the bones 0x1A..0x2E */
void func_0014DD70(void *p, T165Anm *a, f32 t);                     /* tu_00147B30.c */
void func_0014DBB0(void *p, T165Anm *a, u32 lo, u32 hi, f32 t);     /* tu_00147B30.c */
void func_0014E390(void *p, void *a, void *b, int k, f32 t);        /* tu_00147B30.c */
void func_0014E750(void *p);                                        /* tu_00147B30.c */
void func_0014DA90(void *p);                                        /* tu_00147B30.c */

/* the bones 0x1A..0x2E of an animation at time t (tu_002EC250.c's t2ec_keys) */
static inline void t165_keys(T165Bone *bones, T165Anm *a, f32 t)
{
    T165Keys *h = a->f00;
    u32 *p = h->keys;
    u32 i;
    u32 type;
    u32 w;
    u32 k;
    u32 n;
    u32 cnt;
    f32 *q;
    f32 v;
    u32 ty;

    for (i = 0; i < h->f4; i++) {
        w = *p;
        k = w & 0xFF;
        n = (w >> 13) & 7;
        cnt = (w >> 18) & 0x3FFF;
        q = (f32 *)(p + 1);
        if (k >= 0x1A && k < 0x2F) {
            T165Bone *b;

            type = (w >> 8) & 0x1F;
            if (n == 0) {
                v = 0.0f;
            } else if (n == 1) {
                v = q[0];
            } else {
                int j;
                f32 prev = 0.0f;
                f32 *s;
                f32 u, d;

                for (j = 0; q[j] <= t; j += n) {
                    prev = q[j];
                }
                s = &q[j];
                d = s[0] - prev;
                u = (t - prev) / d;
                v = s[4] + (s[1] * (u * (u * u)) + s[2] * (u * u) + u * s[3]);
            }
            b = &bones[k];
            b->f68 = 1;
            ty = type;
            switch (ty) {
            case 0: b->v10.x = v; break;
            case 1: b->v10.y = v; break;
            case 2: b->v10.z = v; break;
            case 3: b->v00.x = v; break;
            case 4: b->v00.y = v; break;
            case 5: b->v00.z = v; break;
            }
        }
        p = (u32 *)q + n * cnt;
    }
}

/* the animation of action a in o's motion set */
static inline T165Anm *t165_anm(Chara *o, Act *a)
{
    T165Mot20 *e = &o->f110->f08[a->f00];
    T165Anm *x;

    if (e->f1C & 0x40000000) {
        x = &D_004C7838[0][e->f02];
    } else if (e->f1C & 0x80000000) {
        int n = e->f02;
        x = &D_004C45E8[o->f110->f1C].f50[n];
    } else {
        int n = e->f02;
        x = &D_004C45E8[o->f110->f1C].f00[n];
    }
    return x;
}

/* o is posed this frame: a far character only every second one */
static inline int t165_due(Chara *o)
{
    int n;

    if (o->f118 == 0x3C) {
        return 1;
    }
    n = D_0039C4C8;
    if (o->f14E % 2 == (n & 1) && o->f181 > 1 && (o->m.f30->f18 & 0x20101)) {
        return 0;
    }
    return 1;
}

/* Extra bones first (0x1A..0x2E, from D_004C45B0 at frame 0), the action's motion (a far character
   every second frame: t165_due), the second action's from bone 8 on, the blend f1B4, the root bone's
   offset, the head bone's turn m.f60, the matrices; then f80 (the motion's offset turned by o's
   rotation) and f90 = position + f80, or both from the holder m.fA8. What decided it: a second name
   for a value read in a later block (`ty = type;`, `Act *c = a;`: the first then stays a declared
   local and is numbered as one), the animation of the second action in its own statement, the frame
   counter read before o->f14E, `f181 > 1` / `f204 > 2` / `f29 > 0x1A`, the keys in the order k, n,
   cnt, q */
//@ func_00166280 0x166280
//== fix
void func_00166280(Chara *o)
{
    Mov *m = &o->m;
    int f = 0;

    if (o->b19C_7 && o->f15A == 3) {
        f = 1;
    }
    if (T165_IV(o)->f1E8->f29 > 0x1A) {
        T165Anm *const a = (T165Anm *)D_004C45B0;
        t165_keys(T165_IV(o)->f1F0, a, 0.0f);
    }
    if (t165_due(o)) {
        func_0014DD70((void *)o->f11C, t165_anm(o, m->f30), m->f3C);
    }
    if (m->f70 != NULL) {
        T165Anm *x = t165_anm(o, m->f70);

        func_0014DBB0((void *)o->f11C, x, 8, T165_IV_MDL(T165_IV(o))->f24, m->f74);
    }
    if (o->f1B4 != NULL) {
        void *r = &D_0051F8A0[o->f118].pad08[0x108];

        func_0014E390((void *)o->f11C, r, o->f1B4, 0, 0.0f);
        func_0014E390((void *)o->f11C, r, o->f1B4, 1, 0.0f);
        func_0014E390((void *)o->f11C, r, o->f1B4, 2, 0.0f);
        o->f1B4 = NULL;
    }
    if (f) {
        T165Bone *b = t165_bones((T165Inst2 *)o->f11C);

        b->v00.x = 0.0f;
        b->v00.y = 0.0f;
        b->v00.z = 0.0f;
        b->v00.w = 1.0f;
    } else if (o->b19F_7) {
        T165Bone *b = t165_bones((T165Inst2 *)o->f11C);

        b->v00.x = 0.0f;
        b->v00.z = 0.0f;
    }
    {
        Act *a = m->f30;

        if (o->f11C) {
            T165Bone *b = t165_bones((T165Inst2 *)o->f11C);
            Act *c = a;
            f32 y = o->f114->f80.x;

            if (c->f1C & 0x40000000) {
                b->v00.y *= y / 117.468f;
            }
            if (!(c->f18 & 0x40020)) {
                if (b->v00.y < -1.0f * y) {
                    b->v00.y = -1.0f * y;
                }
            }
        }
    }
    if (o->m.f30->f18 & 0x80000000) {
        f32 z = o->m.f60;
        T165Bone *b = &T165_IV(o)->f208[8];

        b->v10.z = wrap_h(b->v10.z + z);
    }
    if (T165_IV(o)->f214 > 0.0f) {
        func_0014E750((void *)o->f11C);
    }
    if (t165_due(o)) {
        func_0014DA90((void *)o->f11C);
    }
    if (f) {
        T165Bone *b;

        b = &T165_IV(o)->f208[3];
        func_00118BC0(b->m20, 0x40);
        b->m20[3][3] = 1.0f;
        b = &T165_IV(o)->f208[2];
        func_00118BC0(b->m20, 0x40);
        b->m20[3][3] = 1.0f;
    }
    {
        Chara *p = o->m.fA8;

        if ((o->m.f30->f18 & 0x8000000) && p != NULL && p->f11C) {
            vu0CopyVector(&o->f80, T165_IV(o)->f208);
            o->f80.w = 0.0f;
            if (T165_IV(p)->f204 > 2) {
                void *t = func_00169350(p, m->f94);

                o->f80.w = 1.0f;
                vu0ApplyMatrix(&o->f90, t, &o->f80);
                o->f80.w = 0.0f;
            } else {
                T165Bone *b = T165_IV(o)->f208;
                T165Mat r;

                vu0Micro40(&r, &o->f50);
                vu0MulMatrix(&r, &r, (void *)0x70000080);
                vu0ApplyMatrix(&o->f80, &r, b);
                o->f80.w = 0.0f;
                vu0AddVector(&o->f90, &o->f40, &o->f80);
                o->f90.y -= p->f114->f80.x;
            }
        } else {
            T165Bone *b = T165_IV(o)->f208;
            T165Mat r;

            vu0Micro40(&r, &o->f50);
            vu0MulMatrix(&r, &r, (void *)0x70000080);
            vu0ApplyMatrix(&o->f80, &r, b);
            o->f80.w = 0.0f;
            vu0AddVector(&o->f90, &o->f40, &o->f80);
        }
    }
}
