/* func_002CF4C0 (0x2CF4C0, 0x3A0) -- MATCH against src/ScenePreBattle.c (batch 324 Part F; was 78.0%, with a pragma).
   What it is: fills the two unit lists of a PbSide from the two unit groups: kind 0 into f180, kinds 1 and 2 into f198, no unit twice.
   What made it match: one search counter j of the function for all four loops, one counter i for the clear and
   the four group loops, the kind in its own k; no pragma.
   Outside the function: nothing; it stays global (StatePreBattle, tu_0023C8C0). */
/* unit i of group g */
#define PB_UNIT(g, i) (func_0018BC80(g, i, &idx, &v), (PbUnit *)&D_004E5BE0.unit[idx])
/* u at the end of the list (cnt entries) unless it is in it; j = the function's search counter */
#define PB_ADD(list, cnt, u)                                                            \
    {                                                                                   \
        u8 n = cnt;                                                                     \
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
//@ func_002CF4C0 0x2cf4c0
//== fix
void func_002CF4C0(PbSide *s)
{
    u32 i;
    u32 j;
    u32 k;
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
    for (i = 0; i < 6; i++) {
        s->f180[i] = 0;
        s->f198[i] = 0;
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
    for (k = 1; k < 3; k++) {
        for (i = 0; i < n0; i++) {
            PbUnit *u = PB_UNIT(g0, i);
            if (u != NULL && k == u->f79) {
                PB_ADD(s->f198, s->n1B9, u)
            }
        }
        for (i = 0; i < n1; i++) {
            PbUnit *u = PB_UNIT(g1, i);
            if (u != NULL && k == u->f79) {
                PB_ADD(s->f198, s->n1B9, u)
            }
        }
    }
}
