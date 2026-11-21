/* ObjAction.c -- 0x2B9890-0x2BBF00 (46 functions, 0x2670 bytes).
   Batch 5 decomp (staging); functions tagged "//@ name 0xADDR" for tools/mwcc_try.py.
   Stage-object actions: a table of 30 action types (D_0038DDC0, 0x30 bytes each, callbacks),
   per-stage action entries (D_0039C71C, 3 bytes), 50 running action slots (D_005C4820).
   Status: 37/46 MATCH (harness defaults, --data clean); 6 parked under #if 0 (func_002B9890,
   func_002B9B40, func_002BA400, func_002BA650, func_002BB340, func_002BB4A0), 2 VU0 skipped
   (func_002BA170, func_002BA210), 1 not attempted (func_002BBB60). See docs/notes/batch5.md.

   Data of this unit:
     .rodata 0x38E360 u8[4] {0,1,2,3} (func_002BA030), 0x38E368 u8[4] {0,1,2,3}
             (func_002BA080) -- function-local static const tables, emitted by the C
             0x38E370 "ObjAction.c" (func_002BB7F0); 0x38E37C "" (user unknown, not emitted)
             0x38DDB0 u8[16] {0x11, 0...} (parked func_002BA400, index a0-1)
             0x38DDC0 ActType[30] (0x5A0, function pointers into other units) -- extern
     .sbss   0x39C71C..0x39C744 (10 objects, all extern)
     .bss    0x5C1F20 u8[0x100], 0x5C2020 u8[0x2800], 0x5C4820 ActSlot[50] -- extern */

#include "common.h"
#include "linkdata.h"
#include "types.h"

/* Stage object (0x70 bytes), array at *(Obj **)0x700001D0 (scratchpad) */
typedef struct Obj {
    u8 pad00[0x54];
    u16 f54;      /* 0x54 */
    u8 pad56[0x5B - 0x56];
    u8 f5B;       /* 0x5B bit index tested against func_002B9B40's mask */
    u8 pad5C[0x69 - 0x5C];
    u8 f69;       /* 0x69 flags (0x40) */
    u8 f6A;       /* 0x6A ActSlot index, 0xFF = none */
    u8 pad6B[0x70 - 0x6B];
} Obj;

/* 0x0C bytes, StageInfo.f10C[] */
typedef struct {
    u8 pad0[0xB];
    u8 fB;        /* 0x0B 0xFF = unused */
} StageEnt;

/* *D_0039C4E8 (owner unknown) */
typedef struct StageInfo {
    u8 pad000[0x10A];
    u8 f10A;          /* 0x10A number of f10C entries */
    u8 pad10B;
    StageEnt *f10C;   /* 0x10C */
} StageInfo;

/* linked list returned by func_00194990 (grid cell -> objects) */
typedef struct ObjNode {
    u32 id;               /* 0x00 index into OBJ_ARRAY */
    struct ObjNode *next; /* 0x04 */
} ObjNode;

/* 0x0C bytes, table D_005C4820 */
typedef struct {
    struct Obj *obj; /* 0x00 */
    float f4;     /* 0x04 timer, += D_0039C730 per frame */
    u8 f8;        /* 0x08 state, 0x1E = free */
    u8 f9;        /* 0x09 */
    u8 padA[2];
} ActSlot;
#define ACT_SLOT_FREE 0x1E
#define ACT_NUM_SLOTS 50

/* 3-byte action entry, array at D_0039C71C */
typedef struct {
    u8 type;      /* 0x00 index into D_0038DDC0 */
    u8 f1;
    u8 f2;
} ActEnt;

typedef int (*ActFn)();

/* context passed through the f14 iterator to func_002BAE20 / func_002BACF0 (stack, 8 bytes) */
typedef struct {
    int i;        /* 0x00 action entry index */
    u8 a1;        /* 0x04 */
} ActCtx;

/* 0x30 bytes, .rodata table D_0038DDC0 */
typedef struct {
    ActFn f00;    /* 0x00 init(data, size), called by func_002BB7F0 */
    ActFn f04;
    void *f08;
    void *f0C;
    int f10;
    void *f14;
    void *f18;
    void *f1C;
    void *f20;
    void *f24;
    ActFn f28;
    void *f2C;
} ActType;

extern const ActType D_0038DDC0[];
/* the cast keeps the member offset in the load (lw 0x28(v1)), docs/notes/pilot1.md 12 */
#define ACT_TYPE(t) (((ActType *)D_0038DDC0)[t])

