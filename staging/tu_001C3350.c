/* tu_001C3350: staging file (batch 210), written from scratch. The file map's row
   0x1C3350-0x1C40D0 (4 functions); no .rodata / .data of its own; the map's .bss row
   0x4FC4B4-0x4FC500 is the tail of the unit block D_004E5BE0 (see docs/notes/batch210.md,
   "Unit boundary: tu_001C3350": most likely the tail of tu_001BF8E0.c).

   The battle's unit / entry pool across a save: func_001C39D0 writes it into the save
   buffer (the slot pointers, the unit list, the two players' flag entries, the per-side
   counters, the first escort entry - an entry of the save-function table D_0039A270),
   func_001C3350 reads it back (sc_ctrl.c, a = 0 when the battle is resumed), func_001C3DB0
   sets it up at the battle start (and the view distance, the entry limit SPR 0x164 by the
   difficulty) and func_001C3D80 frees it (both sc_ctrl.c). The types are views of
   tu_001BF8E0.c's T1BFE / T1BFU (types.h Obj4F5940 / Unit88). All data is extern. */

#include "common.h"
#include "types.h"          /* Big4E5BE0 D_004E5BE0, Unit88, Chara, QVec, D_004E2F70, D_004E2FA8,
                               D_004E2DC0, D_004E2DC4, D_004E2DC8, D_004E2F94, D_004E18C5,
                               D_00378680, D_00484350, D_0039C4A8 */
#include "macros.h"         /* SPR, MIN, MAX */
#include "sc_ubase.h"       /* UBaseRec, D_004C7850 */
#include "vu0.h"            /* wrap_h */

/* ---- types ---- */

/* the unit's boolean (tu_001BF8E0.c's T1BFBool) */
typedef enum { T1C3_FALSE, T1C3_TRUE } T1C3Bool;

/* a world x / z pair, copied with ld / sd (tu_001BF8E0.c's T1BFXZ) */
typedef struct {
    f32 x;
    f32 z;
} __attribute__((aligned(8))) T1C3XZ;

/* a unit-base record (sc_ubase.h UBaseRec, 0x2C; tu_001BF8E0.c's T1BFRec) as this unit
   writes it: the kind byte and its 0x28 flags */
typedef struct {
    u8 pad00[8];
    u8 f08;             /* 0x08 kind (the entry records are 0x23C + kind) */
    u8 pad09[0x28 - 9];
    u32 f28;            /* 0x28 flags (bit 31 set while the kind is written) */
} T1C3Rec; /* 0x2C */

/* a unit slot, D_004E5BE0.unit[k] (types.h Unit88, 0x88; tu_001BF8E0.c's T1BFU); also the
   template on the stack that func_001BFC90 makes an entry from */
typedef struct {
    u8 pad00[8];
    T1C3Rec *f08;       /* 0x08 unit-base record */
    u8 pad0C[8];
    u32 f14;            /* 0x14 index into D_004E5BE0.e */
    u8 pad18[8];
    f32 f20;            /* 0x20 direction */
    u8 pad24[4];
    T1C3XZ f28;         /* 0x28 x / z point */
    T1C3XZ f30;         /* 0x30 the same, used when flags & 0x20000 */
    T1C3XZ f38;         /* 0x38 goal point */
    u8 pad40[0x79 - 0x40];
    u8 f79;             /* 0x79 side */
    u8 pad7A[6];
    u32 flags;          /* 0x80 */
    u32 f84;            /* 0x84 */
} T1C3U; /* 0x88 */

#define T1C3_U(k)   ((T1C3U *)&D_004E5BE0.unit[k])
#define T1C3_POS(u) (((u)->flags & 0x20000) ? &(u)->f30 : &(u)->f28)

/* a battle entry, D_004E5BE0.e[k] (tu_001BF8E0.c's T1BFE, 0xC0) */
typedef struct T1C3E {
    u8 pad00[8];
    struct T1C3E *f08;  /* 0x08 the entry it targets */
    struct T1C3E *f0C;  /* 0x0C grab partner */
    Unit88 *f10;        /* 0x10 its unit */
    Chara *f14;         /* 0x14 its character */
    u8 pad18[0x30 - 0x18];
    T1C3XZ f30;         /* 0x30 */
    u8 pad38[0x68 - 0x38];
    UBaseRec *f68;      /* 0x68 its record */
    u8 pad6C[0xB8 - 0x6C];
    u32 fB8;            /* 0xB8 flags (bit 0: used) */
    u32 fBC;            /* 0xBC flags */
} T1C3E; /* 0xC0 */

