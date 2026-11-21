/* SeManager.c -- 0x243FC0-0x245B50 (50 functions, 0x1B90 bytes).
   Batch 4 decomp (staging); functions tagged "//@ name 0xADDR" for tools/mwcc_try.py.
   Sound-effect manager: SE banks (table D_0036A9B0) uploaded to SPU2 RAM, SE files from
   LINKDATA.ANS entry 40 (0x28), per-character voice banks, stage SE list.
   Status: 48/50 MATCH with the harness defaults (also with -DDEFINE_DATA); 2 parked under
   #if 0 (func_00245190, func_00245560), see the comments there.

   Data of this unit:
     .rodata 0x389820 int[11], 0x389850 int[11]  (func_00244740)      -- defined under DEFINE_DATA
             0x389880 "SeManager.c" (0xC)       (emitted by func_002445E0, 3 uses, 1 copy)
             0x389890 int[28], 0x389900 int[28]  (func_002453E0)      -- defined under DEFINE_DATA
     .data   0x36A9B0 SeBank[181] (0x1974) + 4 bytes to 0x36C328 -- extern (not defined)
     .sdata/.sbss 0x39C678 int (gp) -- also used by im_manager.c (0x229260) -> global
     .bss    0x59AA90 SeMgr (0x28, only this unit), 0x59AAB8 SeQueue (>= 0x6C, also used by
             tu_002E9440 -> global). The rest of the unit .bss range (to 0x5A1C04) is not
             referenced by this unit. */

#include "common.h"
#include "linkdata.h"

/* One SE bank (0x24 bytes), table of 181 (0xB5) banks at 0x36A9B0 (.data) */
typedef struct {
    u32 spu;     /* 0x00 SPU2 address of the bank (set when loaded) */
    int f04;     /* 0x04 */
    int f08;     /* 0x08 */
    int f0C;     /* 0x0C */
    int f10;     /* 0x10 sectors of the second part (0 = none) */
    int f14;     /* 0x14 sector offset in BNS 0xF5 */
    u32 size;    /* 0x18 bytes in SPU2 RAM */
    int lib;     /* 0x1C sound library group/handle (4..10 = loadable banks) */
    int slot;    /* 0x20 library slot, 15 = not loaded */
} SeBank;
#define SE_NUM_BANKS 0xB5
#define SE_NO_SLOT 15

/* LINKDATA.ANS entry 40 header: count + 0x14-byte entries at +8 */
typedef struct {
    int f0;      /* 0x00 */
    int ofs;     /* 0x04 sectors */
    int size;    /* 0x08 sectors */
    u8 pad0C[8];
} SeFile; /* 0x14 */

typedef struct {
    int count;   /* 0x00 */
    int f4;
    SeFile e[1]; /* 0x08 */
} SeFileTbl;

/* 0x59AA90 (.bss, 0x28 bytes, referenced only by this unit) */
typedef struct {
    int f00;          /* 0x00 */
    int f04;          /* 0x04 */
    SeFileTbl *tbl;   /* 0x08 LINKDATA BNS 0xF6 */
    int bank[2];      /* 0x0C per player */
    u32 f14;          /* 0x14 SPU2 base */
    u32 f18;          /* 0x18 SPU2 bytes used */
    u8 *buf[2];       /* 0x1C double buffer (SPU addresses) */
    int cur;          /* 0x24 */
} SeMgr;

/* 16-byte entry filled by func_0031DEF0 */
typedef struct {
    u8 d[16];
} SeEnt16;

