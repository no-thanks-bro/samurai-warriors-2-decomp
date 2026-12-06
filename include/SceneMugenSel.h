#ifndef SCENEMUGENSEL_H
#define SCENEMUGENSEL_H
/* SceneMugenSel.c (0x323930-0x327170) functions other C units call (batch 65; StateShop.c,
   whose asm func_002DD770 also calls func_00325920 .. func_00327010). */

void func_00326250(int k);      /* phase switch (asm) */
void func_00326E30(void);       /* load the parts pack */
void func_00326EE0(void);       /* set up */
void func_00326FC0(void);       /* free the parts pack */
void func_003270C0(void);       /* draw */
/* batch 101 (StateShop.c func_002DD770, the floor menu) */
u8 func_00325920(void);         /* selected floor group x 10 */
u8 func_00325940(void);         /* selected stage id, 0x38 = none */
void func_00325980(void);       /* step the selection back */
void func_00325A70(void);       /* step the selection forward */
u8 func_00326E20(void);         /* phase */
void func_00327010(void);

#endif /* SCENEMUGENSEL_H */
