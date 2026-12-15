/* Fix file, batch 224 (harness only; study: //%%perm sweeps over s-register numbering).
   func_001F51C0 (0x1F51C0, 0x2C0, tu_001F2180) -- MATCH (was parked at 97.1%, batch 151).
   The nearest enemy unit of u that it can attack (see the parked file's header).
   What closed it (docs/notes/batch224.md, member 3):
   (1) the declarations in the order side, i, v, r - i declared BEFORE v and r (one perm run of
       the four declarations: every order with i < v < r gave 99.4%, the r / i swap gone);
   (2) the last slot (`daddu s2, zero, zero` = r = NULL after the `addiu s3` of the unit array):
       v = T1F2_UNIT as its own statement right after the position copy, the loop's init only
       `i = 0`, and r = NULL after a.z (or after m) - one run of eleven placements.
   Checked (batch 224) against a scratch copy of src/tu_001F2180.c and include/ (as on
   2026-12-15), and again against the live src/ and include/:
     tools/dk.sh python3 tools/mwcc_try.py src/tu_001F2180.c --variants staging/fixes/tu_001F2180__func_001F51C0.c
     -> fix  MATCH  0 bad  comp 175  100.0%
   Apply: `tools/apply_variant.py src/tu_001F2180.c staging/fixes/tu_001F2180__func_001F51C0.c
   fix`, delete nonmatching/tu_001F2180/func_001F51C0.c and this file, update the unit's
   "Parked:" line, `mwcc_try.py --data`, ninja. */
//@ func_001F51C0 0x1f51c0
//== fix
T1F2U *func_001F51C0(T1F2U *u) {
    UnitCell a;
    UnitCell b;
    T1F2XZ p;
    T1F2XZ q;
    u8 side = u->f79;
    u32 i;
    T1F2U *v;
    T1F2U *r;
    f32 m;
    p = *T1F2_POS(u);
    v = T1F2_UNIT;
    a.x = (s32)p.x / 5000;
    a.z = (s32)p.z / 5000;
    r = NULL;
    m = 1.5625e10f;
    for (i = 0; i < 0x184; i++, v++) {
        if (t1f2_unit_ok(v) && side != v->f79 && !(v->flags & 0x100000) && t1f2_free(v) && func_001F75A0(u, v)) {
            if (v->flags & 0x8000) {
                return v;
            }
            if (v->flags & 0x30) {
                return v;
            }
            q = *T1F2_POS(v);
            b.x = (s32)q.x / 5000;
            b.z = (s32)q.z / 5000;
            if (a.w == b.w || func_001F9BB0((u8 *)&b, u)) {
                if ((u->flags & 0x20000) == (v->flags & 0x20000)) {
                    f32 d = func_0018C890(&p, &q);
                    if (d < m) {
                        m = d;
                        r = v;
                    }
                }
            }
        }
    }
    return r;
}
