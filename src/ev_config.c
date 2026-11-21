#include "common.h"
#include "linkdata.h"
#include "macros.h"
#include "sc_ubase.h"

#define EV_NUM 0xB0     /* number of event slots */

/* Loaded per-event block (LINKDATA BNS 0x892 + i): starts with the number of
 * sub-entries [V]. */
typedef struct {
    u32 num;
    u32 ofs[1];     /* [num]: byte offset of sub-entry i from the block start */
} EvData;

/* 0x58D360 (.bss, 0x330 bytes, cleared as a whole by func_00216D40): the unit's
 * state. Global: D_0058D674 (cur) is also read by tu_001DDC50 (func_001DDF60).
 * Offsets [V], meaning [I]. */
typedef struct {
    u8 pad000[0x20];        /* 0x000 */
    void *f020;             /* 0x020 D_0058D380 (= D_00581E90) */
    EvData *data[EV_NUM];   /* 0x024 D_0058D384: per-event data (LINKDATA BNS 0x892 + i) */
    u32 loaded[6];          /* 0x2E4 D_0058D644: bit set, event i loaded */
    u32 bits2[6];           /* 0x2FC D_0058D65C: bit set */
    int cur;                /* 0x314 D_0058D674: current event (EV_NUM = none) */
    int f318;               /* 0x318 D_0058D678 */
    u8 pad31C[4];           /* 0x31C (D_0058D67C, 2 bytes) */
    u8 f320;                /* 0x320 D_0058D680 */
    u8 f321;                /* 0x321 */
    u8 f322;                /* 0x322 */
    u8 f323[2];             /* 0x323 D_0058D683, indexed by f325 */
    u8 f325;                /* 0x325 */
    u8 f326;                /* 0x326 */
    u8 f327;                /* 0x327 */
    u8 pad328[8];           /* 0x328 */
} EvConfig;
extern EvConfig D_0058D360;

/* Address of data[i]. The original folds the member offset into %lo(D_0058D384):
 * "&D_0058D360.data[i]" does not (it adds 0x24 afterwards), this cast does [V]. */
#define EV_SLOT(i) (&((EvData **)D_0058D360.data)[i])

extern u8 D_00581E90[];
extern u16 D_003693C0[];        /* .data, indexed by event 0x20..0x40 */
extern u8 D_00369450[];         /* .data, 0x1C entries */
extern u8 D_00369470[];         /* .data, 0x1C entries */
extern int D_0039C5C0;          /* .sbss (outside this unit): 0 = use cur/f320, 1 = f318/f321 */
extern u32 D_0039C610;
extern u32 D_0039C614;
extern u32 D_004E2F70[];        /* flag word (bss, absolute) */
extern int D_0039C890[];        /* bss, absolute; just before the mode block */

/* Mode block 0x39C894 (bss, owner unknown). Same layout as Mode39C894 in
 * StateInitialize.c - should move to a shared header (include/types.h). */
typedef struct {
    int prev;   /* 0x39C894 */
    int cur;    /* 0x39C898 */
    int next;   /* 0x39C89C */
    int req;    /* 0x39C8A0 */
} Mode39C894;
extern Mode39C894 D_0039C894;

extern void func_001DE600(void);
extern u32 func_00102650(int arc, int idx);    /* file.c: LINKDATA entry size */
extern void *func_00102D00(u32 size);          /* allocator */

/* .sbss of this unit: a linear work buffer [D_0039C5F8, D_0039C5FC), next free D_0039C600 */
extern u8 *D_0039C5F8;
extern u8 *D_0039C5FC;
extern u8 *D_0039C600;
/* second buffer [D_0039C604, D_0039C608), next free D_0039C60C (64-byte aligned blocks) */
extern u8 *D_0039C604;
extern u8 *D_0039C608;
extern u8 *D_0039C60C;
extern void *func_00102D80(u32 align, u32 size);   /* aligned allocator */

