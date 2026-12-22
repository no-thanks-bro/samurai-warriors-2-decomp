/* tu_00103060: written from scratch as a staging file (batch 244). The file map's row
   tu_00103060_pad_multitap (0x103060-0x104290, 20 functions); the unit drops the suffix.

   The pads: up to five controllers (port 0 with a multitap: slots 0-3 = pads 0-3, port 1 =
   pad 4, k / 4 and k % 4 = port and slot), each a 0x68-byte record D_0043FA00[k] with its
   libpad DMA buffer D_0043F500[k]. func_00104110 / func_001041F0 start / stop libmtap and
   libpad, func_00104050 / func_00103FE0 open / close the pads that D_0039C404's bits allow,
   func_001038F0 runs every frame: the libpad state machine per pad (analog lock, pressure
   mode, actuator alignment), the read, the button words (held / pressed / auto-repeat), the
   analog dead zones and the vibration, then the soft-reset test (func_00103820).

   The libpad / libmtap callees (gcc library code, asm) are declared with the SDK's names in
   comments; only scePadInit, scePadPortOpen and sceMtapInit have their names in
   config/symbol_addrs.txt.

   Data used:
     .sbss   0x39C404-0x39C418  D_0039C404 (the pads allowed, bit k), D_0039C408 (soft-reset
                                frame count), D_0039C40C (soft reset requested), D_0039C410,
                                D_0039C414 (soft reset enabled; func_00103810) - extern
     .bss    0x43F500-0x43FC08  the DMA buffers D_0043F500[5][0x100], the pads D_0043FA00[5]
                                - extern (the file map's row runs on to 0x46FC20, but
                                0x43FC10-0x46FC18 is tu_00104290's and the next units')

   The loop counters of func_00103FE0 / func_00104050 / func_00104110 are T103Idx (an
   enum): with an int counter MWCC drops the constant-init guard the original keeps
   (tools/loop_guards.py, rule A); the enum needs its -1 member for the "k >= 0" test. */

#include "common.h"
#include "vu0.h"
#include "tu_00103060.h"   /* T103Flags / T103Pad (types.h's Pad68), D_0043FA00, the prototypes (batch 243) */

/* ---- types ---- */

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) T103Vec;

/* ---- data (all extern) ---- */

extern u8 D_0039C404;               /* .sbss bit k: pad k may be opened */
extern int D_0039C408;              /* .sbss frames left of the soft-reset hold */
extern int D_0039C40C;              /* .sbss 1 = soft reset */
extern int D_0039C410;              /* .sbss */
extern int D_0039C414;              /* .sbss 1 = the soft reset is enabled */
extern u8 D_0043F500[][0x100];      /* .bss the DMA buffers */

/* ---- prototypes ---- */

int scePadInit(int mode);
int func_0016FA60(void);                                    /* scePadEnd */
int scePadPortOpen(int port, int slot, void *addr);
int func_0016FE10(int port, int slot);                      /* scePadPortClose */
int func_00170078(int port, int slot, u8 *rdata);           /* scePadRead */
int func_001700F0(int port, int slot);                      /* scePadGetState */
int func_00170258(int port, int slot);                      /* scePadGetReqState */
int func_00170650(int port, int slot, int offs, int lock);  /* scePadSetMainMode */
int func_00170708(int port, int slot, u8 *data);            /* scePadSetActDirect */
int func_001707D0(int port, int slot, u8 *data);            /* scePadSetActAlign */
int func_00170A08(int port, int slot);                      /* scePadInfoPressMode */
int func_00170A88(int port, int slot);                      /* scePadEnterPressMode */
int func_00170D40(int x);
int sceMtapInit(void);
int func_00171088(void);                                    /* sceMtapEnd */
int func_001710A8(int port);                                /* sceMtapPortOpen */
int func_00171118(int port);                                /* sceMtapPortClose */
int func_00171268(int port);                                /* sceMtapGetConnection */
void func_00118BC0(void *p, u32 size);                      /* tu_00118670: clear memory */

/* pad k is open and was read this frame */
static inline int t103_ok(int k) {
    if (D_0043FA00[k].fl.open) {
        return D_0043FA00[k].ok == 1;
    }
    return 0;
}

static inline u16 t103_btn(int k) {
    if (t103_ok(k)) {
        return D_0043FA00[k].btn;
    }
    return 0;
}

