/* tu_0031EF00.c -- 0x31EF00-0x31FBB0 (9 functions), the file map's row tu_0031EF00, one
   source file of its own (the evidence is in docs/notes/batch246.md, "Unit boundary:
   tu_0031EF00"). Written from scratch as a staging file in batch 246, promoted in batch 245.
   Status: 9/9 MATCH (func_0031F0A0 in batch 245, func_0031F7A0 in batch 247, func_0031F300 in
   batch 303, study 314 Part E). All functions global for now (the main session's
   decision; func_0031F290 / func_0031F640 have only func_0031FB00 as caller).

   The special battle objects: the battle entries (D_004E5BE0.e, tu_0020A1F0.c's T20AE)
   whose sc_ubase record is 0x239, 0x23A or 0x23B (gates / a battering ram - [I]; the record
   index is `e->f68 - D_004C7850[0]`). tu_0020A1F0.c calls func_0031FB00 (the per-frame step,
   flag 0x400000) and func_0031F7A0; tu_001BF8E0.c calls func_0031F930 (placing one).
   func_0031EF00 turns the object's character toward an angle by at most 0.75 degrees a
   frame; func_0031F5B0 picks the object-action id (0x21 / 0x22) by the stage word
   D_004E2DDC and the unit's cell row.

   Data used: .rodata D_00398BC0 (10 x / z float pairs, func_0031F0A0 only, 0x398BC0-
   0x398C10; the row's only data, the jump table before it is tu_0031DDD0's) - extern, still
   in the asm data (the rodata column is empty; with func_0031F0A0 C the C object could
   provide it only by defining the table), SPR 0xC0 (a zero vector), SPR 0x15C (the random
   seed), sc_ctrl.c's direction floats D_003772D0[0..3] (func_0031F300 / func_0031F7A0). */

#include "common.h"
#include "types.h"          /* Chara, Unit88, D_004E2DC0 / 2DDC / 2FA8, D_004E5BE0 */
#include "macros.h"         /* SPR() */
#include "sc_ubase.h"       /* D_004C7850 */
#include "vu0.h"            /* vu0CopyVector, wrap_h */
#include "ObjAction.h"      /* func_002BB340 */
#include "tu_002E9440.h"    /* func_002EB0E0 */
#include "tu_0015FB70.h"    /* func_0015FB70 */

/* ---- types ---- */

/* an x / z pair of a unit, compared as one doubleword (tu_0020A1F0.c's T20AXZ) */
typedef union {
    u64 w;
    struct {
        f32 x;
        f32 z;
    } p;
} TefXZ;

/* a unit slot (types.h Unit88, 0x88) as these functions use it */
typedef struct {
    u8 pad00[0x28];
    TefXZ f28;          /* 0x28 x / z point */
    TefXZ f30;          /* 0x30 the same, used when flags & 0x20000 */
    TefXZ f38;          /* 0x38 goal point */
    UnitCell f40;       /* 0x40 map cell */
    u8 pad42[0x79 - 0x42];
    u8 f79;             /* 0x79 */
    u8 pad7A[0x80 - 0x7A];
    u32 flags;          /* 0x80 */
    u32 f84;            /* 0x84 */
} TefU; /* 0x88 */

/* a battle entry (types.h Obj4F5940, 0xC0) as these functions use it: tu_0020A1F0.c's T20AE */
typedef struct {
    u8 pad00[0x10];
    TefU *f10;          /* 0x10 its unit */
    Chara *f14;         /* 0x14 its character */
    u8 pad18[0x20 - 0x18];
    QVec f20;           /* 0x20 goal position */
    TefXZ f30;          /* 0x30 the point it walks to (T20AE f30) */
    u8 pad38[0x68 - 0x38];
    UBaseRec *f68;      /* 0x68 its sc_ubase record */
    u8 pad6C[0x78 - 0x6C];
    u16 f78;            /* 0x78 timer */
    u8 pad7A[0xBC - 0x7A];
    u32 fBC;            /* 0xBC flags */
} TefE; /* 0xC0 */

/* a point of the table D_00398BC0 */
typedef struct {
    f32 x;
    f32 z;
} TefPt;