/* 0x59AAB8 (.bss, also used by tu_002E9440) */
typedef struct {
    u64 f00;      /* 0x00 */
    u64 f08;      /* 0x08 */
    u64 f10;      /* 0x10 */
    u64 f18;      /* 0x18 */
    u64 f20;      /* 0x20 */
    int f28;      /* 0x28 */
    int f2C;      /* 0x2C */
    int f30;      /* 0x30 */
    int f34;      /* 0x34 */
    int f38;      /* 0x38 */
    SeEnt16 *p3C; /* 0x3C allocated by func_002453E0: count entries */
    int *p40;     /* 0x40 SE ids (bank << 8 | sound) */
    u8 *p44;      /* 0x44 SE kind 0..4 */
    u32 count;    /* 0x48 <= 100 */
    int f4C;      /* 0x4C */
    int f50;      /* 0x50 */
    int f54;      /* 0x54 */
    int f58;      /* 0x58 */
    int f5C;      /* 0x5C */
    int f60;      /* 0x60 */
    int f64;      /* 0x64 */
    int f68;      /* 0x68 */
} SeQueue;

/* Big object at 0x4E5BE0 (253 functions in 65 units use it): 0x184 unit slots of 0x88 bytes;
   slots 2 and 3 (0x4E5CF0, 0x4E5D78) are the two players. */
typedef struct {
    u8 pad[5];
    u8 chara;    /* 0x05 character id */
} UnitInfo;
typedef struct {
    u8 pad00[8];
    UnitInfo *info; /* 0x08 */
    u8 pad0C[0x80 - 0xC];
    u32 flags;   /* 0x80 bit 0: active, bit 10 (0x400): checked by func_00245560 */
    u8 pad84[4];
} Unit88; /* 0x88 */
typedef struct {
    u8 data[0xC0];
} Obj4F5940;
typedef struct {
    Unit88 unit[0x184];             /* 0x0000 */
    u8 padCE20[0xFD60 - 0xCE20];
    Obj4F5940 e[1];                 /* 0xFD60 (= 0x4F5940), indexed by Chara.f178 */
} Big4E5BE0;
extern Big4E5BE0 D_004E5BE0;

extern SeBank D_0036A9B0[SE_NUM_BANKS];
/* Indexing through a cast of the base keeps the member offset in the load
   (lw 0x1C(base + 0x24*i)); plain D_0036A9B0[i].lib folds it into %lo(). */
#define SE_BANK(i) (((SeBank *)D_0036A9B0)[i])
extern SeMgr D_0059AA90;
extern SeQueue D_0059AAB8;
extern int D_0039C678;

extern int func_00102930(int);
extern void func_00115040(int);
extern void func_001150E0(int);
extern void func_001151E0(void);
extern void func_00115360(int, int);
extern void func_00117610(int, int, int, int, int, int, int);
extern void func_001176F0(int, int, int, int);
extern void func_001177A0(int, int, int, int, int, int, int);
extern void func_001179B0(int);
extern void func_001179E0(int, int);
extern void func_00117C30(void);
extern u32 func_0031DEE0(void);
extern void func_0031DEF0(u32, SeEnt16 *, int *);
extern void func_002EA130(long, SeEnt16 *, int);
extern void func_00118000(int);
extern int func_00118020(int);
extern void func_00118050(void);
extern void func_00118070(SeFile *, int, int, int, int, int);
extern u8 *func_00118150(void);
extern void func_0017C060(void);
extern void func_0017C0C0(void);
extern void func_0017C150(void);
extern void func_0017C170(int);
extern void func_0017C2E0(void);
extern void func_002EB920(void);
extern void func_002EBB80(void);
extern void func_002EBBD0(void);
extern void func_002EBC00(void);
extern void func_002EBC40(void);
extern void func_002EBD00(void);

extern u32 D_004E2F70[];
extern int D_004E2DC8[];
extern int D_004CA8C4[];
typedef struct {
    u16 f0;
    u16 f2;      /* 0x02 */
} Obj4CA8AC;
extern Obj4CA8AC *D_004CA8AC[];

extern u8 D_004E18F3[];

