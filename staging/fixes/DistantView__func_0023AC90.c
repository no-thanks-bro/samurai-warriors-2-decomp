/* FIX for func_0023AC90 (DistantView.c) - reread study, 2026-11-28 (docs/notes/reread_study.md).
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py src/DistantView.c --variants staging/fixes/DistantView__func_0023AC90.c --short
 * Score: MATCH (0 bad, 74/74 insns; whole unit with this substituted: every tagged function
 * MATCH, --data clean). Was 91.9% (parked nonmatching/DistantView/func_0023AC90.c).
 * Cause of the re-read: the game-mode word is reached through two different SYMBOLS. stg_cur()
 * (types.h) reads D_004E2DC0; this function's own tests read it through the GameState block
 * D_004DEAB0 + 0x4310. MWCC CSEs a global load only when symbol + offset are equal, so the
 * second symbol gives the fresh lui/lw after the inline (nothing in between kills anything).
 * The read after the call is a plain reload (calls kill all globals); it may use either form.
 * To apply: replace the INCLUDE_ASM line of func_0023AC90 in src/DistantView.c with the prefix
 * below (typedef + macro) and the function. No shared declaration changes; stg_cur() stays.
 * (Equivalent alternative that also matches: a unit-local copy of stg_cur() whose test reads
 * GS_MODE, with the caller reading D_004E2DC0[0] - do NOT change stg_cur() in types.h.)
 */
typedef struct { u8 pad[0x4310]; int mode; } GsMode4310;   /* D_004DEAB0 + 0x4310 = D_004E2DC0 */
#define GS_MODE (((GsMode4310 *)&D_004DEAB0)->mode)
//@ func_0023AC90 0x23AC90
//== fix
void func_0023AC90(void)
{
    int k;
    int id;
    u32 i;

    k = stg_cur();
    if (GS_MODE == 2) {
        k = 0x54;
    } else if (GS_MODE == 3) {
        k = 0x55;
    }
    {
        Info64 *r = &D_004C7844[0][k];
        id = r->f2;
    }
    if (GS_MODE == 3) {
        func_00102FD0(1);
    } else {
        func_00102FD0(0);
    }
    if (D_004E2DC0[0] != 2) {
        for (i = 0; i < 2; i++) {
            D_0039C698[i] = NULL;
            func_0023AA00(i, id);
        }
    }
    func_00102FD0(1);
}
