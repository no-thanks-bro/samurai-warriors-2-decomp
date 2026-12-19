/* func_0019C3F0 (tu_0019BA20, 0x1A0): PARKED by batch 238 - best 99.0% (2 bad of 103, same
   length; order only).
 * Batch 288 Part C (tools/regwhatif.py: order only, the two IV increments; 3 forms, none
 * better): the group pointer `g` as a two-definition local before the calls (`g =
 * D_004E5BE0.grp; g += k;`: 74.5%, [code]), with a dead first definition at function scope
 * (NULL or the grp base) assigned at the block top / before either call (99.0%), and the pragma
 * sweep --set all (58 forms, 99.0%).
   A --variants file against staging/tu_0019BA20.c (later the unit's C file):
   tools/dk.sh python3 tools/mwcc_try.py src/tu_0019BA20.c --variants nonmatching/tu_0019BA20/func_0019C3F0.c

   Best: "best" 99.0% - the only miss is the order of the three increments at the end of the
   placed-record branch: the original steps the strength-reduced group IV (s1 += 0x6C) before
   the unit-slot IV (s2 += 0x88), ours the other way round. Registers, the rest of the order and
   the frame are exact.
   What made it (73.8% -> 99.0%): `Sc4C794C *const s = &D_004C794C;` (base register, reads 0 / 4
   of it), the declaration order t, i, k, w, n (03412 of a 120-way permutation), `int side` with
   the test `(u8)side` (the original's andi 0xFF of the lbu), the side test materialised via
   T19BBool (`none = w->f14 != 0x184`: xori; sltu; bnez).
   Tried (9 runs + one pragma_variants run, --set core: nothing above 99.0%): explicit unit /
   group pointer locals (as IVs: 71-82%; in the body: same 99.0%), the group pointer as the first
   statement of the block, `D_004E5BE0.grp + k`, `u32 k`, `k = k + 1`, k++ outside the block,
   the flag word in a local, the 0x40000 test inverted. Not tried: a do-while form of the loop,
   the unit slot through the group's own pointer. */
//@ func_0019C3F0 0x19c3f0
//== best
void func_0019C3F0(void)
{
    Sc4C794C *const s = &D_004C794C;
    u8 *t = D_004CA8AC[0];
    u32 i;
    int k = 4;
    T19BW *w = (T19BW *)s->f4;
    u32 n = *s->p - 4;
    for (i = 0; i < n; i++, w++) {
        T19BBool none = w->f14 != 0x184;
        if (!none) {
            int side = t[w->f08 + 0xB];
            int id;
            w->f16 = side;
            id = func_0019BD90(w);
            func_001C2770(w, T19B_U(k), id, func_0019BF30(w, id, 1));
            func_001C1E70(w, T19B_U(k), &D_004E5BE0.grp[k]);
            func_001F9FC0(T19B_U(k));
            if ((u8)side) {
                if (t19b_unit_ok(T19B_U(k)) || !(T19B_U(k)->flags & 0x40000)) {
                    D_004CA8B8[0] += T19B_U(k)->f74 + 1;
                }
            }
            k++;
        }
    }
    D_004FC480[0] = k;
}
