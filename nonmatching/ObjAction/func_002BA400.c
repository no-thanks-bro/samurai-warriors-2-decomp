/* 2026-11-28 batch 39: pragma recipe (opt_propagation + opt_strength_reduction off) plus an ActEnt *e = &D_0039C71C[j] local (fixes the base/index registers of the j loop) - 67.4% -> 83.0% (28 bad, 3 runs + this check). Left: the D_004E2DC0 re-read for the 0x54/0x55 override (CSE'd here; stg_cur() and opt_common_subs off do not help), the +8 of the Info64 byte index added to a1 first (addiu v1,s5,8; an Info64 view struct with u8 f8[3] gives the same), and bne s1,v1 operand order of the type test (either source order). */
/* func_002BA400 - NON-MATCHING (ObjAction.c, batch 5, promoted in batch 7).
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py nonmatching/ObjAction/func_002BA400.c --diff
 * Current score (batch 7, with the real-build headers): 54 bad, orig 141 / comp 136, 67.4%.
 * Residual pattern: unfolded loop guard (for j = const; j < global).
 */
/* PARKED func_002BA400 (0x240): 56 bad of 141 (65.2%), 5 runs. Residuals: (1) the j loop has
   the same unfolded guard / no strength reduction as func_002BB4A0 and func_002BA650 (here
   s3 = 1, `sltu at,s3,v1`; i*3 recomputed), which also costs one s-register (frame 0x80 vs
   0x70); (2) the k loop guard `slti at,s0,0x30` is kept after the two `k = 0` paths; (3)
   D_004E2DC0 is re-read for the 0x54/0x55 override (CSE'd here). Experiment: `#pragma
   opt_propagation off` + `opt_strength_reduction off` reproduces (1)/(2) here (25 bad) but
   makes func_002BB4A0 / func_002BA650 worse, so it is not the explanation. */

/* ObjAction.c -- 0x2B9890-0x2BBF00 (46 functions, 0x2670 bytes).
   Batch 5 decomp (harness), promoted into the real build in batch 7; functions tagged
   "//@ name 0xADDR" for tools/mwcc_try.py.
   Stage-object actions: a table of 30 action types (D_0038DDC0, 0x30 bytes each, callbacks),
   per-stage action entries (D_0039C71C, 3 bytes), 50 running action slots (D_005C4820).
   Status: 37/46 MATCH (harness defaults, --data clean). Still INCLUDE_ASM: 6 parked attempts
   in nonmatching/ObjAction/ (func_002B9890, func_002B9B40, func_002BA400, func_002BA650,
   func_002BB340, func_002BB4A0), 2 VU0 functions (func_002BA170, func_002BA210, guide
   section 7) and func_002BBB60. See docs/notes/batch5.md, docs/notes/batch7.md.

   Data of this unit:
     .rodata 0x38E360-0x38E37C from this C object (units.csv): 0x38E360 u8[4] {0,1,2,3}
             (func_002BA030), 0x38E368 u8[4] {0,1,2,3} (func_002BA080) -- function-local
             static const tables; 0x38E370 "ObjAction.c" (func_002BB7F0)
             0x38E37C "" (user unknown, not emitted; stays in the asm data)
             0x38DDB0 u8[16] {0x11, 0...} (parked func_002BA400, index a0-1)
             0x38DDC0 ActType[30] (0x5A0, function pointers into other units) -- extern
     .sbss   0x39C71C..0x39C744 (10 objects, all extern)
     .bss    0x5C1F20 u8[0x100], 0x5C2020 u8[0x2800], 0x5C4820 ActSlot[50] -- extern */

#include "common.h"
#include "linkdata.h"
#include "types.h"
#include "ObjAction.h"

/* Obj70 (stage object, array at SPR 0x1D0), ObjNode, StageHdr *D_0039C4E8: include/types.h */

/* 0x0C bytes, table D_005C4820 */
typedef struct {
    Obj70 *obj;   /* 0x00 */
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

#define OBJ_ARRAY (*(Obj70 **)0x700001D0)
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
extern ActSlot D_005C4820[];
extern int D_004E2F7C[];

extern void func_00190350(u8);
extern void func_0030AB90(void);
extern u8 *func_003525B0(int);
extern void func_00250F30(void);
extern u8 *func_0030AAB0(void);
extern u8 *func_0030AAC0(void);
extern void func_001FD2A0(void);
extern int func_00309B10(int);
extern void func_00302410(void);
extern void func_00303010(void);
extern void func_00307DB0(void);
extern void func_00308250(void);
extern void func_00305F50(void);
extern void func_00308FE0(void);
extern void func_0030A330(void);
extern void func_0030AB40(void);

int func_002B9890(Obj70 *o, int a1);
int func_002B9B40(int a0, u8 *p1, u8 *p2, int (*cb)(Obj70 *, u8 *), u8 *ctx);
void func_002BA9E0(Obj70 *o, int a1);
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

void func_002BA8C0(Obj70 *o, int a1, int a2);


//@ func_002BA400 0x2BA400
#pragma push
#pragma opt_propagation off
#pragma opt_strength_reduction off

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
                ActEnt *e = &D_0039C71C[j];
                if (type == e->type) {
                    t->f28(j, &e->f2, (u8)a1);
                }
            }
        }
    }
    if (a0 == 1) {
        if (a1 < 3) {
            idx = stg_cur();
            if (D_004E2DC0[0] == 2) {
                idx = 0x54;
            } else if (D_004E2DC0[0] == 3) {
                idx = 0x55;
            }
            sel = func_00309B10(((u8 *)&D_004C7844[0][idx])[8 + a1] /* Info64 +8: u8[3] */);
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
#pragma pop
