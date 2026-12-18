/* tu_0030B0B0: written from scratch as a staging file (batch 252). The file map's row
   tu_0030B0B0 (0x30B0B0-0x30BFF0, 14 functions), the unit before tu_0030BFF0.c. Boundary:
   docs/notes/batch252.md, "Unit boundary: tu_0030B0B0".

   The battle message log and small text helpers: the log of the last 16 messages
   (func_0030B0B0 adds one with the game time and the map point, func_0030B140 /
   func_0030B180 load / save it with the save data, func_0030B1D0 clears it), the text
   draws at a size (func_0030B220 right-aligned, func_0030B2C0 .. func_0030B610 at 20 wide
   with the advance-12 flag of the font state, func_0030B750 boxed) and the list cursor of
   the menus (func_0030B810 down = next, func_0030BC00 up = next: twins).

   Data: none of its own. D_004C9730 (the log, 0x1108) lies in sc_ctrl.c's .bss row
   (0x4C7848-0x4CA8D0), extern; the font state words D_0047C0A4 .. D_0047C0CF are font.c's. */

#include "common.h"
#include "types.h"          /* D_004E2FAC, func_00120C98, func_00118E30, padn_trig / padn_rep */
#include "font.h"           /* D_0047C0A4 .. D_0047C0C4, func_00146630 / 0x146F10 / 0x1471D0 */
#include "SeManager.h"      /* func_00244890 */

/* ---- types ---- */

/* a message of the log (0x110) */
typedef struct {
    int time;               /* 0x00 D_004E2FAC when it was added (-1 = empty) */
    u8 pad4[4];
    f32 pt[2];              /* 0x08 the map point */
    char str[0x100];        /* 0x10 */
} T30BMsg;

/* the log (D_004C9730, 0x1108; tu_0023C8C0.c reads it as T23Hists) */
typedef struct {
    T30BMsg msg[16];        /* 0x0000 */
    u32 count;              /* 0x1100 messages in the log, up to 16 */
    u32 next;               /* 0x1104 the slot the next message goes to */
} T30BLog;

/* the flag byte of font.c's state (FontState 0x2F) */
typedef struct {
    u8 b0 : 1;              /* bit 0: fixed advance */
    u8 b1 : 1;              /* bit 1: advance 12 */
} T30BFlags;

/* ---- data (extern) ---- */

extern T30BLog D_004C9730;              /* .bss (sc_ctrl.c's row) the message log */
extern T30BFlags D_0047C0CF[];          /* .bss font.c's FontState.b0 / b1 */

/* ---- prototypes ---- */

void func_0030B0B0(f32 *pt, char *s);
u8 *func_0030B140(u8 *p);
u8 *func_0030B180(u8 *p);
void func_0030B1C0(void);
void func_0030B1D0(void);
void func_0030B220(void *buf, int x, int y, int a, int *b, f32 sc);
void func_0030B2C0(void *buf, int x, int y, int a, int *b);
/* func_0030B380 / 0x30B420 / 0x30B500 / 0x30B610 / 0x30B810: types.h */
void func_0030B750(void *s, int x, int y, int w, int a, int b, f32 sc);
int func_0030BC00(int k, u8 *pos, u8 *cur, u8 m, u8 n);

//@ func_0030B0B0 0x30B0B0
void func_0030B0B0(f32 *pt, char *s) {
    T30BLog *log = (T30BLog *)D_004C9730.msg;   /* not &D_004C9730: that one is folded into %lo */
    T30BMsg *m = &log->msg[log->next];
    m->time = D_004E2FAC[0];
    m->pt[0] = pt[0];
    m->pt[1] = pt[1];
    func_00120C98(m->str, s);
    if (log->count < 16) {
        log->count++;
    }
    log->next = (log->next + 1) & 0xF;
}

//@ func_0030B140 0x30B140
u8 *func_0030B140(u8 *p) {
    func_00118E30(&D_004C9730, p, sizeof(T30BLog));
    return p + sizeof(T30BLog);
}

//@ func_0030B180 0x30B180
u8 *func_0030B180(u8 *p) {
    func_00118E30(p, &D_004C9730, sizeof(T30BLog));
    return p + sizeof(T30BLog);
}