#define OBJ_ARRAY (*(Obj **)0x700001D0)
#define OBJ_SEEN ((u8 *)0x700001E0) /* scratchpad bit array, 0x50 bytes */

extern ActEnt *D_0039C71C;
extern u8 D_0039C720[4];
extern u8 *D_0039C724;
extern u8 *D_0039C728;
extern float D_0039C72C;
extern float D_0039C730;
extern u8 *D_0039C734;
extern u8 *D_0039C738;
extern ActSlot **D_0039C73C;
extern u32 D_0039C740;

extern u8 D_005C1F20[];
extern u8 D_005C2020[];
extern u8 D_0058DBA0[];
extern struct StageInfo *D_0039C4E8;
extern ActSlot D_005C4820[];
extern int D_004E2F7C[];

extern u8 func_002081B0(u16, int);
extern void func_00190350(u8);
extern u32 func_00196F70(void);
extern void func_00118920(void *p, int size);
extern struct ObjNode *func_00194990();
extern void func_0030AB90(void);
extern u8 *func_003525B0(int);
extern void func_00118E30(void *dst, void *src, u32 n);
extern void func_00250F30(void);
extern u8 *func_0030AAB0(void);
extern u8 *func_0030AAC0(void);
extern void func_001FD2A0(void);
extern void func_001FCFA0(Obj *, int);
extern int func_00309B10(int);
extern void func_00118950(void *p, int c, u32 n);
extern void func_00302410(void);
extern void func_00303010(void);
extern void func_00307DB0(void);
extern void func_00308250(void);
extern void func_00305F50(void);
extern void func_00308FE0(void);
extern void func_0030A330(void);
extern void func_0030AB40(void);

int func_002B9890(Obj *o, int a1);
int func_002B9B40(int a0, u8 *p1, u8 *p2, int (*cb)(Obj *, u8 *), u8 *ctx);
void func_002BA9E0(Obj *o, int a1);
void func_002BB640(void);
void func_002BB1C0(int i, int a1);
void func_002BB340(int i, int a1);
int func_002BAFE0(int i, int a1);
int func_002BAE20();
int func_002BACF0();
void func_002BB7F0(void);
void func_002BB8D0(void);
void func_002BBB60(void);

/* bit n of the bit arrays D_0039C734 / D_0039C738 (bit 0 is never set) */
static inline int bit734(int n)
{
    u8 *bits = D_0039C734;
    u8 b;

    if (n == 0) {
        return 0;
    }
    b = bits[n / 8];
    return ((1U << (n % 8)) & b) != 0;
}

static inline int bit738(int n)
{
    u8 *bits = D_0039C738;
    u8 b;

    if (n == 0) {
        return 0;
    }
    b = bits[n / 8];
    return ((1U << (n % 8)) & b) != 0;
}

/* "flip" test of action entry i: f1 != 0 in mode 2 of D_004E2DC0, else f1 == 1
   (u32 parameter: an int one changes func_002BB4A0's loop) */
static inline int act_flip(u32 i)
{
    int f1 = D_0039C71C[i].f1;

    return D_004E2DC0[0] == 2 ? f1 != 0 : f1 == 1;
}

/* 1 for a1 = 0 / 2, 0 for 1 / 3 and anything else */
static inline int act_on(u8 a1)
{
    int on;

    switch (a1) {
    case 0:
    case 2:
        on = 1;
        break;
    case 1:
    case 3:
        on = 0;
        break;
    default:
        on = 0;
        break;
    }
    return on;
}

void func_002BA8C0(Obj *o, int a1, int a2);

/* PARKED func_002B9890 (0x2B0): 7 bad of 172 (96.0%), 6 runs. Residual: the same switch-join
   delay-slot difference as func_002BB340: the original ends the flip switch with
   `b L9AC; andi a1,a1,0xFF` (default case: `b join; nop`), MWCC here puts the andi before the
   b, fills the b's delay slot from its target and copies the andi into the default branch.
   Found on the way: a1 is int (masked at each u8 use), else-path k = (u8)a1, the last argument
   needs the separate `f = o->f69 & 1; ... !f`. */
#if 0
//@ func_002B9890 0x2B9890
static inline u8 flip_dir(u8 kk)
{
    switch (kk) {
    case 0:
        kk = 1;
        break;
    case 2:
        kk = 3;
        break;
    case 1:
        kk = 0;
        break;
    case 3:
        kk = 2;
        break;
    }
    return kk;
}

