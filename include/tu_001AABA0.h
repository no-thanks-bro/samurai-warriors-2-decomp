/* tu_001AABA0 (C since batch 184): the button icons of the font's message text. Each draws
   one sprite of the common texture pack at x / y, depth z, alpha a, size w x h, GS argument
   pri. w / h are u32: font.c's func_001463B0 passes its int members through them and loads
   them first only with this type (an `int` prototype gave 46.5%); the sprite math divides
   them signed (the unit's fillers take int, the two one-body functions work on int copies).
   font.c's func_001463B0 calls all fourteen, tu_002F9D10.c func_001AB080. The twelve packet
   fillers are static in the unit. */
#ifndef TU_001AABA0_H
#define TU_001AABA0_H

#include "common.h"

void func_001AADB0(int x, int y, int z, int a, int pri, u32 w, u32 h);  /* icon 0x3F03 */
void func_001AB080(int x, int y, int z, int a, int pri, u32 w, u32 h);  /* icon 0x3F04 */
void func_001AB350(int x, int y, int z, int a, int pri, u32 w, u32 h);  /* icon 0x3F05 */
void func_001AB620(int x, int y, int z, int a, int pri, u32 w, u32 h);  /* icon 0x3F06 */
void func_001AB8F0(int x, int y, int z, int a, int pri, u32 w, u32 h);  /* icon 0x3F07 (280, 96) */
void func_001ABBC0(int x, int y, int z, int a, int pri, u32 w, u32 h);  /* icon 0x3F07 (300, 96) */
void func_001ABE90(int x, int y, int z, int a, int pri, u32 w, u32 h);  /* icon 0x3F07 (320, 96) */
void func_001AC160(int x, int y, int z, int a, int pri, u32 w, u32 h);  /* icon 0x3F08 */
void func_001AC430(int x, int y, int z, int a, int pri, u32 w, u32 h);  /* icon 0x3F09 */
void func_001AC700(int x, int y, int z, int a, int pri, u32 w, u32 h);  /* icon 0x3EF9 */
void func_001AC9D0(int x, int y, int z, int a, int pri, u32 w, u32 h);  /* icon 0x3EFA */
void func_001ACCA0(int x, int y, int z, int a, int pri, u32 w, u32 h);  /* icon 0x3EFB (double width) */
void func_001ACD60(int x, int y, int z, int a, int pri, u32 w, u32 h);  /* icon 0x3EFC (double width) */
void func_001ACF80(int x, int y, int z, int a, int pri, u32 w, u32 h);  /* icon 0x3F43 (double width) */

#endif
