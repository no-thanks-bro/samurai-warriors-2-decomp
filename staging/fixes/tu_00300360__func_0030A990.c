/* func_0030A990 (0x30A990, 0x120) - batch 328 Part C: MATCH (was 98.6%, one operand order).
 * What it is: counts the objects fn(i, arg) accepts among those whose kind (func_002081B0) has its bit set in row p[0] + 2 of D_005E8010.
 *
 * What made it match: the mask as the first operand of the `&`, with the byte read before it through
 * a pointer local that is const (`u8 *const q`): MWCC does not propagate a copy of a const value, so
 * the load stays in front of the mask. With a plain local the load moves behind it.
 * No edit outside the function and its inline. */
/* bit k of a row (bit 0 = none) */
static inline int t30b_bit(u8 *bits, int k)
{
    if (k == 0) {
        return 0;
    } else {
        u8 *const q = &bits[(u32)k >> 3];
        u8 m = *q;

        return ((1 << (k % 8)) & m) != 0;
    }
}

//@ func_0030A990 0x30A990
//== fix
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
