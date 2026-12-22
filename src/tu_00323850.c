/* tu_00323850.c - 0x323850-0x323930: the two prices of a stage at a floor. The stage record's base
   value (s16 0 / 2 of the 34-byte record at D_00378680 + 0x1E60) grows by 5% per floor, at most six
   times the base. No data of its own. */

#include "common.h"
#include "types.h"          /* D_00378680, func_00323850, func_003238C0 */

/* the 34-byte stage records at D_00378680 + 0x1E60 seen from here: the two base prices */
typedef struct {
    s16 f0;             /* 0x00 base of func_00323850 */
    s16 f2;             /* 0x02 base of func_003238C0 */
    u8 pad4[0x22 - 4];
} T323St;
typedef struct {
    u8 pad0[0x1E60];
    T323St st[1];       /* 0x1E60 */
} T323Tbl;
#define T323_ST(i) (&((T323Tbl *)D_00378680)->st[i])

//@ func_00323850 0x323850
int func_00323850(int a, u8 b)
{
    int v = T323_ST(b)->f0;
    int r = v + v * a / 20;
    int m = v * 6;

    return r < m ? r : m;
}

//@ func_003238C0 0x3238C0
int func_003238C0(int a, u8 b)
{
    int v = T323_ST(b)->f2;
    int r = v + v * a / 20;
    int m = v * 6;

    return r < m ? r : m;
}
