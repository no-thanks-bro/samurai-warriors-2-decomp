/* What it is: resets the effect system: the 15 draw groups (no nodes, tails on their own list heads) and the global words.
 *
 * func_001C6870 (0x1C6870, 0x240, effect) - MATCH (142/142), study 330 Part H. Was 42.3%.
 *  - the loop is unrolled by five in the source: the compiler's own unrolling folds the four later records to +0x350, +0x6A0 ...;
 *    here each record has its own `i + k`, `mult`, `sll`;
 *  - the counter has an enum type (no strength reduction) and goes into an inline with a u32 parameter (int or enum parameter: the
 *    index is folded, 31.0%);
 *  - a do-while: a `for` keeps the start test (96.6%).
 * No edit outside the function (type, enum and inline go in with it), no data range, stays global (its callers func_001CE200,
 * func_001CE350 and func_001CE460 are in the unit: a static candidate, not tried).
 */
/* FxGrp's real layout: the three list heads are nodes of their own, the tails point at them */
typedef struct { FxN1 n1; FxN2 n2; FxLists n3; FxN1 *t1; FxN2 *t2; FxLists *t3; u8 pad34C[4]; } FxGrpV;
typedef enum { FXG_0 } FxGi;
/* empties draw group k */
static inline void fx_grp_init(u32 k) {
    FxGrpV *g = &((FxGrpV *)D_0057EA50)[k];
    D_0057EA10[k] = 0;
    g->n1.next = NULL;
    g->n2.next = NULL;
    g->n3.next = NULL;
    g->n1.prev = NULL;
    g->n2.prev = NULL;
    g->n3.prev = NULL;
    g->t1 = &g->n1;
    g->t2 = &g->n2;
    g->t3 = &g->n3;
}
//@ func_001C6870 0x1c6870
//== fix
void func_001C6870(void) {
    FxGi i;
    func_001D2C50(&D_00364B20, D_00364B70);
    i = 0;
    do {
        fx_grp_init(i);
        fx_grp_init(i + 1);
        fx_grp_init(i + 2);
        fx_grp_init(i + 3);
        fx_grp_init(i + 4);
        i += 5;
    } while (i < 15u);
    func_001D1740();
    func_001FA1A0();
    if (D_0039C4C0 != NULL) {
        func_001CF860();
    }
    D_0039C564 = 0;
    SPR(int, 0xD60) = 0;
    SPR(int, 0xD64) = 0;
    SPR(int, 0xD68) = 0;
    SPR(f32, 0xD6C) = 1.0f;
    D_00524CC0[0] = NULL;
    D_00524CC0[1] = NULL;
    D_00524CC0[2] = NULL;
    D_00524CC0[3] = NULL;
    D_00524CC0[4] = NULL;
    D_0057E0A0[0][0] = 0;
    D_0057E0A0[0][1] = 0;
    D_0057E0A0[1][0] = 0;
    D_0057E0A0[1][1] = 0;
    func_00217F50();
    D_0039C524 = 0.0f;
    func_00102380(func_001CFB80);
}
