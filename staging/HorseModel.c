/* HorseModel.c -- 0x2F3750-0x2F3AD0 (5 functions, 0x380 bytes).
   Pilot decomp (staging); functions tagged for tools/mwcc_try.py.
   Status: 5/5 MATCH with the harness defaults.

   Data owned by this unit:
     .rodata 0x38F580 (0xD, align 8)  "HorseModel.c" -- emitted by func_002F3750 (two uses, one copy)
     .data   0x36D950 u8[16]          D_0036D950, read by func_002F3990
             0x36D960 u8[16][5]       D_0036D960, model index per (horse type, part); >=17 = none
             0x36D9B0 u16[17]         D_0036D9B0, LINKDATA BNS entry per model; pad to 0x36D9E0
     .bss    0x5D3010 HorseInst[150] (0xD7A0), 0x5E07B0 HorseModel[17] (0x330),
             0x5E0AE0 HorseShared (0x4060) -- contiguous up to 0x5E4B40, each align 16.
             MWCC emits these three .bss sections in REVERSE declaration order.
   Not owned: D_0039C500 / D_0039C508 (u64, .sbss, set elsewhere). */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long u64;
typedef signed char s8;
typedef short s16;
typedef int s32;

#define NUM_HORSE_MODELS 17
#define NUM_HORSE_INSTS 150

/* 0x30 bytes */
typedef struct {
    u8 data[0x30];
} HorseModel;

/* 0x170 bytes */
typedef struct {
    u8 pad[0x168];
    s8 used : 1; /* 0x168 bit 0 */
    u8 pad169[7];
} HorseInst;

typedef struct {
    u8 data[0x4060];
} HorseShared;

extern void *func_001026A0(int, int, void *, int, u32, u32, char *, int);
extern void func_001480D0(HorseShared *);
extern void func_001480E0(void *, HorseShared *, int, int);
extern void func_00148500(HorseModel *);
extern void func_001486C0(void *, HorseModel *, u64);
extern void func_0014FC20(HorseInst *);
extern void func_0014FC80(HorseInst *, int);
extern void func_001482F0(HorseShared *);
extern void func_00148740(HorseModel *);
extern void func_0014FD20(HorseInst *);
extern void func_00150070(HorseInst *, HorseModel *);

extern u8 D_0036D950[16];                 /* .data */
extern u8 D_0036D960[16][5];              /* .data */
extern u16 D_0036D9B0[NUM_HORSE_MODELS];  /* .data: LINKDATA indices 0x157.. */
extern u64 D_0039C500;
extern u64 D_0039C508;

/* .bss of this unit */
extern HorseInst D_005D3010[NUM_HORSE_INSTS];
extern HorseModel D_005E07B0[NUM_HORSE_MODELS];
extern HorseShared D_005E0AE0;

//@ func_002F3750 0x2F3750
void func_002F3750(void) {
    int i;
    HorseModel *m;
    void *p = func_001026A0(1, 0x155, 0, 1, 0, 0, "HorseModel.c", 104);
    func_001480D0(&D_005E0AE0);
    func_001480E0(p, &D_005E0AE0, 0x2920, 0x3CE4);
    m = D_005E07B0;
    for (i = 0; i < NUM_HORSE_MODELS; i++, m++) {
        func_00148500(m);
        p = func_001026A0(1, D_0036D9B0[i], 0, 1, 0, 0, "HorseModel.c", 116);
        /* The range test is written out; "i >= 14 && i <= 16" and a switch both compile differently. */
        if (i == 9 || (u32)(i - 14) < 3) {
            func_001486C0(p, m, D_0039C508);
        } else {
            func_001486C0(p, m, D_0039C500);
        }
    }
    for (i = 0; i < NUM_HORSE_INSTS; i++) {
        func_0014FC20(&D_005D3010[i]);
        func_0014FC80(&D_005D3010[i], 0);
    }
}

//@ func_002F38A0 0x2F38A0
void func_002F38A0(void) {
    int i;
    func_001482F0(&D_005E0AE0);
    for (i = 0; i < NUM_HORSE_MODELS; i++) {
        func_00148740(&D_005E07B0[i]);
    }
    for (i = 0; i < NUM_HORSE_INSTS; i++) {
        func_0014FD20(&D_005D3010[i]);
    }
}

//@ func_002F3920 0x2F3920
void func_002F3920(void) {
    HorseInst *p = D_005D3010; /* declared before i: swaps s0/s1 */
    int i;
    for (i = 0; i < NUM_HORSE_INSTS; i++, p++) {
        p->used = 0;
        func_00150070(p, 0);
    }
}

//@ func_002F3990 0x2F3990
u8 func_002F3990(int i) {
    return D_0036D950[i];
}

inline HorseModel *get_model(int k) {
    if (k < NUM_HORSE_MODELS) {
        return &D_005E07B0[k];
    }
    return 0;
}

inline HorseInst *find_free_inst(void) {
    int i;
    HorseInst *p = D_005D3010;
    for (i = 0; i < NUM_HORSE_INSTS; i++, p++) {
        if (!p->used) {
            return p;
        }
    }
    return 0;
}

//@ func_002F39B0 0x2F39B0
void func_002F39B0(int type, HorseInst **out) {
    int j;
    for (j = 0; j < 5; j++) {
        HorseModel *m = get_model(D_0036D960[type][j]);
        if (m) {
            out[j] = find_free_inst();
            if (out[j]) {
                func_00150070(out[j], m);
                out[j]->used = 1;
            }
        } else {
            out[j] = 0;
        }
    }
}
