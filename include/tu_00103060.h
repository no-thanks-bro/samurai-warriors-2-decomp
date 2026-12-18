/* tu_00103060.h - the pads / multitap (tu_00103060.c, 0x103060-0x104290; batch 244, promoted
 * in batch 243): the pad record and the functions other C units call, with the definitions'
 * types. include/types.h includes this header: its `Pad68` is a name for T103Pad, and the
 * `f64` / `f65` bytes of its padn_* inlines are the flag bytes seen whole.
 */
#ifndef TU_00103060_H
#define TU_00103060_H

#include "common.h"

/* a pad's flags (0x64) */
typedef struct {
    u8 open : 1;            /* bit 0: the port is open */
    u8 lock : 1;            /* bit 1: the analog mode is set (and locked) */
    u8 vib : 1;             /* bit 2: vibration on */
    u8 b3 : 1;              /* bit 3 */
    u8 a2d : 1;             /* bit 4: the left stick sets the d-pad bits */
    u8 press : 1;           /* bit 5: pressure mode on */
    u8 pchk : 1;            /* bit 6: the pressure mode is set up */
    u8 achk : 1;            /* bit 7: the actuators are aligned */
} T103Flags;

/* a pad (D_0043FA00[k], k = 0..4: port 0's multitap slots 0-3, then port 1) */
typedef struct T103Pad {
    u8 *dma;                /* 0x00 libpad's DMA buffer, D_0043F500[k] */
    u8 rd[0x20];            /* 0x04 scePadRead's data: [1] mode id, [2] / [3] buttons (0 =
                               pressed), [4] .. [7] the sticks (rx, ry, lx, ly), [8] .. [19]
                               the pressures */
    int state;              /* 0x24 scePadGetState */
    u8 cnt[16];             /* 0x28 per button: frames held, up to 16 */
    u8 rpt[16];             /* 0x38 per button: frames since the last repeat */
    u16 btn;                /* 0x48 the buttons held (1 = pressed) */
    u16 old;                /* 0x4A btn of the last frame */
    u16 trig;               /* 0x4C pressed this frame */
    u16 rep;                /* 0x4E pressed this frame, or repeated */
    s16 vtime[2];           /* 0x50 vibration time per motor */
    u16 vlast;              /* 0x54 the actuator word last sent */
    u8 act[6];              /* 0x56 scePadSetActDirect's data */
    u8 align[6];            /* 0x5C scePadSetActAlign's data */
    u8 phase;               /* 0x62 the set-up step (4 = idle) */
    u8 pad63;
    union {
        T103Flags fl;       /* 0x64 */
        u8 f64;             /* 0x64 the flag byte whole (types.h padn_ok) */
    };
    union {
        struct {
            u8 ok : 1;      /* 0x65 bit 0: read this frame */
            u8 pad65 : 7;
        };
        u8 f65;             /* 0x65 the byte whole (types.h padn_ok) */
    };
    u8 pad66[2];
} T103Pad; /* 0x68 */

extern T103Pad D_0043FA00[];        /* .bss the pads */

void func_00103630(int k, int i, int t, int v); /* vibration: pad k, motor i, strength t, frames v */
void func_001036C0(int k, int off);             /* vibration on (0) / off */
int func_00103810(int on);                      /* soft reset enable; returns the old value (saved
                                                   and restored: SceneChapterTitle.c, saveload.c) */
void func_001038F0(void);                       /* the frame update (asm, parked) */
void func_00103FE0(void);                       /* close all pads */
void func_00104050(void);                       /* open the allowed pads */
int func_001040E0(void);                        /* the multitap is connected */
void func_00104110(void);                       /* libmtap / libpad start */
void func_001041F0(void);                       /* close all, libpad / libmtap end */

#endif