extern void func_00118BC0(void *p, u32 size);
void func_00216810(u32 n, int on, u32 *bits);
u32 func_00216860(u32 n, u32 *bits);
void func_00216890(u32 *bits);
void func_002173F0(int i, int wait, int alt);
void func_00217500(u32 i);
void func_00217670(void);
void func_00217570(void);
void func_00217640(u32 i);
void func_00217710(u32 size);
void func_00217750(void);
void func_002177A0(void);
void func_00217860(void);
EvData *func_002178D0(int idx, int wait);
void func_00217980(void);
int func_00216C50(u8 x);

/* static: callers here rely on it keeping $a0 (MWCC knows the register use of
 * static functions defined earlier in the file and does not reload $a0) */
//@ func_002167F0 0x2167f0
static int func_002167F0(int i) {
    return i == 0x1C || i == 0x24;
}

//@ func_00216810 0x216810
void func_00216810(u32 n, int on, u32 *bits) {
    u32 *p = &bits[n >> 5];
    u32 b = n & 0x1F;
    if (on) {
        *p |= 1 << b;
    } else {
        *p &= ~(1 << b);
    }
}

//@ func_00216860 0x216860
u32 func_00216860(u32 n, u32 *bits) {
    u32 *p = &bits[n >> 5];
    u32 b = n & 0x1F;
    return *p & (1 << b);
}

//@ func_00216890 0x216890
void func_00216890(u32 *bits) {
    bits[0] = 0;
    bits[1] = 0;
    bits[2] = 0;
    bits[3] = 0;
    bits[4] = 0;
    bits[5] = 0;
}

//@ func_002168B0 0x2168b0
void func_002168B0(u32 i, int on) {
    func_00216810(i, on, D_0058D360.loaded);
}

//@ func_002168D0 0x2168d0
u32 func_002168D0(u32 i) {
    if (D_0058D360.data[i] != NULL) {
        return func_00216860(i, D_0058D360.loaded);
    }
    return 0;
}

//@ func_00216920 0x216920
void func_00216920(void) {
    func_00217670();
    func_00216890(D_0058D360.loaded);
    D_0058D360.cur = EV_NUM;
    D_0039C614 = 0;
    D_0039C610 = 0;
    D_0058D360.f318 = EV_NUM;
}

//@ func_00216970 0x216970
void func_00216970(void) {
    int i;
    for (i = 0; i < EV_NUM; i++) {
        if (func_002167F0(i)) {
            func_002173F0(i, 1, 0);
        }
    }
}

//@ func_002169C0 0x2169c0
void func_002169C0(void) {
    int i;
    for (i = 0; i < EV_NUM; i++) {
        if (func_002167F0(i)) {
            func_00217500(i);
        }
    }
}

/* House style for booleans in this file: "int r = 0; if (c) r = 1; return r;" with r
 * declared first. Declared after another local (or inside an inline function that takes
 * the value as a parameter) MWCC if-converts it into slti/xori. */

//@ func_00216A10 0x216a10
int func_00216A10(int i, int flag) {
    if ((i >= 0x28 && i < 0x42) || (i >= 0x42 && i < 0x5C)) {
        return 1;
    }
    if (i >= 0x5C && i < EV_NUM) {
        return flag == 0;
    }
    return 0;
}

//@ func_00216A80 0x216a80
int func_00216A80(void) {
    int r = 0;
    if (D_0058D360.cur >= 0x28 && D_0058D360.cur < 0x42) {
        r = 1;
    }
    return r;
}

//@ func_00216AB0 0x216ab0
int func_00216AB0(void) {
    int r = 0;
    if (D_0058D360.cur >= 0x42 && D_0058D360.cur < 0x5C) {
        r = 1;
    }
    return r;
}

inline int ev_cur_is_c(void) {
    int r = 0;
    if (D_0058D360.cur >= 0x5C && D_0058D360.cur < EV_NUM) {
        r = 1;
    }
    return r;
}

//@ func_00216AE0 0x216ae0
int func_00216AE0(void) {
    int r = 0;
    if (ev_cur_is_c() && D_0058D360.f320 == 0) {
        r = 1;
    }
    return r;
}

//@ func_00216B30 0x216b30
int func_00216B30(void) {
    return func_00216A80() || func_00216AB0();
}

