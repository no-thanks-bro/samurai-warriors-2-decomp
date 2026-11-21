/* FlagModel.c -- 0x2EBD50-0x2EC250 (8 functions, 0x500 bytes).
   Batch 2 decomp (staging); functions tagged "//@ name 0xADDR" for tools/mwcc_try.py.
   Status: 8/8 MATCH with the harness defaults (config/compiler.txt).

   Data owned by this unit:
     .rodata 0x38F4D8 (0xC, align 8)   "FlagModel.c" -- emitted by func_002EBE80 (two uses, one copy)
     .data   0x36D830 u16[15][2]       D_0036D830, LINKDATA BNS entries (texture, model) per flag
                                       type: 0x374,0x375 ... 0x390,0x391; pad to 0x36D870
     .sbss   0x39C750 int              D_0039C750, number of slots in use
     .bss    0x5CEBB0 ModelInst[10]    D_005CEBB0 (0xE60)
             0x5CFA10 FlagSlot[4]      D_005CFA10 (0x100) -- unit .bss ends at 0x5CFB10 */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long u64; /* MWCC PS2: long is 64-bit */
typedef signed char s8;
typedef short s16;
typedef int s32;

#define FLAG_NONE 15
#define NUM_FLAG_TYPES 15
#define NUM_FLAG_SLOTS 4
#define NUM_FLAG_INSTS 10

/* 0x30 bytes; the same model object as HorseModel in HorseModel.c (func_00148500 init,
   func_001486C0 setup, func_00148740 release). */
typedef struct {
    u8 data[0x30];
} Model;

/* 0x170 bytes; the same instance object as HorseInst in HorseModel.c
   (func_0014FC20 / func_0014FC80 / func_0014FD20 / func_00150070). */
typedef struct {
    u8 pad[0x160];
    int f160;      /* 0x160 */
    u8 pad164[4];
    s8 used : 1;   /* 0x168 bit 0 */
    u8 pad169[7];
} ModelInst;

/* texture header loaded from LINKDATA (only the two fields used here) */
typedef struct {
    u8 pad[0x24];
    u16 w; /* 0x24 */
    u16 h; /* 0x26 */
} TexHeader;

/* 0x40 bytes */
typedef struct {
    TexHeader *tex; /* 0x00 loaded texture file, freed after upload */
    void *mdl;      /* 0x04 loaded model file */
    int type;       /* 0x08 FLAG_NONE = free */
    int ready;      /* 0x0C */
    Model model;    /* 0x10 */
} FlagSlot;

extern void *func_001026A0(int arc, int idx, void *buf, int wait, u32 size, u32 ofs, char *file, int line);
extern void func_00102E90(void *);
extern void func_00102FD0(int);
extern u64 func_001077F0(void *, int, int);
extern void func_00148500(Model *);
extern void func_001486C0(void *, Model *, u64);
extern void func_00148740(Model *);
extern void func_0014FC20(ModelInst *);
extern void func_0014FC80(ModelInst *, int);
extern void func_0014FD20(ModelInst *);

#ifdef DEFINE_DATA /* -DDEFINE_DATA: data defined here (checked against the ELF) */
u16 D_0036D830[NUM_FLAG_TYPES][2] = {
    { 0x374, 0x375 }, { 0x376, 0x377 }, { 0x378, 0x379 }, { 0x37A, 0x37B }, { 0x37C, 0x37D },
    { 0x37E, 0x37F }, { 0x380, 0x381 }, { 0x382, 0x383 }, { 0x384, 0x385 }, { 0x386, 0x387 },
    { 0x388, 0x389 }, { 0x38A, 0x38B }, { 0x38C, 0x38D }, { 0x38E, 0x38F }, { 0x390, 0x391 },
};
int D_0039C750;
ModelInst D_005CEBB0[NUM_FLAG_INSTS];
FlagSlot D_005CFA10[NUM_FLAG_SLOTS];
#else
extern u16 D_0036D830[NUM_FLAG_TYPES][2]; /* .data */
extern int D_0039C750;                    /* .sbss */
extern ModelInst D_005CEBB0[NUM_FLAG_INSTS];
extern FlagSlot D_005CFA10[NUM_FLAG_SLOTS];
#endif

