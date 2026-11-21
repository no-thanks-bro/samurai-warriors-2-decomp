/* linkdata.h - LINKDATA archive access (file.c, 0x1023E0-0x1029F0), used game-wide, and
 * the allocator the loaders use (tu_00102A50).
 * Layouts from docs/notes/pilot1.md section 5 ([V] = offsets checked in the code).
 */
#ifndef LINKDATA_H
#define LINKDATA_H

#include "common.h"

#define LINKDATA_MAGIC 0x33B59   /* first word of every archive header block [V] */

/* Archives: 0 = LINKDATA.ANS, 1 = .BNS, 2 = .CNS, 3 = .DNS */

/* One entry of a LINKDATA table (8 bytes) [V]. */
typedef struct {
    u32 sector; /* start sector inside the archive */
    u32 size;   /* bytes */
} LinkEntry;

typedef struct {
    void *buf;        /* loaded header block, starts with LINKDATA_MAGIC */
    LinkEntry *table; /* buf + 0x10 */
} LinkHeader;

/* 0x43F460 (.bss of file.c, 0x34 bytes) - also read outside file.c (0x17BED0.., 0x244014). */
typedef struct {
    int inited;        /* 0x00 */
    u32 lsn[4];        /* 0x04 */
    LinkHeader hdr[4]; /* 0x14 */
} FileState;
extern FileState D_0043F460;

/* LINKDATA loader (125 callers): load entry `idx` of archive `arc` into `buf` (allocated
 * when NULL). wait != 0: blocking read. file/line: caller's source position, written as
 * literals at the call site (e.g. "HorseModel.c", 104 - see docs/decomp_guide.md).
 * Returns the buffer. */
void *func_001026A0(int arc, int idx, void *buf, int wait, u32 size, u32 offset, char *file, int line);

/* Size in bytes of entry `idx` of archive `arc`. */
u32 func_00102650(int arc, int idx);

/* Load a file by path (same file/line convention). */
void *func_00102850(char *path, void *buf, int read, u32 size, u32 offset, char *file, int line);

/* Read status. func_00102930 passes its argument unchanged in a0 to func_00100A00, which
 * tests it (a0 != 0 -> func_00116040(0), else func_00116040(1)) [V: asm]; callers pass 1
 * or 0. func_00116040 looks like sceCdSync(mode) [I], so `wait` != 0 = block.
 * Returns whether func_00100A00 returned 1. */
int func_00102930(int wait);
int func_00102960(void);

/* Allocator (tu_00102A50, 0x102A50-0x103060, still asm). */
void *func_00102D00(u32 size);
void *func_00102D80(u32 align, u32 size);   /* align is divided with divu [V] */
void func_00102E90(void *p);                /* free a buffer from the loaders / allocator */
int func_00102FD0(int mode);                /* sets D_0043F4D8 if mode < 2 (unsigned), returns the old value */

#endif /* LINKDATA_H */