#define T1C3_E(k)   ((T1C3E *)&D_004E5BE0.e[k])

/* the words past the end of types.h's Big4E5BE0 (tu_001BF8E0.c's T1BFSide): the two
   players' flag entries, reached from the block's base register (a cast view) */
typedef struct {
    u8 pad00000[0x168CC];
    T1C3E *flag[2];     /* 0x168CC (= D_004FC4AC) */
} T1C3Side;
#define T1C3_SIDE   ((T1C3Side *)&D_004E5BE0)

/* ---- data (all extern) ---- */

extern u32 D_004FC480[];        /* .bss: D_004E5BE0 + 0x168A0 (tu_001BF8E0.c) */
extern u32 D_004FC484[];
extern u32 D_004FC488[];
extern u32 D_004FC48C[];
extern T1C3E *D_004FC4AC[];     /* = T1C3_SIDE->flag (tu_001BF8E0.c, ScenePreBattle.c) */
extern int D_004FC4B4[];        /* .bss: frames to the next new unit, per side (tu_001BF8E0.c) */
extern int D_004FC4C0[];        /* .bss: the most units a side had (tu_001BF8E0.c) */
extern int D_004FC4CC[];        /* .bss: units per side (tu_001BF8E0.c) */
extern int D_004FC4D8[];        /* .bss: a timer per player (tu_001BF8E0.c, tu_001D5740.c) */
extern int D_004FC4E0[];        /* .bss: a unit index per player, 0x184 = none (tu_001D5740.c) */
extern f32 D_004FC4EC[];        /* .bss */
extern int D_004FC4F0[];        /* .bss */

/* ---- functions of other units ---- */

void func_00118E30(void *dst, void *src, u32 size);     /* tu_00118670: memcpy */
u8 *func_003525B0(int k);                               /* the save buffer */
u8 *func_001DD9B0(u8 *src);                             /* the load chain (tu_001DB650) */
u8 *func_00180FF0(u8 *src);
u8 *func_00181A80(u8 *src);
u8 *func_001DDAD0(u8 *dst);                             /* the save chain (tu_001DB650) */
u8 *func_001811C0(u8 *dst);
u8 *func_00181BE0(u8 *dst);
void func_00181CC0(void);
void func_001DDC10(void);
void func_00181410(void);
void func_00181420(void);
void func_001DDC20(void);
void func_00181CD0(void);
void func_001C3260(int on, f32 x);                      /* tu_001BF8E0.c */
void func_00191510(void *xz, void *pos);                /* Field.c */
T1C3E *func_001BFC90(T1C3U *t, T1C3E *src);             /* tu_001BF8E0.c (T1BFU *, T1BFE *) */
void func_001C1470(T1C3U *u);                           /* tu_001BF8E0.c (T1BFU *) */
void func_0016AF70(Chara *o, Chara *p, int k);          /* tu_00167600.c */
void func_0031F930(T1C3E *e, QVec *pos, f32 dir);       /* tu_0031EF00 (asm) */
void func_0020FB30(T1C3E *e, QVec *p);                  /* tu_0020ABD0.c (T20AE *) */
void func_0020FB70(T1C3E *e, T1C3XZ *p);                /* tu_0020ABD0.c (T20AE *, T20AXZ *) */
void func_001659F0(Chara *o, QVec *p);                  /* tu_001652F0 */
void func_00165A90(Chara *c);                           /* tu_001652F0 */
void func_001DBC10(Unit88 *u);                          /* tu_001DB650.h (asm) */
void func_001F9FC0(Unit88 *u);                          /* tu_001F6F20.c */

/* ---- helpers ---- */