#ifdef DEFINE_DATA /* -DDEFINE_DATA: .rodata tables defined here (checked against the ELF) */
/* 0x389820, 0x389850: per sound-library-group settings for func_00244740 */
const int D_00389820[11] = { 2, 100, 30, 40, 3, 50, 1, 20, 10, 4, 5 };
const int D_00389850[11] = { 10, 20, 30, 10, 10, 10, 10, 20, 10, 5, 5 };
/* 0x389890, 0x389900: banks per character slot for func_002453E0 (0xB5 = none) */
const int D_00389890[28] = {
    0x4E, 0x4F, 0xB5, 0x50, 0x51, 0xB5, 0x52, 0x53, 0x54, 0x55, 0x56, 0xB5, 0xB5, 0x58,
    0x59, 0x5A, 0x5B, 0x5C, 0x5D, 0x5E, 0x5F, 0x60, 0x61, 0x62, 0x63, 0x64, 0xB5, 0xB5,
};
const int D_00389900[28] = {
    0x81, 0x82, 0x83, 0xB5, 0xB5, 0x85, 0x86, 0x87, 0x88, 0x89, 0x8A, 0x8B, 0x8C, 0x8D,
    0xB5, 0xB5, 0x8E, 0x8F, 0x90, 0x91, 0x92, 0x93, 0x94, 0x95, 0x96, 0xB5, 0x97, 0x98,
};
#else
extern const int D_00389820[11];
extern const int D_00389850[11];
extern const int D_00389890[28];
extern const int D_00389900[28];
#endif
extern void func_00117DD0(int, int);
extern void func_00117E20(int, int);
extern void func_00117880(int, int, int);
extern void func_00117E70(int, int);
extern int func_00117F20(void);
extern int func_00117EB0(int, SeBank *);
extern void func_00244AD0(int, int);
extern void func_0016BB80(void *);
extern void func_0020DA00(void *);

typedef struct {
    u8 pad000[0x118];
    int kind;           /* 0x118 */
    u8 pad11C[0x178 - 0x11C];
    s16 f178;           /* 0x178 */
    u8 pad17A[0x198 - 0x17A];
    s8 b0 : 1;          /* 0x198 */
    s8 b1 : 1;
    u8 pad199[0x630 - 0x199];
} Chara; /* 0x630 */
extern Chara D_00484350[143];


typedef struct {
    int chara;     /* 0x00 */
    u8 pad04[0x14];
    int active;    /* 0x18 */
    u8 pad1C[0x2C];
} GsPlayer; /* 0x48 */
typedef struct {
    u8 pad[0x4340];
    GsPlayer pl[2];
} GameState;
extern GameState D_004DEAB0;

void func_002445E0(int id, u8 *buf, int wait);
void func_00244680(int id, int a1);
void func_00244740(void);
void func_00244920(void);
void func_00244BA0(void);
void func_002449B0(int bank, int wait);
void func_00245070(u8 vol);
void func_002446A0(void);
void func_00245130(void);
void func_002453E0(void);
int func_00245190(void);
void func_00245560(void);
void func_00245710(void);
void func_00245840(void);
void func_002458E0(void);
void func_002442F0(void);
void func_002447C0(void);
void func_002445C0(void);
void func_002450C0(void);
void func_00245920(void);

//@ func_00243FC0 0x243FC0
void func_00243FC0(int id, int a1, int a2) {
    SeFileTbl *t = D_0059AA90.tbl;
    if (id < t->count) {
        SeFile *e = &t->e[id];
        if (a1 < 4) {
            int sector;
            if (D_0043F460.hdr[0].buf) {
                sector = D_0043F460.hdr[0].table[40].sector;
            } else {
                sector = 0;
            }
            func_00118070(e, a1, sector, 0, a2 + (int)func_00118150(), 0);
        }
    }
}

//@ func_00244080 0x244080
int func_00244080(void) {
    return func_00118020(0) == 1;
}

//@ func_002440B0 0x2440B0
void func_002440B0(int id) {
    if (func_00102930(0) && id < 0x12E) {
        func_00244680(id, 1);
        func_00243FC0(id, 0, 0);
    }
}

//@ func_00244110 0x244110
int func_00244110(void) {
    return func_00118020(0) == 1;
}

