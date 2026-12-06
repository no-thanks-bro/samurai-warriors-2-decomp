/* func_00304AB0 - NON-MATCHING (tu_00304880.c, parked in batch 97), 69.7% (26 bad).

   Is either camera (D_004C4130[i], flag bit 0 of byte 0x230) closer than 5000 to the
   object's slot vector (func_003024E0(p->fB) + 0x10)? Then func_00304880(p, D_00398180),
   else func_00304910(p); returns 0. The loop keeps its constant-init guard through the enum
   counter (guide §6 "Loop pragmas as plain C" (A)).

   The only difference: the original keeps p in a1 across `jal func_003024E0` (`daddu a1, a0`
   before the call, `daddu a0, a1` after it) - MWCC knows that func_003024E0 never writes a1,
   so func_003024E0 is a function defined EARLIER IN THE SAME FILE (guide §6 "Static callee
   keeps registers"). Ours saves p in s0 (an extra sq / frame 0x20) and the arrays take other
   temps. Batch 97 checked it: with the line
       extern u8 D_005EC090[];
       static u8 *func_003024E0(u8 id) { return D_005EC090 + id * 32; }
   in place of the prototype below, both versions MATCH (75 / 75, the nop after bc1t too).
   func_003024E0 is at 0x3024E0 in tu_00302200 (asm, asm/tu_00302200.s): so tu_00302200 and
   tu_00304880 look like ONE source file, cut in two by our unit split. This function waits for
   that (merge the two units, or func_003024E0 as C in front of it in the same object).

   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_00304880.c --variants nonmatching/tu_00304880/func_00304AB0.c --short
*/
#include "types.h"
#include "vu0.h"
//@ func_00304AB0 0x304AB0
typedef enum { T304_0 } T304Idx;
typedef struct { u8 pad[0x230]; s8 b0 : 1; s8 rest : 7; u8 pad2[0xF]; } T304Cam;
typedef struct { u8 pad[0xB]; u8 fB; } T304Obj;
u8 *func_003024E0(u8 id);
void func_00304910(T304Obj *p);
void func_00304880(T304Obj *p, void *d);
extern u8 D_00398180[];
//== best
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
