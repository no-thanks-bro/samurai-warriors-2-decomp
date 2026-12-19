/* tu_002AF810: written from scratch as a staging file (batch 270). The file map's row
   tu_002AF810 (0x2AF810-0x2B03C0, 7 functions), between src/SceneCharaSel.c and
   src/SceneStageSel.c. Boundary: docs/notes/batch270.md, "Unit boundary: tu_002AF810".

   A battle light flash: the colour table D_0038DB90 (QVec per kind, .rodata), the flash
   state D_005C1D00 (0x30: position, colour, frames, the frame count, a radius; .bss, extern)
   and the stage's ambience light (StgAmbient.c's file D_0039C640 and its tables D_0058E120 /
   D_0058E150). func_002AF8A0 starts a flash (tu_00151020.c), func_002AF860 counts it down
   (MotionManager.c), func_002AF830 clears it (StateBattle.c), func_002AF810 is a colour
   (tu_001E2F60.c); func_002AF8E0 / func_002AF920 fetch the ambience's light vectors for
   func_002AF950, the per-character light set-up (tu_00167600.c's func_00168AD0). */

#include "common.h"
#include "types.h"          /* QVec, D_0039C640, func_00118BC0 */
#include "vu0.h"            /* vu0CopyVector */

/* the flash state */
typedef struct {
    QVec pos;           /* 0x00 */
    QVec col;           /* 0x10 a row of D_0038DB90 */
    int n;              /* 0x20 frames */
    int left;           /* 0x24 frames left */
    f32 r;              /* 0x28 */
    u8 pad2C[4];
} T2AFFlash; /* 0x30 */
extern T2AFFlash D_005C1D00;            /* .bss */

extern QVec D_0038DB90[];               /* .rodata: the flash colours */
extern QVec *D_0058E120[];              /* .bss (StgAmbient.c): [k] -> D_0058EF30[5][k] */
extern QVec *D_0058E150[];              /* .bss (StgAmbient.c): [k] -> D_0058EF30[4][k] */

/* StgAmbient.c's ambience file (its struct Obj1E8) seen from here: the vector at 0x10 */
typedef struct {
    QVec dir;           /* 0x00 */
    QVec f10;           /* 0x10 */
} T2AFAmb;

/* ---- this unit ---- */

//@ func_002AF810 0x2AF810
QVec *func_002AF810(int k)
{
    return &D_0038DB90[k];
}

//@ func_002AF830 0x2AF830
void func_002AF830(void)
{
    func_00118BC0(&D_005C1D00, sizeof(D_005C1D00));
}

//@ func_002AF860 0x2AF860
void func_002AF860(void)
{
    T2AFFlash *f = &D_005C1D00;     /* the members directly: 42.9% */

    if (f->left > 0) {
        f->left--;
    } else {
        f->left = 0;
        f->n = 0;
    }
}

//@ func_002AF8A0 0x2AF8A0
void func_002AF8A0(QVec *pos, int k, int n, f32 r)
{
    T2AFFlash *f = &D_005C1D00;     /* the members directly: 35.0% */

    vu0CopyVector(&f->pos, pos);
    vu0CopyVector(&f->col, &D_0038DB90[k]);
    f->r = r;
    f->n = n;
    f->left = n;
}

//@ func_002AF8E0 0x2AF8E0
void func_002AF8E0(QVec *a, QVec *b, int k)
{
    vu0CopyVector(a, &((T2AFAmb *)D_0039C640)->f10);
    vu0CopyVector(b, D_0058E120[k]);
}

//@ func_002AF920 0x2AF920
void func_002AF920(QVec *a, int k)
{
    vu0CopyVector(a, D_0058E150[k]);
}

/* func_002AF950: NON-MATCHING (batch 263 (81.1%, registers; 82.1% with func_002AF8E0 /
   func_002AF920 static)), best attempt in nonmatching/tu_002AF810/func_002AF950.c */
INCLUDE_ASM("asm/nonmatchings/tu_002AF810", func_002AF950);