//@ func_00244140 0x244140
int func_00244140(int a, int b) {
    SeMgr *m;
    if (!func_00102930(0)) {
        return 0;
    }
    m = &D_0059AA90;
    if (a < 0x5AA) {
        u8 *t = m->buf[m->cur];
        func_00243FC0(a + 0x12E, 0, t - func_00118150());
    }
    m->cur = m->cur == 0;
    if (b < 0x5AA) {
        func_002445E0(b + 0x12E, m->buf[m->cur], 0);
        func_00102930(0);
    }
    return 1;
}

//@ func_00244210 0x244210
int func_00244210(int id) {
    if (id > 0x5AA) {
        return 0;
    }
    func_00244680(id + 0x12E, 0);
    D_0039C678 = 1;
    func_00102930(0);
    return 1;
}

//@ func_00244260 0x244260
int func_00244260(int id) {
    if (id >= 0x5AA) {
        return 1;
    }
    if (D_0039C678 == 0) {
        func_00244680(id + 0x12E, 1);
        D_0039C678 = 1;
    }
    if (!func_00102930(0)) {
        return 0;
    }
    if (id < 0x5AA) {
        func_00243FC0(id + 0x12E, 0, 0);
        D_0039C678 = 0;
    }
    return 1;
}

//@ func_002442F0 0x2442F0
void func_002442F0(void) {
    u8 *a = func_00118150();
    D_0059AA90.buf[0] = a;
    D_0059AA90.buf[1] = a + 0x28000;
    D_0059AA90.cur = 0;
}

//@ func_00244330 0x244330
int func_00244330(void) {
    return func_00118020(0) == 1;
}

//@ func_00244360 0x244360
int func_00244360(int id) {
    if (!func_00102930(0)) {
        return 0;
    }
    if (id >= 0x16A0) {
        return 1;
    }
    func_00243FC0(id + 0x6DF, 0, 0);
    return 1;
}

//@ func_002443C0 0x2443C0
int func_002443C0(int id) {
    if (!func_00102930(0)) {
        return 0;
    }
    if (id >= 0x16A0) {
        return 1;
    }
    func_00244680(id + 0x6DF, 0);
    func_00102930(0);
    return 1;
}

//@ func_00244430 0x244430
int func_00244430(int id) {
    if (!func_00102930(0)) {
        return 0;
    }
    if (id >= 7) {
        return 1;
    }
    func_00243FC0(id + 0x6D8, 0, 0);
    return 1;
}

//@ func_00244490 0x244490
int func_00244490(int id) {
    if (!func_00102930(0)) {
        return 0;
    }
    if (id >= 7) {
        return 1;
    }
    func_00244680(id + 0x6D8, 0);
    func_00102930(0);
    return 1;
}

//@ func_00244500 0x244500
int func_00244500(void) {
    return func_00118020(0) == 1;
}

//@ func_00244530 0x244530
int func_00244530(int id) {
    if (!func_00102930(0)) {
        return 0;
    }
    func_00244680(id, 0);
    func_00102930(0);
    return 1;
}

//@ func_00244580 0x244580
void func_00244580(int id) {
    if (func_00102930(0)) {
        func_00243FC0(id, 0, 0);
    }
}

//@ func_002445C0 0x2445C0
void func_002445C0(void) {
    func_00118050();
}

//@ func_002445E0 0x2445E0
void func_002445E0(int id, u8 *buf, int wait) {
    SeFileTbl *t = D_0059AA90.tbl;
    if (id < t->count) {
        SeFile *e = &t->e[id];
        if (buf == NULL) {
            buf = func_00118150();
        }
        func_001026A0(0, 0x28, (void *)((u32)buf | 0x80000001), wait, e->size << 11, e->ofs << 11, "SeManager.c", 0x1C0);
    }
}

//@ func_00244680 0x244680
void func_00244680(int id, int a1) {
    func_002445E0(id, NULL, a1);
}

//@ func_002446A0 0x2446A0
void func_002446A0(void) {
    D_0059AA90.tbl = func_001026A0(1, 0xF6, 0, 1, 0, 0, "SeManager.c", 0x1CC);
}

//@ func_002446F0 0x2446F0
void func_002446F0(u8 vol) {
    func_00118000(vol * 0x2CDC / 15);
}

