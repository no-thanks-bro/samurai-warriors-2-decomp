/* FIX for func_002BA400 (ObjAction.c) - reread study, 2026-11-28 (docs/notes/reread_study.md).
 * Re-run (harness stand-in symbol, unchanged unit and headers):
 *   tools/dk.sh python3 tools/mwcc_try.py src/ObjAction.c --variants staging/fixes/ObjAction__func_002BA400.c --short
 * Score: MATCH (0 bad, 141/141). Was 83.0% (28 bad, parked nonmatching/ObjAction/func_002BA400.c).
 * Three changes on top of the batch-39 parked body (pragmas, ActEnt *e):
 *  1. the 0x54/0x55 override reads the mode word as a MEMBER of the GameState block
 *     (D_004DEAB0 + 0x4310), not as D_004E2DC0[0] (which stg_cur() uses): two symbols -> the
 *     original's fresh lui/lw after the inline. A cast view ((T *)&D_004DEAB0)->mode re-reads
 *     too but, with opt_propagation off, keeps the address in a register (lui/addiu, lw 0(v1):
 *     85-88%); it has to be a member of the declared struct.
 *  2. `if (e->type == type)` (operand order of the bne s1, v1).
 *  3. `u8 *bb = (u8 *)&D_004C7844[0][idx]; ... (bb + a1)[8]` (addu s5 first, +8 in the lbu).
 * TO APPLY for real: in include/types.h split GameState's `u8 pad2184[0x4318 - 0x2184];` into
 *     u8 pad2184[0x4310 - 0x2184];
 *     int f4310;                      (0x4310 game mode word = D_004E2DC0)
 *     u8 pad4314[0x4318 - 0x4314];
 * (layout unchanged), then replace the INCLUDE_ASM line of func_002BA400 in src/ObjAction.c with
 * the `fix` text below with `D_004DEAB0y.mode` written as `D_004DEAB0.f4310` (drop the
 * stand-in typedef / extern). Verified that way on a copy of the whole unit with a copy of
 * types.h carrying that member: see docs/notes/reread_study.md.
 */
typedef struct { u8 pad[0x4310]; int mode; } GsMode4310;
extern GsMode4310 D_004DEAB0y;   /* harness stand-in for the GameState member f4310 */
//@ func_002BA400 0x2BA400
//== fix
#pragma push
#pragma opt_propagation off
#pragma opt_strength_reduction off

void func_002BA400(int a0, int a1)
{
    static const u8 D_0038DDB0[16] = { 0x11 };
    u8 type;
    const ActType *t;
    u32 j;
    int idx;
    int r;
    int sel;
    int k;

    if (a0 >= 0 && a0 <= 0) {
        D_0039C720[a0] = a1;
    } else if (a0 > 0 && a0 < 2) {
        type = D_0038DDB0[a0 - 1];
        t = &D_0038DDC0[type];
        if (t->f28) {
            for (j = 1; j < D_0039C740; j++) {
                ActEnt *e = &D_0039C71C[j];
                if (e->type == type) {
                    t->f28(j, &e->f2, (u8)a1);
                }
            }
        }
    }
    if (a0 == 1) {
        if (a1 < 3) {
            idx = stg_cur();
            if (D_004DEAB0y.mode == 2) {
                idx = 0x54;
            } else if (D_004DEAB0y.mode == 3) {
                idx = 0x55;
            }
            {
                u8 *bb = (u8 *)&D_004C7844[0][idx];
                sel = func_00309B10((bb + a1)[8]);
            }
            if (sel) {
                func_002BB340(sel, 2);
            }
        } else {
            sel = 0;
        }
        for (k = 0; k < 48; k++) {
            r = func_00309B10(k);
            if (r && r != sel) {
                func_002BB340(r, 3);
            }
        }
    }
}
#pragma pop
