#ifndef FONT_H
#define FONT_H
/* font.c (0x144340-0x147B20; C since batch 95, font.c includes this header): the text layout /
   draw functions and the .bss draw state that several C units use (batch 63, moved from the
   local copies of PartsSugo6.c, SceneTitle.c, MovieTelop.c and ScenePreBattle.c; all
   lui-addressed, so incomplete arrays - font.c itself reads the state as `FontState
   D_0047C0A0`). */

#include "common.h"

/* draw state: colour / mode words set around text draws */
extern int D_0047C0A4[];        /* (PartsSugo6.c, SceneTitle.c, ScenePreBattle.c) */
extern int D_0047C0A8[];        /* (PartsSugo6.c, ScenePreBattle.c) */
extern int D_0047C0AC[];
extern int D_0047C0B0[];
extern int D_0047C0B4[];        /* text draw mode (MovieTelop.c, PartsSugo6.c) */
extern int D_0047C0B8[];        /* text alignment (batch 171: PartsSugo6.c, tu_002BBF00.c,
                                   tu_002ED2E0.c dropped their copies) */
extern f32 D_0047C0C0[];        /* text cell width / height (MovieTelop.c, PartsSugo6.c,
                                   SceneTitle.c, ScenePreBattle.c) */
extern f32 D_0047C0C4[];
/* (batch 73) text colour bytes r, g, b, a (MovieTelop.c, SceneCharaSel.c) */
extern u8 D_0047C0C8[];
extern u8 D_0047C0C9[];
extern u8 D_0047C0CA[];
extern u8 D_0047C0CB[];
extern u8 D_0047C0CC[];         /* text size byte, saved / set to 0x12 around draws (SceneStageSel.c) */

/* text layout of msg into buf, w = the line width; *pw / *ph (may be NULL: MovieTelop.c passes
   0, 0) = the size; returns the width (batch 95: font.c is C, the definitions return int) */
int func_001475B0(void *msg, void *buf, int w, int *pw, int *ph);
void func_00146630(void *buf, int x, int y, int a, int *b);
void func_00146F10(void *s, int x, int y, int w, int h, int a, int b);   /* boxed text */
void func_00147060(void *s, int x, int y, int w, int h, int a, int b);   /* the same, centred
                                                   (batch 95: SceneMugenSel.c dropped its copy) */
int func_001471D0(void *s, int *w, int *h);     /* size of a laid-out text (batch 73: MovieTelop.c,
                                                   SceneCharaSel.c); returns the width */

#endif /* FONT_H */
