/* func_002073E0 (0x2073E0, 0xB0, tu_00204B00) - PARKED, batch 168. 95.2% (3 bad, 42 / 42).
 * Check: tools/dk.sh python3 tools/mwcc_try.py staging/tu_00204B00.c --variants staging/nonmatching/tu_00204B00/func_002073E0.c
 * The list walk through a local `ObjNode *p = n` (n / b registers right). Left: the bit set
 * `*bits |= m` takes v1 here and v0 there (`or v0, a0, a1; sb v0` before `lui v0, 0x7000`).
 * Tried: `*bits = *bits | m`, a loaded copy, `int m`, mask before pointer, `continue` form,
 * an inline mark helper (worse); the pragma sweep changed nothing. func_00207490 (the same
 * walk) matched with the local p. */
//@ func_002073E0 0x2073e0
//== best
void func_002073E0(ObjNode *n, int b)
{
    ObjNode *p;
    for (p = n; p; p = p->next) {
        u32 id = p->id;
        u8 *bits = &((u8 *)0x700001E0)[id >> 3];
        u8 m = 1 << (id & 7);
        if (!(m & *bits)) {
            *bits |= m;
            if (!func_001FCA30(id, SPR(int, 0x88C))) {
                func_00206E40(id, b);
            }
        }
    }
}
