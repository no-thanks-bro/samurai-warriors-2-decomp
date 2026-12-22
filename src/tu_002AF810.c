/* tu_002AF810: written from scratch as a staging file (batch 270). The file map's row
   tu_002AF810 (0x2AF810-0x2B03C0, 7 functions), between src/SceneCharaSel.c and
   src/SceneStageSel.c. Boundary: docs/notes/batch270.md, "Unit boundary: tu_002AF810".

   A battle light flash: the colour table D_0038DB90 (QVec per kind, .rodata), the flash
   state D_005C1D00 (0x30: position, colour, frames, the frame count, a radius; .bss, extern)
   and the stage's ambience light (StgAmbient.c's file D_0039C640 and its tables D_0058E120 /
   D_0058E150). func_002AF8A0 starts a flash (tu_00151020.c), func_002AF860 counts it down
   (MotionManager.c), func_002AF830 clears it (StateBattle.c), func_002AF810 is a colour
   (tu_001E2F60.c); func_002AF8E0 / func_002AF920 fetch the ambience's light vectors for
   func_002AF950, the per-character light set-up (tu_00167600.c's func_00168AD0). */

#include "common.h"
#include "types.h"          /* QVec, D_0039C640, func_00118BC0 */
#include "vu0.h"            /* vu0CopyVector */

/* the flash state */
typedef struct {
    QVec pos;           /* 0x00 */
    QVec col;           /* 0x10 a row of D_0038DB90 */
    int n;              /* 0x20 frames */
    int left;           /* 0x24 frames left */
    f32 r;              /* 0x28 */
    u8 pad2C[4];
} T2AFFlash; /* 0x30 */
extern T2AFFlash D_005C1D00;            /* .bss */

extern QVec D_0038DB90[];               /* .rodata: the flash colours */
extern QVec *D_0058E120[];              /* .bss (StgAmbient.c): [k] -> D_0058EF30[5][k] */
extern QVec *D_0058E150[];              /* .bss (StgAmbient.c): [k] -> D_0058EF30[4][k] */

/* StgAmbient.c's ambience file (its struct Obj1E8) seen from here: the vector at 0x10 */
typedef struct {
    QVec dir;           /* 0x00 */
    QVec f10;           /* 0x10 */
} T2AFAmb;

/* ---- this unit ---- */

//@ func_002AF810 0x2AF810
QVec *func_002AF810(int k)
{
    return &D_0038DB90[k];
}

//@ func_002AF830 0x2AF830
void func_002AF830(void)
{
    func_00118BC0(&D_005C1D00, sizeof(D_005C1D00));
}

//@ func_002AF860 0x2AF860
void func_002AF860(void)
{
    T2AFFlash *f = &D_005C1D00;     /* the members directly: 42.9% */

    if (f->left > 0) {
        f->left--;
    } else {
        f->left = 0;
        f->n = 0;
    }
}

//@ func_002AF8A0 0x2AF8A0
void func_002AF8A0(QVec *pos, int k, int n, f32 r)
{
    T2AFFlash *f = &D_005C1D00;     /* the members directly: 35.0% */

    vu0CopyVector(&f->pos, pos);
    vu0CopyVector(&f->col, &D_0038DB90[k]);
    f->r = r;
    f->n = n;
    f->left = n;
}

//@ func_002AF8E0 0x2AF8E0
static void func_002AF8E0(QVec *a, QVec *b, int k)
{
    vu0CopyVector(a, &((T2AFAmb *)D_0039C640)->f10);
    vu0CopyVector(b, D_0058E120[k]);
}

//@ func_002AF920 0x2AF920
static void func_002AF920(QVec *a, int k)
{
    vu0CopyVector(a, D_0058E150[k]);
}

/* a model's per-frame block (0xD0; tu_001E2F60.c's E2Pk): the two light matrices */
typedef struct {
    u8 pad00[0x40];
    f32 l0[4][4];       /* 0x40 light directions */
    f32 l1[4][4];       /* 0x80 light colours */
    u32 fC0[4];         /* 0xC0 */
} T2AFPk; /* 0xD0 */

/* a stage-part record of tu_002F3C20 (D_005E0B80[255], 0x40) */
typedef struct {
    u8 pad00[0xC];
    u8 f0C;             /* 0x0C used */
    u8 pad0D[0x23];
    QVec f30;           /* 0x30 position */
} T2AFPart;

