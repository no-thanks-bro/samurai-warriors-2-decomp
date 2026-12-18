/* tu_0023A040.h - the memory-card layer of tu_0023A040.c (batch 253; written from scratch in
   batch 258): one libmc command at a time on port 0. saveload.c sets the command and its
   arguments and polls func_0023A810 every frame; tu_00106300.c calls the init. */
#ifndef TU_0023A040_H
#define TU_0023A040_H

#include "common.h"

void func_0023A040(int port);               /* reset the command state */
void func_0023A080(int port);               /* reset the open file of a port */
void func_0023A6A0(int k);                  /* select directory entry k (< 5) */
int func_0023A6E0(void);                    /* the selected entry */
char *func_0023A710(int i);                 /* name of directory entry i ("" past the count) */
u32 func_0023A780(void);                    /* free space */
int func_0023A7B0(void);                    /* entry count */
int func_0023A7E0(void);                    /* card flags */
int func_0023A810(void);                    /* per frame: issue or wait; 1 = finished */
void func_0023A890(void);                   /* start the command */
int func_0023A8A0(void);                    /* the state */
void func_0023A8B0(int cmd);                /* set the command (MC_*) */
void func_0023A8C0(void *buf, int size);    /* read / write buffer */
void func_0023A900(int whence, int offset); /* seek */
void func_0023A940(int mode, u8 *name);     /* open mode and file name */
void func_0023A990(u8 *name);               /* directory name */
void func_0023A9C0(void);                   /* init: sceMcInit, the three resets */

#endif
