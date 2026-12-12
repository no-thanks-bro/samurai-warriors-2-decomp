/* file.c -- 0x1023E0-0x1029F0 (10 functions, 0x610 bytes).
   LINKDATA archive access. Pilot decomp (docs/notes/pilot1.md), promoted to src/; functions tagged for tools/mwcc_try.py.
   Status: 10/10 MATCH with the harness defaults.

   Data owned by this unit (defined below; placed by the ranges in config/units.csv):
     .rodata 0x3746F0-0x3747AE  4 x "cdrom0:LINKDATA.?NS;1" (align 16), "/LINKDATA.BNS",
                                then the function literals "\\LINKDATA.ANS", "file.c",
                                "\\LINKDATA.BNS", "\\LINKDATA.CNS" (align 8) -- MWCC emits
                                them in exactly this order when the two objects below are
                                defined at the top of the file.
     .data   0x35D6A0 (0x10)    D_0035D6A0[4], pointers to the 4 "cdrom0:" strings
     .sdata  0x39BF04 (4)       D_0039BF04 -> "/LINKDATA.BNS"
     .bss    0x43F460 (0x34)    D_0043F460 (FileState); unit bss ends 0x43F4A0 (16-byte align) */

#include "common.h"
#include "linkdata.h"
#include "types.h"

/* sceCdlFILE (libcdvd, SDK 2.x+): 0x24 bytes */
typedef struct {
    u32 lsn;
    u32 size;
    char name[16];
    u8 date[8];
    u32 flag;
} sceCdlFILE;

/* The table pointer is read through an explicit cast of the work struct: without the cast
   MWCC folds the member offset into %lo(sym+0x18); the original keeps it in the load,
   lw 0x18(sym + 8*arc). Probably a macro in the original source. */
#define LINK_TABLE(arc) (((FileState *)&D_0043F460)->hdr[arc].table)

/* Data of this unit, defined here: config/units.csv gives file the ranges
   .rodata 0x3746F0-0x3747B0, .data 0x35D6A0-0x35D6B0, .sdata 0x39BF04-0x39BF08. */
char *D_0035D6A0[4] = {
    "cdrom0:LINKDATA.ANS;1",
    "cdrom0:LINKDATA.BNS;1",
    "cdrom0:LINKDATA.CNS;1",
    "cdrom0:LINKDATA.DNS;1",
};
char *D_0039BF04 = "/LINKDATA.BNS";

extern void func_00100840(sceCdlFILE *, char *, int);
extern int func_00116030(void);
extern void func_00100CD0(char *, u32, u32, void *);
extern void func_00100B60(char *, u32, u32, void *);
extern void func_00100C30(u32, u32, u32, void *);
extern void func_00100A90(u32, u32, u32, void *);
extern u32 func_00115E80(char *);
extern int func_00100A00(int wait);
extern int func_00100A70(void);
extern int func_00115580(void);
extern void func_00100D70(void);

/* load a file by path (same file / line convention; static: only this unit calls it) */
static void *func_00102850(char *path, void *buf, int read, u32 size, u32 offset, char *file, int line);

//@ func_001023E0 0x1023E0
static void func_001023E0(void) {
    int i;
    for (i = 0; i < 4; i++) {
        LinkHeader *h = &D_0043F460.hdr[i];
        switch (i) {
        case 0: {
            sceCdlFILE f;
            func_00100840(&f, "\\LINKDATA.ANS", 0);
            D_0043F460.lsn[i] = f.lsn;
            h->buf = func_00102D80(0x40, 0x800);
            func_00102850(D_0035D6A0[i], h->buf, 1, 0x800, 0, "file.c", 61);
            break;
        }
        case 1: {
            sceCdlFILE f;
            func_00100840(&f, "\\LINKDATA.BNS", 0);
            D_0043F460.lsn[i] = f.lsn;
            h->buf = func_00102D80(0x40, 0x5800);
            func_00102850(D_0035D6A0[i], h->buf, 1, 0x5800, 0, "file.c", 74);
            break;
        }
        case 2: {
            sceCdlFILE f;
            func_00100840(&f, "\\LINKDATA.CNS", 0);
            D_0043F460.lsn[i] = f.lsn;
            h->buf = func_00102D80(0x40, 0x800);
            func_00102850(D_0035D6A0[i], h->buf, 1, 0x800, 0, "file.c", 87);
            break;
        }
        case 3:
            h->buf = 0;
            break;
        default:
            h->buf = 0;
            break;
        }
        if (h->buf) {
            if (*(int *)h->buf != LINKDATA_MAGIC) {
                func_00102E90(h->buf);
                h->buf = 0;
                h->table = 0;
            } else {
                h->table = (LinkEntry *)((u8 *)h->buf + 0x10);
            }
        }
    }
}

