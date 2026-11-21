/* FIX for func_001FA5E0 (SecretsScene.c, parked in nonmatching/SecretsScene/ at 75.9%) -> MATCH.
   Research: docs/notes/research1.md, pattern 6 ("0/1 index from a two-armed if/else").

   What must change in the unit's source (src/SecretsScene.c):
   1. Add `#pragma opt_rebuildconditionals off` to the unit. Recommended place: right after the
      #include lines at the top of src/SecretsScene.c (a per-file setting). Verified: with the
      pragma at the top, all 16 functions that already match in SecretsScene.c still match and
      this one matches too (17/17, --data clean). A per-function form also works:
          #pragma push
          #pragma opt_rebuildconditionals off
          int func_001FA5E0(int id) { ... }
          #pragma pop
      (the 16 other functions do not react to the pragma either way, so the two forms cannot be
      told apart from this unit alone).
   2. Write the index as the plain two-armed if/else below (no tricks).
   Why: opt_rebuildconditionals (on by default at -O4) turns `if (c) x = 0; else x = 1;` into
   xor+sltu; the original keeps the branches (bne; nop; b join; li 0 / li 1). It is the only one
   of ~70 optimizer pragmas that produces the original code (full sweep). It is NOT a global
   flag: with it on the command line 10 already-matching functions in 7 other units break
   (they need the if-conversion), so it was set for this file/function only.

   Check standalone:
     tools/dk.sh python3 tools/mwcc_try.py staging/fixes/SecretsScene__func_001FA5E0.c --data */

#include "common.h"

#pragma opt_rebuildconditionals off

typedef struct Chara {
    u8 pad0[0x118];
    int f118;           /* 0x118 */
    u8 pad11C[0x32];
    u8 f14E;            /* 0x14E */
    u8 pad14F[0x36];
    u8 f185;            /* 0x185 */
    u8 pad186[0x106];
    struct Chara *f28C; /* 0x28C */
} Chara;

typedef struct {
    u8 pad0[0x20];
    float f20; /* 0x20 */
    u8 pad24[0xC];
} SceneElem; /* 0x30 */

typedef struct {
    int mode;        /* 0x00 */
    int f04;
    float dt;        /* 0x08 */
    float t0;        /* 0x0C */
    float t1;        /* 0x10 */
    float t2;        /* 0x14 */
    float tend;      /* 0x18 */
    u32 step;        /* 0x1C */
    int f20;         /* 0x20 */
    int f24;
    Chara *p28;      /* 0x28 */
    Chara *p2C;      /* 0x2C */
    void *buf;       /* 0x30 */
    u8 pad34[0x10];
    u8 f44;          /* 0x44 */
    u8 f45;          /* 0x45 */
    u8 pad46[0x2A];
    SceneElem e[2];  /* 0x70 */
} SecretScene;

extern SecretScene D_00582DE0;

//@ func_001FA5E0 0x1FA5E0
int func_001FA5E0(int id)
{
    int i;

    if (id == D_00582DE0.p28->f14E) {
        i = 0;
    } else {
        i = 1;
    }
    return D_00582DE0.step >= 6 || 0.0f < ((SecretScene *)&D_00582DE0)->e[i].f20;
}
