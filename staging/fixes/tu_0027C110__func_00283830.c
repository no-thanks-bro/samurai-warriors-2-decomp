/* func_00283830 (tu_0027C110, 0xD90) - MATCH, batch 292 Part B (study): the b1 / b3 bit of D_005C1287 cleared at the head of steps 3 and 0x18 written as a byte offset of the board block it lies in, ((SgBits *)(D_005BE140 + 0x3147))->b1 = 0; (D_005C1287 = D_005BE140 + 0x3147) - the store and the money load T27_GAME->pl[j].f00 are then one object, so MWCC keeps the store above the load (idioms.md "A store (or load) of a separate label inside a big block", study 284). Step 3 alone gave 99.9% (the step 0x18 address addu one slot early), both match. D_005C1289 / D_005C1815 as byte offsets too also match; D_005C1289 or D_005C1815 alone change nothing. Batch 241's best was 99.3% (10 bad). Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_0027C110.c --variants staging/fixes/tu_0027C110__func_00283830.c - then delete nonmatching/tu_0027C110/func_00283830.c */
//@ func_00283830 0x283830
//== fix
#define T27_MONEY(k) ((int)T27_GAME->pl[k].f00)
/* a message step: the piece colour, message m, 3 s, the message box on */
#define T27_MSG1(m)                                                         \
    if (j >= 4) {                                                           \
        c = 4;                                                              \
    } else {                                                                \
        c = SG_GAME->pl[j].f23;                                             \
    }                                                                       \
    D_005C1814[0] = c;                                                      \
    func_00120C98(D_005C1610, (m)[0]);                                      \
    D_005C1815[0].b2 = 1;                                                   \
        D_005BE128[0] = 0xB4;                                                   \
        D_005BE130[0]++;
/* the next message after the timer */
#define T27_MSG2(m)                                                         \
    if (D_005BE128[0] > 0) {                                                \
        D_005BE128[0]--;                                                    \
        if (D_005BE128[0] == 0) {                                           \
            func_00120C98(D_005C1610, (m)[0]);                              \
            D_005BE128[0] = 0xB4;                                           \
            D_005BE130[0]++;                                                \
        }                                                                   \
    }
/* the end after the timer */
#define T27_MSGE()                                                          \
    if (D_005BE128[0] > 0) {                                                \
        D_005BE128[0]--;                                                    \
        if (D_005BE128[0] == 0) {                                           \
            D_005C1815[0].b5 = 0;                                           \
                        D_005BE130[0] = 0x1E;                                                           \
        }                                                                   \
    }
#define T27_EV(a, b) D_005C1287[0].a = 1; D_005C1289[0] = j; D_005C1287[0].b = 1;

int func_00283830(int sq, int j) {
    char fmt[0x100];
        u8 buf[0x100];
        char name[0x40];
    int c;
    int s;
    switch (D_005BE130[0]) {
    case 0:
        T27_GAME->pl[j].f18 = 0x50;
        T27_GAME->pl[j].f17 = sq;
        if (func_0028A960(j)) {
            T27_EV(b4, b1)
            func_00244890(0x219, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_005BE130[0] = 1;
        } else if (func_0028AAB0(j)) {
            T27_EV(b5, b2)
            func_00244890(0x219, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_005BE130[0] = 0xB;
        } else if (func_0028AC00(j)) {
            T27_EV(b6, b3)
            func_00244890(0x219, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_005BE130[0] = 0x15;
        } else {
            D_005BE130[0] = 0x1E;
        }
        break;
    case 1:
        T27_MSG1(D_00396578)
        break;
    case 2:
        T27_MSG2(D_0039657C)
        break;
    case 3:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                
                D_005C1815[0].b2 = 0;
                D_005C1289[0] = 4;
                ((SgBits *)(D_005BE140 + 0x3147))->b1 = 0;
                s = T27_MONEY(j) * 20 / 100;
                T27_GAME->pl[j].f00 = T27_CLAMP(T27_MONEY(j) - s);
                func_00120C98(fmt, D_00396568[0]);
                func_00120820(buf, fmt, s);
                func_00120C98(D_005C1610, buf);
                D_005C1815[0].b5 = 1;
                D_005BE128[0] = 0xB4;
                func_002E8010(j, 0xED, NULL);
                func_00244890(0xD, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_005BE130[0]++;
            }
        }
        break;
    case 4:
        T27_MSGE()
        break;
    case 0xB:
        T27_MSG1(D_00396594)
        break;
    case 0xC:
        T27_MSG2(D_00396598)
        break;
    case 0xD:
        T27_MSG2(D_0039659C)
        break;
    case 0xE:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                D_005C1815[0].b2 = 0;
                D_005C1289[0] = 4;
                D_005C1287[0].b2 = 0;
                {
                    int o = (j + t27_roll(3) + 1) & 3;
                    int t = T27_MONEY(o) * 20 / 100;
                    T27_GAME->pl[j].f00 = T27_CLAMP(t + T27_MONEY(j));
                    T27_GAME->pl[o].f00 = T27_CLAMP(T27_MONEY(o) - t);
                    func_00120C98(fmt, D_00396574[0]);
                    func_00120820(buf, fmt, func_0019D0B0(name, T27_GAME->pl[o].f15), t);
                }
                func_00120C98(D_005C1610, buf);
                D_005C1815[0].b5 = 1;
                D_005BE128[0] = 0xB4;
                func_00244890(9, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_005BE130[0]++;
            }
        }
        break;
    case 0xF:
        T27_MSGE()
        break;
    case 0x15:
        T27_MSG1(D_003965C0)
        break;
    case 0x16:
        T27_MSG2(D_003965C4)
        break;
    case 0x17:
        T27_MSG2(D_003965C8)
        break;
    case 0x18:
        if (D_005BE128[0] > 0) {
            D_005BE128[0]--;
            if (D_005BE128[0] == 0) {
                
                D_005C1815[0].b2 = 0;
                D_005C1289[0] = 4;
                ((SgBits *)(D_005BE140 + 0x3147))->b3 = 0;
                s = T27_MONEY(j) * 20 / 100;
                T27_GAME->pl[j].f00 = T27_CLAMP(s + T27_MONEY(j));
                func_00120C98(fmt, D_00396554[0]);
                func_00120820(buf, fmt, s);
                func_00120C98(D_005C1610, buf);
                D_005C1815[0].b5 = 1;
                D_005BE128[0] = 0xB4;
                func_00244890(9, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_005BE130[0]++;
            }
        }
        break;
    case 0x19:
        T27_MSGE()
        break;
    }
    return D_005BE130[0] >= 0x1E ? 8 : 7;
}
