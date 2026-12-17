/* tu_00100840: written from scratch as a staging file (batch 234). The second part of the
   file map's row tu_00100240 (0x100240-0x100DE0): 0x100840-0x100DE0, 10 functions. The
   first part (0x100240-0x100840, the mode loop) is staging/tu_00100240.c - boundary:
   docs/notes/batch234.md, "Unit boundary: tu_00100240 / tu_00100840".

   The CD read requests of file.c (the LINKDATA loader): a request is a file (an LSN, or a
   path pointer with bit 31 set), a start sector, a sector count and a buffer. A blocking
   read (func_00100C30 / func_00100CD0) waits for the drive and runs the one request at
   D_0039C8D0[0] at once; a queued read (func_00100A90 / func_00100B60) is added to the queue
   D_0039C8F0, which func_00100950 sorts by start sector and starts as one list when the
   drive is free. Each list ends with a request whose words are all -1. The CD layer
   functions func_00115E10 .. func_00116100 are tu_00114ED0_gs_cdvd (asm).

   Data used:
     .sbss   0x39C380           the queue's count D_0039C380 - extern
     .bss    0x39C8D0-0x39D900  the blocking request + its end mark D_0039C8D0[2], the
                                queue D_0039C8F0 - extern */

#include "common.h"

/* ---- types ---- */

/* sceCdlFILE (libcdvd, SDK 2.x+): 0x24 bytes (the same view as src/file.c) */
typedef struct {
    u32 lsn;
    u32 size;
    char name[16];
    u8 date[8];
    u32 flag;
} sceCdlFILE;

/* a read request */
typedef struct {
    u32 file;               /* 0x00 the LSN, or the path pointer | 0x80000000; -1 = end */
    u32 sector;             /* 0x04 the first sector (relative to the file) */
    u32 n;                  /* 0x08 the number of sectors */
    void *buf;              /* 0x0C */
} T1008Req; /* 0x10 */

/* ---- data (all extern) ---- */

extern int D_0039C380;              /* .sbss the number of queued requests */
extern T1008Req D_0039C8D0[2];      /* .bss the blocking request and its end mark */
extern T1008Req D_0039C8F0[];       /* .bss the queue */

/* ---- prototypes ---- */

int func_00115E10(sceCdlFILE *fp, char *name, int x);  /* tu_00114ED0_gs_cdvd: search a file */
void func_00115F80(T1008Req *list);                     /* tu_00114ED0_gs_cdvd: read a list */
int func_00116040(int mode);                            /* tu_00114ED0_gs_cdvd: sync; 1 = busy */
int func_00116100(void);                                /* tu_00114ED0_gs_cdvd */

void func_00100840(sceCdlFILE *fp, char *name, int x);
static void func_00100890(void);
static void func_00100950(void);
int func_00100A00(int wait);
int func_00100A70(void);
void *func_00100A90(u32 lsn, u32 sector, u32 n, void *buf);
void *func_00100B60(char *path, u32 sector, u32 n, void *buf);
void *func_00100C30(u32 lsn, u32 sector, u32 n, void *buf);
void *func_00100CD0(char *path, u32 sector, u32 n, void *buf);
void func_00100D70(void);

//@ func_00100840 0x100840
void func_00100840(sceCdlFILE *fp, char *name, int x) {
    while (!func_00115E10(fp, name, 0)) {
    }
}

//@ func_00100890 0x100890
static void func_00100890(void) {
    int i, j;
    u32 t;
    T1008Req *a, *b;
    a = D_0039C8F0;
    for (i = 0; i < D_0039C380 - 1; i++) {
        b = a + 1;
        for (j = i + 1; j < D_0039C380; j++) {
            if (a->file + a->sector > b->file + b->sector) {
                t = a->file; a->file = b->file; b->file = t;
                t = a->sector; a->sector = b->sector; b->sector = t;
                t = a->n; a->n = b->n; b->n = t;
                t = (u32)a->buf; a->buf = b->buf; b->buf = (void *)t;
            }
            b++;
        }
        a++;
    }
}

//@ func_00100950 0x100950
static void func_00100950(void) {
    if (func_00116040(1) == 1 || D_0039C380 == 0) {
        return;
    }
    func_00100890();
    D_0039C8F0[D_0039C380].buf = (void *)-1;
    D_0039C8F0[D_0039C380].n = -1;
    D_0039C8F0[D_0039C380].sector = -1;
    D_0039C8F0[D_0039C380].file = -1;
    func_00116040(0);
    func_00115F80(D_0039C8F0);
    D_0039C380 = 0;
}

//@ func_00100A00 0x100A00
int func_00100A00(int wait) {
    int r = 1;
    int mode = r;
    if (D_0039C380) {
        func_00100950();
    }
    if (wait) {
        mode = 0;
    }
    if (func_00116040(mode) == 1) {
        r = 0;
    }
    return r;
}

//@ func_00100A70 0x100A70
int func_00100A70(void) {
    return func_00116100();
}

//@ func_00100A90 0x100A90
void *func_00100A90(u32 lsn, u32 sector, u32 n, void *buf) {
    if (func_00116040(1) == 1) {
        return 0;
    }
    if (!buf) {
        return 0;
    }
    D_0039C8F0[D_0039C380].file = lsn;
    D_0039C8F0[D_0039C380].sector = sector;
    D_0039C8F0[D_0039C380].n = n;
    D_0039C8F0[D_0039C380].buf = buf;
    D_0039C380++;
    return buf;
}

//@ func_00100B60 0x100B60
void *func_00100B60(char *path, u32 sector, u32 n, void *buf) {
    if (func_00116040(1) == 1) {
        return 0;
    }
    if (!buf) {
        return 0;
    }
    D_0039C8F0[D_0039C380].file = (u32)path | 0x80000000;
    D_0039C8F0[D_0039C380].sector = sector;
    D_0039C8F0[D_0039C380].n = n;
    D_0039C8F0[D_0039C380].buf = buf;
    D_0039C380++;
    return buf;
}

//@ func_00100C30 0x100C30
void *func_00100C30(u32 lsn, u32 sector, u32 n, void *buf) {
    func_00116040(0);
    if (!buf) {
        return 0;
    }
    D_0039C8D0[0].file = lsn;
    D_0039C8D0[0].sector = sector;
    D_0039C8D0[0].n = n;
    D_0039C8D0[0].buf = buf;
    func_00115F80(D_0039C8D0);
    func_00116040(0);
    return buf;
}

//@ func_00100CD0 0x100CD0
void *func_00100CD0(char *path, u32 sector, u32 n, void *buf) {
    func_00116040(0);
    if (!buf) {
        return 0;
    }
    D_0039C8D0[0].file = (u32)path | 0x80000000;
    D_0039C8D0[0].sector = sector;
    D_0039C8D0[0].n = n;
    D_0039C8D0[0].buf = buf;
    func_00115F80(D_0039C8D0);
    func_00116040(0);
    return buf;
}

//@ func_00100D70 0x100D70
void func_00100D70(void) {
    D_0039C380 = 0;
    D_0039C8F0[0].buf = (void *)-1;
    D_0039C8F0[0].n = -1;
    D_0039C8F0[0].sector = -1;
    D_0039C8F0[0].file = -1;
    D_0039C8D0[1].buf = (void *)-1;
    D_0039C8D0[1].n = -1;
    D_0039C8D0[1].sector = -1;
    D_0039C8D0[1].file = -1;
    D_0039C8D0[0].buf = (void *)-1;
    D_0039C8D0[0].n = -1;
    D_0039C8D0[0].sector = -1;
    D_0039C8D0[0].file = -1;
}
