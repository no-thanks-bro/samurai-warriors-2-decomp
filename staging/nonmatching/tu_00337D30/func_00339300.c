/* func_00339300 - NON-MATCHING (batch 280): best 99.5% (4 bad, orig 577 / compiled 577 insns)
 * against staging/tu_00337D30.c (a --variants file: the version below replaces the function's
 * placeholder there). The third battle set-up of tu_00329680.c's func_00329680 (event step 3,
 * called with (j, 4)): a state machine on D_005BE133 - the message, the battle result
 * D_004E2FD9 (func_0033E6E0), the money (clamped to -99999 .. 99999, the kept-back money
 * D_005C1228 at most 0xFFFF), the piece moves (func_00280520 / func_00280960); returns 1 when
 * the step reaches 10.
 * Exact: everything but four instructions - the frame, the jump table, every call and message,
 * the three money clamps, the u64 add of the kept-back money (`daddu`), the step / state stores.
 * What is not: in step 6 the clamp's join starts with the `lui` of D_005C1228 (its `sh zero`)
 * and then the money store, the original stores first and so fills the branch delay slot with
 * the store (`b; sw` against our `b; nop`). Tried: the clamp as an if / else (99.1%), the
 * D_005C1228 store after the offset vector (99.3%), D_005C1228 as a scalar (92.0%) or through
 * a pointer cast (99.5%), a volatile store (99.5%), the money through an int pointer (98.1%)
 * or a volatile int (98.8%); the full pragma sweep (none better).
 * Found on the way (step 2): the call result into a local first (`add = func_0028A7F0();
 * m = add + money;`) - written inline the record address is computed before the call (85%).
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/tu_00337D30.c --variants staging/nonmatching/tu_00337D30/func_00339300.c --short
 */
//@ func_00339300 0x339300
//== best
int func_00339300(int j, int k)
{
    char fmt[0x100];
    char buf[0x100];
    char n1[0x40];
    char n2[0x40];
    QVec o;
    int m;
    int add;
    int two = k < 4;
    switch (D_005BE133[0]) {
    case 0:
        if (func_0033E6E0(j, k)) {
            D_004E2FD9[0] = 0;
        } else if (two) {
            D_004E2FD9[0] = 1;
        } else {
            D_004E2FD9[0] = 2;
        }
        if (two) {
            func_00120C98(fmt, D_00396420[457]);
            func_00120820((u8 *)buf, fmt, func_0019D0B0(n1, T337_GAME->pl[j].kind),
                          func_0019D0B0(n2, T337_GAME->pl[k].kind));
        } else {
            func_00120C98(fmt, D_00396420[454]);
            func_00120820((u8 *)buf, fmt, func_0019D0B0(n1, T337_GAME->pl[j].kind));
        }
        func_00120C98(D_005C1610, buf);
        D_005C1815[0].b5 = 1;
        D_005BE128[0] = 0xB4;
        D_005BE133[0]++;
        break;
    case 1:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                switch (D_004E2FD9[0]) {
                case 0:
                    if (!two) {
                        func_00120C98(fmt, D_00396420[455]);
                        func_00120820((u8 *)buf, fmt, func_0028A7F0());
                    } else {
                        func_00120C98(fmt, D_00396420[459]);
                        func_00120820((u8 *)buf, fmt, func_0019D0B0(n1, T337_GAME->pl[j].kind),
                                      func_0019D0B0(n2, T337_GAME->pl[k].kind));
                        func_00289350(T337_GAME->pl[j].sq, j, 1);
                    }
                    break;
                case 1:
                    func_00120C98(fmt, D_00396420[458]);
                    {
                        int t = T337_GAME->pl[k].kind;
                        func_00120820((u8 *)buf, fmt, func_0019D0B0(n2, t), func_0019D0B0(n2, t));
                    }
                    break;
                case 2:
                    func_00120C98(buf, D_00396420[456]);
                    {
                        u64 g = (u16)func_0028A7F0();
                        g += D_005C1228[0];
                        D_005C1228[0] = T337_MIN(g, 0xFFFF);
                    }
                    break;
                }
                func_00120C98(D_005C1610, buf);
                D_005BE128[0] = 0xB4;
                D_005BE133[0]++;
            }
        }
        break;
    case 2:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005C1815[0].b5 = 0;
                if (two && D_004E2FD9[0] == 0) {
                    func_00289350(T337_GAME->pl[j].sq, j, 1);
                    D_005BE128[0] = 0x3C;
                    D_005BE133[0]++;
                    D_005BE12C[0] = 0;
                } else if (!two && D_004E2FD9[0] == 0) {
                    if (D_005C1228[0] > 0) {
                        add = func_0028A7F0();
                        m = add + T337_GAME->pl[j].money;
                        T337_GAME->pl[j].money = T337_CLAMP(m);
                        o.x = 0.0f;
                        o.y = -150.0f;
                        o.z = 0.0f;
                        o.w = 0.0f;
                        func_002E8010(j, 0xED, &o);
                        func_00244890(0xD, 0, 0x2CDC, 0x2CDC, 0x1000);
                        func_00120C98(fmt, D_00396420[39]);
                        func_00120820((u8 *)buf, fmt, D_005C1228[0]);
                        func_00120C98(D_005C1610, buf);
                        D_005C1815[0].b5 = 1;
                        D_005BE128[0] = 0xB4;
                        D_005BE133[0] = 6;
                    } else {
                        add = func_0028A7F0();
                        m = add + T337_GAME->pl[j].money;
                        T337_GAME->pl[j].money = T337_CLAMP(m);
                        o.x = 0.0f;
                        o.y = -150.0f;
                        o.z = 0.0f;
                        o.w = 0.0f;
                        func_002E8010(j, 0xED, &o);
                        func_00244890(0xD, 0, 0x2CDC, 0x2CDC, 0x1000);
                        D_005BE133[0] = 10;
                    }
                } else {
                    D_005BE133[0] = 10;
                }
            }
        }
        break;
    case 3:
        {
            u8 d = T337_MIN(D_005BE128[0], 1);
            D_005BE128[0] -= d;
        }
        if (D_005BE128[0] == 0) {
            D_005BE133[0]++;
        }
        break;
    case 4:
        if (func_00280520(T337_GAME->pl[j].sq, j, NULL, 0)) {
            D_005BE133[0]++;
        }
        break;
    case 5:
        if (func_00280960(T337_GAME->pl[j].sq, k, 0)) {
            D_005BE133[0] = 10;
        }
        break;
    case 6:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005C1815[0].b5 = 0;
                D_005BE133[0] = 10;
                m = D_005C1228[0] + T337_GAME->pl[j].money;
                T337_GAME->pl[j].money = T337_CLAMP(m);
                D_005C1228[0] = 0;
                o.x = 0.0f;
                o.y = -150.0f;
                o.z = 0.0f;
                o.w = 0.0f;
                func_002E8010(j, 0xED, &o);
                func_00244890(0xD, 0, 0x2CDC, 0x2CDC, 0x1000);
            }
        }
        break;
    }
    if (D_005BE133[0] >= 10) {
        D_005BE133[0] = 0;
        return 1;
    }
    return 0;
}
