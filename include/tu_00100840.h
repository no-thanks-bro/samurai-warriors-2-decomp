/* tu_00100840.h - the CD read queue (tu_00100840.c, 0x100840-0x100DE0; batch 234, promoted in
 * batch 235): the type and the functions other C units call, with the definitions' types.
 * file.c is the main user; tu_00343F40.c calls func_00100A70.
 */
#ifndef TU_00100840_H
#define TU_00100840_H

#include "common.h"

/* sceCdlFILE (libcdvd, SDK 2.x+): 0x24 bytes */
typedef struct {
    u32 lsn;
    u32 size;
    char name[16];
    u8 date[8];
    u32 flag;
} sceCdlFILE;

void func_00100840(sceCdlFILE *fp, char *name, int x);     /* search a file (retries until found) */
int func_00100A00(int wait);                               /* run the queue */
int func_00100A70(void);                                   /* the drive's status */
void *func_00100A90(u32 lsn, u32 sector, u32 n, void *buf);    /* queue a read by LSN; buf, or 0 */
void *func_00100B60(char *path, u32 sector, u32 n, void *buf); /* queue a read by path */
void *func_00100C30(u32 lsn, u32 sector, u32 n, void *buf);    /* read by LSN now */
void *func_00100CD0(char *path, u32 sector, u32 n, void *buf); /* read by path now */
void func_00100D70(void);

#endif