int func_002B9890(Obj *o, int a1)
{
    u8 n = func_002081B0(o->f54, 10);
    u8 type;
    int k;
    const ActType *t;
    int f;

    if (bit738(n)) {
        type = D_0039C71C[n].type;
        if (act_flip(n)) {
            k = flip_dir(a1);
        } else {
            k = (u8)a1;
        }
        t = &D_0038DDC0[type];
        if (t->f1C == NULL || ((ActFn)t->f1C)(o, k)) {
            if (act_on(a1)) {
                if (type == 0) {
                    func_001FCFA0(o, 1);
                } else {
                    o->f69 |= 6;
                }
                if (t->f10 & 1) {
                    o->f69 |= 8;
                }
            } else {
                if (type == 0) {
                    func_001FCFA0(o, 0);
                } else {
                    o->f69 &= 0xF9;
                }
                if (t->f10 & 1) {
                    o->f69 &= 0xF7;
                }
            }
            f = o->f69 & 1;
            func_002BA8C0(o, act_on(a1), !f);
            return 1;
        }
    }
    return 0;
}
#endif

/* PARKED func_002B9B40 (0x2A0): 20 bad of 165 (89.7%), 4 runs. Residual: register/stack
   allocation only -- p1[0] is loaded into a3 (original v1, after p2[0]) and the spilled a0
   lands at sp+0xBC (original sp+0xB0); everything else lines up. Tried: 4 declaration orders,
   compare operand order, locals for p1[0]/p2[0]. */
#if 0
//@ func_002B9B40 0x2B9B40
int func_002B9B40(int a0, u8 *p1, u8 *p2, int (*cb)(Obj *, u8 *), u8 *ctx)
{
    ObjNode *n;
    int x1;
    int y1;
    int y;
    int x;
    int x0;
    u8 mask;
    u8 *bp;
    u8 m;
    Obj *o;
    u8 k;
    u32 id;

    if (p1[0] == p2[0]) {
        mask = 5;
        x0 = p1[0] * 10 + 1;
        x1 = x0 + 8;
        y = (p1[1] + p2[1]) * 5 + 3;
        y1 = y + 4;
    } else {
        mask = 10;
        x0 = (p1[0] + p2[0]) * 5 + 3;
        x1 = x0 + 4;
        y = p1[1] * 10 + 1;
        y1 = y + 8;
    }
    func_00118920(OBJ_SEEN, 0x50);
    for (; y < y1; y++) {
        for (x = x0; x < x1; x++) {
            for (n = func_00194990(a0, x, y); n; n = n->next) {
                id = n->id;
                bp = OBJ_SEEN + (id >> 3);
                m = 1 << (id & 7);
                if (!(m & *bp)) {
                    *bp |= m;
                    o = &OBJ_ARRAY[id];
                    k = func_002081B0(o->f54, 10);
                    if (bit738(k)) {
                        if (!(D_0038DDC0[D_0039C71C[k].type].f10 & 2) || (mask & (1 << o->f5B))) {
                            if (!cb(o, ctx)) {
                                return 0;
                            }
                        }
                    }
                }
            }
        }
    }
    return 1;
}
#endif

//@ func_002B9DE0 0x2B9DE0
int func_002B9DE0(Obj *o, u8 *ctx)
{
    if (func_002B9890(o, ctx[0])) {
        ctx[1]++;
    }
    return 1;
}

//@ func_002B9E20 0x2B9E20
void func_002B9E20(Obj *o)
{
    if (func_002081B0(o->f54, 10) == 0x6E) {
        o->f69 |= 0x40;
    }
}

//@ func_002B9E70 0x2B9E70
void func_002B9E70(u8 *pos)
{
    ObjNode *n;
    int x;
    int y1;
    int y;
    int x1;
    int x0;
    u8 *bp;
    u8 m;

    x0 = pos[0] * 10 + 2;
    x1 = x0 + 6;
    y = pos[1] * 10 + 2;
    y1 = y + 6;
    func_00118920(OBJ_SEEN, 0x50);
    for (; y < y1; y++) {
        for (x = x0; x < x1; x++) {
            for (n = func_00194990(0, x, y); n; n = n->next) {
                bp = OBJ_SEEN + (n->id >> 3);
                m = 1 << (n->id & 7);
                if (!(m & *bp)) {
                    *bp |= m;
                    func_002B9E20(&OBJ_ARRAY[n->id]);
                }
            }
        }
    }
}

//@ func_002B9FC0 0x2B9FC0
void func_002B9FC0(void)
{
    u32 i;
    u32 n;

    i = 0;
    n = func_00196F70();
    for (; i < n; i++) {
        func_002B9E20(&OBJ_ARRAY[i]);
    }
}

