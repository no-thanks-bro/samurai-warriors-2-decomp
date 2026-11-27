/* FIX for func_001EC600 (StateConfig.c) - reread study, 2026-11-28 (docs/notes/reread_study.md).
 * Re-run (harness stand-in, unchanged unit):
 *   tools/dk.sh python3 tools/mwcc_try.py src/StateConfig.c --variants staging/fixes/StateConfig__func_001EC600.c --short
 *   -> fix: MATCH 0 bad (416 insns); cast_view: 95.2% (24 bad, see below). Was 90.1% (43 bad).
 * Real-build form, verified on a copy of the WHOLE unit (all 31 tagged functions MATCH, --data
 * clean): the work block at 0x582950 declared as ONE struct.
 * Both re-reads come from the block being one object in the original:
 *  (1) D_00582A14 reloaded for func_001A6CF0(): the top test reads it as D_00582A14[0], the call
 *      argument as a block member (D_00582950.pl, +0xC4) - two symbols, so no CSE.
 *  (2) D_00582A2D / D_00582A35 reloaded after w->key[i] = ...: w points INTO the block
 *      (w = &D_00582950.w, +0x14) and the swap reads the bytes as block members; a store with a
 *      variable index into an object kills the loads of that object's other members. With
 *      w = &D_00582964 and the bytes as separate incomplete arrays, MWCC knows the store cannot
 *      touch them and reuses the loads.
 * TO APPLY in src/StateConfig.c:
 *  a) replace `extern CfgOpt D_00582950;` with
 *       typedef struct {
 *           int f0, f4, f8, fC;     (0x00 = CfgOpt, reached as (CfgOpt *)&D_00582950)
 *           u8 f10, f11, f12, f13;
 *           PadW w;                 (0x14 = D_00582964)
 *           u8 pad38[0xC4 - 0x38];
 *           int pl;                 (0xC4 = D_00582A14)
 *           u8 padC8[0xDD - 0xC8];
 *           u8 b2D;                 (0xDD = D_00582A2D)
 *           u8 padDE[0xE5 - 0xDE];
 *           u8 b35;                 (0xE5 = D_00582A35)
 *       } CfgBlk;
 *       extern CfgBlk D_00582950;
 *  b) write the 5 existing `&D_00582950` as `(CfgOpt *)&D_00582950` (three
 *     `CfgOpt *const p = &D_00582950;`, the func_001EA370(&D_00582950) call and the
 *     func_002FE570(..., &D_00582950, ...) argument);
 *  c) replace the INCLUDE_ASM line with `void func_001A6CF0(int);` and the `fix` function below
 *     with `D_00582950x` renamed to `D_00582950` (and its `extern CfgAll ...` line dropped).
 *  No other unit uses D_00582950 (check with grep before applying). Do NOT use a cast view
 *  `(*(CfgAll *)&D_00582950).b2D` instead of a declared struct: a cast makes the address a
 *  pointer expression (lui/addiu into a register, loads at 0(reg)) - variant cast_view, 95.2%.
 */
