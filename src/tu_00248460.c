/* tu_00248460: written from scratch as a staging file (batch 270). The file map's row
   tu_00248460 (0x248460-0x2486C0, 5 functions), between src/tu_00245B90.c and
   src/sc_sysmsg.c. Boundary: docs/notes/batch270.md, "Unit boundary: tu_00248460".

   The battle message queue: 64 records of 8 bytes at 0x4C9530 (= sc_ctrl.c's work area
   D_004C7840 + 0x1CF0, right after its request queue f1BE8), id 0x15 = free. func_002484A0
   posts a message (sc_ctrl.c, tu_001DB650.c; while the battle flag word has bit 2 set only
   the kinds 1, 0xC, 0xD, 0x11, 0x12, none with bit 3) and hands its slot to sc_ctrl.c's
   func_00182550; func_00248590 / func_00248600 load / save the queue from / into a save
   block, func_00248670 empties it. No data of its own (.bss extern). */

#include "common.h"
#include "types.h"          /* D_004E2F70, func_002484A0, func_00118E30 */

/* a message: its kind and three argument words */
typedef struct {
    u16 id;                 /* 0x0 kind, 0x15 = free */
    u16 f2[3];              /* 0x2 */
} T248Msg; /* 8 */

/* sc_ctrl.c's work area (its ScBlk) seen from here: the queue at 0x1CF0 */
typedef struct {
    u8 pad0000[0x1CF0];
    T248Msg msg[0x40];      /* 0x1CF0 (0x4C9530) */
} T248Blk;
extern T248Blk D_004C7840;

/* sc_ctrl.c (its own prototype has `u8 d`; the caller here passes its int argument
   unmasked) */
int func_00182550(int a, u32 b, int c, int d, int e); /* keeps its view: the definition (sc_ctrl) has (int a, u32 b, int c, u8 d, int e); with it func_002484A0 falls to 98.3% (batch 263) */

/* ---- this unit ---- */

/* the first free record, 0x40 = none. static (only func_002484A0 calls it): the caller keeps
   m in a3 across the call only so (global: 68.9%) */
//@ func_00248460 0x248460
static u32 func_00248460(void)
{
    u32 i;
    T248Msg *m = D_004C7840.msg;

    for (i = 0; i < 0x40; i++, m++) {
        if (m->id >= 0x15) {
            return i;
        }
    }
    return 0x40;
}

//@ func_002484A0 0x2484A0
void func_002484A0(u16 *m, int a, int b)
{
    u32 i;

    if (D_004E2F70[0] & 8) {
        return;
    }
    if (D_004E2F70[0] & 4) {
        /* a switch with ascending cases: the original's descending beq chain and its `b` to
           the exit (an || chain inverts the last compare, 84.7%) */
        switch (*m) {
        case 1:
        case 0xC:
        case 0xD:
        case 0x11:
        case 0x12:
            break;
        default:
            return;
        }
    }
    i = func_00248460();
    if (i < 0x40) {
        func_00118E30(&D_004C7840.msg[i], m, 8);
        func_00182550(1, i, 3, a, b);
    }
}

/* load the queue from a save block */
//@ func_00248590 0x248590
u8 *func_00248590(u8 *p)
{
    u32 i;

    for (i = 0; i < 0x40; i++) {
        func_00118E30(&D_004C7840.msg[i], p, 8);
        p += 8;
    }
    return p;
}

/* save the queue into a save block */
//@ func_00248600 0x248600
u8 *func_00248600(u8 *p)
{
    u32 i;

    for (i = 0; i < 0x40; i++) {
        func_00118E30(p, &D_004C7840.msg[i], 8);
        p += 8;
    }
    return p;
}

//@ func_00248670 0x248670
void func_00248670(void)
{
    u32 i;
    T248Msg *m = D_004C7840.msg;    /* the pointer starts the store pointer at 0x4C9530 (the
                                       member form keeps 0x1CF0 in each sh: 55.6%) */

    for (i = 0; i < 0x40; i++, m++) {
        m->id = 0x15;
    }
}
