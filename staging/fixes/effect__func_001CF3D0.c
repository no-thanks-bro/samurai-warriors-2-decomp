/* Fix file, batch 138 (study: optimizer pragmas and const tables over the parked functions).
   func_001CF3D0 (0x1cf3d0, effect) -- MATCH. Parked attempt: nonmatching/effect/func_001CF3D0.c (fragment form, best `fragment`), plain 86.8% (9 bad).
   Both pragmas give the original's layout: the k == 3 arm falls into the shared `return 1` (no `b +1; nop` default block) and the compare constants stay in v0 (the parked residual).
   Versions: `fix` = #pragma opt_rebuildconditionals off; `deadcode` = #pragma opt_dead_code off; `plain` = the parked best unchanged.
   Each pragma version is the function between `#pragma push` / `#pragma <name> <value>` /
   `#pragma pop` (the setting only for this function).
   Check (against the unit, in place of its INCLUDE_ASM line):
     tools/dk.sh python3 tools/mwcc_try.py src/effect.c --variants staging/fixes/effect__func_001CF3D0.c
     -> fix      MATCH    0 bad  comp  66  100.0%
     -> deadcode MATCH    0 bad  comp  66  100.0%
     -> plain    diff     9 bad  comp  68   86.8%
   Apply: tools/dk.sh python3 tools/apply_variant.py src/effect.c staging/fixes/effect__func_001CF3D0.c fix
   (keep a comment line above it saying the pragma is what matched it), delete this file and
   the parked file, check with --data. */
//@ func_001CF3D0 0x1cf3d0
//== fix
#pragma push
#pragma opt_rebuildconditionals off
int func_001CF3D0(int k, Vec *x) {
    if (k >= 6) {
        return 1;
    }
    if (k == 0) {
        return func_001CD8E0(x, D_0039C080, D_0039C084, D_0039C088);
    } else if (k == 5) {
        return func_001CD8E0(x, D_0039C0BC, D_0039C0C0, D_0039C0C4);
    } else if (k == 1) {
        return func_001CD8E0(x, D_0039C08C, D_0039C090, D_0039C094);
    } else if (k == 4) {
        return func_001CD8E0(x, D_0039C0B0, D_0039C0B4, D_0039C0B8);
    } else if (k == 2) {
        return func_001CD8E0(x, D_0039C098, D_0039C09C, D_0039C0A0);
    } else if (k == 3) {
        return func_001CD8E0(x, D_0039C0A4, D_0039C0A8, D_0039C0AC);
    }
    return 1;
}
#pragma pop

//== deadcode
#pragma push
#pragma opt_dead_code off
int func_001CF3D0(int k, Vec *x) {
    if (k >= 6) {
        return 1;
    }
    if (k == 0) {
        return func_001CD8E0(x, D_0039C080, D_0039C084, D_0039C088);
    } else if (k == 5) {
        return func_001CD8E0(x, D_0039C0BC, D_0039C0C0, D_0039C0C4);
    } else if (k == 1) {
        return func_001CD8E0(x, D_0039C08C, D_0039C090, D_0039C094);
    } else if (k == 4) {
        return func_001CD8E0(x, D_0039C0B0, D_0039C0B4, D_0039C0B8);
    } else if (k == 2) {
        return func_001CD8E0(x, D_0039C098, D_0039C09C, D_0039C0A0);
    } else if (k == 3) {
        return func_001CD8E0(x, D_0039C0A4, D_0039C0A8, D_0039C0AC);
    }
    return 1;
}
#pragma pop

//== plain
int func_001CF3D0(int k, Vec *x) {
    if (k >= 6) {
        return 1;
    }
    if (k == 0) {
        return func_001CD8E0(x, D_0039C080, D_0039C084, D_0039C088);
    } else if (k == 5) {
        return func_001CD8E0(x, D_0039C0BC, D_0039C0C0, D_0039C0C4);
    } else if (k == 1) {
        return func_001CD8E0(x, D_0039C08C, D_0039C090, D_0039C094);
    } else if (k == 4) {
        return func_001CD8E0(x, D_0039C0B0, D_0039C0B4, D_0039C0B8);
    } else if (k == 2) {
        return func_001CD8E0(x, D_0039C098, D_0039C09C, D_0039C0A0);
    } else if (k == 3) {
        return func_001CD8E0(x, D_0039C0A4, D_0039C0A8, D_0039C0AC);
    }
    return 1;
}
