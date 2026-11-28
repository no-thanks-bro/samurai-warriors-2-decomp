/* func_002E9140 - fix for the real unit src/ModelSugo6.c (select study, docs/notes/select_study.md).
 * Re-run (harness only; --variants does not check data):
 *   tools/dk.sh python3 tools/mwcc_try.py src/ModelSugo6.c --variants staging/fixes/ModelSugo6__func_002E9140.c --short
 * Score: MATCH, 0 bad, orig 130 / comp 130, 100.0% (was 96.2%, 5 bad: the square-count select's
 * two padding nops). Whole-unit check with the change applied to a copy of the unit:
 * all functions that matched before still match, --data clean (see select_study.md).
 *
 * What to change in src/ModelSugo6.c (no pragma for this function):
 *   1. Above the function, at file scope: the enum typedef and the inline helper below
 *      (everything between this comment and the `//@` line).
 *   2. Replace `INCLUDE_ASM("asm/nonmatchings/ModelSugo6", func_002E9140);` by the `//@` line
 *      and the function body below.
 *   3. Delete nonmatching/ModelSugo6/func_002E9140.c (superseded).
 * Why: an enum-typed target variable stops MWCC from rebuilding the if/else into a conditional
 * expression, so the count select stays as branches with 8-aligned labels (`b J; li 0x50; nop;
 * L: li 0x39; nop; J:`), while the colour selects keep the default (rebuilt) shape. The enum's
 * values are only names for 0x39 / 0x50 (D_005C127F == 1: the small board, 0x50 squares).
 * The same result comes from `(D_005C127F[0] == 1 ? (n = SG_SQ_SMALL) : (n = SG_SQ_LARGE)),
 * n > i` as the loop test with an `SgSqCount n;` local (also MATCH). */
typedef enum { SG_SQ_LARGE = 0x39, SG_SQ_SMALL = 0x50 } SgSqCount;
static inline int sg_sq_count(void) {
    SgSqCount n;
    if (D_005C127F[0] == 1) {
        n = SG_SQ_SMALL;
    } else {
        n = SG_SQ_LARGE;
    }
    return n;
}
//@ func_002E9140 0x2E9140
//== enum_inline
void func_002E9140(int load) {
    SgBlk *const b = &D_005C5C30;
    int t0;
    int t1;
    int next;
    int vram;
    int i, j;
    int k, c;
    if (load) {
        SgTex *t = b->tex;
        SgTexEnt *e = (SgTexEnt *)(t + 1);
        vram = 0x1820;
        for (i = 0; i < 21; i++) {
            func_00107790((u8 *)t + t->f8 * e[D_0038EFF0[i][1]].f0, vram, 0x4000, &next, 0);
            vram = next;
        }
    }
    b->texk = 0x27;
    b->texc = 0xFF;
    for (i = 0; i < 4; i++) {
        func_002E7BC0(i);
    }
    for (i = 0; i < 2; i++) {
        func_002E6370(i, 1);
    }
    for (i = 0; sg_sq_count() > i; i++) {
        func_002E72F0(i, &t0, &t1);
        k = D_005BE140[0x2F0A + i * 6];
        if (k >= 4) c = 4; else c = D_005BE140[0x2E73 + k * 0x30];
        func_002E7580(i, t0, t1, c);
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            if (i >= 4) c = 4; else c = D_005BE140[0x2E73 + i * 0x30];
            func_002E8050(i, j, 3, c);
        }
    }
    func_002E8420(0, 4);
    func_002E87D0(2, 4);
}
