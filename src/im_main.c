#include "common.h"
#include "linkdata.h"

/* 0x597AB0 (.bss, absolute): object handed to the 0x229xxx/0x22Axxx module.
 * Only im_main.c touches 0x38/0x3C/0x7C [V: refs.py]; 0x00 is also read by
 * tu_00223410. Size >= 0x80 (unknown end). */
typedef struct {
    int flags;      /* 0x00: bit 3 tested by func_002233D0, bit 4 by func_00223340 */
    int pad04[13];  /* 0x04 */
    int f38;        /* 0x38: index of the next f3C entry */
    int f3C[16];    /* 0x3C: count unknown (only [0] is read) */
    int f7C;        /* 0x7C: current entry, passed to func_00244210 */
} Big_597ab0;
extern Big_597ab0 D_00597AB0;
extern void *D_0039C674;    /* .sbss: buffer from LINKDATA BNS */

extern void func_00229070(Big_597ab0 *);
extern void func_00229120(Big_597ab0 *);
extern void func_002291C0(Big_597ab0 *);
extern void func_00229230(Big_597ab0 *);
extern void func_00229260(Big_597ab0 *);
extern void func_002292F0(Big_597ab0 *);
extern void func_0022A880(Big_597ab0 *);
extern void func_0022A980(Big_597ab0 *, void *);
extern void func_0022A9D0(Big_597ab0 *);
extern int func_00244210(int);  /* SeManager.c */
/* file.c defines these as (void); the callers here pass an argument (a0 = 1/0),
 * see docs/notes/batch3.md. */
extern int func_00102930(int);
extern int func_00102960(void);

//@ func_00223270 0x223270
void func_00223270(int idx) {
    D_0039C674 = func_001026A0(1, idx, 0, 1, 0, 0, "im_main.c", 0xD9);
    func_00229070(&D_00597AB0);
    func_0022A980(&D_00597AB0, D_0039C674);
    func_0022A9D0(&D_00597AB0);
    func_0022A980(&D_00597AB0, D_0039C674);
    /* store-forwarded 0: the original keeps "0" in a register for f3C[0] */
    D_00597AB0.f38 = 0;
    D_00597AB0.f7C = D_00597AB0.f3C[D_00597AB0.f38++];
    func_00244210(D_00597AB0.f7C);
    func_00102930(1);
    func_00229120(&D_00597AB0);
    func_00102930(0);
}

//@ func_00223340 0x223340
void func_00223340(void) {
    if (!(D_00597AB0.flags & 0x10)) {
        func_00102960();
        func_00102930(1);
    }
    func_002291C0(&D_00597AB0);
    func_00229230(&D_00597AB0);
    if (D_0039C674 != NULL) {
        func_00102E90(D_0039C674);
        D_0039C674 = NULL;
    }
}

//@ func_002233B0 0x2233b0
void func_002233B0(void) {
    func_002292F0(&D_00597AB0);
}

//@ func_002233D0 0x2233d0
int func_002233D0(void) {
    func_00229260(&D_00597AB0);
    func_0022A880(&D_00597AB0);
    return !(D_00597AB0.flags & 8);
}