/* Chara (types.h) + 0xD0 */
typedef struct {
    u8 pad00[5];
    u8 f05;             /* 0x05 stage-part record, 0xFF = none */
    u8 pad06[0x17];
    u8 f1D;             /* 0x1D ambience light set */
    u8 pad1E[0x22];
} T2AFSub; /* 0x40 */

/* Chara + 0x2D4: four linked models */
typedef struct {
    void *pk;           /* 0x00 their per-frame blocks (T2AFPk) */
    u8 pad04[4];
    s8 b08_0 : 1;       /* 0x08 */
    s8 b08_1 : 1;
    s8 b08_2 : 1;
    s8 b08_3 : 1;
    s8 b08_4 : 1;
    s8 b08_5 : 1;
    s8 b08_6 : 1;
    s8 b08_7 : 1;
    u8 pad09[0x70 - 9];
} T2AFLink; /* 0x70 */

/* the character (types.h Chara) as this function sees it */
typedef struct {
    u8 pad000[0x40];
    QVec f40;           /* 0x040 */
    u8 pad050[0x40];
    QVec f90;           /* 0x090 position */
    u8 pad0A0[0x30];
    T2AFSub sub;        /* 0x0D0 */
    u8 pad110[0xC];
    void *f11C;         /* 0x11C the model's per-frame blocks (T2AFPk) */
    u8 pad120[0x18];
    int f138;           /* 0x138 frame counter */
    u8 pad13C[0x12];
    u8 f14E;            /* 0x14E side */
    u8 pad14F[0xB];
    u8 f15A;            /* 0x15A */
    u8 f15B;            /* 0x15B */
    u8 pad15C[0x1C];
    s16 f178;           /* 0x178 index into D_004E5BE0.e[] */
    u8 pad17A[0x22];
    s8 b19C_0 : 1;      /* 0x19C */
    s8 b19C_1 : 1;
    s8 b19C_2 : 1;
    s8 b19C_3 : 1;
    s8 b19C_4 : 1;
    s8 b19C_5 : 1;
    s8 b19C_6 : 1;
    s8 b19C_7 : 1;
    u8 pad19D[0x2D4 - 0x19D];
    T2AFLink lk[4];     /* 0x2D4 */
} T2AFChr;

/* a D_004E5BE0.e[] record (Obj4F5940, 0xC0) */
typedef struct {
    u8 pad00[0xB8];
    u32 fB8;            /* 0xB8 flags */
    u32 fBC;            /* 0xBC flags */
} T2AFE;

/* GameState.pl[] (types.h GsPlayer has pads at 0x1C..0x3F), a cast view as ItemModel.c's */
typedef struct {
    u8 pad00[0x1C];
    u32 f1C;            /* 0x1C buff flags */
    u8 pad20[0x28];
} T2AFPl; /* 0x48 */
typedef struct {
    u8 pad0[0x4340];
    T2AFPl pl[2];
} T2AFGs;
#define T2AF_GS ((T2AFGs *)&D_004DEAB0)

extern T2AFPart D_005E0B80[];           /* .bss (tu_002F3C20) */
extern QVec D_00369B80;                 /* .data (StgAmbient.c) */
extern QVec D_0036CB60;                 /* .data: the buff colours */
extern QVec D_0036CB70;
extern QVec D_0036CB80;
extern QVec D_0036CB90;
extern int D_0036CB9C[];                /* .data: [n] = the period for n buffs (0x36CBA0..) */
extern QVec D_0036CBB0;                 /* .data */
void func_001434E8(void *, void *, void *, void *);
void func_001435A8(void *, void *, void *, void *, void *);