//@ func_002BA030 0x2BA030
int func_002BA030(int a0, u8 *p1, u8 *p2, u8 a3)
{
    static const u8 D_0038E360[4] = { 0, 1, 2, 3 };
    u8 ctx[2];

    ctx[0] = D_0038E360[a3];
    ctx[1] = 0;
    func_002B9B40(a0, p1, p2, func_002B9DE0, ctx);
    return ctx[1] != 0;
}

//@ func_002BA080 0x2BA080
void func_002BA080(int mode, u8 a1)
{
    static const u8 D_0038E368[4] = { 0, 1, 2, 3 };
    u32 i;
    u32 n;
    Obj *o;

    /* switches: `mode == 0 || mode == 1` is merged into one sltiu */
    switch (mode) {
    case 0:
    case 1:
        func_00190350(a1);
    }
    switch (mode) {
    case 0:
    case 2:
        n = func_00196F70();
        for (i = 0; i < n; i++) {
            o = &OBJ_ARRAY[i];
            if (func_002081B0(o->f54, 10) == 2) {
                func_002B9890(o, D_0038E368[a1]);
            }
        }
    }
}

/* SKIPPED (VU0) func_002BA170 (0xA0): func_002BA170(int a0, u8 *p1, u8 *p2, int a3, float *t0):
   writes (p2[0]-p1[0], 0, p2[1]-p1[1], 0) as floats to t0[0..3], then a VU0 cross product with
   the scratchpad vector at 0x70000010 (lqc2 / vopmula / vopmsub / vsub.w / sqc2) into a 16-byte
   stack vector, and calls func_002B9B40(a0, p1, p2, func_002BA210, &ctx) with
   ctx = { vec, a3, t0, 0 } at sp+0x10..0x2C. */

/* SKIPPED (VU0) func_002BA210 (0x1F0): func_002B9B40 callback (Obj *, ctx *): reads the object's
   matrix via func_002081F0(o->f54) and transforms points with lqc2 vf1-vf4 / vmula / vmadd /
   sqc2, qmtc2.ni, side tests against ctx's vector (calls func_002BA9E0/func_002BA8C0-like
   flag updates). */

/* PARKED func_002BA400 (0x240): 56 bad of 141 (65.2%), 5 runs. Residuals: (1) the j loop has
   the same unfolded guard / no strength reduction as func_002BB4A0 and func_002BA650 (here
   s3 = 1, `sltu at,s3,v1`; i*3 recomputed), which also costs one s-register (frame 0x80 vs
   0x70); (2) the k loop guard `slti at,s0,0x30` is kept after the two `k = 0` paths; (3)
   D_004E2DC0 is re-read for the 0x54/0x55 override (CSE'd here). Experiment: `#pragma
   opt_propagation off` + `opt_strength_reduction off` reproduces (1)/(2) here (25 bad) but
   makes func_002BB4A0 / func_002BA650 worse, so it is not the explanation. */
#if 0
//@ func_002BA400 0x2BA400
void func_002BA400(int a0, int a1)
{
    static const u8 D_0038DDB0[16] = { 0x11 };
    u8 type;
    const ActType *t;
    u32 j;
    int idx;
    int r;
    int sel;
    int k;

    if (a0 >= 0 && a0 <= 0) {
        D_0039C720[a0] = a1;
    } else if (a0 > 0 && a0 < 2) {
        type = D_0038DDB0[a0 - 1];
        t = &D_0038DDC0[type];
        if (t->f28) {
            for (j = 1; j < D_0039C740; j++) {
                if (D_0039C71C[j].type == type) {
                    t->f28(j, &D_0039C71C[j].f2, (u8)a1);
                }
            }
        }
    }
    if (a0 == 1) {
        if (a1 < 3) {
            if (D_004E2DC0[0] == 2) {
                idx = D_004E2DC8[D_004E2FA8[0] % 5];
            } else {
                idx = D_004E2DC8[0];
            }
            if (D_004E2DC0[0] == 2) {
                idx = 0x54;
            } else if (D_004E2DC0[0] == 3) {
                idx = 0x55;
            }
            sel = func_00309B10(((u8 *)&D_004C7844[0][idx])[8 + a1]); /* Info64 +8: u8[3] */
            if (sel) {
                func_002BB340(sel, 2);
            }
        } else {
            sel = 0;
        }
        for (k = 0; k < 48; k++) {
            r = func_00309B10(k);
            if (r && r != sel) {
                func_002BB340(r, 3);
            }
        }
    }
}
#endif

//@ func_002BA640 0x2BA640
u8 func_002BA640(int i)
{
    return D_0039C720[i];
}

