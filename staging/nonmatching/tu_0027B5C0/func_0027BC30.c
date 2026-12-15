/* func_0027BC30 (tu_0027B5C0, 0x70): PARKED by batch 220 after 8 runs (+ one
   pragma_variants run, core set: nothing above 92.0%). A --variants file against
   staging/tu_0027B5C0.c (later src/tu_0027B5C0.c); every other function of the unit
   matches (docs/notes/batch220.md).

   Best: "best" 92.0% - one register: the original loads the listener record q into a2 and
   computes the argument `&q->mode` (addiu a0, a2, 0x14) before `lbu a2, 0(a1)` (the first
   kind byte); ours gives q a3 and computes the address after that lbu. Everything else is
   exact. So in the original q's last use comes before the kind byte is loaded (no
   interference with a2).
   Tried (all 92.0% or worse): q as a local (first / last declaration, two definitions,
   NULL first), the inline body written out with q before / after the stream pointers, the
   argument as a `u16 *` / `void *` / `u8 *` + 0x14 local, the side in a local, q through an
   inline accessor, the arg inline with a `u16 *dst` parameter or with dst first, a macro
   form; no local at all = 88.5% (an extra `daddu a0, a3`); the core pragma set (common_subs
   off 61.5%, schedule off 63.0%, the rest 92.0%).
   Leads: the original may evaluate the destination of the argument reader before the
   increments of f10 / f14 (another inline shape in this file only), or read the record
   through another view of D_0039C700. */
//@ func_0027BC30 0x27BC30
//== best
void func_0027BC30(T27BScr *s) {
    T27BCtl *q = D_0039C700[D_0039C5C0];
    t27b_arg(s, &q->mode);
}