//@ func_00216B70 0x216b70
u16 func_00216B70(int i) {
    u16 ofs;
    if (i < 4) {
        ofs = 0;
    } else if (i < 7) {
        ofs = 1;
    } else if (i < 0xE) {
        ofs = 2;
    } else if (i < 0x1A) {
        ofs = 3;
    } else if ((u32)(i - 0x1A) < 2) {
        ofs = 9;
    } else if (i >= 0x20 && i < 0x41) {
        return D_003693C0[i];
    } else if (i == 0x41) {
        return 0x24E;
    } else if (i == 0x42) {
        return 0x24F;
    } else {
        return 0x252;
    }
    return i + ofs;
}

//@ func_00216C50 0x216c50
int func_00216C50(u8 x) {
    u16 ofs = 0;
    if (x < 0x1C) {
        ofs = 0;
    } else if (x < 0x40) {
        ofs = 4;
    }
    return x + ofs;
}

//@ func_00216C90 0x216c90
int func_00216C90(void) {
    return func_00216C50(D_004C7850[0][0x24E].f06);
}

//@ func_00216CC0 0x216cc0
int func_00216CC0(void) {
    return func_00216C50(D_004C7850[0][0x24F].f06);
}

//@ func_00216CF0 0x216cf0
void func_00216CF0(int which) {
    if (which == 0) {
        D_0058D360.f326 = func_00216C90();
    } else if (which == 1) {
        D_0058D360.f326 = func_00216CC0();
    }
}

//@ func_00216D40 0x216d40
void func_00216D40(void) {
    func_00118BC0(&D_0058D360, sizeof(EvConfig));
    func_00216920();
    func_00216970();
    D_0058D360.f020 = D_00581E90;
}

//@ func_00216D90 0x216d90
void func_00216D90(void) {
    func_002169C0();
}

//@ func_00216DB0 0x216db0
void func_00216DB0(void) {
    func_00217570();
    func_00216920();
}

//@ func_00216DE0 0x216de0
void func_00216DE0(void) {
    D_0058D360.f326 = func_00216C90();
    D_0058D360.f327 = func_00216CC0();
}

//@ func_00216E10 0x216e10
void func_00216E10(int x) {
    D_0058D360.f322 = x;
    func_00216DE0();
}

//@ func_00216E30 0x216e30
void func_00216E30(int on, int ev, u32 sub) {
    if (D_0058D360.data[ev] != NULL && sub >= D_0058D360.data[ev]->num) {
        return;
    }
    D_0058D360.cur = ev;
    D_0058D360.f320 = sub;
    if (on == 0) {
        return;
    }
    if (func_00216A10(ev, sub)) {
        D_004E2F70[0] |= 0x10000000;
        D_004E2F70[0] |= 0x100000;
        if (func_00216A80() || func_00216AB0()) {
            D_0039C890[0] = 1;
        }
        if (D_0039C894.next >= 0x1C && D_0039C894.req >= 0x1C) {
            D_0039C894.next = 0xE;
        }
        if (D_0039C894.req < 0x1C && D_0039C894.cur != D_0039C894.req) {
            D_0039C894.prev = D_0039C894.cur;
            D_0039C894.cur = D_0039C894.req;
            D_0039C894.next = 0x1C;
        } else {
            D_0039C894.prev = D_0039C894.cur;
            D_0039C894.cur = D_0039C894.next;
            D_0039C894.next = D_0039C894.req;
        }
    } else {
        D_004E2F70[0] |= 0x10000000;
        D_004E2F70[0] |= 0x80000;
        func_001DE600();
    }
}

//@ func_00216FB0 0x216fb0
void func_00216FB0(int on, int ev, u32 sub, int ev2, u32 sub2) {
    func_00216E30(on, ev, sub);
    if (D_0058D360.data[ev2] != NULL && sub2 >= D_0058D360.data[ev2]->num) {
        return;
    }
    D_0058D360.f318 = ev2;
    D_0058D360.f321 = sub2;
}