typedef struct {
    u8 pad0[0x14];
    PadW w;                 /* 0x14 = D_00582964 */
    u8 pad38[0xC4 - 0x38];
    int pl;                 /* 0xC4 = D_00582A14 */
    u8 padC8[0xDD - 0xC8];
    u8 b2D;                 /* 0xDD = D_00582A2D */
    u8 padDE[0xE5 - 0xDE];
    u8 b35;                 /* 0xE5 = D_00582A35 */
} CfgAll;                   /* harness stand-in type for CfgBlk */
#define CA (*(CfgAll *)&D_00582950)
void func_001A6CF0(int);
//@ func_001EC600 0x1ec600
//== fix
extern CfgAll D_00582950x;
void func_001EC600(void)
{
    PadW *const w = &D_00582950x.w;
    int t;
    int r;
    int i;

    if (D_00582A14[0] == 0) {
        t = pad_trig();
        r = pad_rep();
    } else if (D_00582A14[0] == 1) {
        t = pad1_trig();
        r = pad1_rep();
    } else {
        return;
    }
    if (t & 0x40) {
        switch (D_00582A0C[0]) {
        default:
            return;
        case 0:
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_00582A0C[0] = 1;
            D_00582A35[0] = w->key[D_00582A2D[0]];
            func_002F9D10(0x18);
            break;
        case 1:
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_00582A0C[0] = 0;
            for (i = 0; i < 8; i++) {
                if (D_00582950x.b35 == w->key[i]) {
                    break;
                }
            }
            w->key[i] = w->key[D_00582950x.b2D];
            w->key[D_00582950x.b2D] = D_00582950x.b35;
            func_002F9D10(0x19);
            break;
        }
    } else if (t & 0x10) {
        switch (D_00582A0C[0]) {
        case 0:
            func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_001EADA0(9);
            break;
        case 1:
            func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_00582A0C[0] = 0;
            func_002F9D10(0x19);
            break;
        }
    } else if (t & 0x800) {
        switch (D_00582A0C[0]) {
        case 0:
            func_001A6CF0(D_00582950x.pl);
            func_001EA430(D_00582A14[0], &D_00582964);
            func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            break;
        case 1:
            break;
        }
    } else if (r & 0x1000) {
        switch (D_00582A0C[0]) {
        case 0:
            if (D_00582A2D[0] <= 1) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_00582A2D[0] = (D_00582A2D[0] + 1) % 2;
            } else {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_00582A2D[0] = (D_00582A2D[0] + 3) % 6 + 2;
            }
            break;
        case 1:
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_00582A35[0] = (D_00582A35[0] + 7) % 8;
            break;
        }
    } else if (r & 0x4000) {
        switch (D_00582A0C[0]) {
        case 0:
            if (D_00582A2D[0] <= 1) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_00582A2D[0] = (D_00582A2D[0] + 1) % 2;
            } else {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_00582A2D[0] = (D_00582A2D[0] - 1) % 6 + 2;
            }
            break;
        case 1:
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_00582A35[0] = (D_00582A35[0] + 1) % 8;
            break;
        }
    } else if (r & 0x8000) {
        switch (D_00582A0C[0]) {
        case 0:
            if (D_00582A2D[0] > 1) {
                if (D_00582A2D[0] <= 3) {
                    func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                    D_00582A2D[0] = 0;
                } else {
                    func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                    D_00582A2D[0] = 1;
                }
            }
            break;
        case 1:
            break;
        }
    } else if (r & 0x2000) {
        switch (D_00582A0C[0]) {
        case 0:
            if (D_00582A2D[0] <= 1) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_00582A2D[0] += 3;
            }
            break;
        case 1:
            break;
        }
    }
}
//== cast_view
void func_001EC600(void)
{
    PadW *const w = &CA.w;
    int t;
    int r;
    int i;

    if (D_00582A14[0] == 0) {
        t = pad_trig();
        r = pad_rep();
    } else if (D_00582A14[0] == 1) {
        t = pad1_trig();
        r = pad1_rep();
    } else {
        return;
    }
    if (t & 0x40) {
        switch (D_00582A0C[0]) {
        default:
            return;
        case 0:
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_00582A0C[0] = 1;
            D_00582A35[0] = w->key[D_00582A2D[0]];
            func_002F9D10(0x18);
            break;
        case 1:
            func_00244890(1, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_00582A0C[0] = 0;
            for (i = 0; i < 8; i++) {
                if (CA.b35 == w->key[i]) {
                    break;
                }
            }
            w->key[i] = w->key[CA.b2D];
            w->key[CA.b2D] = CA.b35;
            func_002F9D10(0x19);
            break;
        }
    } else if (t & 0x10) {
        switch (D_00582A0C[0]) {
        case 0:
            func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            func_001EADA0(9);
            break;
        case 1:
            func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_00582A0C[0] = 0;
            func_002F9D10(0x19);
            break;
        }
    } else if (t & 0x800) {
        switch (D_00582A0C[0]) {
        case 0:
            func_001A6CF0(CA.pl);
            func_001EA430(D_00582A14[0], &D_00582964);
            func_00244890(2, 0, 0x2CDC, 0x2CDC, 0x1000);
            break;
        case 1:
            break;
        }
    } else if (r & 0x1000) {
        switch (D_00582A0C[0]) {
        case 0:
            if (D_00582A2D[0] <= 1) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_00582A2D[0] = (D_00582A2D[0] + 1) % 2;
            } else {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_00582A2D[0] = (D_00582A2D[0] + 3) % 6 + 2;
            }
            break;
        case 1:
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_00582A35[0] = (D_00582A35[0] + 7) % 8;
            break;
        }
    } else if (r & 0x4000) {
        switch (D_00582A0C[0]) {
        case 0:
            if (D_00582A2D[0] <= 1) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_00582A2D[0] = (D_00582A2D[0] + 1) % 2;
            } else {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_00582A2D[0] = (D_00582A2D[0] - 1) % 6 + 2;
            }
            break;
        case 1:
            func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
            D_00582A35[0] = (D_00582A35[0] + 1) % 8;
            break;
        }
    } else if (r & 0x8000) {
        switch (D_00582A0C[0]) {
        case 0:
            if (D_00582A2D[0] > 1) {
                if (D_00582A2D[0] <= 3) {
                    func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                    D_00582A2D[0] = 0;
                } else {
                    func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                    D_00582A2D[0] = 1;
                }
            }
            break;
        case 1:
            break;
        }
    } else if (r & 0x2000) {
        switch (D_00582A0C[0]) {
        case 0:
            if (D_00582A2D[0] <= 1) {
                func_00244890(0, 0, 0x2CDC, 0x2CDC, 0x1000);
                D_00582A2D[0] += 3;
            }
            break;
        case 1:
            break;
        }
    }
}
