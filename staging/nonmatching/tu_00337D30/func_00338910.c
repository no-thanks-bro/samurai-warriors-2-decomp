/* func_00338910 - NON-MATCHING (batch 280): best 99.5% (4 bad, orig 635 / compiled 635 insns)
 * against staging/tu_00337D30.c (a --variants file: the version below replaces the function's
 * placeholder there). The second battle set-up of tu_00329680.c's func_00329680 (event step 2,
 * called with (j, 4) after func_00337ED0): a state machine on D_005BE133 - the fade and the
 * battle flag (func_0028A5F0), the board UI modes 0xB / 5, the pieces of the player in turn,
 * the result (D_004E2FD9) with the money and the kept-back money D_005C1228, the pads'
 * button 0x40 to go on, the piece moves; at step 10 both game-state players' f43 = 10, the
 * gauges (func_001A4460) and the characters back to 0x1A.
 * Exact: everything but four instructions.
 * What is not: in step 5 the clamp's join starts with the `lui` of D_005C1228 (its
 * `sh zero`) and then the money store; the original stores first and so fills the branch
 * delay slot with the store (`b; sw` against our `b; nop`) - the same miss as
 * func_00339300's step 6 (see its file). Tried here: the clamp as an if / else (98.3%: the
 * join is right, the -99999 goes to another register), D_005C1228 as a member of the board
 * block at 0x30E8 (91.8%: its address is kept in a register); the full pragma sweep.
 * Found on the way: the turn block T337Turn must be bigger than 8 bytes (no gp-relative
 * access); the pad values are int (u16 locals add `andi 0xFFFF` at the tests); step 4's two
 * pad values are block-scoped (function-scoped ones take other registers, 98.6%), step 5's
 * second value is never set when k >= 4 (the original reads an unset register).
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/tu_00337D30.c --variants staging/nonmatching/tu_00337D30/func_00338910.c --short
 */
//@ func_00338910 0x338910
//== best
int func_00338910(int j, int k)
{
    char fmt[0x100];
    char buf[0x100];
    QVec o;
    int m;
    int add;
    int a;
    int b;
    switch (D_005BE133[0]) {
    case 0:
        func_001BF590(1, 6, 8);
        func_0028A5F0(j, k);
        T337_MODE(0xB);
        func_00297A00();
        D_005BE133[0]++;
        break;
    case 1:
        if (D_005C1817[0] == 0xC) {
            D_005BE128[0] = 0xB4;
            D_005BE133[0]++;
        }
        break;
    case 2:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005BE133[0]++;
                T337_MODE(5);
            }
        }
        break;
    case 3:
        func_002E8A80(T337_CUR >= 4 ? 4 : T337_GAME->pl[T337_CUR].col);
        func_002E87B0(T337_CUR >= 4 ? 4 : T337_GAME->pl[T337_CUR].col);
        if (k < 4) {
            if (D_004E2FD9[0] == 0) {
                func_002879C0(7, 1, j);
                func_00289350(T337_GAME->pl[j].sq, j, 1);
                D_005BE128[0] = 0x3C;
                D_005BE133[0] = 6;
                D_005BE12C[0] = 0;
            } else {
                func_002879C0(8, 1, k);
                D_005BE133[0] = 10;
            }
        } else {
            add = func_0028A7F0();
            if (D_004E2FD9[0] == 0) {
                func_00120C98(fmt, D_00396420[451]);
                func_00120820((u8 *)buf, fmt, add);
                func_00120C98(D_005C1610, buf);
                D_005C1815[0].b5 = 1;
            } else {
                {
                    u64 g = (u16)add;
                    g += D_005C1228[0];
                    D_005C1228[0] = T337_MIN(g, 0xFFFF);
                }
                func_00120C98(fmt, D_00396420[452]);
                func_00120C98(D_005C1610, fmt);
                D_005C1815[0].b5 = 1;
            }
            D_005BE128[0] = 0xB4;
            D_005BE133[0]++;
        }
        D_005C1815[0].b7 = 0;
        D_005C1815[0].b0 = 1;
        break;
    case 4:
        {
            int a;
            int b;
            a = padn_trig(T337_GS->pl[0].f42);
            b = 0;
            if (k < 4) {
                b = padn_trig(T337_GS->pl[1].f42);
            }
            if ((a & 0x40) || (b & 0x40)) {
                func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
                if (D_004E2FD9[0] == 0) {
                    add = func_0028A7F0();
                    m = add + T337_GAME->pl[j].money;
                    T337_GAME->pl[j].money = T337_CLAMP(m);
                    o.x = 0.0f;
                    o.y = -150.0f;
                    o.z = 0.0f;
                    o.w = 0.0f;
                    func_002E8010(j, 0xED, &o);
                    func_00244890(0xD, 0, 0x2CDC, 0x2CDC, 0x1000);
                    if (D_005C1228[0] > 0) {
                        func_00120C98(fmt, D_00396420[39]);
                        func_00120820((u8 *)buf, fmt, D_005C1228[0]);
                        func_00120C98(D_005C1610, buf);
                        D_005BE133[0]++;
                    } else {
                        D_005C1228[0] = 0;
                        D_005BE133[0] = 10;
                        D_005C1815[0].b5 = 0;
                    }
                } else {
                    D_005BE133[0] = 10;
                    D_005C1815[0].b5 = 0;
                }
            }
        }
        break;
    case 5:
        a = padn_trig(T337_GS->pl[0].f42);
        if (k < 4) {
            b = padn_trig(T337_GS->pl[1].f42);
        }
        if ((a & 0x40) || (b & 0x40)) {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            m = D_005C1228[0] + T337_GAME->pl[j].money;
            T337_GAME->pl[j].money = T337_CLAMP(m);
            D_005C1228[0] = 0;
            o.x = 0.0f;
            o.y = -150.0f;
            o.z = 0.0f;
            o.w = 0.0f;
            func_002E8010(j, 0xED, &o);
            func_00244890(0xD, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_005BE133[0] = 10;
            D_005C1815[0].b5 = 0;
        }
        break;
    case 6:
        {
            u8 d = T337_MIN(D_005BE128[0], 1);
            D_005BE128[0] -= d;
        }
        if (D_005BE128[0] == 0) {
            D_005BE133[0]++;
        }
        break;
    case 7:
        if (func_00280520(T337_GAME->pl[j].sq, j, NULL, 0)) {
            D_005BE133[0]++;
        }
        break;
    case 8:
        if (func_00280960(T337_GAME->pl[j].sq, k, 0)) {
            D_005BE133[0] = 10;
        }
        break;
    }
    if (D_005BE133[0] >= 10) {
        T337_GS->pl[0].f43 = 10;
        T337_GS->pl[1].f43 = 10;
        func_001A4460();
        T337_GS->pl[0].chara = 0x1A;
        T337_GS->pl[1].chara = 0x1A;
        D_005BE133[0] = 0;
        return 1;
    }
    return 0;
}
