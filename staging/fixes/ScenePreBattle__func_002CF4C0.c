/* Fix file, batch 138 (study: optimizer pragmas and const tables over the parked functions).
   func_002CF4C0 (0x2cf4c0, ScenePreBattle) -- NOT A MATCH. Parked attempt: nonmatching/ScenePreBattle/func_002CF4C0.c (variants form, best `best`), plain 66.8% (88 bad).
   opt_lifetimes off 78.0%, opt_dead_assignments off 75.9% (also opt_loop_invariants off 70.7%, opt_unroll_loops off 69.8%); a second pragma on top of opt_lifetimes off changes nothing.
   Versions: `fix` = #pragma opt_lifetimes off; `dead` = #pragma opt_dead_assignments off; `plain` = the parked best unchanged.
   Each pragma version is the function between `#pragma push` / `#pragma <name> <value>` /
   `#pragma pop` (the setting only for this function).
   Check (against the unit, in place of its INCLUDE_ASM line):
     tools/dk.sh python3 tools/mwcc_try.py src/ScenePreBattle.c --variants staging/fixes/ScenePreBattle__func_002CF4C0.c
     -> fix   diff    61 bad  comp 232   78.0%
     -> dead  diff    65 bad  comp 232   75.9%
     -> plain diff    88 bad  comp 232   66.8%
   Apply (NOT A MATCH): make `fix` the parked file's `//== best` (or the standalone file's
   definition) with its new score, keep the old best as another version; delete this file. */
#define PB_ADD(list, cnt, u)                                                            \
    {                                                                                   \
        u8 n = cnt;                                                                     \
        u32 j;                                                                          \
        for (j = 0; j < n; j++) {                                                       \
            if (list[j] == u) {                                                         \
                break;                                                                  \
            }                                                                           \
        }                                                                               \
        if (j == n) {                                                                   \
            list[n] = u;                                                                \
            cnt++;                                                                      \
        }                                                                               \
    }
#define PB_UNIT(g, i) (func_0018BC80(g, i, &idx, &v), (PbUnit *)&D_004E5BE0.unit[idx])
//@ func_002CF4C0 0x2cf4c0
//== fix
#pragma push
#pragma opt_lifetimes off
void func_002CF4C0(PbSide *s)
{
    u32 k;
    u32 i;
    u8 n0;
    u8 n1;
    int idx;
    QVec v;
    PbGrp *const g0 = D_004C91F0;
    PbGrp *const g1 = g0 + 1;
    s->f1B0 = g0->msg;
    s->f1B4 = g1->msg;
    n0 = g0->n;
    n1 = g1->n;
    for (k = 0; k < 6; k++) {
        s->f180[k] = 0;
        s->f198[k] = 0;
    }
    s->n1B8 = 0;
    for (i = 0; i < n0; i++) {
        PbUnit *u = PB_UNIT(g0, i);
        if (u != NULL && u->f79 == 0) {
            PB_ADD(s->f180, s->n1B8, u)
        }
    }
    for (i = 0; i < n1; i++) {
        PbUnit *u = PB_UNIT(g1, i);
        if (u != NULL && u->f79 == 0) {
            PB_ADD(s->f180, s->n1B8, u)
        }
    }
    s->n1B9 = 0;
    for (i = 1; i < 3; i++) {
        for (k = 0; k < n0; k++) {
            PbUnit *u = PB_UNIT(g0, k);
            if (u != NULL && i == u->f79) {
                PB_ADD(s->f198, s->n1B9, u)
            }
        }
        for (k = 0; k < n1; k++) {
            PbUnit *u = PB_UNIT(g1, k);
            if (u != NULL && i == u->f79) {
                PB_ADD(s->f198, s->n1B9, u)
            }
        }
    }
}
#pragma pop

//== dead
#pragma push
#pragma opt_dead_assignments off
void func_002CF4C0(PbSide *s)
{
    u32 k;
    u32 i;
    u8 n0;
    u8 n1;
    int idx;
    QVec v;
    PbGrp *const g0 = D_004C91F0;
    PbGrp *const g1 = g0 + 1;
    s->f1B0 = g0->msg;
    s->f1B4 = g1->msg;
    n0 = g0->n;
    n1 = g1->n;
    for (k = 0; k < 6; k++) {
        s->f180[k] = 0;
        s->f198[k] = 0;
    }
    s->n1B8 = 0;
    for (i = 0; i < n0; i++) {
        PbUnit *u = PB_UNIT(g0, i);
        if (u != NULL && u->f79 == 0) {
            PB_ADD(s->f180, s->n1B8, u)
        }
    }
    for (i = 0; i < n1; i++) {
        PbUnit *u = PB_UNIT(g1, i);
        if (u != NULL && u->f79 == 0) {
            PB_ADD(s->f180, s->n1B8, u)
        }
    }
    s->n1B9 = 0;
    for (i = 1; i < 3; i++) {
        for (k = 0; k < n0; k++) {
            PbUnit *u = PB_UNIT(g0, k);
            if (u != NULL && i == u->f79) {
                PB_ADD(s->f198, s->n1B9, u)
            }
        }
        for (k = 0; k < n1; k++) {
            PbUnit *u = PB_UNIT(g1, k);
            if (u != NULL && i == u->f79) {
                PB_ADD(s->f198, s->n1B9, u)
            }
        }
    }
}
#pragma pop

//== plain
void func_002CF4C0(PbSide *s)
{
    u32 k;
    u32 i;
    u8 n0;
    u8 n1;
    int idx;
    QVec v;
    PbGrp *const g0 = D_004C91F0;
    PbGrp *const g1 = g0 + 1;
    s->f1B0 = g0->msg;
    s->f1B4 = g1->msg;
    n0 = g0->n;
    n1 = g1->n;
    for (k = 0; k < 6; k++) {
        s->f180[k] = 0;
        s->f198[k] = 0;
    }
    s->n1B8 = 0;
    for (i = 0; i < n0; i++) {
        PbUnit *u = PB_UNIT(g0, i);
        if (u != NULL && u->f79 == 0) {
            PB_ADD(s->f180, s->n1B8, u)
        }
    }
    for (i = 0; i < n1; i++) {
        PbUnit *u = PB_UNIT(g1, i);
        if (u != NULL && u->f79 == 0) {
            PB_ADD(s->f180, s->n1B8, u)
        }
    }
    s->n1B9 = 0;
    for (i = 1; i < 3; i++) {
        for (k = 0; k < n0; k++) {
            PbUnit *u = PB_UNIT(g0, k);
            if (u != NULL && i == u->f79) {
                PB_ADD(s->f198, s->n1B9, u)
            }
        }
        for (k = 0; k < n1; k++) {
            PbUnit *u = PB_UNIT(g1, k);
            if (u != NULL && i == u->f79) {
                PB_ADD(s->f198, s->n1B9, u)
            }
        }
    }
}
