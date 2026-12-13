/* Fix file, batch 208 (harness only; study: a reload the original keeps). func_00332030
   (0x332030, 0x2E0, tu_00329680) -- MATCH (was parked at 95.7%, batch 190).
   The event entry of square kind 7 (the parked file's header describes it).
   The two forms that mattered:
   1. The event bytes as MEMBERS of one struct over tu_0027C110's .bss row 0x5BE120-0x5BE140
      (T329Ev at D_005BE120: next = D_005BE122, timer = 128, step = 130, ev = 132), every access
      of this function through it. At the end the original reads D_005BE122 again for the
      return value after the two f1D4 stores (stores through pointers): a struct member's load
      is killed by them, the incomplete array `extern u8 D_005BE122[];` never is (guide §6
      "Re-reads", R2) - 95.7% -> 98.9%.
   2. The tail as `T329_EV.step = 0; r = T329_EV.next; T329_EV.next = 13;` - the step store
      written BEFORE the read: MWCC lifts the load above a store it can tell apart (two
      members), and the original has the `lbu` first; written after the read it sinks below
      the store (98.9%, the same as the parked file's volatile try) - 98.9% -> MATCH.
   Checked (batch 208) against src/tu_00329680.c and include/ as on 2026-12-13 (the function
   still its INCLUDE_ASM line):
     tools/dk.sh python3 tools/mwcc_try.py src/tu_00329680.c --variants staging/fixes/tu_00329680__func_00332030.c
     -> fix  MATCH  0 bad  comp 184  100.0%
   Applied to a scratch copy of the unit (the head with the unit's types, the function in place
   of its INCLUDE_ASM line): `mwcc_try.py <copy> --data` -> 28/28 match, data OK.
   Apply: put the typedef T329Ev, `extern T329Ev D_005BE120;` and the #define with the unit's
   types / data externs (the unit keeps its incomplete arrays D_005BE122[] .. D_005BE134[] for
   every other function; no other C unit of the build declares D_005BE120 as a struct -
   tu_0027C110.c has `extern u8 D_005BE120[]`, a separate file), then `tools/apply_variant.py
   src/tu_00329680.c staging/fixes/tu_00329680__func_00332030.c fix --func-only`, delete
   nonmatching/tu_00329680/func_00332030.c and this file, `mwcc_try.py --data`, ninja. */
//@ func_00332030 0x332030
/* tu_0027C110's event bytes 0x5BE120..0x5BE140 as one struct (lui-addressed, 0x20 bytes) */
typedef struct {
    u8 f0;              /* 0x00 D_005BE120 */
    u8 f1;              /* 0x01 D_005BE121 */
    u8 next;            /* 0x02 D_005BE122 the event machine's next state */
    u8 pad03[5];
    u8 timer;           /* 0x08 D_005BE128 the event timer */
    u8 pad09[7];
    u8 step;            /* 0x10 D_005BE130 the event step */
    u8 f11;             /* 0x11 D_005BE131 */
    u8 ev;              /* 0x12 D_005BE132 the special event 0..35 */
    u8 pad13[0x20 - 0x13];
} T329Ev;
extern T329Ev D_005BE120;
#define T329_EV D_005BE120
//== fix
int func_00332030(int sq, int j) {
    u8 a;
    u8 b;
    u8 r;
    switch (T329_EV.step) {
    case 0:
        func_00244890(0xB, 0, 0x2CDC, 0x2CDC, 0x1000);
        func_00288060(6, 1);
        T329_EV.next = 13;
        D_005C5C30.a[0]->f1D4 = 1;
        D_005C5C30.a[1]->f1D4 = 1;
        T329_EV.step++;
        break;
    case 1:
        if (func_0027CBB0(sq, !T329_GAME->pl[j].f2C.b1)) {
            T329_EV.timer = 30;
            T329_EV.step++;
        }
        break;
    case 2:
        if (T329_EV.timer > 0) {
            T329_EV.timer--;
            if (T329_EV.timer == 0) {
                a = func_002E6F10(1);
                b = func_002E6F10(0);
                T329_EV.ev = (b - 1) + (a - 1) * 6;
                D_005C5C30.a[0]->f1D4 = 0;
                D_005C5C30.a[1]->f1D4 = 0;
                if (D_005C127A.size == 0) {
                    if (T329_EV.ev == 0x18) {
                        T329_EV.ev = 1;
                    } else if (T329_EV.ev == 0x19) {
                        T329_EV.ev = 0xC;
                    } else if (T329_EV.ev == 0x1A) {
                        T329_EV.ev = 0xD;
                    }
                }
                T329_EV.step++;
            }
        }
        break;
    case 3:
        if (func_00331D60(T329_EV.ev, sq, j)) {
            T329_EV.step = 10;
        }
        break;
    }
    if (T329_EV.next < 13) {
        if (T329_EV.next != 2) {
            if (T329_EV.next != 5) {
                D_005C5C30.a[0]->f1D4 = 0;
                D_005C5C30.a[1]->f1D4 = 0;
            }
        }
        T329_EV.step = 0;
        r = T329_EV.next;
        T329_EV.next = 13;
        return r;
    }
    if (T329_EV.step >= 10) {
        D_005C5C30.a[0]->f1D4 = 0;
        D_005C5C30.a[1]->f1D4 = 0;
        T329_EV.step = 0;
        return 8;
    }
    return 7;
}