//@ func_00103060 0x103060
static int func_00103060(int k) {
    T103Pad *p = &D_0043FA00[k];
    u16 v;
    int i;
    if (p->fl.vib == 1) {
        v = p->act[0] + (p->act[1] << 1);
        if (p->vlast != v) {
            if (func_00170708(k / 4, k % 4, p->act) != 1) {
                return 0;
            }
            p->vlast = v;
        }
    }
    for (i = 0; i < 2; i++) {
        if (p->vtime[i] > 0) {
            if (--p->vtime[i] == 0) {
                p->act[i] = 0;
            }
        } else {
            p->act[i] = 0;
        }
    }
    return 1;
}

//@ func_00103180 0x103180
static void func_00103180(T103Pad *p) {
    int i;
    u16 m;
    u16 held;
    p->trig = p->btn & (p->old ^ 0xFFFF);
    p->rep = p->trig;
    held = p->btn & p->old;
    for (i = 0, m = 1; i < 16; i++, m <<= 1) {
        if (held & m) {
            if (p->cnt[i] < 0x10) {
                if (++p->cnt[i] >= 0x10) {
                    p->rep |= m;
                }
            } else {
                if (++p->rpt[i] >= 4) {
                    p->rep |= m;
                    p->rpt[i] = 0;
                }
            }
        } else {
            p->cnt[i] = 0;
            p->rpt[i] = 0;
        }
    }
}

//@ func_00103260 0x103260
static void func_00103260(T103Pad *p) {
    int i;
    for (i = 8; i < 20; i++) {
        if (p->rd[i] < 0x20) {
            p->rd[i] = 0;
        }
    }
}

//@ func_001032A0 0x1032A0
static void func_001032A0(T103Pad *p) {
    T103Vec v;
    v.x = p->rd[4] - 0x80;
    v.y = p->rd[5] - 0x80;
    v.z = 0.0f;
    v.w = 1.0f;
    if ((int)vu0InnerProduct(&v, &v) < 0x1000) {
        p->rd[4] = 0x80;
        p->rd[5] = 0x80;
    }
    v.x = p->rd[6] - 0x80;
    v.y = p->rd[7] - 0x80;
    v.z = 0.0f;
    v.w = 1.0f;
    if ((int)vu0InnerProduct(&v, &v) < 0x1000) {
        p->rd[6] = 0x80;
        p->rd[7] = 0x80;
    }
    if (p->fl.a2d == 1) {
        if (p->rd[6] < 0x40) {
            p->btn |= 0x8000;
        } else if (p->rd[6] > 0xC0) {
            p->btn |= 0x2000;
        }
        if (p->rd[7] < 0x40) {
            p->btn |= 0x1000;
        } else if (p->rd[7] > 0xC0) {
            p->btn |= 0x4000;
        }
    }
}

//@ func_00103430 0x103430
static void func_00103430(T103Pad *p) {
    p->old = p->btn;
    p->btn = ((p->rd[2] ^ 0xFF) << 8) | (p->rd[3] ^ 0xFF);
    func_001032A0(p);
    func_00103260(p);
    func_00103180(p);
}

//@ func_00103480 0x103480
static void func_00103480(T103Pad *p) {
    int i;
    p->rep = 0;
    p->trig = 0;
    p->old = 0;
    p->btn = 0;
    p->rd[4] = 0x80;
    p->rd[5] = 0x80;
    p->rd[6] = 0x80;
    p->rd[7] = 0x80;
    for (i = 0; i < 16; i++) {
        p->cnt[i] = 0;
        p->rpt[i] = 0;
    }
    for (i = 0; i < 2; i++) {
        p->act[i] = 0;
        p->vtime[i] = 0;
    }
}

//@ func_00103510 0x103510
static void func_00103510(T103Pad *p) {
    int i;
    p->fl.lock = 0;
    p->fl.press = 0;
    p->fl.b3 = 1;
    p->fl.pchk = 0;
    p->fl.achk = 0;
    p->state = 0;
    p->phase = 4;
    for (i = 0; i < 0x20; i++) {
        p->rd[i] = 0;
    }
    p->rd[4] = 0x80;
    p->rd[5] = 0x80;
    p->rd[6] = 0x80;
    p->rd[7] = 0x80;
    p->align[0] = 0;
    p->align[1] = 1;
    p->align[2] = 0xFF;
    p->align[3] = 0xFF;
    p->align[4] = 0xFF;
    p->align[5] = 0xFF;
    for (i = 0; i < 6; i++) {
        p->act[i] = 0;
    }
    func_00103480(p);
}

