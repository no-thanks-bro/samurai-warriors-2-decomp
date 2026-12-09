/* HorseModel.c -- 0x2F3750-0x2F3C20 (9 functions, 0x4D0 bytes).
   Pilot decomp (docs/notes/pilot1.md), promoted to src/; functions tagged for tools/mwcc_try.py.
   The tail 0x2F3AD0-0x2F3C20 (4 functions, the file map's row tu_002F3AD0) joined in batch 163
   (docs/notes/batch160.md "Unit boundary") and decompiled in the same batch: all 9 match.

   Data owned by this unit:
     .rodata 0x38F580 (0xD, align 8)  "HorseModel.c" -- emitted by func_002F3750 (two uses, one copy)
     .data   0x36D950 u8[16]          D_0036D950, read by func_002F3990
             0x36D960 u8[16][5]       D_0036D960, model index per (horse type, part); >=17 = none
             0x36D9B0 u16[17]         D_0036D9B0, LINKDATA BNS entry per model; pad to 0x36D9E0
     .bss    0x5D3010 ModelInst[150] (0xD7A0), 0x5E07B0 Model[17] (0x330),
             0x5E0AE0 HorseShared (0xA0, the model resource object of model.h) -- contiguous
             up to 0x5E0B80, each align 16 (batch 163: 0x5E0B80.. is tu_002F3C20's D_005E0B80;
             the block was taken as 0x4060 bytes while the map gave HorseModel.c up to 0x5E4B40).
             MWCC emits these three .bss sections in REVERSE declaration order.
   Not owned: D_0039C500 / D_0039C508 (u64, .sbss of ModelManager.c: include/ModelManager.h). */

#include "common.h"
#include "linkdata.h"
#include "types.h"
#include "model.h"
#include "HorseModel.h"
#include "ModelManager.h"

#define NUM_HORSE_MODELS 17
#define NUM_HORSE_INSTS 150

/* Model / ModelInst and their functions: include/model.h */

typedef struct {
    u8 data[0xA0];
} HorseShared;

extern void func_001482F0(HorseShared *);
void func_00148440(void *o, int k);  /* tu_00147B30.c (T147Res *): frame k */

extern u8 D_0036D950[16];                 /* .data */
extern u8 D_0036D960[16][5];              /* .data */
extern u16 D_0036D9B0[NUM_HORSE_MODELS];  /* .data: LINKDATA indices 0x157.. */

/* .bss of this unit */
extern ModelInst D_005D3010[NUM_HORSE_INSTS];
extern Model D_005E07B0[NUM_HORSE_MODELS];
extern HorseShared D_005E0AE0;

//@ func_002F3750 0x2F3750
void func_002F3750(void) {
    int i;
    Model *m;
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
    ModelInst *p = D_005D3010; /* declared before i: swaps s0/s1 */
    int i;
    for (i = 0; i < NUM_HORSE_INSTS; i++, p++) {
        p->used = 0;
        func_00150070(p, 0);
    }
}

/* int, not u8: func_002F3B80 passes the result on without an andi (the same lbu either way) */
//@ func_002F3990 0x2F3990
int func_002F3990(int i) {
    return D_0036D950[i];
}

inline Model *get_model(int k) {
    if (k < NUM_HORSE_MODELS) {
        return &D_005E07B0[k];
    }
    return 0;
}

inline ModelInst *find_free_inst(void) {
    int i;
    ModelInst *p = D_005D3010;
    for (i = 0; i < NUM_HORSE_INSTS; i++, p++) {
        if (!p->used) {
            return p;
        }
    }
    return 0;
}

//@ func_002F39B0 0x2F39B0
void func_002F39B0(int type, ModelInst **out) {
    int j;
    for (j = 0; j < 5; j++) {
        Model *m = get_model(D_0036D960[type][j]);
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

/* frees the five instances of a set from func_002F39B0 (tu_001E2F60.c, tu_002EC250.c) */
//@ func_002F3AD0 0x2F3AD0
void func_002F3AD0(ModelInst **m) {
    int i;
    for (i = 0; i < 5; i++) { /* indexed: a stepped pointer swaps s0 / s1 */
        if (m[i]) {
            func_00150070(m[i], 0);
            m[i]->used = 0;
        }
    }
}

/* sets frame k on a model resource object and on the horses' shared one */
//@ func_002F3B40 0x2F3B40
void func_002F3B40(void *o, int k) {
    func_00148440(o, k);
    func_00148440(&D_005E0AE0, k);
}

/* the same for a character's object, with the frame of its horse type (MotionManager.c) */
//@ func_002F3B80 0x2F3B80
void func_002F3B80(Chara *c) {
    func_002F3B40(c->f130, func_002F3990(c->f180));
}

/* draws the five instances of a set (tu_002EC250.c) */
//@ func_002F3BC0 0x2F3BC0
void func_002F3BC0(ModelInst **m) {
    int i;
    for (i = 0; i < 5; i++) { /* indexed: a stepped pointer swaps s0 / s1 */
        if (m[i]) {
            func_0014FD40(m[i]);
        }
    }
}
