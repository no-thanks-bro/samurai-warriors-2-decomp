/* What it is: draws the numbers of a result page: two totals, eight values and, when the total changed, the eight differences.
 *
 * func_002C4DA0 (0x2C4DA0, 0x330, tu_002C2160) - MATCH (202/202), study 330 Part G. Was 85.1%.
 *  - the flag as a select of two enum constants (`f() ? T2C2_ON : T2C2_OFF`): with the literals 1 : 0 the compiler makes
 *    a `sltu` of it, as an if / else it pads the joins;
 *  - the template of ten limits copied by an initialiser through a cast, as in the siblings func_002C44C0 / func_002C4840.
 * No edit outside the function (its two types and five externs go in with it), no data range, stays global.
 */
//@ func_002C4DA0 0x2c4da0
typedef struct { int v[10]; } T2C2I10;
typedef struct { int x, y; } T2C2XY;
typedef enum { T2C2_OFF, T2C2_ON } T2C2Sw;
extern T2C2I10 D_0036D0D0;      /* .data the ten limits */
extern T2C2XY D_0038E730[2];    /* .rodata the places of the numbers */
extern T2C2XY D_0038E740[2];
extern T2C2XY D_0038E750[8];
extern T2C2XY D_0038E790[8];
//== fix
void func_002C4DA0(u32 *a, u32 *b, int mode, u8 c)
{
    T2C2I10 t = *(T2C2I10 *)&D_0036D0D0;
    int i;
    int f;
    for (i = 0; i < 2; i++) {
        switch (mode) {
        case 0:
            f = func_002C4CB0(c, t.v[i], b[i]) ? T2C2_ON : T2C2_OFF;
            func_00314660(b[i], f, D_0038E740[i].x, D_0038E740[i].y, 0, 0xE, 0xE, 0x80, 0);
            break;
        case 1:
            f = func_002C4BC0(c, t.v[i], b[i]) ? T2C2_ON : T2C2_OFF;
            func_00314660(b[i], f, D_0038E730[i].x, D_0038E730[i].y, 0, 0xE, 0xE, 0x80, 0);
            break;
        }
    }
    for (i = 0; i < 8; i++) {
        switch (mode) {
        case 0:
            f = func_002C4CB0(c, t.v[i + 2], b[i + 2]) ? T2C2_ON : T2C2_OFF;
            break;
        case 1:
            f = func_002C4BC0(c, t.v[i + 2], b[i + 2]) ? T2C2_ON : T2C2_OFF;
            break;
        }
        func_00314810(b[i + 2], f, D_0038E750[i].x, D_0038E750[i].y, 0, 0xE, 0xE, 0x80, 0);
    }
    if (b[0] - a[0] != 0) {
        for (i = 0; i < 8; i++) {
            func_002C2E40(b[i + 2] - a[i + 2], 0, D_0038E790[i].x, D_0038E790[i].y, 0, 0xE, 0xE, 0x80, 0);
        }
    }
}