/* PARKED func_002BA650 (0x180): 18 bad of 96 (85.4%), 5 runs. Residuals: (1) the original
   materialises 0x100000 first (`lui a0` at +0xC, `and s0,v1,a0`); (2) the unlink loop keeps
   j = 0 in a register for the guard (`sltu at,a3,a2`, not folded to `beqz n`) and recomputes
   j*4 every iteration (no strength reduction) -- the same loop shape as func_002BB4A0.
   Tried: operand orders, int/u32 j, inline accessor, loop in an inline helper, -O2/-O3. */
#if 0
//@ func_002BA650 0x2BA650
void func_002BA650(void)
{
    u32 fl = D_004E2F70[0] & 0x100000;
    ActSlot *s = D_005C4820;
    int i;
    u32 j;
    const ActType *t;

    for (i = 0; i < ACT_NUM_SLOTS; i++, s++) {
        if (s->f8 == ACT_SLOT_FREE) {
            continue;
        }
        t = &D_0038DDC0[s->f8];
        if (fl && (t->f10 & 8)) {
            if (t->f2C) {
                ((ActFn)t->f2C)(s);
            }
            continue;
        }
        if (!(t->f10 & 0x10)) {
            D_0039C730 = *(float *)0x70000878;
            D_0039C72C = *(float *)0x70000874;
        } else {
            D_0039C730 = 1.0f / 60.0f;
            D_0039C72C = 60.0f;
        }
        s->f4 += D_0039C730;
        if (((ActFn)t->f18)(s)) {
            if (s->obj == NULL) {
                for (j = 0; j < D_0039C740; j++) {
                    if (D_0039C73C[j] == s) {
                        D_0039C73C[j] = NULL;
                        break;
                    }
                }
            } else {
                s->obj->f6A = 0xFF;
            }
            s->f8 = ACT_SLOT_FREE;
        }
    }
}
#endif

//@ func_002BA7D0 0x2BA7D0
ActSlot *func_002BA7D0(int i)
{
    return D_0039C73C[i];
}

//@ func_002BA7F0 0x2BA7F0
void func_002BA7F0(int i)
{
    ActSlot *s = func_002BA7D0(i);

    if (s) {
        s->f8 = 0x1E;
        D_0039C73C[i] = NULL;
    }
}

//@ func_002BA840 0x2BA840
ActSlot *func_002BA840(Obj *o)
{
    u8 idx = o->f6A;

    if (idx == 0xFF) {
        return NULL;
    }
    return &D_005C4820[idx];
}

//@ func_002BA880 0x2BA880
void func_002BA880(Obj *o)
{
    ActSlot *s = func_002BA840(o);

    if (s) {
        o->f6A = 0xFF;
        s->f8 = 0x1E;
    }
}

//@ func_002BA8C0 0x2BA8C0
void func_002BA8C0(Obj *o, int a1, int a2)
{
    if (a2) {
        func_002BA9E0(o, a1);
    } else if (a1) {
        func_002BA9E0(o, 1);
    } else {
        o->f69 |= 0x40;
    }
}

//@ func_002BA910 0x2BA910
void func_002BA910(Obj *o, int a1)
{
    if (bit738(func_002081B0(o->f54, 10))) {
        func_002BA8C0(o, o->f69 & 2, a1);
    } else if (a1) {
        o->f69 &= 0xB9;
    } else {
        o->f69 |= 0x46;
    }
}

//@ func_002BA9E0 0x2BA9E0
void func_002BA9E0(Obj *o, int a1)
{
    u8 n = func_002081B0(o->f54, 10);

    a1 = bit734(n) ? a1 : !a1;
    if (a1) {
        o->f69 &= ~0x40;
    } else {
        o->f69 |= 0x40;
    }
}

//@ func_002BAAA0 0x2BAAA0
ActSlot *func_002BAAA0(int i, int a1)
{
    u8 type = D_0039C71C[i].type;
    u8 j;
    ActSlot *s;

    if (func_002BA7D0(i)) {
        return NULL;
    }
    for (j = 0; j < ACT_NUM_SLOTS; j++) {
        s = &D_005C4820[j];
        if (s->f8 == ACT_SLOT_FREE) {
            s->obj = NULL;
            s->f4 = 0;
            s->f8 = type;
            s->f9 = a1;
            D_0039C73C[i] = s;
            return s;
        }
    }
    return NULL;
}

