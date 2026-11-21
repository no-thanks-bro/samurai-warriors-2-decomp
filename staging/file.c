/* file.c -- 0x1023E0-0x1029F0 (10 functions, 0x610 bytes).
   LINKDATA archive access. Pilot decomp (staging); functions tagged for tools/mwcc_try.py.
   Status: 10/10 MATCH with the harness defaults.

   Data owned by this unit (verified by compiling with PILOT_DEFINE_DATA and comparing bytes):
     .rodata 0x3746F0-0x3747AE  4 x "cdrom0:LINKDATA.?NS;1" (align 16), "/LINKDATA.BNS",
                                then the function literals "\\LINKDATA.ANS", "file.c",
                                "\\LINKDATA.BNS", "\\LINKDATA.CNS" (align 8) -- MWCC emits
                                them in exactly this order when the two objects below are
                                defined at the top of the file.
     .data   0x35D6A0 (0x10)    D_0035D6A0[4], pointers to the 4 "cdrom0:" strings
     .sdata  0x39BF04 (4)       D_0039BF04 -> "/LINKDATA.BNS"
     .bss    0x43F460 (0x34)    D_0043F460 (FileState); unit bss ends 0x43F4A0 (16-byte align) */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long u64;
typedef signed char s8;
typedef short s16;
typedef int s32;

#define LINKDATA_MAGIC 0x33B59

/* sceCdlFILE (libcdvd, SDK 2.x+): 0x24 bytes */
typedef struct {
    u32 lsn;
    u32 size;
    char name[16];
    u8 date[8];
    u32 flag;
} sceCdlFILE;

/* One entry of a LINKDATA table (8 bytes). */
typedef struct {
    u32 sector; /* start sector inside the archive */
    u32 size;   /* bytes */
} LinkEntry;

typedef struct {
    void *buf;        /* loaded header block (0x800 bytes, starts with LINKDATA_MAGIC) */
    LinkEntry *table; /* buf + 0x10 */
} LinkHeader;

/* 0x43F460, .bss of this unit (0x43F460-0x43F4A0) */
typedef struct {
    int inited;            /* 0x00 */
    u32 lsn[4];            /* 0x04 */
    LinkHeader hdr[4];     /* 0x14 */
} FileState;
extern FileState D_0043F460;

/* The table pointer is read through an explicit cast of the work struct: without the cast
   MWCC folds the member offset into %lo(sym+0x18); the original keeps it in the load,
   lw 0x18(sym + 8*arc). Probably a macro in the original source. */
#define LINK_TABLE(arc) (((FileState *)&D_0043F460)->hdr[arc].table)

#ifdef PILOT_DEFINE_DATA
char *D_0035D6A0[4] = {
    "cdrom0:LINKDATA.ANS;1",
    "cdrom0:LINKDATA.BNS;1",
    "cdrom0:LINKDATA.CNS;1",
    "cdrom0:LINKDATA.DNS;1",
};
char *D_0039BF04 = "/LINKDATA.BNS";
#else
extern char *D_0035D6A0[4];   /* .data: "cdrom0:LINKDATA.ANS;1" ... ".DNS;1" */
extern char *D_0039BF04;      /* .sdata: "/LINKDATA.BNS" */
#endif

extern void func_00100840(sceCdlFILE *, char *, int);
extern void *func_00102D80(int align, u32 size);
extern void func_00102E90(void *);
extern int func_00116030(void);
extern void func_00100CD0(char *, u32, u32, void *);
extern void func_00100B60(char *, u32, u32, void *);
extern void func_00100C30(u32, u32, u32, void *);
extern void func_00100A90(u32, u32, u32, void *);
extern u32 func_00115E80(char *);
extern void func_00118BC0(void *, u32);
extern int func_00100A00(void);
extern int func_00100A70(void);
extern int func_00115580(void);
extern void func_00100D70(void);

void *func_00102850(char *path, void *buf, int read, u32 size, u32 offset, char *file, int line);

//@ func_001023E0 0x1023E0
void func_001023E0(void) {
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
void func_001025E0(void) {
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
u32 func_00102830(char *path) {
    return func_00115E80(path);
}

//@ func_00102850 0x102850
void *func_00102850(char *path, void *buf, int read, u32 size, u32 offset, char *file, int line) {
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
int func_00102930(void) {
    return func_00100A00() == 1;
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
