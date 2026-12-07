/* func_001D5B10 - NON-MATCHING (batch 116, harness): 7 bad of 18 (77.8%), instruction order / registers.
 * Plays the sound D_00368D90[kind][k] of the character's ground kind (Chara+0xD4, kinds < 0x11).
 * The original computes kind*4 into a2 first, then k*2 into v0, then the table address into v1,
 * and adds (table + kind*4) + k*2; ours builds the table address first and reuses v1 for kind*4.
 * The form `(&D_00368D90[0][k])[kind * 2]` (below, 83.3%) gets the order right but adds the
 * wrong pair first. Tried (5 runs): a row pointer, kind as int / u8 local, flat and byte
 * offsets, a struct row, an inline, a pointer-to-row local, k as u32, a complete-type view.
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/tu_001D5740.c --variants staging/nonmatching/tu_001D5740/func_001D5B10.c --short
 */

//@ func_001D5B10 0x1D5B10
//== best
void func_001D5B10(Chara *o, int k) {
    if (T57_GND(o)->f04 < 0x11) {
        func_002EB0E0(o->f14E, D_00368D90[T57_GND(o)->f04][k]);
    }
}
//== kfirst
void func_001D5B10(Chara *o, int k) {
    if (T57_GND(o)->f04 < 0x11) {
        func_002EB0E0(o->f14E, (&D_00368D90[0][k])[T57_GND(o)->f04 * 2]);
    }
}