//@ func_001025E0 0x1025E0
static void func_001025E0(void) {
    int i;
    for (i = 0; i < 4; i++) {
        LinkHeader *h = &D_0043F460.hdr[i];
        D_0043F460.lsn[i] = 0;
        if (h->buf) {
            func_00102E90(h->buf);
        }
    }
}

//@ func_00102650 0x102650
u32 func_00102650(int arc, int idx) {
    if (D_0043F460.hdr[arc].buf == 0) {
        return 0;
    }
    return LINK_TABLE(arc)[idx].size;
}

//@ func_001026A0 0x1026A0
/* LINKDATA loader (125 callers). arc = archive 0..3 (A/B/C/DNS), idx = entry in its table,
   buf = destination or NULL to allocate (align 0x40, size rounded up to 0x800),
   wait != 0: callers use the buffer right away (header loads pass 1) -> blocking read,
   size = bytes or 0 for the table size, offset = byte offset (rounded UP to sectors),
   file/line = __FILE__/__LINE__ of the caller (unused in this build). Returns buf. */
void *func_001026A0(int arc, int idx, void *buf, int wait, u32 size, u32 offset, char *file, int line) {
    if (size == 0) {
        size = func_00102650(arc, idx);
    }
    size = (size + 0x7FF) >> 11;
    offset = (offset + 0x7FF) >> 11;
    if (buf == 0) {
        buf = func_00102D80(0x40, ((size << 11) + 0x7FF) & ~0x7FF);
    }
    if (func_00116030() && arc == 1 && !((u32)buf & 0x80000003)) {
        u32 sector = LINK_TABLE(arc)[idx].sector;
        if (wait) {
            func_00100CD0(D_0039BF04, offset + sector, size, buf);
        } else {
            func_00100B60(D_0039BF04, offset + sector, size, buf);
        }
    } else {
        u32 lsn;
        idx = LINK_TABLE(arc)[idx].sector; /* reusing the parameter gives the original operand order */
        lsn = D_0043F460.lsn[arc] + idx;
        if (wait) {
            func_00100C30(lsn, offset, size, buf);
        } else {
            func_00100A90(lsn, offset, size, buf);
        }
    }
    return buf;
}

//@ func_00102830 0x102830
static u32 func_00102830(char *path) {
    return func_00115E80(path);
}

//@ func_00102850 0x102850
static void *func_00102850(char *path, void *buf, int read, u32 size, u32 offset, char *file, int line) {
    u32 len = size;
    if (size == 0) {
        size = func_00102830(path);
    }
    size = (size + 0x7FF) >> 11;
    offset = (offset + 0x7FF) >> 11;
    if (buf == 0) {
        buf = func_00102D80(0x40, ((size << 11) + 0x7FF) & ~0x7FF);
    }
    if (read) {
        func_00100CD0(path, offset, size, buf);
        if (len & 0x7FF) {
            func_00118BC0((u8 *)buf + len, 0x800 - (len & 0x7FF));
        }
    }
    return buf;
}

//@ func_00102930 0x102930
int func_00102930(int wait) {
    return func_00100A00(wait) == 1;
}

//@ func_00102960 0x102960
int func_00102960(void) {
    return func_00100A70();
}

//@ func_00102980 0x102980
void func_00102980(void) {
    while (func_00115580() < 0) {
    }
    func_00100D70();
    func_001023E0();
    D_0043F460.inited = 1;
}

//@ func_001029D0 0x1029D0
void func_001029D0(void) {
    D_0043F460.inited = 0;
    func_001025E0();
}
