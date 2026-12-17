/* func_00283830 (0x283830, 0xD90) -- PARKED, batch 241: best 99.3% (10 bad, orig 867 / comp 867,
   version `best` below; 6 runs + the pragma sweep).
   Re-run (against the INCLUDE_ASM line of src/tu_0027C110.c, which has the labels D_005C1287 /
   D_005C1289, T27_CLAMP and t27_roll):
     tools/dk.sh python3 tools/mwcc_try.py src/tu_0027C110.c --variants nonmatching/tu_0027C110/func_00283830.c --short
   The special square's three events (step D_005BE130, returns 7 running / 8 done; no other caller
   than the event table): step 0 marks the piece and asks the chance tests func_0028A960 /
   0x28AAB0 / 0x28AC00 in turn - the first that says yes sets D_005C1289 = j, two flag bits of
   D_005C1287 (b4 + b1, b5 + b2, b6 + b3), plays sound 0x219 and goes to step 1 / 0xB / 0x15
   (none: 0x1E, done). Each event shows three messages, then: 1 (step 3) the player loses 20% of
   his money, 2 (0xE) takes 20% of the money of one other player picked by the scratchpad roll
   ((j + roll(3) + 1) & 3), 3 (0x18) gets 20% more; money clamped to -99999 .. 99999 (T27_CLAMP).
   What made it (91.2% -> 99.3%): in step 0, the first flag bit before D_005C1289 = j, the second
   after it (b4, j, b1: 95.4% alone); at the end of each event, the message-box bit b5 before the
   timer 0xB4 (with it 99.3%); in 0xE a block with its own o / t (t sits in s1 like j - one `s`
   for all three events shares no register with j).
   Left (10 bad): step 3's head only (and one addu of step 0x18) - the original stores the b1
   bit of D_005C1287 before the money load (`sb a2, 0x1287; addiu a1, a0, 0x2E48; lw a0`), ours
   after it, and computes `D_005BE140 + j * 0x30` two slots later. Tried: the three head stores
   in all six orders (93.3% .. 98.8%), the money through a pointer / an int / a u32 pointer
   (same 99.3%), the pointer taken before the flags (93.1%), the 57 pragmas (none better). */
//@ func_00283830 0x283830
//== best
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
                D_005C1287[0].b1 = 0;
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
                D_005C1287[0].b3 = 0;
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