//@ func_0030B1C0 0x30B1C0
void func_0030B1C0(void) {
}

//@ func_0030B1D0 0x30B1D0
void func_0030B1D0(void) {
    T30BLog *log = (T30BLog *)D_004C9730.msg;   /* not &D_004C9730: that one is folded into %lo */
    u32 i;
    log->count = 0;
    log->next = 0;
    for (i = 0; i < 16; i++) {
        log->msg[i].time = -1;
    }
}

//@ func_0030B220 0x30B220
void func_0030B220(void *buf, int x, int y, int a, int *b, f32 sc) {
    D_0047C0C0[0] = sc;
    D_0047C0C4[0] = sc;
    func_00146630(buf, x - func_001471D0(buf, 0, 0), y, a, b);
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
}

//@ func_0030B2C0 0x30B2C0
void func_0030B2C0(void *buf, int x, int y, int a, int *b) {
    f32 h, w;
    int old;
    w = D_0047C0C0[0];
    h = D_0047C0C4[0];
    old = D_0047C0CF[0].b1 ? 1 : 0;
    D_0047C0CF[0].b1 = 1;
    D_0047C0C0[0] = 20.0f;
    D_0047C0C4[0] = h;
    func_00146630(buf, x, y, a, b);
    D_0047C0CF[0].b1 = old ? 1 : 0;
    D_0047C0C0[0] = w;
    D_0047C0C4[0] = h;
}

//@ func_0030B380 0x30B380
void func_0030B380(void *buf, int x, int y, int a, int b, f32 sc) {
    int old = D_0047C0CF[0].b1 ? 1 : 0;
    D_0047C0CF[0].b1 = 1;
    D_0047C0C0[0] = 20.0f;
    D_0047C0C4[0] = sc;
    func_00146630(buf, x, y, a, (int *)b);
    D_0047C0CF[0].b1 = old ? 1 : 0;
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
}

//@ func_0030B420 0x30B420
void func_0030B420(void *buf, int x, int y, int k, int a, int c, f32 sc) {
    int old = D_0047C0CF[0].b1 ? 1 : 0;
    D_0047C0CF[0].b1 = 1;
    D_0047C0A4[0] = c;
    D_0047C0A8[0] = c;
    D_0047C0AC[0] = c;
    D_0047C0B0[0] = c;
    D_0047C0C0[0] = 20.0f;
    D_0047C0C4[0] = sc;
    func_00146630(buf, x, y, k, (int *)a);
    D_0047C0CF[0].b1 = old ? 1 : 0;
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    D_0047C0A4[0] = 5;
    D_0047C0A8[0] = 5;
    D_0047C0AC[0] = 5;
    D_0047C0B0[0] = 5;
}

//@ func_0030B500 0x30B500
void func_0030B500(void *buf, int x, int y, int a, int *b) {
    f32 h, w;
    int old;
    w = D_0047C0C0[0];
    h = D_0047C0C4[0];
    old = D_0047C0CF[0].b1 ? 1 : 0;
    D_0047C0CF[0].b1 = 1;
    D_0047C0C0[0] = 20.0f;
    D_0047C0C4[0] = h;
    func_00146630(buf, x - func_001471D0(buf, 0, 0), y, a, b);
    D_0047C0CF[0].b1 = old ? 1 : 0;
    D_0047C0C0[0] = w;
    D_0047C0C4[0] = h;
}

//@ func_0030B610 0x30B610
void func_0030B610(void *buf, int x, int y, int k, int a, int c, f32 sc) {
    int old = D_0047C0CF[0].b1 ? 1 : 0;
    D_0047C0CF[0].b1 = 1;
    D_0047C0A4[0] = c;
    D_0047C0A8[0] = c;
    D_0047C0AC[0] = c;
    D_0047C0B0[0] = c;
    D_0047C0C0[0] = 20.0f;
    D_0047C0C4[0] = sc;
    func_00146630(buf, x - func_001471D0(buf, 0, 0), y, k, (int *)a);
    D_0047C0CF[0].b1 = old ? 1 : 0;
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    D_0047C0A4[0] = 5;
    D_0047C0A8[0] = 5;
    D_0047C0AC[0] = 5;
    D_0047C0B0[0] = 5;
}

