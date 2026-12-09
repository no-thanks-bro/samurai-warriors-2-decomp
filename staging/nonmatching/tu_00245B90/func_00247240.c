/* func_00247240 (0x247240, 0x2B0, tu_00245B90) - PARKED, batch 162. 95.9% (7 bad, 168 / 170);
 * the pragma sweep changes nothing.
 * Check: tools/dk.sh python3 tools/mwcc_try.py staging/tu_00245B90.c --variants staging/nonmatching/tu_00245B90/func_00247240.c
 * Command 6: a group's leader tells which side reached it (lines 0xA..0xF of D_004C7870's file
 * by side and a[1]), the speaker's name into the message, its position (or -1, -1 when f84 bit
 * 15 is set) into w->f138 / f13C, then func_0030B0B0 and func_0023BAE0(p, 0, 3).
 * Exact: everything but the two early exits. The original keeps the unit check's `return` as
 * `bnez ok, L; nop; b epilogue; ld ra` (two more instructions) and the switch's default as
 * `b epilogue; nop` (no delay-slot fill); here the return becomes `beqz ok, epilogue` and the
 * default `b; ld ra`. The default looks like a jump to a label (goto / break), not a return.
 * What it took: `r = T245_INFO(u)` before `side = u->f79` (r in s1, side in s0; 90.6% -> 95.9%).
 * Tried without a change (9 runs): `ok` locals (int, T245Bool, == 0, == T245_FALSE), if / else
 * return, do { break; } while (0), flat early returns, goto out at the end (34 bad with the old
 * statement order; not retried with the new one - try it first), the u64 point copy, every
 * order of the r / side / k declarations. */
//@ func_00247240 0x247240
//== best
void func_00247240(u8 *p, T245Msg *w, u8 *buf, u16 *a) {
    T245XZ pt;
    T245XZ q;
    u8 name[0x100];
    u8 fmt[0x100];
    Rec6C *g = &D_004E5BE0.grp[a[0]];
    Unit88 *u;
    T245Info *r;
    u32 side;
    int k;
    u16 n0;
    u16 n1;
    if (g->flags & 1) {
        u = g->u[0];
        if (u != NULL) {
            if (!t245_unit_ok(u)) {
                return;
            }
            r = T245_INFO(u);
            side = u->f79;
            switch (side) {
            case 0:
                k = a[1] ? 0xA : 0xD;
                break;
            case 1:
                k = a[1] ? 0xB : 0xE;
                break;
            case 2:
                k = a[1] ? 0xC : 0xF;
                break;
            default:
                return;
            }
            func_0023BC70(w, fmt, t245_msg(D_004C7870[0], k));
            n0 = r->f0;
            n1 = r->f2;
            func_0019D020(name, n0, n1);
            func_00120820(buf, (char *)fmt, name);
            pt = *T245_POS(u);
            w->f11C = r->f6;
            if (a[1]) {
                w->f128 = 3;
                w->f120 = 1;
            } else {
                w->f128 = 4;
                w->f120 = 3;
            }
            w->f12C = n0;
            w->f12E = n1;
            w->f130 = side;
            if (u->f84 & 0x8000) {
                pt.x = -1.0f;
                pt.z = -1.0f;
                *(u64 *)&q = *(u64 *)&pt;
            } else {
                func_001F8580(&pt, &q.x, &q.z);
            }
            w->f138 = q.x;
            w->f13C = q.z;
            w->f14C = 3;
            func_0030B0B0(&pt, buf);
            func_0023BAE0(p, 0, 3);
        }
    }
}
