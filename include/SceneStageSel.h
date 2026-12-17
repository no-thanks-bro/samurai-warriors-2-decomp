#ifndef SCENESTAGESEL_H
#define SCENESTAGESEL_H
/* SceneStageSel.c (0x2B03C0-0x2B6E30) functions other C units call (batch 69).
   The asm caller tu_0015FFD0 needs no declaration. */

void func_002B6AE0(void);           /* load the parts (tu_00278E50.c, batch 221) */
void func_002B6B50(void);           /* set up (tu_00278E50.c, batch 221) */
void func_002B6C40(void);           /* free the parts pack (StateShop.c, tu_00278E50.c) */
void func_002B6D50(void);           /* draw (tu_00278E50.c, batch 221) */
/* (tu_00278E50.c func_0027A620, batch 229) */
void func_002B4FB0(int g);          /* the group to start on */
int func_002B4FD0(void);
u8 func_002B5090(void);             /* the chosen group */
u8 func_002B5100(void);             /* the chosen stage */
void func_002B5500(void);           /* cursor up / down */
void func_002B5730(void);
void func_002B5D10(int k);          /* the phase switch */
u8 func_002B6AD0(void);             /* the phase */
void func_002B6C90(void);           /* step */

#endif /* SCENESTAGESEL_H */
