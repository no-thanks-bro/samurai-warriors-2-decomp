/* func_00309C20 (tu_00300360) - MATCH (study 318 Part G).
 * What it is: type 7's f14 iterator, calls fn(i, arg) for each object of this mode's cell kind that has a cell of id p[0] in its box.
 * What made it match: the cell kind in an enum local (T309Kind) and the table byte on the left of the test;
 * an int local loads the table byte before the kind is known (90.9%), the operands swapped give 1 bad (99.0%).
 */

typedef enum { T309_P1, T309_P2 } T309Side;
/* what t309_cell gives: the kind number, 0x28 = no kind */
typedef enum { T309_NOKIND = 0x28 } T309Kind;

//@ func_00309C20 0x309C20
//== fix
int func_00309C20(u8 *p, int (*fn)(u32, void *), void *arg)
{
    Obj70 *o = SPR(Obj70 *, 0x1D0);
    u32 i = 0;
    u32 n = func_00196F70();
    T309Side k = (D_004E2F70[0] & 0x100000) ? T309_P2 : T309_P1;

    for (; i < n; i++, o++) {
        T309Kind c = t309_cell(o);

        if (D_0039C798[k] == c) {
            u8 *b = &o->f6C;
            int found = 0;
            int x;
            int z;

            for (z = b[1]; z <= b[3] && !found; z++) {
                for (x = b[0]; x <= b[2] && !found; x++) {
                    if (p[0] == func_00194CC0(o->f60, x, z)) {
                        found = 1;
                    }
                }
            }
            if (found) {
                fn(i, arg);
            }
        }
    }
    return 1;
}