//@ func_00244740 0x244740
void func_00244740(void) {
    int i;
    for (i = 0; i < 11; i++) {
        func_00117E20(i, 100 - D_00389820[i]);
        func_00117DD0(i, D_00389850[i]);
    }
}

//@ func_002447C0 0x2447C0
void func_002447C0(void) {
    func_00117C30();
    func_002EBBD0();
    func_00244740();
}

//@ func_002447F0 0x2447F0
void func_002447F0(int id, int a1, int a2, int a3, int a4) {
    SeBank *b = &D_0036A9B0[id >> 8];
    func_00117610(b->lib, b->slot, id & 0xFF, a1, a2, a3, a4);
}

//@ func_00244840 0x244840
void func_00244840(int id, int a1) {
    SeBank *b = &D_0036A9B0[id >> 8];
    func_001176F0(b->lib, b->slot, id & 0xFF, a1);
}

//@ func_00244890 0x244890
void func_00244890(int id, int a1, int a2, int a3, int a4) {
    SeBank *b = &D_0036A9B0[id >> 8];
    func_001177A0(b->lib, b->slot, id & 0xFF, a1, a2, a3, a4);
}

//@ func_002448E0 0x2448E0
void func_002448E0(int bank) {
    SeBank *b = &D_0036A9B0[bank];
    func_001179E0(b->lib, b->slot);
}

//@ func_00244920 0x244920
void func_00244920(void) {
    int i;
    SeBank *b;
    for (i = 0, b = D_0036A9B0; i < SE_NUM_BANKS; i++, b++) {
        if (b->lib >= 4 && b->lib < 11 && b->slot < SE_NO_SLOT) {
            func_00117E70(b->lib, b->slot);
            b->slot = SE_NO_SLOT;
        }
    }
    D_0059AA90.f18 = 0;
    D_0059AA90.f04 = 0;
}

//@ func_002449B0 0x2449B0
void func_002449B0(int bank, int wait) {
    SeMgr *const m = &D_0059AA90;
    SeBank *b = &D_0036A9B0[bank];
    int has = b->f10 != 0;
    int p;
    if (has) {
        p = m->f00 + m->f04;
        b->f04 = m->f04 + 0x21000;
        m->f04 += b->f10 << 11;
    }
    func_001026A0(1, 0xF5, (void *)(b->spu | 2), wait, b->size << 11, b->f14 << 11, "SeManager.c", 0x25D);
    if (has) {
        func_001026A0(1, 0xF4, (void *)(p | 3), wait, b->f10 << 11, (b->f0C + 0x42) << 11, "SeManager.c", 0x261);
    }
    if (wait) {
        func_002448E0(bank);
    }
}

//@ func_00244AD0 0x244AD0
void func_00244AD0(int bank, int wait) {
    SeBank *b = &D_0036A9B0[bank];
    if (b->slot == SE_NO_SLOT) {
        SeMgr *const m = &D_0059AA90;
        b->slot = func_00117EB0(b->lib, b);
        if (b->slot < SE_NO_SLOT) {
            b->spu = m->f14 + m->f18;
            m->f18 += b->size;
            if (m->f14 + m->f18 < 0x1FE0BF) {
                func_002449B0(bank, wait);
            }
        }
    }
}

/* group of SE bank i (inlined into func_00244BA0); 0..3 = resident banks */
static inline int se_bank_lib(int i) {
    if (i == 0) return 0;
    if (i == 1) return 1;
    if (i == 2) return 2;
    if (i == 3 || i == 8) return 4;
    if (i == 4 || (i >= 0x4E && i < 0x65)) return 5;
    if (i == 5 || (i >= 0x65 && i < 0x81)) return 6;
    if (i == 6 || (i >= 0x81 && i < 0x99)) return 7;
    if (i == 7 || (i >= 0x99 && i < 0xB5)) return 8;
    if (i >= 9 && i < 0x23) return 9;
    if (i >= 0x23 && i < 0x3F) return 10;
    if (i >= 0x3F && i < 0x4A) return 3;
    if (i >= 0x4A && i < 0x4E) return 10;
    return 0;
}

