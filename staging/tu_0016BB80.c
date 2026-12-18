/* tu_0016BB80: written from scratch as a staging file (batch 266). The file map's row
   tu_0016BB80 (0x16BB80-0x16BDA0, 5 functions), between the asm row tu_0016B970 and src/Weapon.c
   (0x16BDA0). Boundary: docs/notes/batch266.md, "Unit boundary: tu_0016BB80".

   Small character helpers: stop the character's sound (func_0016BB80), a flag bit
   (func_0016BBD0), the musou gain factor by the officer's kind (func_0016BBE0), a motion set's
   kind lookup (func_0016BCF0) and the pad vibration unless switched off (func_0016BD30).

   Data used: none of its own (the float constants are immediates). */

#include "common.h"
#include "types.h"          /* Chara, D_00484350, D_004E5BE0, D_004E2F70 */
#include "tu_002E9440.h"    /* func_002E9ED0, func_002EAB30 */
#include "tu_00103060.h"    /* func_00103630 */

/* ---- types ---- */

/* the motion set (tu_00151020.c MotSet) as func_0016BCF0 reads it */
typedef struct {
    u8 pad00[0x1C];
    u8 f1C;             /* 0x1C kind */
} T16BMs;

/* Chara as func_0016BBD0 reads it: byte 0xE8 (in types.h's pad) */
typedef struct {
    u8 pad000[0xE8];
    u8 b0 : 1;          /* 0xE8 bit 0 */
    u8 b1 : 1;
    u8 b2 : 1;          /*      bit 2 */
} T16BChE8;

/* a word of the unit block record D_004E5BE0.e[i] (Obj4F5940, 0xC0; tu_0016B1C0.c T16B_B8) */
#define T16B_E(i, ofs) (*(u32 *)&D_004E5BE0.e[i].data[ofs])

/* ---- functions of other units ---- */

int func_001C5EA0(int i);                       /* tu_001C5DE0 (staging) */

/* ---- functions ---- */

/* stop character o's sound and its side's sound 0x23E */
//@ func_0016BB80 0x16BB80
void func_0016BB80(Chara *o)
{
    if (o->f128 != -1) {
        func_002E9ED0(o->f128);
        o->f128 = -1;
    }
    func_002EAB30(o->f14E, 0x23E);
}

//@ func_0016BBD0 0x16BBD0
int func_0016BBD0(Chara *o)
{
    return ((T16BChE8 *)o)->b2;
}

/* the musou gain factor of character o: by its kind (f15A) and the officer's rank (f196),
   halved by bit 27 of the unit block word 0xBC. A sweep pragma (tools/pragma_variants.py):
   plain C stays at 80% in every declaration / statement order (the f15A / f15B loads and
   their registers swapped); opt_dead_assignments off matches. */
#pragma push
#pragma opt_dead_assignments off
//@ func_0016BBE0 0x16bbe0
f32 func_0016BBE0(Chara *o)
{
    Chara *c;
    int k;
    f32 f;
    k = o->f15A;
    f = 1.0f;
    c = &D_00484350[o->f15B];
    switch (k) {
    case 0:
    case 1:
        if (c->f196 == 1) {
            f = 0.33333f;
        } else if (c->f196 == 2) {
            f = 0.25f;
        } else {
            f = 0.2f;
        }
        break;
    case 3:
        f = 0.33333f;
        break;
    }
    if (T16B_E(c->f178, 0xBC) & 0x8000000) {
        f *= 0.5f;
    }
    return f;
}
#pragma pop

/* the kind of character o's motion set (0x3E without one) through func_001C5EA0 */
//@ func_0016BCF0 0x16BCF0
int func_0016BCF0(Chara *o)
{
    return func_001C5EA0((u8)(o->f110 != NULL ? ((T16BMs *)o->f110)->f1C : 0x3E));
}

/* vibrate pad `pad` unless vibration is off (the game flag, or the side's unit block bit) */
//@ func_0016BD30 0x16BD30
void func_0016BD30(Chara *o, int pad, int a, int b, int c)
{
    if (!(D_004E2F70[0] & 0x10) && !(T16B_E(o->f14E, 0xB8) & 0x10)) {
        func_00103630(pad, a, b, c);
    }
}