//@ func_0030B750 0x30B750
void func_0030B750(void *s, int x, int y, int w, int a, int b, f32 sc) {
    D_0047C0B8[0] = 3;
    D_0047C0B4[0] = 0x16;
    D_0047C0A4[0] = 0x17;
    D_0047C0A8[0] = 0x17;
    D_0047C0AC[0] = 0x17;
    D_0047C0B0[0] = 0x17;
    D_0047C0C0[0] = sc;
    D_0047C0C4[0] = sc;
    func_00146F10(s, x, y, w, (int)sc, a, b);
    D_0047C0C0[0] = 16.0f;
    D_0047C0C4[0] = 16.0f;
    D_0047C0B4[0] = 5;
    D_0047C0A4[0] = 5;
    D_0047C0A8[0] = 5;
    D_0047C0AC[0] = 5;
    D_0047C0B0[0] = 5;
    D_0047C0B8[0] = 1;
}

/* the list cursor: pad k, *cur the item (0 .. n - 1), *pos its row on the screen (0 .. m - 1);
   NEXT / PREV the buttons (trig: wraps; rep: wraps only when the list fits, m >= n) */
#define T30B_SE() func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000)
#define T30B_CURSOR(NAME, NEXT, PREV)                                   \
    int NAME(int k, u8 *pos, u8 *cur, u8 m, u8 n) {                     \
        int trig = padn_trig(k);                                        \
        int rep = padn_rep(k);                                          \
        if (n < 2) {                                                    \
            return 0;                                                   \
        }                                                               \
        if (trig & NEXT) {                                              \
            if (*cur < n - 1) {                                         \
                (*cur)++;                                               \
                T30B_SE();                                              \
                if (*pos < m - 1) {                                     \
                    (*pos)++;                                           \
                }                                                       \
            } else {                                                    \
                T30B_SE();                                              \
                *pos = 0;                                               \
                *cur = 0;                                               \
            }                                                           \
            return 1;                                                   \
        } else if (rep & NEXT) {                                        \
            if (n <= m) {                                             \
                if (*cur < n - 1) {                                     \
                    (*cur)++;                                           \
                    T30B_SE();                                          \
                    if (*pos < m - 1) {                                 \
                        (*pos)++;                                       \
                    }                                                   \
                    return 1;                                           \
                }                                                       \
                T30B_SE();                                              \
                *pos = 0;                                               \
                *cur = 0;                                               \
                return 1;                                               \
            } else if (*cur < n - 1) {                                  \
                (*cur)++;                                               \
                T30B_SE();                                              \
                if (*pos < m - 1) {                                     \
                    (*pos)++;                                           \
                }                                                       \
                return 1;                                               \
            }                                                           \
        } else if (trig & PREV) {                                       \
            if (*cur > 0) {                                             \
                T30B_SE();                                              \
                (*cur)--;                                               \
                if (*pos > 0) {                                         \
                    (*pos)--;                                           \
                }                                                       \
                return 1;                                               \
            }                                                           \
            T30B_SE();                                                  \
            *cur = n - 1;                                               \
            *pos = m - 1;                                               \
            return 1;                                                   \
        } else if (rep & PREV) {                                        \
            if (n <= m) {                                             \
                if (*cur > 0) {                                         \
                    T30B_SE();                                          \
                    (*cur)--;                                           \
                    if (*pos > 0) {                                     \
                        (*pos)--;                                       \
                    }                                                   \
                    return 1;                                           \
                }                                                       \
                T30B_SE();                                              \
                *cur = n - 1;                                           \
                *pos = m - 1;                                           \
                return 1;                                               \
            } else if (*cur > 0) {                                      \
                T30B_SE();                                              \
                (*cur)--;                                               \
                if (*pos > 0) {                                         \
                    (*pos)--;                                           \
                }                                                       \
                return 1;                                               \
            }                                                           \
        }                                                               \
        return 0;                                                       \
    }

//@ func_0030B810 0x30B810
T30B_CURSOR(func_0030B810, 0x4000, 0x1000)

//@ func_0030BC00 0x30BC00
T30B_CURSOR(func_0030BC00, 0x1000, 0x4000)
