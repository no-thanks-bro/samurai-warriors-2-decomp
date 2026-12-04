/* Fix file, batch 90 (study: loops MWCC does not reduce or fold the usual way).
   func_00193AB0 (0x193AB0, 0x80) -- MATCH without its `#pragma opt_propagation off`.
   What replaces the pragma: the counter has an enum type (StgSlot), which keeps the loop's
   constant-init guard - guide §6 rule of batch 90; docs/notes/batch90.md.
   (StgAmbient's slot enum AmbSlot is the same kind of index - func_002210F0 takes the slot -
   but Stage.c does not include StgAmbient's types, so it gets its own typedef.)
   Checked against: a scratch copy of src/Stage.c with that function's three pragma lines
   removed:
     tools/dk.sh python3 tools/mwcc_try.py scratch_loop/chk_Stage.c --variants staging/fixes/Stage__func_00193AB0.c --short
     -> fix  MATCH
   Apply: first delete `#pragma push` / `#pragma opt_propagation off` above the function and
   the `#pragma pop` below it, then
     tools/dk.sh python3 tools/apply_variant.py src/Stage.c staging/fixes/Stage__func_00193AB0.c fix
   and check with mwcc_try.py src/Stage.c. */
//@ func_00193AB0 0x193ab0
typedef enum { STG_SLOT0 } StgSlot;
//== fix
void func_00193AB0(int a) {
    StgSlot i;
    for (i = 0; i < 10; i++) {
        vu0CopyVector((u8 *)0x70000A10 + a * 160 + i * 16, func_002210F0(0, i));
    }
}