//@ func_00244BA0 0x244BA0
void func_00244BA0(void) {
    SeMgr *const m = &D_0059AA90;
    int i;
    u32 spu;
    SeBank *b;
    D_0059AA90.f00 = func_00117F20();
    func_001026A0(1, 0xF4, (void *)(D_0059AA90.f00 | 3), 1, 0, 0, "SeManager.c", 0x290);
    D_0059AA90.f00 += 0x21000;
    D_0059AA90.f04 = 0;
    func_00245070(D_004E18F3[0]);
    func_00244740();
    b = D_0036A9B0;
    spu = 0;
    for (i = 0; i < SE_NUM_BANKS; i++, b++) {
        b->lib = se_bank_lib(i);
        if (b->lib >= 0 && b->lib < 4) {
            b->slot = func_00117EB0(b->lib, b);
            b->spu = spu + 0x7010;
            spu += b->size;
            func_002449B0(i, 1);
        } else {
            b->slot = SE_NO_SLOT;
        }
    }
    m->f18 = 0;
    m->f14 = 0x110000;
}

//@ func_00244E70 0x244E70
void func_00244E70(void) {
    int i;
    Chara *c;
    for (i = 0, c = D_00484350; i < 143; i++, c++) {
        if (c->b1) {
            func_0016BB80(c);
            if ((u32)(c->kind - 0x3D) < 3) {
                func_0020DA00(&D_004E5BE0.e[c->f178]);
            }
        }
    }
}

//@ func_00244F10 0x244F10
void func_00244F10(int on) {
    int vol;
    if (on) {
        vol = D_004E18F3[0] * 0x3FFF / 15;
    } else {
        vol = 0;
    }
    func_00117880(D_0036A9B0[2].lib, vol, 0);
    {
        SeQueue *const q = &D_0059AAB8;
        if (q->f2C != SE_NUM_BANKS) func_00117880(SE_BANK(q->f2C).lib, vol, 0);
        if (q->f30 != SE_NUM_BANKS) func_00117880(SE_BANK(q->f30).lib, vol, 0);
        if (q->f34 != SE_NUM_BANKS) func_00117880(SE_BANK(q->f34).lib, vol, 0);
        if (q->f38 != SE_NUM_BANKS) func_00117880(SE_BANK(q->f38).lib, vol, 0);
    }
}

//@ func_00245070 0x245070
void func_00245070(u8 vol) {
    func_001179B0(vol * 0x3FFF / 15);
}

//@ func_002450C0 0x2450C0
void func_002450C0(void) {
    func_00115360(0x28800, 0x55800);
    func_00244BA0();
    func_002446A0();
    func_002EBD00();
}

//@ func_00245100 0x245100
void func_00245100(void) {
    SeQueue *const q = &D_0059AAB8;
    q->f28 = 0;
    q->f10 = q->f00;
    q->f20 = q->f00;
    q->f18 = q->f08;
    q->f08 = 0;
    q->f00 = 0;
}

//@ func_00245130 0x245130
void func_00245130(void) {
    SeQueue *const q = &D_0059AAB8;
    if (q->p3C) {
        func_00102E90(q->p3C);
    }
    if (q->p40) {
        func_00102E90(q->p40);
    }
    if (q->p44) {
        func_00102E90(q->p44);
    }
}

/* func_00245190 0x245190 (0x250): PARKED, best 75.9% (35/145 differ).
   Logic complete. Residual: the original frame is 0x90 (ours 0x80: 16 bytes of unexplained
   stack), idx (0x8F..) lives in s0 and is sign-extended (dsll32/dsra32) before *every* use,
   including before the increment (ours: no extension before addiu), and q/idx/i get
   s1/s0/s5 (ours s0/s5/s1). Tried: long/int/u32 idx with (u32)/(u64) compares and
   long/int params, i+0x8F as a derived IV, indexed vs pointer arrays, inline helpers for
   the two switches, unused 16-byte local (removed by MWCC), 4 declaration orders. */
