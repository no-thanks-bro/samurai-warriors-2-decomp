/* func_00309C20 - NON-MATCHING (batch 114, harness only; in src since batch 115): 1 bad of 99 (99.0%), operand order only.
 * Type 7's f14 iterator: fn(i, arg) for each object whose cell kind (func_002081B0(f54, 7) - 1,
 * 0 -> 0x28) equals D_0039C798[mode] and that has a cell of id p[0] in its box f6C..f6F.
 * Exact: every register and the stack (the hoisted &D_0039C798[k] spilled with sq at 0xA0), the
 * materialised mode index with BRANCHES (`beqz; nop; b; li 1; li 0`) - only an enum value keeps
 * them (int / u8 / inline / if-else spellings all fold to sltu; guide: batch 90 / 97 rule), the
 * cell computed BEFORE the table byte is loaded (local `c`, then `c == D_0039C798[k]`).
 * Not exact (1 insn): the original compares `bne v0(table), v1(c)`; ours `bne v1, v0`. Every
 * spelling with the table on the left (`D_0039C798[k] == c`, `!= c` + continue, a u8 / int
 * local for the table byte, the cell inline as ?: or with a result local, u32 c) loads the table
 * byte first, into the delay slot of the cell's `bnez` (11 bad).
 * Tried (12 runs): the above; leads: a different cell inline (the original may test the table
 * inside it), or `D_0039C798` read through a pointer local set before the loop.
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_00300360.c --variants nonmatching/tu_00300360/func_00309C20.c --short
 */

typedef enum { T309_P1, T309_P2 } T309Side;

//@ func_00309C20 0x309C20
//== best
int func_00309C20(u8 *p, int (*fn)(u32, void *), void *arg)
{
    Obj70 *o = SPR(Obj70 *, 0x1D0);
    u32 i = 0;
    u32 n = func_00196F70();
    T309Side k = (D_004E2F70[0] & 0x100000) ? T309_P2 : T309_P1;

    for (; i < n; i++, o++) {
        int c = t309_cell(o);

        if (c == D_0039C798[k]) {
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
