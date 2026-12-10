/* func_0025ED70 (0x25ED70, 0x240, tu_0025CDA0) - PARKED, batch 176. 58.0% (93 bad, 143 / 117).
 * Check: tools/dk.sh python3 tools/mwcc_try.py staging/tu_0025CDA0.c --variants staging/nonmatching/tu_0025CDA0/func_0025ED70.c
 * Mode 2 start. Exact: the head (first save, s->tend / s->f20, the two func_00179EC0 calls)
 * and the tail - the two func_00217AE0 calls are written out with the index read back from
 * s->f04 right after storing it (store-to-load forwarding gives the original's `daddu v1,
 * zero, zero; sll` for 0 and `daddiu a1, zero, 0x10` / `daddiu v1, zero, 4` for 1). Open: the
 * second save of cameras 0 and 1 is a 2-trip loop that the original UNROLLS (copy 0 folded
 * into %lo, copy 1 through base registers $a3 = &D_004C4370, $a2 = &D_005BDC40 - the
 * 0x1E3230 block-local-pointer shape), but MWCC keeps every spelling of it rolled here: the
 * loop unrolls with 1 or 4 float copies in the body, not with all 8 (int / u32 / u8 / s16
 * counters, for / do, block-local pointers in both orders, direct indexing, separate
 * counters, the pragma sweep). Written straight, the addresses are CSE'd into s-registers
 * across the calls (19-23%). Next idea: a body that MWCC counts as smaller (a struct copy of
 * part of the key?) or a 0x1E3230-style loop elsewhere in the code base with 8 float copies. */
//@ func_0025ED70 0x25ed70
//== two_ck
void func_0025ED70(T25CScene *s) {
    int i;
    func_0025DE90(s);
    func_0034B2C0();
    t25c_save(&D_005BDC20[0], &T25C_CAM[0]);
    s->tend = 500.0f;
    s->f20 = 8;
    func_00179EC0((MmCam *)func_0025CDA0(0));
    func_00179EC0((MmCam *)func_0025CDA0(1));
    for (i = 0; i < 2; i++) {
        T25CCam *c = &T25C_CAM[i];
        T25CKey *k = &D_005BDC20[i];
        t25c_save(k, c);
    }
    s->f34 = s->p28->f50.y;
    s->f38 = s->p2C->f50.y;
    s->f3C = 0;
    s->f40 = 0;
    s->f04 = 0;
    func_00217AE0(&s->e[0], &D_0036C750[s->f04], D_0036C790[s->f04]);
    s->f04 = 1;
    func_00217AE0(&s->e[1], &D_0036C750[s->f04], D_0036C790[s->f04]);
    D_0039C564 = 1;
}
