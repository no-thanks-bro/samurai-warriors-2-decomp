/* model.h - the generic model object and model instances of the 0x147xxx-0x150xxx module
   (tu_00147B30.c / tu_0014FF00.c). */
#ifndef MODEL_H
#define MODEL_H

#include "common.h"
#include "types.h"          /* Chara, QVec */

/* Model (0x30 bytes): set up from a loaded model file. */
typedef struct {
    u8 pad00[8];
    int f8;         /* 0x08 nonzero = set up (checked by ModelManager 0x1C5550) */
    u8 pad0C[0x24];
} Model;

/* Model instance (0x170 bytes). */
typedef struct {
    u8 pad[0x120];
    f32 m120[4][4]; /* 0x120 the instance's 4x4 matrix (vu0MulMatrix destination in
                       ModelSugo6.c; copied with lq by func_0014FD40) */
    int f160;       /* 0x160 */
    u8 f164;        /* 0x164 (read by func_0014FD40) */
    u8 f165;        /* 0x165 Weapon.c: the weapon's f49 (read by func_0014FD40) */
    u8 f166;        /* 0x166 pool index (set by ModelManager 0x1C4330); ModelSugo6.c: a
                       colour / variant byte (read with lbu) */
    u8 f167;        /* 0x167 ModelSugo6.c: the model type (index into its model table) */
    s8 used : 1;    /* 0x168 bit 0: instance allocated */
    u8 pad169[7];
} ModelInst;

/* Second, bigger model instance (0x220 bytes) with the same kind of "used" flag
 * (ModelManager.c pools; functions func_00148A70 init, func_001498C0 release,
 * func_00148E80 / func_00149670 / func_00149780 / func_00149960 set-up). */
typedef struct {
    u8 pad[0x1E8];
    int f1E8;       /* 0x1E8 Weapon.c func_0016D940 clears it on release */
    u8 pad1EC[0xC];
    int f1F8;       /* 0x1F8 nonzero = set up (released by func_001498C0) */
    u8 pad1FC[6];
    s8 f202;        /* 0x202 pool index (set by ModelManager 0x1C4330) */
    u8 pad203[9];
    s8 used : 1;    /* 0x20C bit 0: instance allocated */
    u8 pad20D[0x13];
} ModelInst2;

void func_00148500(Model *m);                       /* init */
void func_00148A70(ModelInst2 *p);                  /* init (ModelManager.c) */
void func_001486C0(void *file, Model *m, u64 tex);  /* set up from a loaded file + texture handle */
void func_00148740(Model *m);                       /* release */
void func_0014FC20(ModelInst *inst);
void func_0014FC80(ModelInst *inst, int);
void func_0014FD20(ModelInst *inst);
void func_00150070(ModelInst *inst, Model *m);
void func_00148780(Model *m);                       /* (ModelManager.c) */
/* lights */
void func_00149960(ModelInst2 *, const float (*)[4], const float (*)[4], const float *);
void func_0014FD40(ModelInst *inst);  /* draw: reads 0x160 / 0x164 / 0x165, lq of m120 */
/* lights, as func_00149960 */
void func_0014FF00(const float (*)[4], const float (*)[4], const float *);
void func_001499F0(ModelInst2 *p, Model *m, Model *m2);   /* set a ModelInst2 up from a Model */
/* build the bone matrices of both frames, then n more frames (flag = func_00149B00's byte flag).
   tu_00147B30.c defines it on its own T147Inst2 view and does not include this header. */
void func_0014D930(ModelInst2 *p, int flag, int n);
/* func_0014FBE0 (a model's bone matrix k) is not declared here: Weapon.c needs `u8 k`, effect.c
   `int k` (with u8 its lbu leaves the jal delay slot). */

/* Model resource object, 0xA0 bytes, laid out by func_001480E0: +0x00 file, +0x04 ptr, +0x08..0x0F
   u16 x4, +0x10 u32[16], +0x50 u32[16], +0x90 u64 texture handle (ModelManager's MdlRes.tex),
   +0x98/+0x99 u8. HorseModel.c passes its block D_005E0AE0, ModelManager.c MdlRes+0x10, hence void
   *. */
void func_001480D0(void *obj);                              /* reset (two words) */
void func_001480E0(void *file, void *obj, int vram, int cbp); /* set up from a loaded file */

/* 0x20-byte model object (ModelManager.c MdlRes.o110, MotionManager.c MmSet arrays) */
typedef struct {
    int f0;
    u8 pad[0x1C];
} MdlObj20;
void func_00147B70(MdlObj20 *m);                    /* reset */
void func_00147B90(void *file, MdlObj20 *m);        /* set up from a loaded file entry */

/* tu_0014FF00.c: the GS / VU1 packet functions and the character helpers. func_00150080 /
   func_00150330 are not here: they take that unit's camera view T14FCam *, the callers pass `void
   *cam`. */
void func_00150010(void *c);                        /* ambient colour (ItemModel.c) */
void func_001501D0(void);                           /* (MotionManager.c, tu_0025CDA0.c) */
void func_00150280(void);
void func_001504B0(int aref);  /* GS TEST / ALPHA / ZBUF; aref used as a byte */
void func_00150590(void);
void func_00150660(Chara *c, QVec *d, int k);       /* direction bits */
void func_00150980(Chara *c, QVec *d);
void func_00150CC0(Chara *c, u32 m);
void func_00150CE0(Chara *c, u32 m);
void func_00150D00(Chara *c);
void func_00150DE0(Chara *o);                       /* (tu_001652F0.c) */
void func_00150EF0(Chara *o);
void func_00150F80(Chara *o);                       /* (tu_001652F0.c, tu_00167600.c) */

#endif /* MODEL_H */