//@ func_002BAB70 0x2BAB70
ActSlot *func_002BAB70(int a0, Obj *o, int a2)
{
    u8 i;
    ActSlot *s;

    if (o->f6A != 0xFF) {
        return NULL;
    }
    for (i = 0; i < ACT_NUM_SLOTS; i++) {
        s = &D_005C4820[i];
        if (s->f8 == ACT_SLOT_FREE) {
            s->obj = o;
            s->f4 = 0;
            s->f8 = a0;
            s->f9 = a2;
            o->f6A = i;
            return s;
        }
    }
    return NULL;
}

//@ func_002BABF0 0x2BABF0
int func_002BABF0(int i)
{
    ActFn f = ACT_TYPE(D_0039C71C[i].type).f04;

    if (f == NULL) {
        return 0;
    }
    return f(i);
}

//@ func_002BAC50 0x2BAC50
int func_002BAC50(int i, Obj *o, u32 flags)
{
    ActEnt *e = &D_0039C71C[i];

    if (flags & 4) {
        if (func_002081B0(o->f54, 10) != i) {
            return 0;
        }
    }
    if (D_0038DDC0[e->type].f1C == NULL) {
        return 0;
    }
    return 1;
}

//@ func_002BACF0 0x2BACF0
int func_002BACF0(int idx, ActCtx *c)
{
    Obj *o = &OBJ_ARRAY[idx];
    const ActType *t = &D_0038DDC0[D_0039C71C[c->i].type];
    int flag;
    int on;

    if (func_002BAC50(c->i, o, t->f10)) {
        flag = (t->f10 & 1) != 0;
        if (((ActFn)t->f1C)(o, c->a1)) {
            if (flag) {
                switch (c->a1) {
                case 0:
                case 2:
                    on = 1;
                    break;
                case 1:
                case 3:
                    on = 0;
                    break;
                default:
                    on = 0;
                    break;
                }
                if (on) {
                    o->f69 |= 8;
                } else {
                    o->f69 &= ~8;
                }
            }
            return 1;
        }
    }
    return 0;
}

//@ func_002BAE20 0x2BAE20
int func_002BAE20(int idx, ActCtx *c)
{
    Obj *o = &OBJ_ARRAY[idx];
    const ActType *t = &D_0038DDC0[D_0039C71C[c->i].type];
    int f8;
    int g;
    int on;

    if (func_002BAC50(c->i, o, t->f10)) {
        g = (D_0039C728[idx] & 8) != 0;
        f8 = o->f69 & 8;
        switch (c->a1) {
        case 0:
        case 2:
            on = 1;
            break;
        case 1:
        case 3:
            on = 0;
            break;
        default:
            on = 0;
            break;
        }
        if (on) {
            if (f8 || !g) {
                return 0;
            }
        } else {
            if (!f8 || g) {
                return 0;
            }
        }
        return ((ActFn)t->f1C)(o, c->a1);
    }
    return 0;
}

//@ func_002BAF70 0x2BAF70
int func_002BAF70(int mode, u8 a1)
{
    u8 k;

    switch (a1) {
    case 0:
        k = 0;
        break;
    case 1:
        k = 1;
        break;
    case 2:
        k = 2;
        break;
    case 3:
        k = 3;
        break;
    default:
        k = 4;
        break;
    }
    func_002BA080(mode, k);
    return 0;
}

//@ func_002BAFE0 0x2BAFE0
int func_002BAFE0(int i, int a1)
{
    ActCtx ctx;
    ActEnt *e;
    const ActType *t;
    int r;
    int ok;

    ctx.a1 = a1;
    ctx.i = i;
    e = &D_0039C71C[i];
    t = &D_0038DDC0[e->type];
    if (t->f08 == NULL || ((ActFn)t->f08)(i, &e->f2, a1)) {
        if (t->f14) {
            r = ((ActFn)t->f14)(&e->f2, func_002BACF0, &ctx);
            ok = r && (t->f0C == NULL || ((ActFn)t->f0C)(i, &e->f2, a1));
            if (ok) {
                return r;
            } else {
                r = 0;
                return r;
            }
        }
    }
    return 0;
}

//@ func_002BB110 0x2BB110
void func_002BB110(int i)
{
    ActEnt *e = &D_0039C71C[i];
    const ActType *t = &D_0038DDC0[e->type];

    if (t->f10 & 1) {
        func_002BB1C0(i, 2);
        func_002BB1C0(i, 3);
    }
    if (t->f24) {
        ((ActFn)t->f24)(i, &e->f2, D_0039C724[i]);
    }
}

