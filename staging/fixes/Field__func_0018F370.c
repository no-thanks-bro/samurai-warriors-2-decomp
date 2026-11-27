/* FIX for func_0018F370 (Field.c) - reread study, 2026-11-28 (docs/notes/reread_study.md).
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py src/Field.c --variants staging/fixes/Field__func_0018F370.c --short
 * Score: MATCH (0 bad, 48/48 insns; whole unit with this substituted: every tagged function
 * MATCH, --data clean). Was 83.3% (parked nonmatching/Field/func_0018F370.c).
 * The three loads of e->f10: (1) the test and (3) the 0x40 test go through a pointer
 * `volatile u32 *f = &e->f10;` declared INSIDE the e != NULL block (that placement gives the
 * `addiu a1, a2, 0x10` in the bnez delay slot and folds load 1 into 0x10(a2)); (2) the `|=`
 * goes through e. Load 3 is a real aliasing reload (the store through e kills loads through
 * the other pointer f); load 2 after load 1 with nothing in between needs the volatile
 * (without it MWCC CSEs 1 and 2: 47 insns, 75%). Equivalent matches: plain `u32 *f` with only
 * load 1 volatile (`*(volatile u32 *)f`), or only the `|=` volatile.
 * To apply: replace the INCLUDE_ASM line of func_0018F370 in src/Field.c with the function
 * (fld_cell() and FldCell are already in the unit). No shared declaration changes.
 */
//@ func_0018F370 0x18f370
//== fix
void func_0018F370(u8 *c)
{
    FldCell *e = fld_cell(D_0039C4E8, c);
    if (e != NULL) {
        volatile u32 *f = &e->f10;
        if (!(*f & 0x1000000)) {
            e->f10 |= 0x1000000;
            if (*f & 0x40) {
                func_0018EC20();
                func_002B9E70(c);
            }
        }
    }
}
