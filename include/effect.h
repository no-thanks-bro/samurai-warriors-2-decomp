/* effect.h - functions of effect.c. The record types stay in effect.c; only the tag of the one a
 * prototype needs is declared here. */
#ifndef EFFECT_H
#define EFFECT_H

#include "types.h"

struct Fx5765A0;   /* 0x120-byte effect record (effect.c); SecretsScene.c passes its own blocks */
struct FxN2;       /* the same 0x120 record seen as a group-list node (effect.c) */
struct FxMat;      /* effect.c's 4x4 matrix `Mat` ({ QVec r[4]; }) */

void func_001CDB60(void);   /* load the effect files (tu_00100240) */
void func_001CE350(void);   /* (StateBattle) */
void func_001CE480(void);   /* release the effect buffers (StateBattle, tu_001D5740) */
/* start an effect id on a new pooled 0x120 record; returns the record (as int; 0 = none): a / b
 * to fF0 / fF4 (func_001CEB30) or fF0 / fF8 (func_001CECA0), c = flags. b is a pointer (the
 * effect's direction): with an int parameter a caller's `(int)&r->dir` is kept across the next
 * call in a saved register */
int func_001CEB30(int id, void *a, void *b, int c);
int func_001CECA0(int id, void *a, void *b, int c);
/* the same on a caller-owned record (tu_00151020.c passes its Rec120 table entries) */
void func_001CEE10(struct FxN2 *n, int id, void *a, int b, int c);
int func_001CEF70(int id, Chara *o, int b, int c);    /* the new effect (o != NULL) */
void func_001CF060(int k);  /* (tu_001DDC50, tu_001DEA00) */
void func_001CF140(int k);  /* (tu_00151020.c) */
void func_001CF1F0(void);   /* fade step (tu_0025CDA0, StateBattle, tu_001DEA00, PartsSugo6) */
void func_001CFB80(void);   /* (SecretsScene.c passes it as a callback) */
void func_001CFCC0(int a);  /* (tu_0025CDA0) */
void func_001D1F60(struct Fx5765A0 *p, u32 idx);      /* record init (SecretsScene.c) */
int func_001D2E10(u32 f, QVec *v);                    /* (tu_00221B50, tu_00257480, tu_002F3C20) */
/* fill m with effect id's matrix; returns the FxN1 record (as int) when c & 1, else 0 */
int func_001CE5A0(int id, struct FxMat *m, int c);
/* effect at pos facing dir (tu_00151020.c) */
int func_001CE7B0(int p, QVec *pos, QVec *dir, int x);
int func_001CE720(int p, QVec *pos, QVec *dir, int x);  /* effect at pos (ModelSugo6.c) */
/* effect for character o (tu_00258A10.c) */
void func_001CE920(int id, QVec *pos, QVec *dir, int x, int o);
void func_001CF6C0(u8 s);
extern void *D_0057E1B0[];      /* .bss, 4 texture slots for ids 13..16, right after D_0057E0B0 */
/* the two effect records of each side (func_001CEB30 handles): tu_00151020.c sets them,
   func_001D75E0 sets their 0x800 flag and clears them, func_001C6870 clears all four */
extern int D_0057E0A0[][2];     /* .bss 0x57E0A0-0x57E0B0 */
/* the trail pass (0 / 1) whose hidden trails are skipped (.sbss) */
extern int D_0039C568;
void func_001CF320(void);       /* (PartsSugo6.c) */
void func_001CF4E0(int k);
void func_001CDD10(int a);
void func_001CE200(void);
void func_001CE460(void);
void func_001CFAC0(int a);
/* (tu_00258A10.c casts the result to its effect view) */
int func_001CF000(int id, int x, int b, int c);
int func_001CF3D0(int k, QVec *x);

#endif /* EFFECT_H */