static inline f32 t2af_min(f32 a, f32 b) {
    f32 r;
    __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
static inline f32 t2af_max(f32 a, f32 b) {
    f32 r;
    __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
static inline s8 t2af_b7(T2AFChr *o) {
    return o->b19C_7;
}
/* any buff colour: the flags 0x38000000, or the player's own buff */
static inline int t2af_on(T2AFE *e, int m, T2AFChr *o, int c) {
    int k;
    if (m) {
        if (e->fBC & 0x38000000) {
            return 1;
        }
        if (c) {
            k = o->f15B;
        } else {
            k = o->f14E;
        }
        if (T2AF_GS->pl[k].f1C & 8) {
            return 1;
        }
    } else if (e->fBC & 0x38000000) {
        return 1;
    }
    return 0;
}
static inline int t2af_wave(T2AFChr *o) {
    if (o->b19C_1) {
        return 1;
    }
    return 0;
}
static inline QVec *t2af_dir_col(void) {
    return &D_00369B80;
}
#define T2AF_MIN(a, b) ((a) > (b) ? (b) : (a))

/* Sets up a character's light directions and colours for its model and its linked models */
//@ func_002AF950 0x2af950
void func_002AF950(T2AFChr *o)
{
    QVec dir[3];
    QVec col[3];
    QVec amb;
    QVec tv;
    T2AFSub *s;
    T2AFPart *r;
    QVec *p;
    T2AFPk *b;
    T2AFFlash *fl;
    int lit;
    int i;
    f32 f, x;
    s8 c;
    int k;

    lit = 0;
    s = &o->sub;
    c = o->b19C_7;
    if (c && o->f15A == 3) {
        lit = 1;
    }
    if (o->f11C != NULL) {
        func_002AF8E0(&dir[0], &col[0], s->f1D);
        if (s->f05 != 0xFF) {
            r = &D_005E0B80[o->sub.f05];
            if (r->f0C) {
                p = &r->f30;
            } else {
                p = NULL;
            }
            if (p != NULL) {
                vu0SubVector(&dir[1], &o->f40, p);
                dir[1].y = 0.0f;
                if (o->f14E < 2) {
                    f = vu0DistanceXZ(&dir[1], (void *)0x700000C0);
                    f = (500.0f - f) / 500.0f;
                    f = t2af_max(0.0f, t2af_min(1.0f, f));
                    vu0ScaleVector(&col[1], t2af_dir_col(), f);
                } else {
                    vu0CopyVector(&col[1], t2af_dir_col());
                }
                vu0Normalize(&dir[1], &dir[1]);
            }
        } else {
            dir[1].x = 0.0f;
            dir[1].y = 0.0f;
            dir[1].z = 0.0f;
            dir[1].w = 0.0f;
            col[1].x = 0.0f;
            col[1].y = 0.0f;
            col[1].z = 0.0f;
            col[1].w = 1.0f;
        }
        fl = &D_005C1D00;
        if (!(D_004E2F70[0] & 0x800000) && !(D_004E2F70[0] & 0x2000000)) {
            if (fl->n > 0) {
                vu0SubVector(&tv, &o->f90, &fl->pos);
                f = vu0Distance(&tv, (void *)0x700000C0);
                if (f > 0.0001f) {
                    vu0DivVector(&tv, &tv, f);
                }
                x = 0.0f;
                if (fl->r > f) {
                    x = 1.0f - f / fl->r;
                }
                x = x * ((f32)fl->left / (f32)fl->n);
                vu0CopyVector(&dir[2], &tv);
                vu0ScaleVector(&col[2], &fl->col, 128.0f * x);
            } else {
                dir[2].x = 0.0f;
                dir[2].y = 0.0f;
                dir[2].z = 0.0f;
                dir[2].w = 0.0f;
                col[2].x = 0.0f;
                col[2].y = 0.0f;
                col[2].z = 0.0f;
                col[2].w = 1.0f;
            }
        } else {
            dir[2].x = 0.0f;
            dir[2].y = 0.0f;
            dir[2].z = 0.0f;
            dir[2].w = 0.0f;
            col[2].x = 0.0f;
            col[2].y = 0.0f;
            col[2].z = 0.0f;
            col[2].w = 1.0f;
        }
        if (lit) {
            amb.x = 242.25f;
            amb.y = 242.25f;
            amb.z = 242.25f;
            amb.w = 1.0f;
        } else {
            func_002AF920(&amb, s->f1D);
            if (!(D_004E2F70[0] & 0x800000) && !(D_004E2F70[0] & 0x2000000)) {
                int c2 = t2af_b7(o);
                if (c2 && ((k = o->f15A) == 0 || k == 1)) {
                    amb.x = amb.x * 3.0f;
                    amb.x = T2AF_MIN(255.0f, amb.x);
                    amb.y = amb.y * 3.0f;
                    amb.y = T2AF_MIN(255.0f, amb.y);
                    amb.z = amb.z * 3.0f;
                    amb.z = T2AF_MIN(255.0f, amb.z);
                } else {
                    QVec u;
                    f32 w[4];
                    QVec q;
                    T2AFE *e;
                    int m, j;
                    int n;
                    int ii;
                    int fa, fb, fc, fd;
                    int per, t;
                    f32 ph, x, step, v;
                    int c3 = c2;                /* a copy of c2 that a later block reads: c2 keeps its own number */
                    e = (T2AFE *)&D_004E5BE0.e[o->f178];
                    m = e->fB8 & 0xC;
                    if (t2af_on(e, m, o, c2)) {
                        if (m) {
                            fa = e->fBC & 0x8000000;
                            fb = e->fBC & 0x10000000;
                            fd = e->fBC & 0x20000000;
                            if (c3) {
                                k = o->f15B;
                            } else {
                                k = o->f14E;
                            }
                            if (T2AF_GS->pl[k].f1C & 8) {
                                fc = 1;
                            } else {
                                fc = 0;
                            }
                        } else {
                            fa = e->fBC & 0x8000000;
                            fb = e->fBC & 0x10000000;
                            fc = 0;
                            fd = e->fBC & 0x20000000;
                        }
                        n = 0;
                        if (fa) {
                            n++;
                        }
                        if (fb) {
                            n++;
                        }
                        if (fc) {
                            n++;
                        }
                        if (fd) {
                            n++;
                        }
                        if (n != 0) {
                            per = D_0036CB9C[n];
                            ph = (f32)(o->f138 % per) / (f32)per;
                            step = 1.0f / (f32)n;
                            x = 0.0f;
                            for (ii = 0; ii < n; ii++) {
                                if (ph > x && ph <= x + step) {
                                    v = 2.0f * ((ph - x) / step);
                                    w[ii] = v;
                                    if (v > 1.0f) {
                                        w[ii] = 2.0f - v;
                                    }
                                } else {
                                    w[ii] = 0.0f;
                                }
                                x += step;
                            }
                            j = 0;
                            if (fa) {
                                vu0SubVector(&u, &D_0036CB60, &amb);
                                vu0ScaleVector(&u, &u, w[j++]);
                                vu0AddVector(&amb, &amb, &u);
                            }
                            if (fb) {
                                vu0SubVector(&u, &D_0036CB70, &amb);
                                vu0ScaleVector(&u, &u, w[j++]);
                                vu0AddVector(&amb, &amb, &u);
                            }
                            if (fc) {
                                vu0SubVector(&u, &D_0036CB90, &amb);
                                vu0ScaleVector(&u, &u, w[j++]);
                                vu0AddVector(&amb, &amb, &u);
                            }
                            if (fd) {
                                vu0SubVector(&u, &D_0036CB80, &amb);
                                vu0ScaleVector(&u, &u, w[j++]);
                                vu0AddVector(&amb, &amb, &u);
                            }
                        }
                    } else if (t2af_wave(o)) {
                        t = o->f138 % 32;
                        if (t > 16) {
                            t = 32 - t;
                        }
                        f = (f32)t / 16.0f;
                        if (o->b19C_1) {
                            vu0SubVector(&q, &D_0036CBB0, &amb);
                            vu0ScaleVector(&q, &q, f);
                            vu0AddVector(&amb, &amb, &q);
                        }
                    }
                }
            }
        }
        b = &((T2AFPk *)o->f11C)[*(int *)0x70000150];
        func_001434E8(b->l0, &dir[0], &dir[1], &dir[2]);
        func_001435A8(b->l1, &col[0], &col[1], &col[2], &amb);
        for (i = 0; i < 4; i++) {
            if (o->lk[i].b08_0 && o->lk[i].b08_2) {
                b = &((T2AFPk *)o->lk[i].pk)[*(int *)0x70000150];
                func_001434E8(b->l0, &dir[0], &dir[1], &dir[2]);
                func_001435A8(b->l1, &col[0], &col[1], &col[2], &amb);
            }
        }
    }
}