/* min.s / max.s (tu_001BF8E0.c's t1bf_fmin / t1bf_fmax) */
static inline float t1c3_fmin(float a, float b) {
    float r;
    __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
static inline float t1c3_fmax(float a, float b) {
    float r;
    __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* ---- functions ---- */

/* the load of the pool (the reverse of func_001C39D0): the slot pointers, the list, its
   count, then per player the flag entry - a = 0 makes it again from a template on the stack
   (func_001BFC90) at the saved place and turn, with the record D_004C7850[0][0x24E + i] of
   kind k - 0x23C, grabbed (func_0016AF70) or set as the side's flag entry; the per-side
   counters; with a = 0 the escort entry is put back at its place, the units 2 and 3 of a
   finished duel are taken away and every unit is updated (func_001F9FC0).
   The source pointer is set in four statements (one statement of nested calls keeps a in
   s1 and src in s0: 83.7%); the kind byte through the u8 local v set before the flag test
   (98.1% without: the subtraction after the test); y = rot.y after func_001659F0 (the
   store of 0x54 below the call); (int) i in the indexes (no strength-reduced pointers) */
//@ func_001C3350 0x1C3350
void func_001C3350(int a)
{
    u8 *src;
    u32 i;
    T1C3E *e;
    int k;
    int h;
    int g;
    T1C3XZ xz;
    T1C3U tmp;
    QVec pos;
    QVec rot;

    src = func_003525B0(2);
    src = func_001DD9B0(src);
    src = func_00180FF0(src);
    src = func_00181A80(src);
    func_00118E30(D_004FC480, src, 4);
    func_00118E30(D_004FC484, src + 4, 4);
    func_00118E30(D_004FC488, src + 8, 4);
    func_00118E30(D_004FC48C, src + 0xC, 4);
    src += 0x10;
    for (i = 0; i < D_004E5BE0.n; i++) {
        func_00118E30(&k, src, 4);
        D_004E5BE0.list[i] = &D_004E5BE0.unit[k];
        src += 4;
    }
    for (; i < 6; i++) {
        src += 4;
    }
    func_00118E30(&D_004E5BE0.n, src, 4);
    src += 4;
    for (i = 0; i < 2; i++) {
        func_00118E30(&k, src, 4);
        if (k != -1) {
            func_00118E30(&g, src + 4, 4);
            func_00118E30(&h, src + 8, 4);
            func_00118E30(&pos, src + 0xC, 0x10);
            func_00118E30(&rot, src + 0x1C, 0x10);
            src += 0x2C;
            if (a == 0) {
                func_00191510(&xz, &pos);
                tmp.f28.x = xz.x;
                tmp.f28.z = xz.z;
                tmp.f30.x = xz.x;
                tmp.f30.z = xz.z;
                tmp.f20 = wrap_h(rot.y);
                tmp.f79 = 0;
                tmp.f84 = 0;
                tmp.flags = 0;
                {
                    T1C3Rec *r = (T1C3Rec *)&D_004C7850[0][(int)i + 0x24E];
                    u8 v;

                    r->f28 |= 0x80000000;
                    v = k - 0x23C;
                    if (r->f28 & 0x80000000) {
                        r->f08 = v;
                    }
                    r->f28 &= ~0x80000000;
                    tmp.f08 = r;
                }
                e = func_001BFC90(&tmp, NULL);
                e->f30 = *T1C3_POS(&tmp);
                if (g) {
                    func_0016AF70(&D_00484350[(int)i], e->f14, 1);
                } else {
                    T1C3E **p = &T1C3_SIDE->flag[(int)i];

                    if ((T1C3Bool)(*p != NULL)) {
                        (*p)->fB8 &= ~0x60000;
                        (*p)->fBC &= ~0x1000000;
                        *p = NULL;
                    }
                    e->fB8 |= (i == 0) ? 0x20000 : 0x40000;
                    *p = e;
                }
                if (h) {
                    T1C3E *q = T1C3_E(i);

                    e->fBC |= 0x1000000;
                    if (e->f08 != q) {
                        e->fBC &= ~2;
                    }
                    e->f08 = q;
                }
            }
        } else {
            src += 0x2C;
        }
    }
    func_00118E30(D_004FC4B4, src, 0xC);
    func_00118E30(D_004FC4C0, src + 0xC, 0xC);
    func_00118E30(D_004FC4CC, src + 0x18, 0xC);
    func_00118E30(D_004FC4D8, src + 0x24, 8);
    func_00118E30(D_004FC4E0, src + 0x2C, 8);
    if (a != 0) {
        return;
    }
    func_00118E30(&k, src + 0x34, 4);
    if (k != -1) {
        T1C3U *u = T1C3_U(k);

        func_001C1470(u);
        e = T1C3_E(u->f14);
        func_00118E30(&pos, src + 0x38, 0x10);
        func_00118E30(&rot, src + 0x48, 0x10);
        if (u->f84 & 0x40000) {
            func_0031F930(e, &pos, rot.y);
            func_0020FB30(e, &pos);
        } else {
            Chara *c = e->f14;
            f32 y;

            func_001659F0(c, &pos);
            y = rot.y;
            c->m.f58 = y;
            c->m.b9C_0 = 0;
            c->f50.y = y;
            func_0020FB70(e, &u->f38);
        }
        func_00191510(&xz, &pos);
        e->f30 = xz;
        u->f28 = xz;
        u->f30 = xz;
        e->fBC &= ~0x10000A;
        e->fBC |= 4;
    }
    for (i = 0; i < 2; i++) {
        Unit88 *v = &D_004E5BE0.unit[(int)i + 2];

        if ((v->flags & 1) && (v->flags & 6)) {
            e = T1C3_E((int)i + 2);
            func_00165A90(e->f14);
            func_001DBC10(v);
            func_001F5C10(v);
            e->fBC = 0;
            e->fB8 = 0;
        }
    }
    {
        Unit88 *v = D_004E5BE0.unit;

        for (i = 0; i < 0x184; i++, v++) {
            func_001F9FC0(v);
        }
    }
}

/* the save of the pool: the slot pointers, the list (6 slots), its count, the two players'
   flag entries (record, grabbed, flag 0x1000000, position, rotation; -1 for none), the
   per-side counters, then the first entry of the second pool part that is used, not gone
   and has flag 0x8000 (its unit, position and rotation; -1 for none) */
//@ func_001C39D0 0x1C39D0
u8 *func_001C39D0(u8 *dst)
{
    u32 i;
    T1C3E *e;
    int k;
    int f;

    dst = func_00181BE0(func_001811C0(func_001DDAD0(dst)));
    func_00118E30(dst, D_004FC480, 4);
    func_00118E30(dst + 4, D_004FC484, 4);
    func_00118E30(dst + 8, D_004FC488, 4);
    func_00118E30(dst + 0xC, D_004FC48C, 4);
    dst += 0x10;
    for (i = 0; i < D_004E5BE0.n; i++) {
        k = D_004E5BE0.list[i] - D_004E5BE0.unit;
        func_00118E30(dst, &k, 4);
        dst += 4;
    }
    for (; i < 6; i++) {
        dst += 4;
    }
    func_00118E30(dst, &D_004E5BE0.n, 4);
    dst += 4;
    /* `(int)i` keeps the index out of strength reduction (the base is computed in each pass);
       the test through the enum materialises `sltu; beqz` (plain `e != NULL`: one `beqz`) */
    for (i = 0; i < 2; i++) {
        e = T1C3_SIDE->flag[(int)i];
        if ((T1C3Bool)(e != NULL)) {
            k = e->f68 - D_004C7850[0];
            func_00118E30(dst, &k, 4);
            f = e->f0C != NULL;
            func_00118E30(dst + 4, &f, 4);
            f = e->fBC & 0x1000000;
            func_00118E30(dst + 8, &f, 4);
            func_00118E30(dst + 0xC, &e->f14->f90, 0x10);
            func_00118E30(dst + 0x1C, &e->f14->f50, 0x10);
            dst += 0x2C;
        } else {
            k = -1;
            func_00118E30(dst, &k, 4);
            dst += 0x2C;
        }
    }
    func_00118E30(dst, D_004FC4B4, 0xC);
    func_00118E30(dst + 0xC, D_004FC4C0, 0xC);
    func_00118E30(dst + 0x18, D_004FC4CC, 0xC);
    func_00118E30(dst + 0x24, D_004FC4D8, 8);
    func_00118E30(dst + 0x2C, D_004FC4E0, 8);
    for (i = 0, e = T1C3_E(4); i < 0x8F; i++, e++) {
        if ((e->fB8 & 1) && !(e->fB8 & 2) && (e->fB8 & 0x8000)) {
            break;
        }
    }
    if (i < 0x8F) {
        k = e->f10 - D_004E5BE0.unit;
        func_00118E30(dst + 0x34, &k, 4);
        func_00118E30(dst + 0x38, &e->f14->f40, 0x10);
        func_00118E30(dst + 0x48, &e->f14->f50, 0x10);
        dst += 0x58;
    } else {
        k = -1;
        func_00118E30(dst + 0x34, &k, 4);
        dst += 0x58;
    }
    return dst;
}

/* the pool's end */
//@ func_001C3D80 0x1C3D80
void func_001C3D80(void)
{
    func_00181CC0();
    func_001DDC10();
    func_00181410();
}

/* the stage list of chapter s (D_00378680 + 0x1400, 14-byte rows: up to six stages below
   0x54, the last stage at 6; SceneStageSel.c reads the same rows): the place of stage k in
   it, -1 when it is not there. The returns of the inline give the original's `bne; nop;
   b` (a `goto` out of the loop: one `beq`) */
static inline int t1c3_find(int k, int s) {
    u8 *tb = D_00378680 + s * 14 + 0x1400;
    int i;

    for (i = 0; i < 6; i++) {
        if (tb[i] >= 0x54) {
            break;
        }
        if (tb[i] == k) {
            return i;
        }
    }
    if (tb[6] == k) {
        return i;
    }
    return -1;
}

/* the pool's start: clear it, the view distance 7500, the entry limit SPR 0x164 (0x8F, less
   by the difficulty D_004E18C5) and the unit size factor D_004FC4EC */
/* opt_rebuildconditionals off (the pragma sweep; without it 95.0%: the stage search's
   k / i in a1 / a2 instead of a3 / a1, whatever the declarations and inline forms) */
#pragma push
#pragma opt_rebuildconditionals off
//@ func_001C3DB0 0x1C3DB0
void func_001C3DB0(void)
{
    f32 f;

    func_00181420();
    func_001DDC20();
    func_00181CD0();
    func_001C3260(0, 7500.0f);
    D_004E5BE0.n = 0;
    D_004FC4AC[0] = NULL;
    D_004FC4D8[0] = 0;
    D_004FC4E0[0] = 0x184;
    D_004FC4AC[1] = NULL;
    D_004FC4D8[1] = 0;
    D_004FC4E0[1] = 0x184;
    D_004FC4E0[2] = 0x184;
    D_004FC4B4[0] = 0;
    D_004FC4C0[0] = 0;
    D_004FC4B4[1] = 0;
    D_004FC4C0[1] = 0;
    D_004FC4B4[2] = 0;
    D_004FC4C0[2] = 0;
    if (D_004E2F70[0] & 4) {
        SPR(int, 0x164) = 0x8F;
        f = t1c3_fmin(5.0f, 1.0f + 0.01f * t1c3_fmax(0.0f, (f32)(D_004E2FA8[0] - 60)));
    } else if (D_004E2F70[0] & 8) {
        SPR(int, 0x164) = 0x8F;
        f = 1.0f;
    } else {
        switch (D_004E18C5[0]) {
        case 0:
            SPR(int, 0x164) = 0x23;
            f = 0.5f;
            break;
        case 1:
            SPR(int, 0x164) = 0x2F;
            f = 1.0f;
            break;
        case 2:
            SPR(int, 0x164) = 0x47;
            f = 1.0f;
            break;
        case 3: {
            f32 x;
            int k;
            int s;

            SPR(int, 0x164) = 0x8F;
            if (D_004E2DC0[0] == 0) {
                s = D_004E2DC4[0];
                k = stg_cur();
                x = 1.0f + (f32)t1c3_find(k, s);
            } else {
                x = (f32)D_004E2F94[0];
            }
            /* its own statement: no madd */
            x = x * 0.5f;
            f = t1c3_fmax(1.0f, 1.0f + x);
            break;
        }
        default:
            SPR(int, 0x164) = 0x8F;
            f = 1.0f;
            break;
        }
    }
    D_004FC4EC[0] = f;
    D_004FC4F0[0] = 1;
}
#pragma pop
