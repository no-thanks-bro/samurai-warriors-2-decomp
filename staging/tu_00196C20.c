/* tu_00196C20: written from scratch as a staging file (batch 268). The file map's row
   tu_00196C20 (0x196C20-0x196D40, 1 function), after the row tu_001961E0 (Stage.c's tail).
   Boundary: docs/notes/batch268.md, "Unit boundary: tu_00196C20" (Stage.c's tail too: only
   Stage.c's func_00194420 calls it, with the prototype Stage.c declares, and it fills
   Stage.c's scratchpad words 0x814 / 0x818 / 0x81C that Stage.c's func_00194640 / 0x194650 /
   0x194660 return).

   func_00196C20 relocates the two object tables of the stage file (a and b: the entry count
   at 0x38, the table offset at 0x3C, entries of 0x10 whose first word is a 16-byte index made
   a pointer; an entry of kind 3 (bits 15..17 of word 8) gets f10 = 1), stores the two tables
   and the texture block in SPR 0x814 / 0x818 / 0x81C and uploads the texture
   (func_001077F0). No data. */

#include "common.h"
#include "types.h"          /* func_001077F0 */
#include "macros.h"         /* SPR */

/* ---- types ---- */

/* a table entry: its object (16-byte index from the table's base, made a pointer) */
typedef struct {
    u8 *f0;
    u8 pad4[0xC];
} T196Ent;

/* the object an entry points to */
typedef struct {
    u8 pad0[8];
    u32 f8;             /* 0x08 bits 15..17: kind */
    u8 padC[4];
    u32 f10;            /* 0x10 set to 1 for kind 3 */
} T196Obj;

/* an object table of the stage file */
typedef struct {
    u8 pad0[0x38];
    u32 f38;            /* 0x38 number of entries */
    T196Ent *f3C;       /* 0x3C the entries (an offset / 16 in the file) */
} T196Tbl;

/* ---- this unit ---- */

//@ func_00196C20 0x196C20
void func_00196C20(u32 a, u32 b, u32 c)
{
    T196Tbl *t;
    T196Ent *e;
    T196Obj *o;
    u32 i;

    t = (T196Tbl *)a;
    e = (T196Ent *)(a + (u32)t->f3C * 16);
    t->f3C = e;
    for (i = 0; i < t->f38; i++, e++) {
        o = (T196Obj *)(a + (u32)e->f0 * 16);
        e->f0 = (u8 *)o;
        if ((u8)((o->f8 & 0x38000) >> 15) == 3) {
            o->f10 = 1;
        }
    }
    t = (T196Tbl *)b;
    e = (T196Ent *)(b + (u32)t->f3C * 16);
    t->f3C = e;
    for (i = 0; i < t->f38; i++, e++) {
        o = (T196Obj *)(b + (u32)e->f0 * 16);
        e->f0 = (u8 *)o;
        if ((u8)((o->f8 & 0x38000) >> 15) == 3) {
            o->f10 = 1;
        }
    }
    SPR(u32, 0x814) = a;
    SPR(u32, 0x818) = b;
    SPR(u32, 0x81C) = c;
    func_001077F0((void *)c, 0x1320, 0x3ED8);
}
