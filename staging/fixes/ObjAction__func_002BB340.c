/* FIX for func_002BB340 (ObjAction.c, parked in staging/ObjAction.c at 84.7%) -> MATCH.
   Research: docs/notes/research1.md, pattern 2 ("switch join with andi in the delay slot").

   What must change in the unit's source (staging/ObjAction.c, later src/ObjAction.c):
   1. func_002BB340: add `default: k = a1; break;` to the flip switch (a redundant re-narrowing
      of the int parameter). This is what makes the default edge a real (empty) block, so the
      original `b join; nop` + `b call; andi a1,a2,0xFF` delay-slot layout comes out.
   2. func_002BAF70 (defined earlier in the unit, already MATCH): its second parameter must be
      `int a1` with `switch ((u8)a1)` instead of `u8 a1` / `switch (a1)`. With a u8 parameter
      every caller masks the argument (`andi a1,a1,0xFF` in the jal delay slot), which the
      original call in func_002BB340 does not have. func_002BAF70 itself still matches
      (its entry `andi v1,a1,0xFF` comes from the cast). A K&R definition also works.
   No pragma, no flag change. Verified: both functions MATCH, --data clean, in the full unit
   (39/43 of the tagged functions, the 2 new ones being this and func_002B9890).

   Check standalone:
     tools/dk.sh python3 tools/mwcc_try.py staging/fixes/ObjAction__func_002BB340.c --data */

#include "common.h"
/* self-contained on purpose: only common.h, so shared-header changes cannot break it */
extern int D_004E2DC0[]; /* game mode word (types.h) */

typedef struct {
    u8 type;
    u8 f1;
    u8 f2;
} ActEnt;

extern ActEnt *D_0039C71C;
extern u32 D_0039C740;

int func_002BAF70(int mode, int a1); /* was (int mode, u8 a1): see point 2 above */
int func_002BAFE0(int i, int a1);

//@ func_002BB340 0x2BB340
void func_002BB340(int i, int a1)
{
    int f1;

    if (i < 0) {
        return;
    }
    if (i < 3) {
        func_002BAF70(i, a1);
        return;
    }
    if ((u32)i >= D_0039C740) {
        return;
    }
    f1 = D_0039C71C[i].f1;
    if (D_004E2DC0[0] == 2 ? f1 != 0 : f1 == 1) {
        u8 k = a1;
        switch (k) {
        case 0:
            k = 1;
            break;
        case 2:
            k = 3;
            break;
        case 1:
            k = 0;
            break;
        case 3:
            k = 2;
            break;
        default:
            k = a1; /* redundant on purpose: needed for the delay-slot layout */
            break;
        }
        a1 = k;
    } else {
        a1 = (u8)a1;
    }
    func_002BAFE0(i, a1);
}
