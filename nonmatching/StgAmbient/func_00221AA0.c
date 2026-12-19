/* func_00221AA0 (0x221AA0, 0xB0) -- PARKED, batch 255: best 81.0% (11 bad, orig 42 / compiled
   41 insns) against src/StgAmbient.c as it is now (the row tu_00221AA0 joined as StgAmbient.c's
   tail in batch 255: sha1 OK with this function as INCLUDE_ASM).
   The fog colour packet: the colour bytes of slot 7 (func_002211D0(7, 0)) into a GS packet at
   the scratchpad's packet pointer SPR 0x158: a DMA / VIF head (0x10000002, 0, 0x11000000,
   0x50000002), the GIF tag (NLOOP 1, EOP, one A+D register: 0x1000000000008001, 0xE), the
   FOGCOL word c[0] | c[1] << 8 | c[2] << 16 with register 0x3D, then SPR 0x158 += 0x30.
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/StgAmbient.c --variants nonmatching/StgAmbient/func_00221AA0.c --short
   Diff class: the new packet pointer is three `addiu 0x10` steps in the original (v1 = s0 + 0x10;
   v1 += 0x10; a0 = v1 + 0x10, scheduled among the stores) where ours folds the last two into
   one `addiu a0, v1, 0x20`; with that, `sw zero, 4(s0)` and the 0xE / tag stores sit elsewhere.
   Everything else (the loads of the colour bytes, the shifts, the shared lui of 0x10000002 /
   the tag) is the original's.
   Tried (2 runs, the join test's limit): the words written with `*p++` / `p[k]`, the u64 part
   through a `u64 *q` indexed / `*q++` / `q += 2` per qword (81.0%, the best), the u32 pointer
   stepped `p += 4` per qword (71.4%), the colour as c[2] | c[1] | c[0] (66.7%).
   Untried: the qword writes through inlines that return the advanced pointer (tu_00221B50.c's
   t221_w4 / t221_w2 form - an inline's return value is not folded the same way), a u128
   pointer type.
 */
//@ func_00221AA0 0x221AA0
//== best
void func_00221AA0(void) {
    u32 *p = SPR(u32 *, 0x158);
    u8 *c = func_002211D0(7, 0);
    u64 *q;
    p[0] = 0x10000002;
    p[1] = 0;
    p[2] = 0x11000000;
    p[3] = 0x50000002;
    q = (u64 *)(p + 4);
    q[0] = 0x8001 | ((u64)0x10000000 << 32);
    q[1] = 0xE;
    q += 2;
    q[0] = (u64)c[0] | ((u64)c[1] << 8) | ((u64)c[2] << 16);
    q[1] = 0x3D;
    q += 2;
    SPR(u64 *, 0x158) = q;
}
