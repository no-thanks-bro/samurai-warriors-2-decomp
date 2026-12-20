/* Fix file (study 296 Part A): func_00354B20 (SceneLoading, 0x354B20, 0x260) MATCHES.
 * Unit: src/SceneLoading.c; function: func_00354B20 (replaces its INCLUDE_ASM line and the
 * "PARKED ..." comment above it; nonmatching/SceneLoading/func_00354B20.c goes).
 * Edits outside the function:
 *  - the inline img_u below (from the parked file) goes above the function (the unit has none);
 *  - the function brings its own jump table (switch on i, 6 cases) = the original's table at
 *    .rodata 0x39B5E0 (24 bytes): the unit's config/units.csv row needs the .rodata range
 *    0x39B5E0-0x39B610 instead of 0x39B5F8-0x39B610 (the string "SceneLoading.c" follows the
 *    table), then configure; the unit's header comment "(6 entries, stays in the asm data)" goes.
 *  - the pragma push / pop lines come with the function (they wrap it alone).
 * What made it match (94.1% -> MATCH): `#pragma opt_serializeassignments on` for this function
 * (found by the pragma sweep: 90.8% -> 96.1% with case 2 in the original's store order, the only
 * pragma that moved it), case 2 written as flags, f18 = f14 = 284, f8, end, f28, and case 4 as
 * fC, f14, f10 = fC, f18 = f14, f1C, end, f28 with `last = l` anywhere after the f14 store (one
 * //%%perm run; positions 2..7 all match). With the pragma the stores keep their source order,
 * and each constant's lui stays next to its store, as in the original's cases 2 and 4.
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/SceneLoading.c --variants staging/fixes/SceneLoading__func_00354B20.c
 */
static inline void *img_u(Load *L, u32 k) { return (u8 *)L->fileC + L->fileC[k + 1]; }
//@ func_00354B20 0x354B20
//== fix
#pragma push
#pragma opt_serializeassignments on
void func_00354B20(Load *L)
{
    int i;
    Layer *last;
    Layer *l;
    TexInfo *t;

    for (i = 0; i < 6; i++) {
        l = &L->layer[i];
        l->f8 = 128.0f;
        l->f1C = 1.0f;
        l->f20 = 1.0f;
        l->end = 60.0f;
        if (i < 5) {
            l->tim = img_u(L, i);
            func_001072C0(l->tim);
        }
        switch (i) {
        case 0:
            l->flags = 8;
            l->fC = 0.0f;
            l->f14 = 316.0f;
            l->f10 = l->fC;
            l->f18 = l->f14;
            l->end = 120.0f;
            l->f28 = 60.0f;
            break;
        case 1:
            l->flags = 0x64;
            l->fC = 0.0f;
            l->f14 = 328.0f;
            l->f10 = l->fC;
            l->f18 = l->f14;
            l->f8 = 255.0f;
            l->end = 120.0f;
            l->f28 = 60.0f;
            break;
        case 2:
            l->flags = 0x63;
            l->f18 = l->f14 = 284.0f;
            l->f8 = 255.0f;
            l->end = 105.0f;
            l->f28 = 60.0f;
            break;
        case 3:
            l->fC = 128.0f;
            l->f14 = 102.0f;
            l->f10 = l->fC;
            l->f18 = l->f14;
            l->f1C = 2.3f;
            l->f20 = 2.0f;
            l->end = 50.0f;
            break;
        case 4:
            l->fC = 296.0f;
            l->f14 = 280.0f;
            l->f10 = l->fC;
            l->f18 = l->f14;
            l->f1C = 1.2f;
            l->end = 90.0f;
            l->f28 = 60.0f;
            last = l;
            break;
        case 5:
            l->tim = L->file8;
            func_001072C0(l->tim);
            l->flags = 0x80;
            l->fC = -50.0f;
            l->end = 15.0f;
            break;
        }
    }
    t = func_001072C0(last->tim);
    l = &L->layer[2];
    l->fC = last->f10 - 64.0f;
    l->f10 = last->f10 + (t->w - 0x20);
}
#pragma pop
