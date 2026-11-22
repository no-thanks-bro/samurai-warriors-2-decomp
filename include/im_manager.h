/* im_manager.h - im_manager.c's manager object and the functions other C units call
   (im_main.c). The record (struct ImRec, 0xC8) and key (struct ImKey) types stay in
   im_manager.c. */
#ifndef IM_MANAGER_H
#define IM_MANAGER_H

#include "common.h"

struct ImRec;
struct ImKey;

/* the manager object: a byte-code script state (0x00-0x34) and a record table (0x88);
   the game's one instance is D_00597AB0 (.bss, im_main.c) */
typedef struct Im {
    u32 f00;            /* 0x00 flags (2, 8, 0x10; im_main.c tests 8 and 0x10) */
    u8 *f04;            /* 0x04 script start */
    u8 *f08;            /* 0x08 current command: [4] / [5] opcodes, [6] length */
    u8 *f0C;            /* 0x0C saved f04 */
    u8 *f10;            /* 0x10 saved f08 */
    u8 *f14;            /* 0x14 value stream */
    u8 *f18;            /* 0x18 argument stream a */
    u8 *f1C;            /* 0x1C argument stream b */
    f32 f20;            /* 0x20 */
    f32 f24;            /* 0x24 saved f20 */
    f32 f28;            /* 0x28 */
    f32 f2C;            /* 0x2C 0.5 + 0.5 sin (func_00228290) */
    int f30;            /* 0x30 */
    f32 f34;            /* 0x34 (16.0) */
    int f38;            /* 0x38 number of queued sound ids */
    int f3C[16];        /* 0x3C queued sound ids (0x5AA = none) */
    int f7C;            /* 0x7C current sound id */
    u32 *f80;           /* 0x80 script file: word 1 = offset of the first script */
    f32 f84;            /* 0x84 */
    struct ImRec *f88;  /* 0x88 record table */
    int f8C;            /* 0x8C number of records */
    struct ImKey *f90;  /* 0x90 draw-order keys, one per record */
    void *f94;          /* 0x94 */
    void *f98;          /* 0x98 */
    void *f9C;          /* 0x9C */
    void *fA0;          /* 0xA0 */
    f32 fA4[8];         /* 0xA4 rectangle + fades (func_002246A0 layout), mode 0x800 */
    f32 fC4[8];         /* 0xC4 mode 0x1000 */
    f32 fE4[8];         /* 0xE4 mode 0x4000 (func_00225480 fills 0..3) */
} Im; /* 0x104 */

void func_00229070(Im *m);                  /* (im_main.c) */
void func_00229120(Im *m);
void func_002291C0(Im *m);
void func_00229230(Im *m);
void func_00229260(Im *m, f32 dt);          /* per-frame update */
void func_002292F0(Im *m);
void func_0022A880(Im *s);
void func_0022A980(Im *s, u8 *p);           /* start script p */
void func_0022A9D0(Im *s);

#endif /* IM_MANAGER_H */
