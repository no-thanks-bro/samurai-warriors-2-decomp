/* tu_001C5DE0: written from scratch as a staging file (batch 268). The file map's row
   tu_001C5DE0 (0x1C5DE0-0x1C5F00, 9 functions), between src/ModelManager.c and
   src/StateDemo.c. Boundary: docs/notes/batch268.md, "Unit boundary: tu_001C5DE0".

   The accessors of the motion-resource table D_00364790 (.data 0x364790-0x364A80, 12-byte
   records; the file map gives this .data row to the unit): two halfwords (the LINKDATA
   entries MotionManager.c's func_0017ADF0 loads) and seven bytes. Same shape as
   ModelManager.c's accessors of its D_003636B0 / D_00363AB0 at its end. The table stays an
   extern (.data from C is not solved in a unit whose neighbours read it). */

#include "common.h"

/* ---- types ---- */

/* a record of D_00364790 (0xC) */
typedef struct {
    u16 f0;             /* 0x0 LINKDATA entry (func_0017ADF0) */
    u16 f2;             /* 0x2 second entry (func_0017ADF0 / 0x17B140) */
    u8 f4;              /* 0x4 */
    u8 f5;              /* 0x5 */
    u8 f6;              /* 0x6 */
    u8 f7;              /* 0x7 */
    u8 f8;              /* 0x8 */
    u8 f9;              /* 0x9 */
    u8 fA;              /* 0xA */
    u8 padB;
} T1C5Mot;

/* ---- data (extern) ---- */

extern T1C5Mot D_00364790[];

/* ---- this unit ---- */

//@ func_001C5DE0 0x1C5DE0
u16 func_001C5DE0(int i)
{
    return D_00364790[i].f0;
}

//@ func_001C5E00 0x1C5E00
u16 func_001C5E00(int i)
{
    return D_00364790[i].f2;
}

//@ func_001C5E20 0x1C5E20
int func_001C5E20(int i)
{
    return D_00364790[i].f4;
}

//@ func_001C5E40 0x1C5E40
int func_001C5E40(int i)
{
    return D_00364790[i].f5;
}

//@ func_001C5E60 0x1C5E60
int func_001C5E60(int i)
{
    return D_00364790[i].f6;
}

//@ func_001C5E80 0x1C5E80
int func_001C5E80(int i)
{
    return D_00364790[i].f7;
}

//@ func_001C5EA0 0x1C5EA0
int func_001C5EA0(int i)
{
    return D_00364790[i].f8;
}

//@ func_001C5EC0 0x1C5EC0
int func_001C5EC0(int i)
{
    return D_00364790[i].f9;
}

//@ func_001C5EE0 0x1C5EE0
int func_001C5EE0(int i)
{
    return D_00364790[i].fA;
}