//@ func_002EBD50 0x2EBD50
void func_002EBD50(void) {
    int i;
    FlagSlot *s;
    D_0039C750 = 0;
    s = D_005CFA10;
    for (i = 0; i < NUM_FLAG_SLOTS; i++, s++) {
        func_00148500(&s->model);
        s->type = FLAG_NONE;
        s->tex = 0;
        s->mdl = 0;
        s->ready = 0;
    }
    for (i = 0; i < NUM_FLAG_INSTS; i++) {
        func_0014FC20(&D_005CEBB0[i]);
        func_0014FC80(&D_005CEBB0[i], 0);
    }
}

//@ func_002EBDE0 0x2EBDE0
void func_002EBDE0(void) {
    int i;
    FlagSlot *s;
    for (i = 0; i < NUM_FLAG_INSTS; i++) {
        func_0014FD20(&D_005CEBB0[i]);
    }
    D_0039C750 = 0;
    s = D_005CFA10;
    for (i = 0; i < NUM_FLAG_SLOTS; i++, s++) {
        s->type = FLAG_NONE;
        s->tex = 0;
        s->mdl = 0;
        s->ready = 0;
    }
}

//@ func_002EBE80 0x2EBE80
int func_002EBE80(int type, int wait) {
    FlagSlot *s;
    if (type < 0 || type >= NUM_FLAG_TYPES) {
        return 0;
    }
    s = &D_005CFA10[D_0039C750];
    func_00102FD0(0);
    s->tex = func_001026A0(1, D_0036D830[type][0], 0, wait, 0, 0, "FlagModel.c", 105);
    func_00102FD0(1);
    s->mdl = func_001026A0(1, D_0036D830[type][1], 0, wait, 0, 0, "FlagModel.c", 110);
    s->type = type;
    D_0039C750++;
    return 1;
}

//@ func_002EBF80 0x2EBF80
int func_002EBF80(void) {
    FlagSlot *s; /* declared before i: s gets the higher s-register */
    int i;
    for (i = 0, s = D_005CFA10; i < NUM_FLAG_SLOTS; i++, s++) {
        if (s->type != FLAG_NONE && !s->ready) {
            TexHeader *t = s->tex;
            u64 h = func_001077F0(t, 0x1820 + i * (t->w * t->h) / 256, (i + 0xC5) * 32);
            func_00102FD0(0);
            func_00102E90(t);
            func_00102FD0(1);
            s->tex = 0;
            func_001486C0(s->mdl, &s->model, h);
            s->mdl = 0;
            s->ready = 1;
        }
    }
    return 1;
}

//@ func_002EC070 0x2EC070
void func_002EC070(void) {
    FlagSlot *s; /* declared before i: s gets the higher s-register */
    int i;
    for (i = 0, s = D_005CFA10; i < NUM_FLAG_SLOTS; i++, s++) {
        if (s->type != FLAG_NONE && !s->ready) {
            if (s->tex) {
                func_00102FD0(0);
                func_00102E90(s->tex);
                func_00102FD0(1);
                s->tex = 0;
            }
            if (s->mdl) {
                func_00102E90(s->mdl);
                s->mdl = 0;
            }
            s->type = FLAG_NONE;
        }
    }
}

//@ func_002EC120 0x2EC120
void func_002EC120(void) {
    int i;
    FlagSlot *s = D_005CFA10;
    for (i = 0; i < NUM_FLAG_SLOTS; i++, s++) {
        if (s->type != FLAG_NONE) {
            func_00148740(&s->model);
            s->type = FLAG_NONE;
            s->ready = 0;
        }
    }
    for (i = 0; i < NUM_FLAG_INSTS; i++) {
        D_005CEBB0[i].f160 = 0;
    }
    D_0039C750 = 0;
}

//@ func_002EC1C0 0x2EC1C0
Model *func_002EC1C0(int type) {
    int i;
    FlagSlot *s = D_005CFA10;
    for (i = 0; i < NUM_FLAG_SLOTS; i++, s++) {
        if (type == s->type) {
            return &s->model;
        }
    }
    return 0;
}

//@ func_002EC200 0x2EC200
ModelInst *func_002EC200(void) {
    int i;
    ModelInst *p = D_005CEBB0;
    for (i = 0; i < NUM_FLAG_INSTS; i++, p++) {
        if (!p->used) {
            return p;
        }
    }
    return 0;
}
