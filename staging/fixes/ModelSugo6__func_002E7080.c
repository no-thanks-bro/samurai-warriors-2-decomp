/* func_002E7080 (0x2E7080, 0x4C) -- FIX, batch 76 (scheduling study): MATCH.
   Replaces nonmatching/ModelSugo6/func_002E7080.c (batch 41 / 46, 89.5%: "FPU colouring / load
   order of the two table floats"). The original loads x first (into f1), then z (f0), and stores
   in plain field order x, 0, z, 0. Fix: x read through a volatile pointer (pins its load as the
   first one; docs/notes/batch76.md, "Pinning a chain with a volatile read"), z plain, the table
   sized (`[7]`: an incomplete array lets the first store move above the z load), stores in field
   order x, y, z, w. Both loads volatile share one address computation (16 insns) - only ONE
   volatile read.
   Checked against: src/ModelSugo6.c as of commit 25ae211 (its INCLUDE_ASM line for 0x2E7080):
     tools/dk.sh python3 tools/mwcc_try.py src/ModelSugo6.c --variants staging/fixes/ModelSugo6__func_002E7080.c
     ->  fix   MATCH    0 bad  comp  19  100.0%
   Found with: scratch_sched/t_2e7080.c (gen_variants H=* L=* S=*, 12 versions, 1 run). */
extern SgXZ D_0036D7F8[7];
//@ func_002E7080 0x2E7080
//== fix
void func_002E7080(int i, int k) {
    SgObjA *p = D_005C5C30.a[i];
    f32 x = *(volatile f32 *)&D_0036D7F8[k].x;
    f32 z = D_0036D7F8[k].z;
    p->f1C0.x = x;
    p->f1C0.y = 0.0f;
    p->f1C0.z = z;
    p->f1C0.w = 0.0f;
}