//@ func_00103630 0x103630
void func_00103630(int k, int i, int t, int v) {
    T103Pad *p = &D_0043FA00[k];
    if (p->fl.open) {
        p->vtime[i] = v;
        if (t > 0) {
            switch (i) {
            case 0:
                p->act[i] = 1;
                break;
            case 1:
                p->act[i] = t;
                break;
            }
        } else {
            p->act[i] = 0;
        }
    }
}

//@ func_001036C0 0x1036C0
void func_001036C0(int k, int off) {
    T103Pad *p = &D_0043FA00[k];
    T103Flags *f = &p->fl;
    if (f->open) {
        if (off == 0) {
            if (f->vib != 1) {
                f->achk = 0;
            }
            f->vib = 1;
        } else {
            f->achk = 0;
            f->vib = 0;
        }
    }
}

//@ func_00103780 0x103780
static void func_00103780(int k, int off) {
    if (off == 0) {
        D_0043FA00[k].fl.a2d = 1;
    } else {
        D_0043FA00[k].fl.a2d = 0;
    }
}

//@ func_00103810 0x103810
int func_00103810(int on) {
    int old = D_0039C414;
    D_0039C414 = on;
    return old;
}

//@ func_00103820 0x103820
static void func_00103820(void) {
    int k;
    int hit;
    D_0039C40C = 0;
    if (D_0039C414) {
        hit = 0;
        for (k = 0; k < 5; k++) {
            if ((t103_btn(k) & 0x900) == 0x900) {
                hit = 1;
                break;
            }
        }
        if (hit) {
            if (--D_0039C408 == 0) {
                D_0039C40C = 1;
            }
        } else {
            D_0039C408 = 10;
        }
    } else {
        D_0039C408 = 10;
    }
}

/* t103_ok by the record; the mode byte; a DualShock 2 in analog mode */
static inline int t103_okp(T103Pad *q) {
    if (q->fl.open) {
        return q->ok == 1;
    }
    return 0;
}

static inline u8 t103_modep(T103Pad *q) {
    if (q->fl.open) {
        return q->rd[1];
    }
    return 0;
}

static inline int t103_analogp(T103Pad *q) {
    u8 m;
    if (!q->fl.open) {
        return 0;
    }
    m = t103_modep(q);
    if (m == 0x73 || m == 0x73 || m == 0x79) {
        return 1;
    }
    return 0;
}

/* The pads' frame update: the libpad state machine of each pad, the read, the button words, the
   vibration, the soft-reset test */
//@ func_001038F0 0x1038f0
void func_001038F0(void) {
    int k;
    int req;
    T103Pad *q;
    int r;
    q = D_0043FA00;
    for (k = 0; k < 5; q++, k++) {
        if (!q->fl.open) {
            continue;
        }
        q->ok = 0;
        r = func_001700F0(k / 4, k % 4);
        D_0043FA00[k].state = r;
        if (r == 1 || r == 5) {
            continue;
        }
        if (r == 0 || r == 7) {
            func_00103510(&D_0043FA00[k]);
            continue;
        }
        if (D_0043FA00[k].phase != 4) {
            req = func_00170258(k / 4, k % 4);
            if (req == 2) {
                continue;
            }
        }
        if (q->fl.lock != 1) {
            if (D_0043FA00[k].phase == 4) {
                if (func_00170650(k / 4, k % 4, 1, 3) == 1) {
                    D_0043FA00[k].phase = 0;
                }
                continue;
            }
            if (D_0043FA00[k].phase == 0) {
                if (req == 1) {
                    if (func_00170650(k / 4, k % 4, 1, 3) == 1) {
                        D_0043FA00[k].phase = 0;
                    }
                    continue;
                }
                q->fl.lock = 1;
                D_0043FA00[k].phase = 4;
            }
        }
        if (q->fl.pchk != 1) {
            if (func_00170A08(k / 4, k % 4) == 1) {
                if (D_0043FA00[k].phase == 4) {
                    if (func_00170A88(k / 4, k % 4) == 1) {
                        D_0043FA00[k].phase = 2;
                    }
                    continue;
                }
                if (D_0043FA00[k].phase == 2) {
                    if (req == 1) {
                        if (func_00170A88(k / 4, k % 4) == 1) {
                            D_0043FA00[k].phase = 2;
                        }
                        continue;
                    }
                    if (t103_okp(q)) {
                        q->fl.press = 1;
                    }
                    D_0043FA00[k].phase = 4;
                }
            } else {
                if (t103_okp(q)) {
                    q->fl.press = 0;
                }
            }
            q->fl.pchk = 1;
        }
        if (q->fl.vib == 1 && q->fl.achk != 1) {
            if (D_0043FA00[k].phase == 4) {
                if (func_001707D0(k / 4, k % 4, D_0043FA00[k].align) == 1) {
                    D_0043FA00[k].phase = 1;
                }
                continue;
            }
            if (D_0043FA00[k].phase == 1) {
                if (req == 1) {
                    if (func_001707D0(k / 4, k % 4, D_0043FA00[k].align) == 1) {
                        D_0043FA00[k].phase = 1;
                    }
                    continue;
                }
                q->fl.achk = 1;
                D_0043FA00[k].phase = 4;
            }
        }
        if (func_00170078(k / 4, k % 4, D_0043FA00[k].rd) != 0x20) {
            func_00103510(&D_0043FA00[k]);
            continue;
        }
        if (!t103_analogp(q)) {
            func_00103510(&D_0043FA00[k]);
            continue;
        }
        func_00103430(&D_0043FA00[k]);
        if (func_00103060(k) == 0) {
            func_00103510(&D_0043FA00[k]);
            continue;
        }
        q->ok = 1;
    }
    func_00103820();
}

