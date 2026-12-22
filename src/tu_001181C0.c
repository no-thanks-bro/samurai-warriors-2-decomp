/* tu_001181C0.c - 0x1181C0-0x118310
   The C runtime's start-up and exit hooks that main calls: the static constructors (a table of
   function pointers - empty in this game, all four bounds are the same linker address) and the
   global destructor chain (records registered at run time, each called with -1).

   Data of this unit:
     .bss 0x472680-0x472690  D_00472680, the head of the destructor chain */

#include "common.h"

/* a runtime library file: compiled with branch-likely instructions (func_00118220's bnel) */
#pragma no_branch_likely off

/* a registered destructor */
typedef struct T118Dtor {
    struct T118Dtor *next;          /* 0x0 */
    void (*fn)(void *obj, int k);   /* 0x4 */
    void *obj;                      /* 0x8 */
} T118Dtor;

/* .bss */
extern T118Dtor *D_00472680[];      /* the chain's head (one word, reached with lui) */

/* .rodata: the linker's constructor / exception table bounds (all at 0x39BE80) */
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