//@ func_002BB1C0 0x2BB1C0
void func_002BB1C0(int i, int a1)
{
    ActCtx ctx;
    ActEnt *e;
    const ActType *t;

    ctx.a1 = a1;
    ctx.i = i;
    e = &D_0039C71C[i];
    t = &D_0038DDC0[e->type];
    if (t->f08) {
        if (!((ActFn)t->f08)(i, &e->f2, a1)) {
            return;
        }
    }
    if (t->f14) {
        if (((ActFn)t->f14)(&e->f2, func_002BAE20, &ctx)) {
            if (t->f0C) {
                ((ActFn)t->f0C)(i, &e->f2, a1);
            }
        }
    }
}

//@ func_002BB2A0 0x2BB2A0
int func_002BB2A0(int n)
{
    u8 *bits = D_0039C738;
    u8 b;

    if (n == 0) {
        return 0;
    }
    b = bits[n / 8];
    return ((1U << (n % 8)) & b) != 0;
}

//@ func_002BB300 0x2BB300
u8 *func_002BB300(int i)
{
    return &D_0039C71C[i].f2;
}

//@ func_002BB320 0x2BB320
u8 func_002BB320(int i)
{
    return D_0039C71C[i].type;
}

/* PARKED func_002BB340 (0xF0): 9 bad of 58 (84.7%), 8 runs. Residual: the switch join is
   `b L414; andi a1,a2,0xFF` + `nop` in the default case's delay slot in the original; MWCC
   here moves the andi before the b and copies it into the default branch's delay slot.
   Tried: u8/int param, k as u8/int/u32 local, reusing a1, two calls, ternary/if flag,
   default case, switch on (u8)a1, cast at the call. */
#if 0
//@ func_002BB340 0x2BB340
void func_002BB340(int i, int a1)
{
    int f1;

    if (i < 0) {
        return;
    }
    if (i < 3) {
        func_002BAF70(i, a1);
        return;
    }
    if ((u32)i >= D_0039C740) {
        return;
    }
    f1 = D_0039C71C[i].f1;
    if (D_004E2DC0[0] == 2 ? f1 != 0 : f1 == 1) {
        u8 k = a1;
        switch (k) {
        case 0:
            k = 1;
            break;
        case 2:
            k = 3;
            break;
        case 1:
            k = 0;
            break;
        case 3:
            k = 2;
            break;
        }
        a1 = k;
    } else {
        a1 = (u8)a1;
    }
    func_002BAFE0(i, a1);
}
#endif

//@ func_002BB430 0x2BB430
void func_002BB430(int i, int a1)
{
    ActEnt *e = &D_0039C71C[i];
    ActFn f = ACT_TYPE(e->type).f28;

    if (f) {
        f(i, &e->f2, a1);
    }
}

//@ func_002BB490 0x2BB490
float func_002BB490(void)
{
    return D_0039C730;
}

/* PARKED func_002BB4A0 (0x170): 10 bad of 91 (91.2%), 8 runs. Residual: in the second loop the
   original keeps i = 1 in s0 for the guard (`sltu at,s0,v0`, not folded to `sltiu at,v0,2`)
   and recomputes i*3 every iteration; MWCC here folds the guard and strength-reduces i*3
   (s1 += 3). Tried: int/u32 loop var, separate var, while, goto-rotated do/while, continue,
   ternary call, copy of i, act_flip(int/u32), ACT_TYPE vs direct table access. */
#if 0
//@ func_002BB4A0 0x2BB4A0
void func_002BB4A0(void)
{
    u32 i;
    u32 n;

    if (D_004E2F7C[0] == 1) {
        func_002BB8D0();
    } else {
        i = 0;
        n = func_00196F70();
        for (; i < n; i++) {
            func_002BA9E0(&OBJ_ARRAY[i], 0);
        }
    }
    for (i = 1; i < D_0039C740; i++) {
        if (act_flip(i)) {
            func_002BAFE0(i, 2);
        } else if (D_0038DDC0[D_0039C71C[i].type].f10 & 0x20) {
            func_002BAFE0(i, 3);
        }
    }
    if (D_004E2F7C[0] == 1) {
        func_002BBB60();
    }
    func_001FD2A0();
}
#endif

//@ func_002BB610 0x2BB610
void func_002BB610(void)
{
    func_0030AB90();
    func_00102E90(D_0039C73C);
}

