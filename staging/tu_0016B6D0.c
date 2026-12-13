/* tu_0016B6D0: staging file (batch 210), written from scratch. The file map's row
   0x16B6D0-0x16B970 (2 functions, no data of its own); boundary: docs/notes/batch210.md,
   "Unit boundary: tu_0016B6D0" (most likely the tail of tu_0016B1C0.c: the same musou
   gauge record in the same unfolded view, the same clamp).

   The musou gauge spend (func_0016B6D0: n points off the gauge of character o's unit
   record D_004E5BE0.e[o->f178]) and the gauge's frame step (func_0016B830, called by
   tu_001652F0's func_00165DC0): a running musou attack spends one point a frame and ends
   when the gauge is empty. The types are tu_0016B1C0.c's, with the same names and the
   same definitions (a merge drops these copies). */

#include "common.h"
#include "types.h"          /* Chara, Mov, Act, Atk, D_004E5BE0, D_0039C4A8 */
#include "macros.h"         /* MIN, MAX */

/* ---- types (tu_0016B1C0.c's) ---- */

/* a unit block record D_004E5BE0.e[] (Obj4F5940, 0xC0): the musou gauge at 0x86 / 0x88 */
typedef struct {
    s16 f0;             /* 0x80 troops max */
    s16 f2;             /* 0x82 */
    s16 f4;             /* 0x84 */
    s16 f6;             /* 0x86 musou max */
    s16 f8;             /* 0x88 musou */
} T16BE80;
typedef struct {
    u8 pad00[0x10];
    u8 f10;             /* 0xA8 */
} T16BSub;
typedef struct {
    u8 pad00[0x80];
    T16BE80 f80;        /* 0x80 */
    u8 pad8A[0x98 - 0x8A];
    T16BSub f98;        /* 0x98 */
    u8 padA9[0xB8 - 0xA9];
    u32 fB8;            /* 0xB8 */
} T16BObj;
/* the unfolded view of tu_00167600.c's T167E */
#define T16BE(p) ((T16BObj *)&D_004E5BE0.e[(p)->f178])

/* Mov's f32 at 0x68 (Chara + 0x248; types.h has it as pad68 - a name at the promotion) */
#define T16B_M68(o) (((f32 *)&(o)->m)[0x68 / 4])

/* ---- functions of other units ---- */

void func_00152080(Chara *o, int f);    /* tu_00151020.c */
int func_00152230(Chara *o);            /* tu_00151020.c */
int func_00278310(Chara *o);            /* tu_00277F50 (asm) */
int func_00278360(Chara *o, f32 x);     /* tu_00277F50 (asm) */

/* ---- helpers ---- */

/* the flags of o's attack record, 0 without one (tu_0020ABD0.c's t20a_atk28) */
static inline u32 t16b_atk28(Chara *o, u32 m) {
    Atk *a = o->m.f30->f14;
    return a ? a->f28 & m : 0;
}

/* ---- functions ---- */

/* n points off o's musou gauge: 0 when the gauge cannot be spent (o's flag 0x19C bit 7, an
   attack with flag 0x200, the global pause D_0039C4A8), else 1 when it ran empty */
//@ func_0016B6D0 0x16B6D0
int func_0016B6D0(Chara *o, int n)
{
    T16BE80 *s;
    s16 v;

    if (o->b19C_7) {
        return 0;
    }
    if (t16b_atk28(o, 0x200)) {
        return 0;
    }
    if (D_0039C4A8) {
        return 0;
    }
    s = &T16BE(o)->f80;
    v = s->f8 - n;
    if (v <= 0) {
        /* an s16 zero: the clamp re-extends its MIN as in the other arm (a plain 0: 83.7%) */
        v = 0;
        s->f8 = MAX(MIN(s->f6, v), 0);
        return 1;
    }
    s->f8 = MAX(MIN(s->f6, v), 0);
    return 0;
}

/* the musou gauge's frame step of o */
//@ func_0016B830 0x16B830
void func_0016B830(Chara *o)
{
    if (!o->b19C_1) {
        if (t16b_atk28(o, 0x1C)) {
            func_0016B6D0(o, 1);
        }
        return;
    }
    if (func_00278310(o)) {
        func_00152080(o, 0);
        o->b19C_1 = 0;
        return;
    }
    if (o->m.f30->f18 & 0x8000000) {
        if (func_0016B6D0(o, 1) && (o->m.f30->f18 & 0x400000) && !(o->f13C & 0x20000)) {
            func_00152230(o);
        }
    } else {
        if (func_0016B6D0(o, 1) && func_00278360(o, T16B_M68(o))) {
            func_00152230(o);
        }
    }
}
