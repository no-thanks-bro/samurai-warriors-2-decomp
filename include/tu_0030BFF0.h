#ifndef TU_0030BFF0_H
#define TU_0030BFF0_H

#include "types.h"      /* TexInfo */

/* tu_0030BFF0 (batch 213 as tu_00310490.h; renamed with its unit and widened in batch 219): what
   other C units call, with the definitions' types. The record types are incomplete here; their
   layouts stay in tu_0030BFF0.c, and callers with their own views of a record cast at the call
   (the T310Pl pattern of batch 213):
   T310Pl   a player's item list, 0x9A (GcItem r[8], u8 n at 0x98, u8 sel at 0x99) - StatePostBattle.c
            (SpoPl), StatePreBattle.c (SpbPl), StateShop.c (ShopPl);
   T310Val  the ten values of a character / an officer, 0x28 (lv, exp, u32 st[8]) - StatePostBattle.c
            and tu_002C2160.c pass byte arrays / T2C2Lv;
   TbfBlink a blink object, 0x18 (an alpha moving between two bounds) - ScenePreBattle.c (W.f30C),
            tu_002C2160.c (T2C2Blink);
   T310Vtx  a line end, 0x10 (x, y, z, u8 c[4]) - tu_002F9D10.c (T2F9Vtx). */
typedef struct T310Pl T310Pl;
typedef struct T310Val T310Val;
typedef struct TbfBlink TbfBlink;
typedef struct T310Vtx T310Vtx;
struct CpBuf;

/* the button of action k in player pl's pad set-up: its icon (through D_0036E160) and its glyph
   string */
void func_0030C040(int pl, int k, int x, int y, int z, int a, int pri, u32 w, u32 h);
char *func_0030C090(int pl, int k);
/* a blink's reset and set-up */
void func_0030C160(TbfBlink *o);
void func_0030C190(TbfBlink *o, f32 t, u8 a, u8 hi, u8 lo, int dir);
/* the glyph of a character's base record */
u8 func_0030C2E0(int id);
/* the cursor bar */
void func_0030C740(int x, int y, int w, int h, int k, int a);
/* the nine-slice frame (texture 0x3F5F) */
void func_0030E3D0(int x, int y, int z, int w, int h, int a, int k);
/* the ten values of character ch / officer id into p */
void func_00310490(int ch, T310Val *p);
void func_00310830(int id, T310Val *p);
/* player list p: a copy of character ch's eight items, the number in use and the selected one */
void func_00311E40(T310Pl *p, int ch);
/* a pack image's texture; a textured sprite of it; the same with texel corners */
TexInfo *func_003132F0(u64 *p, struct CpBuf *pk, u8 k, int d);
void func_00313350(TexInfo *t, u64 pk, int x, int y, int z, int w, int h, int a, int b, int c);
void func_00313740(TexInfo *t, u64 pk, int x, int y, int z, int w, int h, int u, int v, int uw,
                   int vh, int a, int b, int c, int d);
/* a thick line from a to b */
void func_00313BB0(T310Vtx *a, T310Vtx *b, int w);
/* an item's name plate */
void func_0031B090(int x, int y, int z, int w, int h, int a, int b, int k, int id, u8 lv);

#endif