#if 0
int func_00245190(void) {
    int idx;
    SeQueue *const q = &D_0059AAB8;
    SeEnt16 *e = q->p3C;
    int *ids = q->p40;
    u8 *fl = q->p44;
    u32 i;
    u32 n;
    idx = 0x8F;
    n = func_0031DEE0();
    for (i = 0; i < n; i++, e++, ids++, fl++) {
        int id;
        int bank;
        if ((u64)idx >= 0xF3) {
            return 0;
        }
        func_0031DEF0(i, e, ids);
        func_002EA130(idx, e, *ids);
        switch (*ids) {
        case 0x404:
        case 0x405:
        case 0x407:
            *fl = 1;
            break;
        case 0x40A:
        case 0x40B:
        case 0x40C:
            *fl = 2;
            break;
        case 0x400:
        case 0x401:
        case 0x408:
        case 0x409:
        case 0x40D:
        case 0x40F:
            *fl = 3;
            break;
        case 0x60B:
            *fl = 4;
            break;
        default:
            *fl = 0;
            break;
        }
        id = *ids;
        bank = id >> 8;
        switch (bank) {
        case 4:
            bank = q->f2C;
            break;
        case 5:
            bank = q->f30;
            break;
        case 6:
            bank = q->f34;
            break;
        case 7:
            bank = q->f38;
            break;
        }
        *ids = (bank << 8) + (id & 0xFF);
        idx++;
    }
    return 1;
}
#endif

//@ func_002453E0 0x2453E0
void func_002453E0(void) {
    SeQueue *const q = &D_0059AAB8;
    int c;
    u32 n;
    if (D_004E2F70[0] & 4) {
        c = 0x1B;
    } else if (D_004E2F70[0] & 8) {
        c = 0x1A;
    } else {
        c = D_004CA8AC[0]->f2;
    }
    q->f2C = D_00389890[c];
    q->f30 = c + 0x65;
    q->f34 = D_00389900[c];
    q->f38 = c + 0x99;
    if (q->f2C != SE_NUM_BANKS) {
        func_00244AD0(q->f2C, 1);
    }
    func_00244AD0(q->f30, 1);
    if (q->f34 != SE_NUM_BANKS) {
        func_00244AD0(q->f34, 1);
    }
    func_00244AD0(q->f38, 1);
    q->f4C = q->f50 = 0xFF;
    q->f54 = q->f58 = 0;
    q->f5C = q->f60 = 0xFF;
    q->f64 = q->f68 = 0;
    q->p3C = NULL;
    q->p40 = NULL;
    q->p44 = NULL;
    if (!(D_004E2F70[0] & 4)) {
        n = func_0031DEE0();
        if (n > 100) {
            n = 100;
        }
        q->count = n;
        if (n != 0) {
            q->p3C = func_00102D80(16, n * 16);
            q->p40 = func_00102D80(16, n * 4);
            q->p44 = func_00102D80(16, n);
            func_00245190();
        }
    }
}

/* voice bank of a character (0x23 + id), SE_NUM_BANKS = none */
static inline int voice_bank(int c) {
    if (c < 0 || c >= 0x2B) return SE_NUM_BANKS;
    return c + 0x23;
}

/* func_00245560 0x245560 (0x1B0): PARKED, best 87.7% (13/106 differ).
   Logic complete. Residual: temp registers only -- the unit counter k is a3 and the voice
   bank b / search pointer share t0 in the original (ours: k t0, b a3), and the list base
   addiu t1,sp,0x40 is scheduled one slot later. Tried ~30 variants: declaration orders,
   explicit write pointer (fixed t1), loop-init orders, block-scoped c/b, inline vs macro. */