//@ func_00217020 0x217020
void func_00217020(void) {
    int ev = 0x1C;
    int flag = 0;
    u8 x = ((u8 *)D_0058D360.f323)[D_0058D360.f325];
    if (x < 0x1C) {
        u8 y = D_00369450[x];
        if (D_0058D360.data[0x1D] != NULL) {
            ev = 0x1D;
        } else if (D_0058D360.data[0x1E] != NULL) {
            ev = 0x1E;
        } else if (D_0058D360.data[0x1F] != NULL) {
            ev = 0x1F;
        } else if (D_0058D360.data[0x20] != NULL) {
            ev = 0x20;
        } else if (D_0058D360.data[0x21] != NULL) {
            ev = 0x21;
        } else if (D_0058D360.data[0x22] != NULL) {
            ev = 0x22;
        } else if (D_0058D360.data[0x23] != NULL) {
            ev = 0x23;
        }
        if (y == 0x1D) {
            if (ev == 0x1C || ev == 0x1E || ev == 0x1F || ev == 0x22) {
                ev = 0x1C;
            }
        } else if (y == 0x1E) {
            if (ev == 0x1C || ev == 0x1D || ev == 0x1F || ev == 0x21) {
                ev = 0x1C;
            } else if (ev == 0x20 || ev == 0x23) {
                flag = 1;
            }
        } else if (y == 0x1F) {
            if (ev == 0x1C || ev == 0x1D || ev == 0x1E || ev == 0x20) {
                ev = 0x1C;
            } else if (ev == 0x21 || ev == 0x22) {
                flag = 1;
            } else if (ev == 0x23) {
                flag = 2;
            }
        } else {
            ev = 0x1C;
        }
    }
    func_00216E30(1, ev, flag);
}

//@ func_00217230 0x217230
void func_00217230(void) {
    int ev = 0x24;
    int flag = 0;
    u8 x = ((u8 *)D_0058D360.f323)[D_0058D360.f325];
    if (x < 0x1C) {
        u8 y = D_00369470[x];
        if (D_0058D360.data[0x25] != NULL) {
            ev = 0x25;
        } else if (D_0058D360.data[0x26] != NULL) {
            ev = 0x26;
        } else if (D_0058D360.data[0x27] != NULL) {
            ev = 0x27;
        }
        if (y == 0x25) {
            if (ev == 0x26) {
                ev = 0x24;
            }
        } else if (y == 0x26) {
            if (ev == 0x25) {
                ev = 0x24;
            } else if (ev == 0x27) {
                flag = 1;
            }
        } else {
            ev = 0x24;
        }
    }
    func_00216E30(1, ev, flag);
}

//@ func_00217320 0x217320
void *func_00217320(void) {
    EvData *d = NULL;   /* one d for both branches: the original sets it once, up front */
    if (D_0039C5C0 == 0) {
        if (D_0058D360.cur < EV_NUM) {
            d = D_0058D360.data[D_0058D360.cur];
        }
        if (d == NULL) {
            return NULL;
        }
        return (u8 *)d + d->ofs[D_0058D360.f320];
    } else if (D_0039C5C0 == 1) {
        if (D_0058D360.f318 < EV_NUM) {
            d = D_0058D360.data[D_0058D360.f318];
        }
        if (d == NULL) {
            return NULL;
        }
        return (u8 *)d + d->ofs[D_0058D360.f321];
    }
    return NULL;
}

//@ func_002173F0 0x2173f0
void func_002173F0(int i, int wait, int alt) {
    EvData **pp = EV_SLOT(i);
    if (*pp == NULL) {
        if (alt) {
            *pp = func_002178D0(i + 0x892, wait);
        } else {
            *pp = func_001026A0(1, i + 0x892, 0, wait, 0, 0, "ev_config.c", 0x238);
        }
        func_002168B0(i, alt);
    }
}

//@ func_00217490 0x217490
void func_00217490(int wait, int alt) {
    int i;
    for (i = 0; i < EV_NUM; i++) {
        if (func_00216860(i, D_0058D360.bits2)) {
            func_002173F0(i, wait, alt);
        }
    }
}

