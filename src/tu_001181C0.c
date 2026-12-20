/* tu_001181C0: written from scratch as a staging file (batch 274). The file map's row
   tu_001181C0 (0x1181C0-0x118310, 5 functions), between tu_001181A0_sound and
   tu_00118310_dma_gs. Boundary: docs/notes/batch274.md, "Unit boundary: tu_001181C0".

   The C runtime's start-up and exit hooks that the game's main (tu_001029F0) calls: the
   static constructors (a table of function pointers - empty in this game, all four bounds
   are the same linker address) and the global destructor chain (records registered at run
   time, each called with -1).

   Data of this unit:
     .bss 0x472680-0x472690  D_00472680, the head of the destructor chain - kept as an extern */

#include "common.h"

/* a runtime library file: built without the project's -flag no_branch_likely (func_00118220's bnel) */
#pragma no_branch_likely off

/* a registered destructor */
typedef struct T118Dtor {
    struct T118Dtor *next;          /* 0x0 */
    void (*fn)(void *obj, int k);   /* 0x4 */
    void *obj;                      /* 0x8 */
} T118Dtor;

/* .bss */
extern T118Dtor *D_00472680[];      /* the chain's head (one word, reached with lui) */

/* .rodata: the linker's constructor / exception table bounds (all at 0x39BE80; the three
   names other than D_0039BE80 are `// ld:` lines of config/symbol_addrs.txt, batch 265) */
extern void (*D_0039BE80[])(void);     /* the constructors: start */
extern void (*_rt_ctors_end[])(void);  /* the constructors: end */
extern u8 _rt_tbl_start[];             /* the second table (func_00118300): start */
extern u8 _rt_tbl_end[];               /* end */

static void func_00118220(void);
static void func_00118280(void (**a)(void), void (**b)(void), void *c, void *d);
static int func_00118300(void *c, void *d);

//@ func_001181C0 0x1181C0
void func_001181C0(void)
{
    func_00118280(D_0039BE80, _rt_ctors_end, _rt_tbl_start, _rt_tbl_end);
}

//@ func_00118200 0x118200
void func_00118200(void)
{
    func_00118220();
}

//@ func_00118220 0x118220
static void func_00118220(void)
{
    T118Dtor *d;

    while ((d = D_00472680[0]) != NULL) {
        D_00472680[0] = d->next;
        d->fn(d->obj, -1);
    }
}

//@ func_00118280 0x118280
static void func_00118280(void (**a)(void), void (**b)(void), void *c, void *d)
{
    void (**p)(void);

    for (p = a; p < b; p++) {
        (*p)();
    }
    func_00118300(c, d);
}

//@ func_00118300 0x118300
static int func_00118300(void *c, void *d)
{
    return 0;
}
