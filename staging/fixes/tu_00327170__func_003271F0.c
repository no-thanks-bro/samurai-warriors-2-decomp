/* Fix file, batch 208 (harness only; study: a reload the original keeps). func_003271F0
   (0x3271F0, 0x5E0, tu_00327170) -- MATCH (was parked at 90.2%, batch 195).
   Phase 0 of the board game scene, the player count (the parked file's header describes it).
   The two forms that mattered:
   1. The player count D_0039C7D1 as a MEMBER of the unit's .sbss block: the six bytes
      D_0039C7D0 .. D_0039C7D5 as one struct T327Sb at D_0039C7D0 (`T327_SB.n` = 0x39C7D1).
      MWCC forwards a byte stored into a whole one-byte object (`extern u8 D_0039C7D1;`): the
      remainder guard of the unrolled first loop then uses the stored value (`andi a3, a3,
      0xFF`), and the unrolled body's registers shift. A byte stored into a member of a bigger
      object is never forwarded: the guard reloads it (`lbu a3, %gp_rel(D_0039C7D1)`), as the
      original does. Rule and miniatures: docs/notes/batch208.md.
   2. The back test reads pad_rep(), not pad_trig(): the original's `lhu` there is at
      D_0043FA4E. With pad_trig() the instructions are the same (offset 0), so the parked
      file's 90.2% also carried a hidden MATCH* ("inconsistent: D_0043FA4C").
   Checked (batch 208) against src/tu_00327170.c and include/ as on 2026-12-13 (the function
   still its INCLUDE_ASM line; the head below is a harness stand-in, see Apply):
     tools/dk.sh python3 tools/mwcc_try.py src/tu_00327170.c --variants staging/fixes/tu_00327170__func_003271F0.c
     -> fix  MATCH  0 bad  comp 376  100.0%  (plus the warning about the stand-in D_0039C7D0x)
   Applied the real way to a scratch copy of the unit (the struct over D_0039C7D0, every use of
   the six bytes renamed, this function in place of its INCLUDE_ASM line):
   `mwcc_try.py <copy> --data` -> 14/14 match, data OK. The parked func_00327EA0 (98.4%) and
   func_003283A0 (93.3%) keep their scores with the same rename.
   Apply:
   (a) in src/tu_00327170.c replace the six lines `extern u8 D_0039C7D0;` .. `extern u8
       D_0039C7D5;` by
         typedef struct {
             u8 phase;       // 0x0 D_0039C7D0: the phase (func_00328F10's switch)
             u8 n;           // 0x1 D_0039C7D1: the player count
             u8 cur;         // 0x2 D_0039C7D2: the player who picks
             u8 next;        // 0x3 D_0039C7D3: the phase after the hold
             u8 hold;        // 0x4 D_0039C7D4: the hold timer
             u8 step;        // 0x5 D_0039C7D5: the stage choice step
         } T327Sb;
         extern T327Sb D_0039C7D0;
         #define T327_SB D_0039C7D0
       (the `//` notes written as block comments in the unit);
   (b) rename every use below it in the unit, and in nonmatching/tu_00327170/*.c:
       D_0039C7D0 -> T327_SB.phase, D_0039C7D1 -> T327_SB.n, D_0039C7D2 -> T327_SB.cur,
       D_0039C7D3 -> T327_SB.next, D_0039C7D4 -> T327_SB.hold, D_0039C7D5 -> T327_SB.step
       (code only; e.g. `sed -E 's/\bD_0039C7D0\b/T327_SB.phase/g; ...'` on the lines after the
       struct - the header comment may keep the addresses);
   (c) `tools/apply_variant.py src/tu_00327170.c staging/fixes/tu_00327170__func_003271F0.c fix
       --func-only` (the head here is only the stand-in), delete
       nonmatching/tu_00327170/func_003271F0.c and this file, `mwcc_try.py --data`, ninja.
   No other unit declares D_0039C7D0 .. D5 (other units' asm keeps the splat labels). */
//@ func_003271F0 0x3271F0
/* harness stand-in for the struct of Apply (a): the same layout under another name */
typedef struct {
    u8 phase;
    u8 n;
    u8 cur;
    u8 next;
    u8 hold;
    u8 step;
} T327Sbx;
extern T327Sbx D_0039C7D0x;
#define T327_SB D_0039C7D0x
//== fix
int func_003271F0(void)
{
    int n = func_00327170();
    int i;
    T327Lerp *l;

    if (t327_busy(&PS.lerp[2])) {
        return 0;
    }
    if (n < 2) {
        PS.f586.b0 = 1;
    } else {
        PS.f586.b0 = 0;
    }
    if (pad_rep() & 0x1000) {
        func_0029BC70();
        func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);

    } else if (pad_rep() & 0x4000) {
        func_0029BCF0();
        func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
    } else if ((pad_trig() & 0x800) || (pad_trig() & 0x40)) {
        if (n < 2 && PS.f589 != 0 && PS.f589 != 4) {
            func_00244890(4, 0, 0x2CDC, 0x2CDC, 0x1000);
            return 0;
        }
        if (PS.f589 == 4) {
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            PS.f588 = PS.f587;
            PS.f587 = 0xE;
            func_00299BF0(0xE);
            return 6;
        }
        T327_SB.n = PS.f589 + 1;
        for (i = 0; i < T327_SB.n; i++) {
            G->pl[i].f2C.b1 = 1;
        }
        for (; i < 4; i++) {
            G->pl[i].f2C.b1 = 0;
        }
        func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
        PS.f588 = PS.f587;
        PS.f587 = 1;
        l = &PS.lerp[2];
        T327_LSET(l, 0)
        l = &PS.lerp[3];
        T327_LSET(l, 0)
        l = &PS.lerp[4];
        T327_LSET(l, 0)
        func_00299BF0(1);
        func_002ADEE0(6);
        G->pl[0].f15 = CSW.list[CSW.cur];
        return 1;
    } else if (pad_rep() & 0x10) {
        t327_mode_req(1);
        func_001BF590(0, 6, 8);
        func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
        return 8;
    }
    return 0;
}
