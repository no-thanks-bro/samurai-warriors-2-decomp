/* tu_0019AD10: written from scratch in staging (batch 238). The file map's row
   0x19AD10-0x19BA20 (7 functions; .data 0x363270-0x3632A0, .rodata 0x377B00-0x377B80 = the
   two jump tables of func_0019B6D0, .sdata 0x39BF90-0x39BFA8); boundary:
   docs/notes/batch238.md, "Unit boundary".

   The map-tile fill of a placed unit: func_0019B6D0 writes n tile ids for the unit record w
   (the 0x20-byte scenario record, tu_001BF8E0.c's T1BFW) into p - by the record's terrain kind
   f10, or at random when the game-state bit 4 is set. The fillers: one id (func_0019AD10), a
   share pct of one id and the rest from a 4-id pattern (func_0019AD90), a 7-id pattern
   (func_0019B020), 2-id patterns (func_0019B210, func_0019B560) and a share of a 2-id pattern
   before the 4-id one (func_0019B380); with flag set each writes one random id instead.

   Data: the id patterns are initialised local arrays (MWCC copies their anonymous templates
   word by word with lwc1 / swc1): the C object emits the templates - .data 0x363270 (4 ids)
   and 0x363280 (7 ids + pad), .sdata 0x39BF90 / 0x39BF98 / 0x39BFA0 (2 ids each) - and the
   two jump tables at 0x377B00 / 0x377B50. No other unit uses any of them. All six fillers are
   static (only func_0019B6D0 calls them; func_0019B380 matches only with a static
   func_0019AD90 above it). */

#include "common.h"
#include "macros.h"         /* SPR */
#include "types.h"          /* D_004E2F70 */

/* ---- types ---- */

/* the scenario record of a unit (0x20; tu_001BF8E0.c's T1BFW) as this unit reads it */
typedef struct {
    u8 pad00[0x10];
    u8 f10;             /* 0x10 terrain kind of the tile fill (0..19) */
    u8 pad11[0x20 - 0x11];
} T19AW;

/* ---- helpers ---- */

/* the game's LCG on the scratchpad seed; one expression, so the stored seed stays in a
   register for a second draw (batch 236's T20A1_RAND) */
#define T19A_RAND() (SPR(u32, 0x15C) = SPR(u32, 0x15C) * 0x41C64E6D + 0x3039, (SPR(u32, 0x15C) >> 16) & 0xFFFF)

/* ---- code ---- */

static void func_0019AD90(int *p, u32 n, int id, int pct, int flag);

//@ func_0019AD10 0x19ad10
static void func_0019AD10(int *p, u32 n, int id)
{
    u32 i;
    for (i = 0; i < n; i++) {
        *p++ = id;
    }
}

//@ func_0019AD90 0x19ad90
static void func_0019AD90(int *p, u32 n, int id, int pct, int flag)
{
    int t[4] = {0x1EE, 0x1EA, 0x1EC, 0x1E8};
    u32 i;
    u32 k;
    if (flag) {
        if (pct > 0 && id != 0x1F0 && id != 0x1F2 && T19A_RAND() % 100 < pct) {
            *p = id;
        } else {
            *p = t[T19A_RAND() & 3];
        }
    } else {
        if (pct > 0) {
            k = n * pct / 100;
            if (k == 0) {
                k = 1;
            }
            for (i = 0; i < k; i++) {
                *p++ = id;
            }
            n -= k;
        }
        for (i = 0; i < n; i++) {
            *p++ = t[i & 3];
        }
    }
}

//@ func_0019B020 0x19b020
static void func_0019B020(int *p, u32 n, int flag)
{
    int t[7] = {0x203, 0x203, 0x203, 0x1E8, 0x1EA, 0x1EC, 0x1EE};
    u32 i;
    if (flag) {
        *p = t[T19A_RAND() % 7];
        return;
    }
    for (i = 0; i < n; i++) {
        *p++ = t[i % 7];
    }
}