#if 0
void func_00245560(void) {
    int list[15];
    int c;
    int b;
    u32 j;
    u32 i;
    u32 n;
    Unit88 *p;
    int *w;
    u32 k;
    for (i = 0; i < 15; i++) {
        list[i] = 0x2B;
    }
    n = 0;
    w = list;
    for (p = &D_004E5BE0.unit[4], k = 4; k < 0x184; k++, p++) {
        if ((p->flags & 1) && (p->flags & 0x400)) {
            c = p->info->chara;
            b = voice_bank(c);
            if (b != SE_NUM_BANKS && (b < 0x3F || b > 0x49)) {
                for (j = 0; j < n; j++) {
                    if (c == list[j]) {
                        break;
                    }
                }
                if (j >= n) {
                    if (n >= 15) {
                        break;
                    }
                    *w++ = c;
                    n++;
                }
            }
        }
    }
    for (i = 0; i < n; i++) {
        b = voice_bank(list[i]);
        if (b != SE_NUM_BANKS) {
            func_00244AD0(b, 1);
        }
    }
}
#endif

//@ func_00245710 0x245710
void func_00245710(void) {
    int a;
    {
        Unit88 *const o = &D_004E5BE0.unit[2];
        if (o->flags & 1) {
            a = voice_bank(o->info->chara);
            if ((a >= 0x23 && a <= 0x3E) || (a >= 0x4A && a < 0x4E)) {
                func_00244AD0(a, 1);
            }
        } else {
            a = SE_NUM_BANKS;
        }
    }
    {
        Unit88 *const o = &D_004E5BE0.unit[3];
        if (o->flags & 1) {
            int b = voice_bank(o->info->chara);
            if (a != b && ((b >= 0x23 && b <= 0x3E) || (b >= 0x4A && b < 0x4E))) {
                func_00244AD0(b, 1);
            }
        }
    }
}

//@ func_00245840 0x245840
void func_00245840(void) {
    int i;
    for (i = 0; i < 2; i++) {
        if (D_004DEAB0.pl[i].active) {
            int b = D_004DEAB0.pl[i].chara + 9;
            D_0059AA90.bank[i] = b;
            if (i == 0) {
                func_00244AD0(b, 1);
            } else if (D_004DEAB0.pl[i].chara != D_004DEAB0.pl[0].chara) {
                func_00244AD0(b, 1);
            }
        }
    }
}

//@ func_002458E0 0x2458E0
void func_002458E0(void) {
    SeQueue *const q = &D_0059AAB8;
    q->f00 = q->f08 = q->f10 = q->f18 = 0;
    q->f20 = 0;
    q->f28 = 0;
    q->f2C = q->f30 = q->f34 = q->f38 = SE_NUM_BANKS;
}

//@ func_00245920 0x245920
void func_00245920(void) {
    func_00244920();
    func_002458E0();
    func_00245840();
    func_00245710();
    func_00245560();
    func_002453E0();
}

//@ func_00245970 0x245970
void func_00245970(void) {
    func_0017C150();
    func_002447C0();
    func_002445C0();
    func_00244920();
    func_00245130();
    func_002EBC00();
    func_00115040(0);
}

//@ func_002459C0 0x2459C0
void func_002459C0(void) {
    func_00115040(0);
    func_002EBC40();
    func_00245920();
    func_002442F0();
    func_0017C0C0();
    if (!(D_004E2F70[0] & 8) || D_004E2DC8[0] < 6) {
        if (D_004CA8C4[0] < 0x28) {
            func_0017C170(D_004CA8C4[0]);
        }
        func_001151E0();
    }
}

//@ func_00245A50 0x245A50
void func_00245A50(int a) {
    switch (a) {
    case 0:
        func_001150E0(3);
        break;
    case 1:
        func_001150E0(2);
        break;
    case 2:
        func_001150E0(1);
        break;
    case 3:
        func_001150E0(0);
        break;
    }
}

//@ func_00245AD0 0x245AD0
void func_00245AD0(void) {
    func_002EB920();
    func_002EBB80();
}

//@ func_00245B00 0x245B00
void func_00245B00(void) {
    func_0017C060();
}

//@ func_00245B20 0x245B20
void func_00245B20(void) {
    func_002450C0();
    func_0017C2E0();
}