//@ func_00217500 0x217500
void func_00217500(u32 i) {
    EvData **pp = EV_SLOT(i);
    if (*pp != NULL) {
        if (!func_002168D0(i)) {
            func_00102E90(*pp);
        }
        *pp = NULL;
        func_002168B0(i, 0);
    }
}

//@ func_00217570 0x217570
void func_00217570(void) {
    int i;
    for (i = 0; i < EV_NUM; i++) {
        if (!func_002167F0(i)) {
            func_00217500(i);
        }
    }
    if (D_0039C604 != NULL) {
        func_00217860();
    }
}

//@ func_002175D0 0x2175d0
void func_002175D0(int i, int reset) {
    if (reset) {
        D_0039C614 = MAX(D_0039C614, D_0039C610);
        D_0039C610 = 0;
    }
    D_0039C610 += (func_00102650(1, i + 0x892) + 0x7FF) & ~0x7FF;
}

//@ func_00217640 0x217640
void func_00217640(u32 i) {
    func_00216810(i, 1, D_0058D360.bits2);
}

//@ func_00217670 0x217670
void func_00217670(void) {
    func_00216890(D_0058D360.bits2);
}

//@ func_00217690 0x217690
void func_00217690(int i, int reset, int mark) {
    if (mark) {
        func_00217640(i);
    }
    func_002175D0(i, reset);
}

//@ func_002176E0 0x2176e0
void func_002176E0(void) {
    if (D_0039C5F8 != NULL) {
        func_00217750();
    }
    func_00217710(0x2800);
}

//@ func_00217710 0x217710
void func_00217710(u32 size) {
    u8 *p = func_00102D00(size);
    D_0039C5F8 = p;
    D_0039C5FC = p + size;
    func_002177A0();
}

//@ func_00217750 0x217750
void func_00217750(void) {
    func_00102E90(D_0039C5F8);
    D_0039C5F8 = NULL;
    D_0039C600 = NULL;
    D_0039C5FC = NULL;
}

//@ func_00217780 0x217780
u8 *func_00217780(u32 size) {
    u8 *p = (u8 *)(((u32)D_0039C600 + 0xF) & ~0xF);
    D_0039C600 = p + size;
    return p;
}

//@ func_002177A0 0x2177a0
void func_002177A0(void) {
    func_00118BC0(D_0039C5F8, D_0039C5FC - D_0039C5F8);
    D_0039C600 = D_0039C5F8;
}

//@ func_002177D0 0x2177d0
void func_002177D0(u32 size) {
    u8 *p = func_00102D80(0x40, size);
    D_0039C604 = p;
    D_0039C608 = p + size;
    func_00217980();
}

//@ func_00217810 0x217810
void func_00217810(void) {
    D_0039C614 = MAX(D_0039C614, D_0039C610);
    if (D_0039C614 != 0) {
        func_002177D0(D_0039C614);
    }
    D_0039C610 = 0;
    D_0039C614 = 0;
}

//@ func_00217860 0x217860
void func_00217860(void) {
    int i;
    for (i = 0; i < EV_NUM; i++) {
        if (func_002168D0(i)) {
            func_00217500(i);
        }
    }
    if (D_0039C604 != NULL) {
        func_00102E90(D_0039C604);
        D_0039C604 = NULL;
        D_0039C60C = NULL;
        D_0039C608 = NULL;
    }
}

//@ func_002178D0 0x2178d0
EvData *func_002178D0(int idx, int wait) {
    u32 size;
    u8 *p = (u8 *)(((u32)D_0039C60C + 0x3F) & ~0x3F);
    D_0039C60C = p;
    size = func_00102650(1, idx);
    func_001026A0(1, idx, p, wait, size, 0, "ev_config.c", 0x30A);
    D_0039C60C += (size + 0x7FF) & ~0x7FF;
    return (EvData *)p;
}

//@ func_00217980 0x217980
void func_00217980(void) {
    u32 size = D_0039C608 - D_0039C604;
    int i;
    for (i = 0; i < EV_NUM; i++) {
        if (func_002168D0(i)) {
            func_00217500(i);
        }
    }
    func_00118BC0(D_0039C604, size);
    D_0039C60C = D_0039C604;
}