//@ func_00103DD0 0x103DD0
static void func_00103DD0(int k) {
    int slot, port;
    T103Pad *p;
    T103Flags *f;
    p = &D_0043FA00[k];
    f = &p->fl;
    if (!f->open) {
        func_00118BC0(p, 0x68);
        p->dma = D_0043F500[k];
        slot = k % 4;
        port = k / 4;
        while (scePadPortOpen(port, slot, p->dma) != 1) {
        }
        func_00103510(p);
        p->vlast = 0;
        func_001036C0(k, 0);
        func_00103780(k, 0);
        f->open = 1;
    }
}

//@ func_00103EE0 0x103EE0
static void func_00103EE0(int k) {
    int slot, port;
    T103Pad *p;
    T103Flags *f;
    int r;
    p = &D_0043FA00[k];
    f = &p->fl;
    if (f->open) {
        f->open = 0;
        slot = k % 4;
        port = k / 4;
        for (;;) {
            r = func_001700F0(port, slot);
            if (r == 1 || r == 5) {
                continue;
            }
            if (func_00170258(port, slot) == 2) {
                continue;
            }
            if (func_0016FE10(port, slot) == 1) {
                break;
            }
        }
        func_00118BC0(p, 0x68);
    }
}

typedef enum { T103_NONE = -1, T103_K0 } T103Idx;

//@ func_00103FE0 0x103FE0
void func_00103FE0(void) {
    T103Idx k;
    for (k = 4; k >= 0; k--) {
        if (D_0043FA00[k].fl.open) {
            func_00103EE0(k);
        }
    }
}

//@ func_00104050 0x104050
void func_00104050(void) {
    T103Idx k;
    for (k = 0; k < 5; k++) {
        if ((D_0039C404 & (1 << k)) && !D_0043FA00[k].fl.open) {
            func_00103DD0(k);
        }
    }
}

//@ func_001040E0 0x1040E0
int func_001040E0(void) {
    return func_00171268(0) == 1;
}

//@ func_00104110 0x104110
void func_00104110(void) {
    T103Idx k;
    while (sceMtapInit() != 1) {
    }
    while (func_001710A8(0) != 1) {
    }
    while (scePadInit(0) != 1) {
    }
    func_00170D40(0);
    D_0039C414 = 0;
    D_0039C410 = 0;
    D_0039C40C = 0;
    for (k = 0; k < 5; k++) {
        func_00118BC0(&D_0043FA00[k], 0x68);
    }
    D_0039C404 = 0x1F;
}

//@ func_001041F0 0x1041F0
void func_001041F0(void) {
    int k;
    for (k = 0; k < 5; k++) {
        func_00103EE0(k);
    }
    while (func_0016FA60() != 1) {
    }
    while (func_00171118(0) != 1) {
    }
    while (func_00171088() != 1) {
    }
}