/* an effect of func_00303D30 (MotionManager.h Eff, 0xC0) as func_0031F0A0 uses it */
typedef struct {
    u8 pad00[0x96];
    s16 f96;            /* 0x96 */
} TefFx;

/* Chara's flag byte 0x198 with its bit 5 (types.h names bits 0..3 only) */
typedef struct {
    s8 b0 : 1;
    s8 b1 : 1;
    s8 b2 : 1;
    s8 b3 : 1;
    s8 b4 : 1;
    s8 b5 : 1;
    s8 b6 : 1;
    s8 b7 : 1;
} TefBits;
#define TEF_B198(c) ((TefBits *)((u8 *)(c) + 0x198))

/* the sc_ubase record index of entry e (0x239..0x23B: the objects of this file) */
#define TEF_REC(e) ((e)->f68 - D_004C7850[0])

/* ---- functions of other units ---- */

void func_0020D9B0(TefE *e, u32 m);         /* tu_0020A1F0.c (T20AE *) */
void func_0020D9E0(TefE *e, u32 m);         /* tu_0020A1F0.c */
void func_0020DA00(TefE *e);                /* tu_0020A1F0.c */
void func_0020DA90(TefE *e, int b);         /* tu_0020A1F0.c */
void func_001659F0(Chara *o, QVec *p);      /* tu_00151020.c */
TefFx *func_00303D30(void *a, QVec *pos, QVec *dir, f32 t);   /* tu_00300360.c (Eff *, T302Fx *) */
int func_0020F9B0(TefE *e);                 /* tu_0020A1F0.c (T20AE *) */
void func_001914E0(void *out, void *pos);   /* tu_00190780.c: an area-local x / z to the world */

extern TefE D_004F5940[];       /* .bss = D_004E5BE0.e (types.h Obj4F5940) */
extern f32 D_003772D0[];        /* .rodata: sc_ctrl.c's direction floats */
extern const TefPt D_00398BC0[10];  /* .rodata 0x398BC0-0x398C10, asm data */

/* this file's asm functions */
void func_0031F0A0(TefE *e);                /* the 0x23B object's step (C since batch 245, below func_0031FB00's callees) */
int func_0031F300(TefE *e);                 /* moves toward the unit's goal, 1 = arrived */

