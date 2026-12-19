/* func_0030A990 - NON-MATCHING (batch 114, harness only; in src since batch 115): 1 bad of 69 (98.6%), operand order only.
 * Batch 288 Part C (tools/regwhatif.py: operand order only; 3 forms, 63 versions, none better):
 * the mask in a two-definition int / u32 / u8 local and `b != 0` (91-92%, [flow]), the byte local
 * as s64 / u64 / int / u16 with either operand order or a mask local (98.6%), the byte through a
 * two-definition local (index first) with the mask first in the source (92.8%) - RelayCamera's
 * matching or form (an s64 local for one term) does not carry over to the `and`.
 * Type 28's f14 iterator: how many objects fn(i, arg) accepts among those whose kind
 * (func_002081B0(f54, 10)) has its bit set in row p[0] + 2 of D_005E8010 (bit 0 = none).
 * Exact: every register (cnt declared before o, as in func_0030A3F0), the byte index with `srl`
 * (`bits[(u32)k >> 3]` with an int k; `k >> 3`, `(u8)k >> 3`, a u32 k all give `sra` or lose the
 * signed `% 8` sequence), the byte loaded BEFORE the mask is built (a u8 local m).
 * Not exact (1 insn): the original ANDs `and v0, v0(mask), a0(byte)`; ours `and v0, a0, v0`.
 * `(1 << (k % 8)) & m` (or a mask local b, `b & m`) moves the byte load after the mask (18 bad);
 * `m & b`, an int m, a u8 cast of the mask, if-return 1 / 0 do not change the order.
 * Tried (8 runs): the above. Lead: the bit test as a separate (non-inline) expression shape, e.g.
 * the mask computed in the caller, or the row pointer passed instead of bits.
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_00300360.c --variants nonmatching/tu_00300360/func_0030A990.c --short
 */

/* bit k of a row (bit 0 = none) */
static inline int t30b_bit(u8 *bits, int k)
{
    u8 m;

    if (k == 0) {
        return 0;
    }
    m = bits[(u32)k >> 3];
    return (m & (1 << (k % 8))) != 0;
}

//@ func_0030A990 0x30A990
//== best
int func_0030A990(u8 *p, int (*fn)(u32, void *), void *arg)
{
    int cnt = 0;
    Obj70 *o = SPR(Obj70 *, 0x1D0);
    u32 i = 0;
    u32 n = func_00196F70();
    u8 *bits = D_005E8010[p[0] + 2];

    for (; i < n; i++, o++) {
        if (t30b_bit(bits, func_002081B0(o->f54, 10))) {
            if (fn(i, arg)) {
                cnt++;
            }
        }
    }
    return cnt;
}