//@ func_002BB640 0x2BB640
void func_002BB640(void)
{
    StageInfo *st = D_0039C4E8;
    u32 n = st->f10A;
    int i;
    u32 j;

    for (i = 0; i < n; i++) {
        if (st->f10C[i].fB != 0xFF) {
            D_0058DBA0[0x278 + (i >> 3)] |= (u8)(1 << (i % 8));
            D_0058DBA0[0x508 + (i >> 3)] |= (u8)(1 << (i % 8));
        }
    }
    func_00118BC0(D_0039C73C, D_0039C740 * 4);
    func_00118BC0(D_005C4820, sizeof(ActSlot) * ACT_NUM_SLOTS);
    for (j = 0; j < ACT_NUM_SLOTS; j++) {
        D_005C4820[j].f8 = ACT_SLOT_FREE;
    }
    func_00118950(D_0039C720, 1, 3);
    func_00302410();
    func_00303010();
    func_00307DB0();
    func_00308250();
    func_00305F50();
    func_00308FE0();
    func_0030A330();
    func_0030AB40();
}

//@ func_002BB7B0 0x2BB7B0
void func_002BB7B0(void)
{
    D_0039C728 = 0;
    D_0039C724 = 0;
    D_0039C73C = func_00102D00(D_0039C740 * 4);
    func_002BB640();
    func_002BB7F0();
}

//@ func_002BB7F0 0x2BB7F0
void func_002BB7F0(void)
{
    u32 i;
    PackHeader *h;
    PackEntry *pe;
    const ActType *t;

    h = func_001026A0(1, 0x37, NULL, 1, 0, 0, "ObjAction.c", 1681);
    for (i = 0, pe = h->e, t = D_0038DDC0; i < 30; i++, t++) {
        u32 ofs = pe->ofs;
        u32 size = pe->size;

        pe++;
        if (t->f00) {
            t->f00((u8 *)h + ofs, size);
        }
    }
    func_00102E90(h);
    D_0039C738 = func_0030AAB0();
    D_0039C734 = func_0030AAC0();
}

//@ func_002BB8B0 0x2BB8B0
void func_002BB8B0(int *p)
{
    D_0039C740 = p[0];
    D_0039C71C = (ActEnt *)(p + 1);
}

//@ func_002BB8D0 0x2BB8D0
void func_002BB8D0(void)
{
    u32 n = func_00196F70();
    u32 i;
    Obj *o;
    u8 f;
    u8 m;

    D_0039C728 = D_005C2020;
    for (i = 0; i < n; i++) {
        o = &OBJ_ARRAY[i];
        f = o->f69;
        m = 0;
        if (f & 1) {
            m |= 1;
        }
        if (f & 2) {
            m |= 2;
        }
        if (f & 4) {
            m |= 4;
        }
        if (f & 0x40) {
            m |= 0x40;
        }
        if (f & 8) {
            m |= 8;
        }
        o->f69 &= 0xB0;
        D_0039C728[i] = m;
    }
    D_0039C724 = func_003525B0(6);
    func_00118E30(D_0039C720, D_0039C724 + 0xFA, 1);
    func_00250F30();
}

//@ func_002BB9E0 0x2BB9E0
void func_002BB9E0(void)
{
    u32 n = func_00196F70();
    u32 i;
    Obj *o;
    u8 f;
    u8 m;
    ActEnt *e;
    ActFn fn;

    D_0039C728 = D_005C2020;
    for (i = 0; i < n; i++) {
        o = &OBJ_ARRAY[i];
        f = o->f69;
        m = 0;
        if (f & 1) {
            m |= 1;
        }
        if (f & 2) {
            m |= 2;
        }
        if (f & 4) {
            m |= 4;
        }
        if (f & 0x40) {
            m |= 0x40;
        }
        if (f & 8) {
            m |= 8;
        }
        D_0039C728[i] = m;
    }
    D_0039C724 = D_005C1F20;
    for (i = 0; i < D_0039C740; i++) {
        e = &D_0039C71C[i];
        fn = (ActFn)ACT_TYPE(e->type).f20;
        if (fn == NULL) {
            D_0039C724[i] = 0;
        } else {
            D_0039C724[i] = fn(i, &e->f2);
        }
    }
    func_00250F30();
}

/* NOT ATTEMPTED func_002BBB60 (0x2E0, batch budget): called from func_002BB4A0 when
   D_004E2F7C[0] == 1; uses D_005C4820 / D_0039C728 / D_004E2DC0 (game mode) / func_001FCFA0. */

//@ func_002BBE40 0x2BBE40
u8 *func_002BBE40(u8 *buf)
{
    u32 i;
    ActEnt *e;
    ActFn f;

    func_00118BC0(buf, 0x100);
    for (i = 1; i < D_0039C740; i++) {
        e = &D_0039C71C[i];
        f = (ActFn)ACT_TYPE(e->type).f20;
        if (f) {
            buf[i] = f(i, &e->f2);
        }
    }
    buf[0xFA] = D_0039C720[0];
    return buf + 0x100;
}
