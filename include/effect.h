/* effect.h - effect.c functions other units call (batch 35). The record types stay in
 * effect.c; only the tag of the one a prototype needs is declared here. */
#ifndef EFFECT_H
#define EFFECT_H

#include "types.h"

struct Fx5765A0;   /* 0x120-byte effect record (effect.c); SecretsScene.c passes its own blocks */
struct FxN2;       /* the same 0x120 record seen as a group-list node (effect.c) */
struct FxMat;      /* effect.c's 4x4 matrix `Mat` ({ QVec r[4]; }) */

void func_001CDB60(void);   /* load the effect files (tu_00100240) */
void func_001CE350(void);   /* (StateBattle) */
void func_001CE480(void);   /* release the effect buffers (StateBattle, tu_001D5740) */
/* start an effect id on a new pooled 0x120 record; returns the record (as int; 0 = none):
 * a / b to fF0 / fF4 (1CEB30) or fF0 / fF8 (1CECA0), c = flags (tu_00151020.c + asm units).
 * b is a pointer (the effect's direction; batch 114): with an int parameter a caller's
 * `(int)&r->dir` is kept across the next call in a saved register */
int func_001CEB30(int id, void *a, void *b, int c);
int func_001CECA0(int id, void *a, void *b, int c);
/* the same on a caller-owned record (tu_00151020.c passes its Rec120 table entries) */
void func_001CEE10(struct FxN2 *n, int id, void *a, int b, int c);
int func_001CEF70(int id, Chara *o, int b, int c);    /* the new effect (o != NULL); tu_0024A2C0.c uses it (batch 243; was void) - tu_00151020.c + 9 asm units ignore it */
void func_001CF060(int k);  /* (tu_001DDC50, tu_001DEA00) */
void func_001CF140(int k);  /* (tu_00151020.c) */
void func_001CF1F0(void);   /* fade step (tu_0025CDA0, StateBattle, tu_001DEA00, PartsSugo6) */
void func_001CFB80(void);   /* (SecretsScene.c passes it as a callback) */
void func_001CFCC0(int a);  /* (tu_0025CDA0) */
void func_001D1F60(struct Fx5765A0 *p, u32 idx);      /* record init (SecretsScene.c) */
int func_001D2E10(u32 f, QVec *v);                    /* (tu_00221B50, tu_00257480, tu_002F3C20) */
/* batch 40 (prototypes settled by the batch 38 matches) */
/* fill m with effect id's matrix; returns the FxN1 record (as int) when c & 1, else 0
 * (MotionManager 0x173380, tu_00167600; both asm) */
int func_001CE5A0(int id, struct FxMat *m, int c);
int func_001CE7B0(int p, QVec *pos, QVec *dir, int x);  /* effect at pos facing dir (tu_00151020.c) */
int func_001CE720(int p, QVec *pos, QVec *dir, int x);  /* effect at pos (ModelSugo6.c; batch 46) */
void func_001CE920(int id, QVec *pos, QVec *dir, int x, int o);  /* effect for character o (tu_00258A10.c; batch 127) */
void func_001CF6C0(u8 s);                             /* (tu_00167600, asm) */
/* batch 60 (StateBattle.c) */
extern void *D_0057E1B0[];      /* .bss, 4 texture slots for ids 13..16, right after D_0057E0B0 */
/* batch 117: the two effect records of each side (func_001CEB30 handles; tu_00151020.c sets them,
   tu_001D5740.c func_001D75E0 sets their 0x800 flag and clears them, func_001C6870 clears all
   four) - moved from those files' own views (Pair8 / T57Fx * / int) */
extern int D_0057E0A0[][2];     /* .bss 0x57E0A0-0x57E0B0 */
/* batch 257: the trail pass (0 / 1) whose hidden trails are skipped (.sbss; effect.c sets it,
   tu_00210B60.c / tu_00221B50.c read it) - moved from the three local copies */
extern int D_0039C568;
void func_001CF320(void);       /* (PartsSugo6.c) */
void func_001CF4E0(int k);
/* (batch 67, moved from StateBattle.c's local list) */
void func_001CDD10(int a);      /* asm */
void func_001CE200(void);
void func_001CE460(void);
void func_001CFAC0(int a);
/* batch 131, moved from the C units' local copies (same type everywhere; effect.c had `Vec *` = QVec) */
int func_001CF000(int id, int x, int b, int c);   /* (tu_00258A10.c casts the result to its effect view) */
int func_001CF3D0(int k, QVec *x);                /* asm, parked (effect.c, tu_002488C0.c, tu_00257480.c, tu_00258A10.c) */

#endif /* EFFECT_H */
