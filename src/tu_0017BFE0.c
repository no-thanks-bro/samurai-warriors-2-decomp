#include "common.h"
#include "linkdata.h"   /* FileState D_0043F460: the BGM archive's sector and table */
#include "tu_0017BFE0.h"

/* tu_0017BFE0.c - 0x17BFE0-0x17C2F0, the BGM front end over the sound driver (tu_00115xxx):
 * the requested and the playing BGM id (0x28 = none). Batch 217: the whole unit in C. */

extern u8 D_0039C4D0;           /* .sbss the requested BGM id (0x28 = none) */
extern u8 D_0039C4D4;           /* .sbss the playing BGM id (0x28 = none) */
extern u8 D_004E1889[];         /* .bss BGM unlocked bits (StateConfig.c) */
extern const u8 D_00377190[];   /* .rodata per BGM id: 1 = loops */

int func_001157F0(void);                    /* tu_00115xxx (asm): the stream is busy */
int func_00115880(int k);                   /* (asm) */
void func_001157B0(int fade);               /* (asm) stop */
void func_001156E0(u32 lsn, u32 sector, int loop);   /* (asm) start */
void func_00115810(int vol, int fade);      /* (asm) volume */

//@ func_0017BFE0 0x17bfe0
int func_0017BFE0(void) {
    return func_001157F0() != 0;
}

//@ func_0017C000 0x17c000
int func_0017C000(void) {
    return func_00115880(0) != 0;
}

//@ func_0017C020 0x17c020
int func_0017C020(void) {
    int r = func_0017C000() != 0;
    if (!r) {
        r = func_0017BFE0() != 0;
    }
    return r;
}

//@ func_0017C060 0x17c060
void func_0017C060(void) {
    if (D_0039C4D0 != 0x28) {
        if (!func_0017C020()) {
            func_0017C170(D_0039C4D0);
            D_0039C4D0 = 0x28;
        } else if (!func_0017BFE0()) {
            func_0017C150();
        }
    }
}

//@ func_0017C0C0 0x17c0c0
void func_0017C0C0(void) {
    D_0039C4D0 = 0x28;
}

//@ func_0017C0D0 0x17c0d0
void func_0017C0D0(int a) {
    D_0039C4D0 = a;
}

//@ func_0017C0E0 0x17c0e0
int func_0017C0E0(int fade) {
    int r = D_0039C4D4;
    if (!func_0017C000() || func_0017BFE0()) {
        if (r != 0x28) {
            r = 0x28;
        }
    } else {
        func_001157B0(fade);
    }
    D_0039C4D4 = 0x28;
    return r;
}

//@ func_0017C150 0x17c150
void func_0017C150(void) {
    func_0017C0E0(0xF);
}

//@ func_0017C170 0x17c170
void func_0017C170(int id) {
    u32 lsn;
    int loop;
    if (func_0017C020()) {
        if (id != func_0017C250()) {
            func_0017C0D0(id);
        }
        return;
    }
    D_004E1889[id >> 3] |= (u8)(1 << (id % 8));
    lsn = D_0043F460.lsn[0];
    loop = -(D_00377190[id] == 1);
    func_001156E0(lsn, D_0043F460.hdr[0].buf ? D_0043F460.hdr[0].table[id].sector : 0, loop);
    D_0039C4D4 = id;
}

//@ func_0017C250 0x17c250
int func_0017C250(void) {
    return D_0039C4D4;
}

//@ func_0017C260 0x17c260
int func_0017C260(void) {
    return D_0039C4D0;
}

//@ func_0017C270 0x17c270
void func_0017C270(u8 vol, int a1) {
    func_00115810(vol * 0x1F72 / 15, a1);
}

//@ func_0017C2C0 0x17c2c0
void func_0017C2C0(u8 vol) {
    func_0017C270(vol, 0xF);
}

/* ---- s04: 0x17c2e0, two gp-relative byte stores */
//@ func_0017C2E0 0x17c2e0
void func_0017C2E0(void) {
    D_0039C4D0 = D_0039C4D4 = 0x28;
}
