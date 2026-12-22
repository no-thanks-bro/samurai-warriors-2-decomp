/* func_002B9B40 - best 98.8% (2 bad, 165 / 165), batch 309: only the spill slot of the parameter a0 is left
   (`sw a0` / `lw a0` at sp+0xBC, the original sp+0xB0).
   The colouring part (20 bad until batch 309) was the order in the two arms: `mask` not first in
   either, and y before x0 in the else arm (tools/sweep_parked.py; 56 orders of the arms after it:
   28 of them give this score).
   What the slot says: sp+0xA0 is x0's 16-byte allocator slot (a local defined twice); 0xB0 looks like
   a second such slot, 0xBC is the 4-byte home of a value defined once. So the original's a0 is
   probably a value with two definitions that survive.
   Tried in batch 309, no change: `a0 = a0`, `a0 += 0`, a dead store to a0 before a return, a0 as the
   return value, a copy g with a second definition (0 first / 1 last), g in the y loop, `if (0) a0 = y`.
   Worse: g = a0 in both arms at 9 places (81.8-84.8%), (u8)a0 at the call (94.6%), (long)a0 (90.5%).
   Next: a form where two different values reach func_00194990's first argument. */
/* 2026-12-06 batch 103: batch 98's merge lead for the spilled parameter a0 (2 runs, 8 forms):
   a copy `g = a0` in both arms of the first if (end of both arms, or start of one / end of the
   other) gives g a 4-byte home at 0xAC and pushes x0 to 0xB0 (49 bad); `int g = a0` at
   function scope, in the y loop or in the x loop, a K&R definition and an inline taking a0:
   unchanged (20 bad, a0 at 0xBC) or worse. The merge rule that matched StgTexture 0x1FDAA0
   (a block-local taking two values on two arms, copied into the result after them) needs a
   value with two different definitions; a parameter has only one. Still open. */
/* 2026-11-28 batch 39: pragma sweep (opt_propagation / opt_strength_reduction / opt_loop_invariants off and combinations; 1 run) - no gain (20 bad = unchanged, with strength reduction off; propagation off 45). */
/* func_002B9B40 - NON-MATCHING (ObjAction.c, batch 5, promoted in batch 7).
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py nonmatching/ObjAction/func_002B9B40.c --diff
 * Score in batch 7: 20 bad, orig 165 / comp 165, 89.7%.
 * Residual pattern: register colouring + spill-slot difference.
 */
/* PARKED func_002B9B40 (0x2A0): 20 bad of 165 (89.7%), 4 runs. Residual: register/stack
   allocation only -- p1[0] is loaded into a3 (original v1, after p2[0]) and the spilled a0
   lands at sp+0xBC (original sp+0xB0); everything else lines up. Tried: 4 declaration orders,
   compare operand order, locals for p1[0]/p2[0]. */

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


//@ func_002B9B40 0x2B9B40
int func_002B9B40(int a0, u8 *p1, u8 *p2, int (*cb)(Obj70 *, u8 *), u8 *ctx)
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
    Obj70 *o;
    u8 k;
    u32 id;

    if (p1[0] == p2[0]) {
        x0 = p1[0] * 10 + 1;
        y = (p1[1] + p2[1]) * 5 + 3;
        mask = 5;
        x1 = x0 + 8;
        y1 = y + 4;
    } else {
        y = p1[1] * 10 + 1;
        x0 = (p1[0] + p2[0]) * 5 + 3;
        x1 = x0 + 4;
        mask = 10;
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
