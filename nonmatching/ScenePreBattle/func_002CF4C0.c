/* func_002CF4C0 (0x2CF4C0, 0x3A0) -- PARKED, batch 61: then 66.8% (88 bad, comp 232 vs orig 232).
   best 78.0% (61 bad) since batch 139: batch 138's pragma sweep - `#pragma opt_lifetimes off` around the
   function (staging/fixes/ScenePreBattle__func_002CF4C0.c, applied here); the version before it is kept as
   `nopragma`. If it matches one day, keep a comment saying the pragma matched it.
   Re-run (batch 63, promoted: against the INCLUDE_ASM line of src/ScenePreBattle.c; score
   re-measured there, unchanged):
     tools/dk.sh python3 tools/mwcc_try.py src/ScenePreBattle.c --variants nonmatching/ScenePreBattle/func_002CF4C0.c --short
   Fills the two unit lists of a PbSide from the two unit groups D_004C91F0[0] / [1]: kind 0
   (Unit f79 == 0) into f180[] / n1B8, kinds 1 and 2 into f198[] / n1B9, no duplicates.
   Structure and every instruction kind match (4 search loops, the 6x unrolled clear, the
   0xB4(s2) count load of group 1 through group 0's base register, `i == u->f79` for the
   original's `bne s3, v1`). Residual = colouring only: the original has s = s4, g0 = s2,
   g1 = s6, n0 = s1, n1 = s0 (re-masked in place, `andi s0, s0, 0xFF`), the first-part counter
   and the kind counter s3, the inner counter s5; ours s0 / s5 / s6 / s4 / s1 (masked copy in s3)
   / s2 / s1. Also the search loops 2-4 of the original swap the counter / pointer temps
   (a2 = j, a3 = pointer; loop 1 a3 / a2 as ours), so the four copies are probably not one macro
   / inline text in the original, or are inlined in a different context.
   The base pointers must be `PbGrp *const` (plain pointers are constant-propagated into
   `%lo(D_004C91F0+k)` per access: 43-50%), declared after the other locals (66.8%; declared
   first 43.5%). No declaration order of n0 / n1 / i / k / idx / v changes anything.
   Ideas left: an inline `pb_add(PbUnit **list, u8 *cnt, PbUnit *u)` for loops 2-4 only; the kind
   loop running 0..2 with the list chosen by kind; `u8` counters.
   4 runs (parked early: outside the batch's 28-function scope).
   Batch 231 (study 232's idioms, one run): the four loops' u declared at the function head
   (one shared / four typed, before k or after v): 78.0% each, no change.
 */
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
//== best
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

//== nopragma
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
