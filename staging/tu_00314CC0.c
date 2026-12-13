/* tu_00314CC0: staging file (batch 202), written from scratch. The file map's rows tu_00314CC0
   (0x314CC0-0x315070, 2 functions) and tu_00315070 (0x315070-0x315390, 6 functions), written as
   the front of tu_00315390's file (src/tu_00315390.c: same includes, same types and names;
   docs/notes/batch194.md "Unit boundary", docs/notes/batch202.md). .rodata 0x398650-0x398670
   (tu_00314CC0: "'", "\"", "0", "%d") and 0x398670-0x3986B4 (tu_00315070: func_00315240's jump
   table, then D_003986B0 of tu_00315390's asm).

   The time display (func_00314CC0: frames as min ' s " 1/100 s in the font) and the small
   picture wrappers of the item panels (pack images by record id, the item-kind picture). The
   strings stay externs (the original keeps each 1-4 byte literal 8 bytes apart, MWCC gives them
   4-aligned sections; "%d" is shared with tu_00315390's C, which has it extern too); the jump
   table of func_00315240 comes from the C (rodata range 0x398670-0x3986B0). */

#include "common.h"
#include "types.h"          /* func_0030B420, func_00120820 */
#include "macros.h"
#include "cmnparts.h"       /* CpBuf, func_001B1890, func_001B15B0, func_001B18F0 */

/* ---- types (tu_00315390.c has the same) ---- */

/* the item records at D_00378680 + 0x1890 (12 bytes; StateShop.c's ShopDef, tu_001F6F20.c's
   T1F6Def) */
typedef struct {
    u8 f0;              /* 0x0 */
    u8 f1;              /* 0x1 level */
    u8 pad2[10];
} T315Def;

/* the five image ids of func_003150C0, copied word by word (lwc1 / swc1) */
typedef struct {
    int v[5];
} T315I5;

/* ---- data (all extern) ---- */

extern const T315Def D_00379F10[];  /* = D_00378680 + 0x1890 under its own label (tu_002ED2E0.c);
                                       const: func_00315170 / 0x3151F0 need it (guide §6 "A .rodata
                                       table declared const"), tu_00315390.c still 28/28 with it */
extern int D_0036E1A0[];            /* .data 5 image ids (func_003150C0; inside tu_00315390's .data
                                       row, before func_00316210's templates) */
extern char D_00398650[];           /* .rodata "'" (minutes mark) */
extern char D_00398658[];           /* .rodata "\"" (seconds mark) */
extern char D_00398660[];           /* .rodata "0" (leading zero) */
extern char D_00398668[];           /* .rodata "%d" (also tu_00315390's func_00316A80 / 0x316E10 /
                                       0x317500) */

/* ---- this file ---- */

static void func_00314F00(int x, int y, int k, int n, int len, int w, int c);

/* frames (60 a second) to 1/1000 s, s, min; `p != NULL` keeps the tests of the callers' stack
   addresses (SceneTitle.c st_time, SceneStageSel.c ss_hms - with a float time here) */
static inline void t315_time(f32 t, int *ms, int *sec, int *min)
{
    if (ms != NULL) {
        *ms = (int)t % 60 * 1000 / 60;
    }
    if (sec != NULL) {
        *sec = (int)t / 60 % 60;
    }
    if (min != NULL) {
        *min = (int)t / 60 / 60;
    }
}

/* the time t (frames) as mm'ss"cc in the font: w = the character width, k / c go to
   func_0030B420 (tu_002BBF00's func_002C04C0) */
//@ func_00314CC0 0x314CC0
void func_00314CC0(int x, int y, int w, int k, int c, f32 t)
{
    int min;
    int sec;
    int ms;
    t315_time(t, &ms, &sec, &min);
    func_00314F00(x, y, k, min, 2, w, c);
    func_0030B420(D_00398650, x + w * 2, y, k, 0, c, w);
    func_00314F00(x + w * 3, y, k, sec, 2, w, c);
    func_0030B420(D_00398658, x + w * 5, y, k, 0, c, w);
    func_00314F00(x + w * 6, y, k, ms / 10, 2, w, c);
}

/* the number n with leading zeros to len digits ("0" per missing digit, then "%d") */
//@ func_00314F00 0x314F00
static void func_00314F00(int x, int y, int k, int n, int len, int w, int c)
{
    u8 buf[0x80];
    int d;
    int v;
    int i;
    int z;
    d = 1;
    for (v = n / 10; (f32)v >= 1.0f; v /= 10) {
        d++;
    }
    z = len - d;
    for (i = 0; i < z; i++) {
        func_0030B420(D_00398660, x + i * w, y, k, 0, c, w);
    }
    func_00120820(buf, D_00398668, n);
    func_0030B420(buf, x + w * i, y, k, 0, c, w);
}

/* pack image id at x, y (alpha 0x80) */
//@ func_00315070 0x315070
void func_00315070(CpBuf *b, int x, int y, int w, int h, int k, u8 id)
{
    func_001B1890(b, id, x, y, 0, w, h, 0x80, k, 0);
}

/* the item-kind picture v (1-5: image D_0036E1A0[v - 1] + 0x3C, texels 0x18 x 0x14) */
//@ func_003150C0 0x3150C0
void func_003150C0(void *a, int x, int y, int w, int h, int k, int v)
{
    T315I5 t = *(T315I5 *)D_0036E1A0;
    if (v > 0) {
        func_001B18F0(a, t.v[v - 1] + 0x3C, x, y, 0, w, h, 0, 0, 0x18, 0x14, 0x80, k, 0);
    }
}

/* the picture of record id (image D_00379F10[id].f0 + 0x31, texels 0x18 x 0x14) */
//@ func_00315170 0x315170
void func_00315170(void *b, int x, int y, int w, int h, int k, int id)
{
    func_001B18F0(b, D_00379F10[id].f0 + 0x31, x, y, 0, w, h, 0, 0, 0x18, 0x14, 0x80, k, 0);
}

/* the same picture at a float position with colour bytes and scale (tu_002ED2E0.c) */
//@ func_003151F0 0x3151F0
void func_003151F0(CpBuf *b, f32 *pos, u8 *col, int k, int id, f32 sx, f32 sy)
{
    func_001B15B0(b, D_00379F10[id].f0 + 0x31, pos, col, k, 0, sx, sy);
}

/* the image of item kind id (0-15; 14 and 15 swapped, 15 otherwise) */
//@ func_00315240 0x315240
int func_00315240(int id)
{
    switch (id) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    case 4:
        return 4;
    case 5:
        return 5;
    case 6:
        return 6;
    case 7:
        return 7;
    case 8:
        return 8;
    case 9:
        return 9;
    case 10:
        return 10;
    case 11:
        return 11;
    case 12:
        return 12;
    case 13:
        return 13;
    case 14:
        return 15;
    case 15:
        return 14;
    }
    return 15;
}

/* the image of item kind id at x, y (alpha 0x80) */
//@ func_00315300 0x315300
void func_00315300(void *b, int x, int y, int w, int h, int k, u8 id)
{
    func_001B1890(b, func_00315240(id), x, y, 0, w, h, 0x80, k, 0);
}
