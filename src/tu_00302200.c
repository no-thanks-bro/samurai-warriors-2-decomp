/* tu_00302200: 0x302200-0x305AE0 - one source file (batch 101 merged the map's tu_00302200,
   tu_00304700 and tu_00304880: 0x304AB0 keeps a1 across its call of the static
   func_003024E0, which MWCC does only for a callee defined earlier in the same file).
   .rodata 0x398170-0x3981A0, .bss 0x5EBF10-0x5EC590 (D_005EC090: 32-byte records). */
#include "common.h"
#include "types.h"          /* D_004C4130, D_00484350 */
#include "vu0.h"            /* vu0Distance */

extern u8 D_005EC090[];     /* .bss: 32-byte records by id (func_003024E0) */

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_00302200);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_003022A0);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_00302330);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_00302350);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_00302410);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_00302450);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_003024A0);

/* the 32-byte record of id; every caller is in this unit (refs.py) */
//@ func_003024E0 0x3024E0
static u8 *func_003024E0(u8 id) {
    return D_005EC090 + id * 32;
}

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_00302500);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_003025D0);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_003026B0);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_00302850);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_00302950);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_00302C00);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_00302C20);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_00302D10);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_00302E20);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_00302F50);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_00302F90);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_00303010);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_00303080);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_00303190);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_003031A0);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_00303550);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_003037D0);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_00303CF0);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_00303D10);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_00303D30);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_00303DE0);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_00303E20);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_00304200);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_003042D0);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_003043F0);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_003045B0);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_003045E0);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_00304610);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_00304640);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_003046A0);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_003046D0);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_00304700);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_00304730);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_00304790);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_003047C0);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_003047F0);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_00304820);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_00304880);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_00304910);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_00304960);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_003049E0);

/* Is either camera (D_004C4130[i], flag bit 0 of byte 0x230) closer than 5000 to the
   object's slot vector? The enum counter keeps the loop's constant-init guard. p stays in a1
   across func_003024E0 because that is a static function defined above (batch 97 / 101). */
typedef enum { T304_0 } T304Idx;
typedef struct { u8 pad[0x230]; s8 b0 : 1; s8 rest : 7; u8 pad2[0xF]; } T304Cam;
typedef struct { u8 pad[0xB]; u8 fB; } T304Obj;
void func_00304910(T304Obj *p);
void func_00304880(T304Obj *p, void *d);
extern u8 D_00398180[];             /* .rodata 0x398170-0x3981A0 (this unit's row) */
//@ func_00304AB0 0x304AB0
int func_00304AB0(T304Obj *p) {
    u8 *q = func_003024E0(p->fB);
    T304Idx i;
    for (i = 0; i < 2; i++) {
        if (((T304Cam *)D_004C4130)[i].b0) {
            if (vu0Distance(&D_00484350[i].f40, q + 0x10) < 5000.0f) {
                break;
            }
        }
    }
    if (i == 2) {
        func_00304910(p);
    } else {
        func_00304880(p, D_00398180);
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_00304BE0);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_00304F40);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_003050A0);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_00305180);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_00305220);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_003053F0);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_003054A0);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_003054D0);

typedef struct { int a[8]; } Blk;
extern Blk D_005EBF50;
extern void func_00302C20(Blk *, int);
//@ func_00305500 0x305500
void func_00305500(int x) {
    func_00302C20(&D_005EBF50, x);
}

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_00305530);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_00305590);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_003055C0);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_00305610);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_003057F0);

INCLUDE_ASM("asm/nonmatchings/tu_00302200", func_003059A0);