//@ func_0019B210 0x19b210
static void func_0019B210(int *p, u32 n, int flag)
{
    int t[2] = {0x1FF, 0x201};
    u32 i;
    if (flag) {
        *p = t[T19A_RAND() & 1];
        return;
    }
    for (i = 0; i < n; i++) {
        *p++ = t[i & 1];
    }
}

//@ func_0019B380 0x19b380
static void func_0019B380(int *p, u32 n, int pct, int flag)
{
    int t[2] = {0x1F6, 0x1F8};
    u32 i;
    u32 k;
    if (flag) {
        if (T19A_RAND() % 100 < pct) {
            *p = t[T19A_RAND() & 1];
            return;
        }
    } else if (pct > 0) {
        k = n * pct / 100;
        if (k == 0) {
            k = 1;
        }
        for (i = 0; i < k; i++) {
            *p++ = t[i & 1];
        }
        n -= k;
    }
    func_0019AD90(p, n, 0, 0, flag);
}

//@ func_0019B560 0x19b560
static void func_0019B560(int *p, u32 n, int flag)
{
    int t[2] = {0x1F3, 0x1F4};
    u32 i;
    if (flag) {
        *p = t[T19A_RAND() & 1];
        return;
    }
    for (i = 0; i < n; i++) {
        *p++ = t[i & 1];
    }
}

//@ func_0019B6D0 0x19b6d0
void func_0019B6D0(T19AW *w, int *p, u32 n, int flag)
{
    if (D_004E2F70[0] & 4) {
        switch (T19A_RAND() % 10) {
        case 0:
        case 5:
        case 6:
        case 7:
            func_0019AD90(p, n, 0, 0, flag);
            return;
        case 1:
            func_0019AD90(p, n, 0x1F0, 0x14, flag);
            break;
        case 2:
            func_0019AD90(p, n, 0x1F2, 0x14, flag);
            break;
        case 3:
        case 8:
            func_0019B560(p, n, flag);
            break;
        case 4:
        case 9:
            func_0019B380(p, n, 100, flag);
            break;
        }
    } else {
        switch (w->f10) {
        case 0:
            func_0019AD90(p, n, 0, 0, flag);
            break;
        case 1:
            func_0019AD90(p, n, 0x1F0, 10, flag);
            break;
        case 2:
            func_0019AD90(p, n, 0x1F0, 0x14, flag);
            break;
        case 3:
            func_0019AD90(p, n, 0x1F2, 10, flag);
            break;
        case 4:
            func_0019AD90(p, n, 0x1F2, 0x14, flag);
            break;
        case 5:
            func_0019AD90(p, n, 0x1F3, 0x32, flag);
            break;
        case 6:
            func_0019AD90(p, n, 0x1F3, 100, flag);
            break;
        case 7:
            func_0019AD90(p, n, 0x1F4, 0x32, flag);
            break;
        case 8:
            func_0019AD90(p, n, 0x1F4, 100, flag);
            break;
        case 9:
            func_0019B560(p, n, flag);
            break;
        case 10:
            func_0019B380(p, n, 0x32, flag);
            break;
        case 11:
            func_0019B380(p, n, 100, flag);
            break;
        case 12:
            func_0019B210(p, n, flag);
            break;
        case 13:
            func_0019B020(p, n, flag);
            break;
        case 14:
            func_0019AD10(p, n, 0x204);
            break;
        case 15:
            func_0019AD10(p, n, 0x206);
            break;
        case 16:
            func_0019AD10(p, n, 0x208);
            break;
        case 17:
            func_0019AD10(p, n, 0x20B);
            break;
        case 18:
            func_0019AD10(p, n, 0x20E);
            break;
        case 19:
            func_0019AD10(p, n, 0x211);
            break;
        default:
            func_0019AD90(p, n, 0, 0, flag);
            break;
        }
    }
}
