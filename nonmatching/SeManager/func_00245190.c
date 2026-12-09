/* Score (batch 165, tools/check_parked.sh): best 77.2% today, standalone (35 bad, 145 / 143 insns; the 75.9% below is the same 35 bad over the older score rule). */
/* func_00245190 - NON-MATCHING (parked in batch 4, SeManager.c; promoted batch 6).
 * Harness (batch 6): 35 bad, orig 145 / compiled 143 insns, 77.2%.
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py nonmatching/SeManager/func_00245190.c --diff
 */
/* func_00245190 0x245190 (0x250): PARKED, best 75.9% (35/145 differ);
   attempt: nonmatching/SeManager/func_00245190.c.
   Logic complete. Residual: the original frame is 0x90 (ours 0x80: 16 bytes of unexplained
   stack), idx (0x8F..) lives in s0 and is sign-extended (dsll32/dsra32) before *every* use,
   including before the increment (ours: no extension before addiu), and q/idx/i get
   s1/s0/s5 (ours s0/s5/s1). Tried: long/int/u32 idx with (u32)/(u64) compares and
   long/int params, i+0x8F as a derived IV, indexed vs pointer arrays, inline helpers for
   the two switches, unused 16-byte local (removed by MWCC), 4 declaration orders. */
#include "common.h"
#include "linkdata.h"
#include "types.h"
#include "SeManager.h"
#include "tu_0017BFE0.h"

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

/* Unit88 / Big4E5BE0 D_004E5BE0 (unit block), Chara, GameState D_004DEAB0: include/types.h */

extern SeBank D_0036A9B0[SE_NUM_BANKS];
/* Indexing through a cast of the base keeps the member offset in the load
   (lw 0x1C(base + 0x24*i)); plain D_0036A9B0[i].lib folds it into %lo(). */
#define SE_BANK(i) (((SeBank *)D_0036A9B0)[i])
extern SeMgr D_0059AA90;
extern SeQueue D_0059AAB8;
extern int D_0039C678;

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
extern void func_002EB920(void);
extern void func_002EBB80(void);
extern void func_002EBBD0(void);
extern void func_002EBC00(void);
extern void func_002EBC40(void);
extern void func_002EBD00(void);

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

extern Chara D_00484350[143];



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


//@ func_00245190 0x245190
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
