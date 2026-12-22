/* Command 1: an officer speaks, then a unit's name goes through a line of the shared file into a floating text at its position.
 * func_00247FA0 (0x247FA0, 0x200, tu_00245B90) - MATCH, batch 330 Part J (93.0% before).
 * What matched: the line number as a select of the two enum constants (the parked file had an if / else).
 * No edit outside the function. The unit's head comment ("Status: 24 of 25 ... parked: func_00247FA0") is stale once it is in. */
//@ func_00247FA0 0x247fa0
//== best
void func_00247FA0(u8 *p, T245Msg *w, u8 *buf, u16 *a) {
    T245XZ pt;
    T245Msg m;
    u8 name[0x100];
    u8 fmt[0x100];
    u8 text[0x100];
    T245Info *r = (T245Info *)&D_004C7850[0][a[0] + 0x24E];
    Unit88 *u;
    T245Bool k;
    if (r->chara < 0x22u) {
        if (t245_say(w, buf, r->chara, 0)) {
            u = &D_004E5BE0.unit[a[0]];
            func_00182810(T245_POS(u));
            u = &D_004E5BE0.unit[a[1]];
            pt = *T245_POS(u);
            k = u->f79 == 1 ? T245_FALSE : T245_TRUE;
            func_0023BC70(&m, fmt, t245_msg(D_004C7870[0], k));
            func_0019D020((char *)name, T245_INFO(u)->f0, T245_INFO(u)->f2);
            func_00120820(text, (char *)fmt, name);
            func_0030B0B0(&pt, text);
            t245_speaker(w, r, 1, 0);
            func_0023BAE0(p, w->f110, 1);
        }
    }
}
