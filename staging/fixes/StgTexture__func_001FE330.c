/* Fix file, batch 138 (study: optimizer pragmas and const tables over the parked functions).
   func_001FE330 (0x1fe330, StgTexture) -- MATCH. Parked attempt: nonmatching/StgTexture/func_001FE330.c
   (standalone form), 95.2% (7 bad: the FPR colouring of the first func_001946E0 call's min.s
   results and the 249.0001f constant).
   `#pragma opt_dead_assignments off` around the function gives the original's f2 / f1 / f0
   (the version `optimizecontrolflow`, `#pragma opt_optimizecontrolflow off`, matches too).
   Written for the unit: the head adds what src/StgTexture.c does not have yet (the prototype of
   Stage.c's func_001946E0 and the min.s inline st_min of the parked file; StVec, StBox and
   func_00196DB0 are in the unit already). `plain` = the parked text unchanged.
   Check (against the unit, in place of its INCLUDE_ASM line):
     tools/dk.sh python3 tools/mwcc_try.py src/StgTexture.c --variants staging/fixes/StgTexture__func_001FE330.c
     -> fix                 MATCH    0 bad  comp 124  100.0%
     -> optimizecontrolflow MATCH    0 bad  comp 124  100.0%
     -> plain               diff     7 bad  comp 124   95.2%
   Apply: tools/dk.sh python3 tools/apply_variant.py src/StgTexture.c staging/fixes/StgTexture__func_001FE330.c fix
   (keep a comment line above it saying the pragma is what matched it; move the prototype to the
   unit's list, or use Stage.h if it gets func_001946E0), delete this file and the parked file,
   check with --data. */
extern void func_001946E0(u8 *out, int x, int z);
static inline f32 st_min(f32 a, f32 b) {
    f32 r;
    __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
//@ func_001FE330 0x1FE330
//== fix
#pragma push
#pragma opt_dead_assignments off
void func_001FE330(Obj70 *o, u8 *out, int flag) {
    u8 k0[2];
    u8 k1[2];
    StBox b;
    StVec c;
    int x, z;
    Rec2081F0 *r = func_002081F0(o->f54);
    func_00196DB0(&b, o, (u8 *)r + 0x10);
    vu0InterVector((u8 *)o + 0x40, &b.a, &b.b, 0.5f);
    vu0ScaleVector(&b.a, &b.a, 0.02f / 10.0f);
    vu0ScaleVector(&b.b, &b.b, 0.02f / 10.0f);
    vu0GrowBoxXZ(&b, &b, flag ? 0.5f : -0.0001f);
    vu0InterVector(&c, &b.a, &b.b, 0.5f);
    x = st_min(b.a.x, 249.0001f);
    z = st_min(b.a.z, 249.0001f);
    func_001946E0(k0, x, z);
    func_001946E0(k1, (int)st_min(b.b.x, 249.0001f), (int)st_min(b.b.z, 249.0001f));
    func_001946E0(out, (int)st_min(c.x, 249.0001f), (int)st_min(c.z, 249.0001f));
    o->f6C = k0[0];
    o->f6D = k0[1];
    o->f6E = k1[0];
    o->f6F = k1[1];
}
#pragma pop
//== optimizecontrolflow
#pragma push
#pragma opt_optimizecontrolflow off
void func_001FE330(Obj70 *o, u8 *out, int flag) {
    u8 k0[2];
    u8 k1[2];
    StBox b;
    StVec c;
    int x, z;
    Rec2081F0 *r = func_002081F0(o->f54);
    func_00196DB0(&b, o, (u8 *)r + 0x10);
    vu0InterVector((u8 *)o + 0x40, &b.a, &b.b, 0.5f);
    vu0ScaleVector(&b.a, &b.a, 0.02f / 10.0f);
    vu0ScaleVector(&b.b, &b.b, 0.02f / 10.0f);
    vu0GrowBoxXZ(&b, &b, flag ? 0.5f : -0.0001f);
    vu0InterVector(&c, &b.a, &b.b, 0.5f);
    x = st_min(b.a.x, 249.0001f);
    z = st_min(b.a.z, 249.0001f);
    func_001946E0(k0, x, z);
    func_001946E0(k1, (int)st_min(b.b.x, 249.0001f), (int)st_min(b.b.z, 249.0001f));
    func_001946E0(out, (int)st_min(c.x, 249.0001f), (int)st_min(c.z, 249.0001f));
    o->f6C = k0[0];
    o->f6D = k0[1];
    o->f6E = k1[0];
    o->f6F = k1[1];
}
#pragma pop
//== plain
void func_001FE330(Obj70 *o, u8 *out, int flag) {
    u8 k0[2];
    u8 k1[2];
    StBox b;
    StVec c;
    int x, z;
    Rec2081F0 *r = func_002081F0(o->f54);
    func_00196DB0(&b, o, (u8 *)r + 0x10);
    vu0InterVector((u8 *)o + 0x40, &b.a, &b.b, 0.5f);
    vu0ScaleVector(&b.a, &b.a, 0.02f / 10.0f);
    vu0ScaleVector(&b.b, &b.b, 0.02f / 10.0f);
    vu0GrowBoxXZ(&b, &b, flag ? 0.5f : -0.0001f);
    vu0InterVector(&c, &b.a, &b.b, 0.5f);
    x = st_min(b.a.x, 249.0001f);
    z = st_min(b.a.z, 249.0001f);
    func_001946E0(k0, x, z);
    func_001946E0(k1, (int)st_min(b.b.x, 249.0001f), (int)st_min(b.b.z, 249.0001f));
    func_001946E0(out, (int)st_min(c.x, 249.0001f), (int)st_min(c.z, 249.0001f));
    o->f6C = k0[0];
    o->f6D = k0[1];
    o->f6E = k1[0];
    o->f6F = k1[1];
}
