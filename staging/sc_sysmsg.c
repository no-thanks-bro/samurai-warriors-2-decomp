/* sc_sysmsg.c -- 0x2486C0-0x2488C0 (2 functions, 0x200 bytes).
   Batch 2 decomp (staging); functions tagged "//@ name 0xADDR" for tools/mwcc_try.py.
   Status: 2/2 MATCH with the harness defaults (config/compiler.txt).

   Data:
     .rodata 0x389C88 (0xC, align 8)  "sc_sysmsg.c" -- emitted by func_002486E0 (owned)
     .bss    0x4C7868 SysMsgRes (0xE0) D_004C7868 -- NOT clearly owned: its fields are read by
             the code just before this unit (0x246170-0x2480EC: +0x4, +0x8, +0xC, +0x94, +0xD8),
             so either the unit really starts earlier or the object is a shared global. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long u64; /* MWCC PS2: long is 64-bit */
typedef signed char s8;
typedef short s16;
typedef int s32;

/* Packed resource file: a count, then (offset, size) pairs; offsets are relative to the
   start of the block that holds the table. The sub-tables have no count. */
typedef struct {
    u32 ofs;
    u32 size;
} PackEntry;

typedef struct {
    u32 count;
    PackEntry e[1];
} PackHeader;

#define SYSMSG_N1 34
#define SYSMSG_N2 17

/* 0x4C7868, 0xE0 bytes */
typedef struct {
    PackHeader *buf;      /* 0x00 loaded file (LINKDATA BNS 0x25) */
    void *p4;             /* 0x04 buf + e[0] */
    void *p8;             /* 0x08 buf + e[1] */
    void *tbl1[SYSMSG_N1]; /* 0x0C sub-table e[2], 34 entries */
    void *tbl2[SYSMSG_N2]; /* 0x94 sub-table e[3], 17 entries */
    void *pD8;            /* 0xD8 buf + e[4] */
    int fDC;              /* 0xDC set to 0x40 */
} SysMsgRes;

extern void *func_001026A0(int arc, int idx, void *buf, int wait, u32 size, u32 ofs, char *file, int line);
extern void func_00102E90(void *);

extern SysMsgRes D_004C7868;

//@ func_002486C0 0x2486C0
void func_002486C0(void) {
    func_00102E90(D_004C7868.buf);
}

//@ func_002486E0 0x2486E0
void func_002486E0(void) {
    u32 i; /* sltiu */
    PackHeader *h;
    PackEntry *t;
    PackEntry *e; /* own register (a0 = h + 4) */
    /* "*const": without it every r-> before the first loop is folded into %lo(D+ofs);
       with it r stays in s0 like the original */
    SysMsgRes *const r = &D_004C7868;
    h = func_001026A0(1, 0x25, 0, 1, 0, 0, "sc_sysmsg.c", 1584);
    r->buf = h;
    e = h->e;
    r->p4 = (u8 *)h + e[0].ofs;
    r->p8 = (u8 *)h + e[1].ofs;
    t = (PackEntry *)((u8 *)h + e[2].ofs);
    for (i = 0; i < SYSMSG_N1; i++) {
        r->tbl1[i] = (u8 *)t + t[i].ofs;
    }
    t = (PackEntry *)((u8 *)h + e[3].ofs);
    for (i = 0; i < SYSMSG_N2; i++) {
        r->tbl2[i] = (u8 *)t + t[i].ofs;
    }
    r->pD8 = (u8 *)h + e[4].ofs;
    r->fDC = 0x40;
}

