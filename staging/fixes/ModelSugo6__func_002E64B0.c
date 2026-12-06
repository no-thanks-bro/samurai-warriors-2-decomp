/* Fix file, batch 102 (study: how MWCC numbers compiler values).
   func_002E64B0 (0x2E64B0, 0x90) -- MATCH. Replaces the parked attempt
   nonmatching/ModelSugo6/func_002E64B0.c (batches 41 / 43 / 46 / 79: 94.4%, 2 bad: the third
   block builds pi with `lui v0; ori v1, v0`, ours `lui v1; ori v1, v1`).
   What made it match: the last block returns the float compare as a value,
   `return 0.0017453294f > 3.1415927f - t;` (c.le.s eps, d; bc1f; li v0, 1 in the delay slot;
   daddu v0, zero, zero). The inline / if-else forms with a preset r = 1 put the 0/1 result's
   definition in front of the constant build, so both halves of the constant avoid v0; the
   compare returned as a value defines its 0/1 after the `ori`, so only the `ori` half has to
   avoid v0. `return 3.1415927f - t < 0.0017453294f;` gives c.lt.s / bc1t (94.4%).
   Found in miniature (scratch_temps/m07.c, m08.c, not published: 27 spellings of the block).
   Checked against src/ModelSugo6.c (commit ca291a2, INCLUDE_ASM line) with a snapshot of
   include/ and again with the live include/:
     tools/dk.sh python3 tools/mwcc_try.py src/ModelSugo6.c --variants staging/fixes/ModelSugo6__func_002E64B0.c
     -> fix  MATCH  0 bad  comp 36  100.0%
   Apply: tools/dk.sh python3 tools/apply_variant.py src/ModelSugo6.c staging/fixes/ModelSugo6__func_002E64B0.c fix --func-only
   then delete this file, nonmatching/ModelSugo6/func_002E64B0.c and the comment above the
   INCLUDE_ASM line. It uses fabsf_m, already defined above it in src/ModelSugo6.c; no new data.
   Linkage: its only callers are func_002E6690 and func_002E6990 of the same unit, and
   src/ModelSugo6.c says func_002E6690 is BLOCKED until 0x2E64B0 is a static C function above
   it (it keeps f3 across the call) - so make it `static int func_002E64B0(f32 a)` if the unit
   has no prototype that says otherwise (check the prototype list) and re-check 0x2E6690.
   The `static int` form was checked too: also MATCH (0 bad, 100.0%). */
//@ func_002E64B0 0x2E64B0
//== fix
int func_002E64B0(f32 a) {
    f32 t;
    if (!(0.0017453294f <= fabsf_m(a))) {
        return 1;
    }
    t = fabsf_m(a);
    if (!(0.0017453294f <= fabsf_m(1.5707964f - t))) {
        return 1;
    }
    t = fabsf_m(a);
    return 0.0017453294f > 3.1415927f - t;
}
