/* FIX for func_002B9890 (ObjAction.c, parked in staging/ObjAction.c at 96.0%) -> MATCH.
   Research: docs/notes/research1.md, pattern 2 ("switch join with andi in the delay slot").

   What must change in the unit's source: the inline helper flip_dir takes the *int* value and
   re-narrows it in an explicit default case:
       static inline u8 flip_dir(int a) { u8 kk = a; switch (kk) { ...; default: kk = a; break; } return kk; }
   (was `static inline u8 flip_dir(u8 kk)` with no default). The call stays `k = flip_dir(a1);`.
   The redundant `default: kk = a;` turns the default edge into a real (empty) block; the original
   then ends the switch with `b join; nop` for the default and `b next; andi a1,a1,0xFF` at the
   join. An equivalent variant: flip_dir(u8 kk, int a) with `default: kk = a;`, called as
   flip_dir(a1, a1). No pragma, no flag change. Verified MATCH, --data clean, in the full unit:
   src/ObjAction.c (2026-11-22 state) + this function + the func_002BB340 fix (incl. the
   func_002BAF70 `int a1` change) = 40/40 tagged functions MATCH. In src/ObjAction.c the object
   type is called Obj70 (types.h); this standalone file uses its own `Obj` typedef.

   Check standalone:
     tools/dk.sh python3 tools/mwcc_try.py staging/fixes/ObjAction__func_002B9890.c --data */

#include "common.h"
/* self-contained on purpose: only common.h, so shared-header changes cannot break it */
extern int D_004E2DC0[]; /* game mode word (types.h) */

typedef struct Obj {
    u8 pad00[0x54];
    u16 f54;      /* 0x54 */
    u8 pad56[0x5B - 0x56];
    u8 f5B;       /* 0x5B */
    u8 pad5C[0x69 - 0x5C];
    u8 f69;       /* 0x69 flags */
    u8 f6A;       /* 0x6A */
    u8 pad6B[0x70 - 0x6B];
} Obj;

typedef struct {
    u8 type;
    u8 f1;
    u8 f2;
} ActEnt;

typedef int (*ActFn)();

typedef struct {
    ActFn f00;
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
extern ActEnt *D_0039C71C;
extern u8 *D_0039C738;

extern u8 func_002081B0(u16, int);
extern void func_001FCFA0(Obj *, int);
void func_002BA8C0(Obj *o, int a1, int a2);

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

static inline int act_flip(u32 i)
{
    int f1 = D_0039C71C[i].f1;

    return D_004E2DC0[0] == 2 ? f1 != 0 : f1 == 1;
}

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

/* THE FIX: int parameter + explicit default that re-narrows it */
static inline u8 flip_dir(int a)
{
    u8 kk = a;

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
    default:
        kk = a;
        break;
    }
    return kk;
}

//@ func_002B9890 0x2B9890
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