/* abs.s (volatile: the next constant's lui stays after it) */
static inline f32 tef_fabs(f32 x)
{
    f32 r;
    __asm__ __volatile__("abs.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

/* like stg_cur() (types.h) but on the D_004E2DDC words, the != 2 arm first (Field.c stg_dd) */
static inline int tef_dd(void)
{
    if (D_004E2DC0[0] != 2) {
        return D_004E2DDC[0];
    }
    return D_004E2DDC[D_004E2FA8[0] % 5];
}

/* turn c toward angle a by at most 0.75 degrees (flag 0x100000 while turning) */
//@ func_0031EF00 0x31EF00
void func_0031EF00(TefE *e, Chara *c, f32 a) {
    f32 d = a - c->f50.y;
    if (d > 3.1415927f) {
        d -= 6.2831855f;
    } else if (d < -3.1415927f) {
        d += 6.2831855f;
    }
    if (tef_fabs(d) > 0.01308997f) {
        if (d >= 0.0f) {
            d = 0.01308997f;
        } else {
            d = -0.01308997f;
        }
        func_0020D9B0(e, 0x30000000);
        e->fBC |= 0x100000;
    } else {
        e->fBC &= ~0x100000;
    }
    d = wrap_h(c->f50.y + d);
    c->m.f58 = d;
    c->m.b9C_0 = 0;
    c->f50.y = d;
}

/* a point of the table: through a cast view, so the .z offset stays in the lwc1 (a direct
   member folds it into a second %lo) */
#define TEF_PT(n) (((const TefPt *)(const u8 *)D_00398BC0)[n])
/* the game's LCG on the scratchpad word 0x15C, upper 16 bits (sc_ctrl.c sc_rand) */
static inline u32 tef_rand(void)
{
    u32 x = SPR(u32, 0x15C) * 0x41C64E6D + 0x3039;
    SPR(u32, 0x15C) = x;
    return (x >> 16) & 0xFFFF;
}

/* the 0x23B object's step: while its character stands still, once flag 0x10000 (asks the
   unit, f84 bit 1); then on the unit's flag 0x40000 sound 0x219 and the effect of
   func_00303D30 (D_0039C4F0 + 0xB50) from a random point of D_00398BC0 (x and z of two random
   records) toward the character, the unit's f79 into the effect, 0xB4 frames of rest.
   The first random value is held in a local over the second one (the original computes both
   seeds before the stack store); batch 245, 4 runs */
//@ func_0031F0A0 0x31F0A0
void func_0031F0A0(TefE *e) {
    Chara *c;
    if (e->fBC & 0x100000) {
        return;
    }
    if (e->f78 > 0) {
        return;
    }
    c = e->f14;
    c->f13C = 0;
    vu0CopyVector(&c->f1D0, (void *)0x700000C0);
    if (!(e->fBC & 0x10000)) {
        e->fBC |= 0x10000;
        e->f10->f84 |= 2;
        func_0020DA00(e);
        return;
    }
    if (e->f10->f84 & 0x40000) {
        TefXZ xz;
        QVec pos;
        QVec d;
        TefFx *o;
        func_0020D9E0(e, 1);
        func_002EB0E0(e - D_004F5940, 0x219);
        {
            f32 x = TEF_PT(tef_rand() % 10).x;
            xz.p.z = TEF_PT(tef_rand() % 10).z;
            xz.p.x = x;
        }
        func_001914B0(&pos, &xz);
        vu0SubVector(&d, &pos, &e->f14->f40);
        d.y = 0.0f;
        vu0Normalize(&d, &d);
        o = func_00303D30((u8 *)D_0039C4F0 + 0xB50, &pos, &d, 3.0f);
        if (o != NULL) {
            o->f96 = e->f10->f79;
        }
        e->f78 = 0xB4;
    }
}

/* the 0x23A object's step */
//@ func_0031F290 0x31F290
void func_0031F290(TefE *e) {
    Chara *c;
    if (e->fBC & 0x100000) {
        return;
    }
    if (e->f78 > 0) {
        return;
    }
    c = e->f14;
    c->f13C = 0;
    vu0CopyVector(&c->f1D0, (void *)0x700000C0);
    func_0020D9E0(e, 1);
    e->f78 = 0xB4;
    func_0020DA00(e);
}

static inline int tef_dd2(void)
{
    if (D_004DEAB0.f4310 != 2) {
        return D_004E2DDC[0];
    }
    return D_004E2DDC[D_004E2FA8[0] % 5];
}
static inline int tef_same(TefXZ *a, TefXZ *b)
{
    return a->w == b->w;
}

/* Sends a battle object toward its unit's goal point; returns 1 once it stands there */
//@ func_0031F300 0x31f300
int func_0031F300(TefE *e) {
    TefU *u = e->f10;
    Chara *c = e->f14;
    Chara *o = c;
    TefXZ *xz;
    TefXZ *g;
    QVec d;
    if (tef_dd() == 5) {
        if (u->f40.z < 8) {
            u->f38.p.x = 54090.0f;
            u->f38.p.z = 22750.0f;
            u->f84 |= 0x10;
        } else {
            u->f38.p.x = 59090.0f;
            u->f38.p.z = 57750.0f;
            u->f84 |= 0x10;
        }
    } else {
        u->f38.p.x = 60910.0f;
        u->f38.p.z = 22250.0f;
        u->f84 |= 0x10;
    }
    g = &u->f38;
    if (u->flags & 0x20000) {
        xz = &u->f30;
    } else {
        xz = &u->f28;
    }
    if (!tef_same(xz, g)) {
        vu0SubVector(&d, &e->f20, &c->f40);
        if (vu0DistanceXZ(&d, (void *)0x700000C0) < 3.0f) {
            func_001659F0(o, &e->f20);
        } else {
            vu0Normalize(&d, &d);
            vu0AddVector(&d, &o->f40, &d);
            func_001659F0(o, &d);
        }
        func_0020D9B0(e, 0x30000000);
        e->fBC |= 0x100000;
        return 0;
    }
    func_0031EF00(e, c, tef_dd2() == 5 ? D_003772D0[0] : D_003772D0[2]);
    return 1;
}

/* the object-action id of entry e */
//@ func_0031F5B0 0x31F5B0
int func_0031F5B0(TefE *e) {
    if (tef_dd() == 5) {
        if (e->f10->f40.z < 8) {
            return 0x21;
        }
        return 0x22;
    }
    return 0x21;
}

/* the 0x239 object's step */
//@ func_0031F640 0x31F640
void func_0031F640(TefE *e) {
    Chara *c;
    if (e->fBC & 0x100000) {
        return;
    }
    if (e->f78 > 0) {
        func_0020DA90(e, 1);
        return;
    }
    c = e->f14;
    c->f13C = 0;
    vu0CopyVector(&c->f1D0, (void *)0x700000C0);
    if (!(e->fBC & 0x10000)) {
        func_0020D9E0(e, 1);
        e->fBC |= 0x210000;
        e->f78 = 0xB4;
        func_0020DA00(e);
        func_0020DA90(e, 1);
    } else if (e->fBC & 0x200000) {
        e->fBC &= ~0x200000;
        c->b19E_7 = 1;
        TEF_B198(c)->b5 = 1;
        c->b19E_6 = 1;
        func_002BB340(func_0031F5B0(e), 0);
        e->fBC |= 0x4000000;
        e->f10->f84 |= 0x40002;
        func_0020DA00(e);
    }
}

/* the objects' step while their entry walks (tu_0020A1F0.c): arrived (func_0020F9B0) - the
   0x239 object moves on (func_0031F300), the 0x23A / 0x23B ones turn to a fixed direction, and
   the step flag 0x400000 is set when done; else the character turns toward the walk point
   (atan2 of the x / z difference; flag 0x100000 off when it stands on it). The point as a
   pointer local before the call (a1 before the jal, as the original; `&e->f30` in the call
   put it in the delay slot) */
//@ func_0031F7A0 0x31F7A0
void func_0031F7A0(TefE *e) {
    Chara *c = e->f14;
    if (func_0020F9B0(e)) {
        int r = 1;
        switch (TEF_REC(e)) {
        case 0x239:
            r = func_0031F300(e);
            break;
        case 0x23A:
            func_0031EF00(e, c, D_003772D0[3]);
            break;
        case 0x23B:
            func_0031EF00(e, c, D_003772D0[1]);
            break;
        }
        if (r) {
            e->fBC |= 0x400000;
        }
    } else {
        QVec p;
        QVec d;
        TefXZ *w = &e->f30;
        func_001914E0(&p, w);
        vu0SubVector(&d, &p, &c->f40);
        if (d.x != 0.0f || d.z != 0.0f) {
            func_0031EF00(e, c, vu0Micro30(d.x, d.z));
        } else {
            e->fBC &= ~0x100000;
        }
    }
}

/* place object e at p facing a */
//@ func_0031F930 0x31F930
void func_0031F930(TefE *e, QVec *p, f32 a) {
    int id;
    Chara *c = e->f14;
    switch (TEF_REC(e)) {
    case 0x239:
        id = func_0031F5B0(e);
        func_002BB340(id, 3);
        e->fBC |= 0x4010000;
        c->b19E_7 = 1;
        TEF_B198(c)->b5 = 1;
        c->b19E_6 = 1;
        func_001659F0(c, p);
        c->m.f58 = a;
        c->m.b9C_0 = 0;
        c->f50.y = a;
        func_0015FB70(c, 0xA);
        func_002BB340(id, 2);
        break;
    case 0x23B:
        e->fBC |= 0x10000;
        func_001659F0(c, p);
        c->m.f58 = a;
        c->m.b9C_0 = 0;
        c->f50.y = a;
        func_0015FB70(c, 0x97);
        break;
    default:
        func_001659F0(c, p);
        c->m.f58 = a;
        c->m.b9C_0 = 0;
        c->f50.y = a;
        break;
    }
}

/* the step of the objects (flag 0x400000) */
//@ func_0031FB00 0x31FB00
void func_0031FB00(TefE *e) {
    if (!(e->fBC & 0x400000)) {
        return;
    }
    switch (TEF_REC(e)) {
    case 0x239:
        func_0031F640(e);
        break;
    case 0x23A:
        func_0031F290(e);
        break;
    case 0x23B:
        func_0031F0A0(e);
        break;
    }
}
