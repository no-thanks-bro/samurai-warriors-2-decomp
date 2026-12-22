/* tu_002F9D10.h - tu_002F9D10.c functions other C units use (batch 169): the windows of
   StateConfig.c's options screen, the UI sound / window set-up func_002F9D10 (StateConfig.c,
   StateTreasures.c) and the 3-part bar func_002FB870 (PartsSugo6.c). The types are the
   definitions' (docs/notes/batch169.md lists what the callers had). */
#ifndef TU_002F9D10_H
#define TU_002F9D10_H

#include "common.h"
#include "StateConfig.h"    /* PadW, CfgOpt */

struct CpBuf;               /* cmnparts.h */

void func_002F9D10(int k);
void func_002FABC0(struct CpBuf *b);
void func_002FADD0(struct CpBuf *b, int mode, int x, int y, int z, int w, int h, u8 a, int pl);
void func_002FB870(u64 *p, int i, int x, int y, int z, int w, int h, int alpha);
int func_002FCF30(struct CpBuf *b, u8 sel);
/* (batch 301) also PartsSugo6.c's pad set-up panel */
void func_002FBB50(struct CpBuf *b, int i, int x, int y, int z, int w, int h, int alpha, int k);
void func_002FCC00(struct CpBuf *b, int i, int x, int y, int w, int h, int icon, int str, int k, u8 hl,
                   u8 alpha);
int func_002FD9E0(struct CpBuf *b, struct CpBuf *pk, int *l, int n, u8 c, u8 sel);
int func_002FDCA0(struct CpBuf *b, int *l, int n, u8 c, u8 side, u8 sel);
int func_002FDD20(struct CpBuf *b, int *l, int n, u8 c, u8 sel);
int func_002FE450(struct CpBuf *b, u8 sel);
int func_002FE4E0(struct CpBuf *b, u8 sel);
int func_002FE570(struct CpBuf *b, CfgOpt *o, u8 sel);
int func_002FEE90(struct CpBuf *b);
int func_002FF0C0(struct CpBuf *b);
int func_002FF2A0(struct CpBuf *b, PadW *pd, u8 sel);
int func_002FF790(struct CpBuf *b, PadW *pd, u8 sel, u8 cur, int mode);
int func_002FF940(struct CpBuf *b, u8 *s, u8 sel);             /* asm (StateConfig.c's types) */

#endif /* TU_002F9D10_H */
