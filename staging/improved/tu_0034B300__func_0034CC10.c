/* func_0034CC10 - NON-MATCHING: best 99.5% (version b310, study 310 Part B: 2 bad of 372, [code])
 * against src/tu_0034B300.c. Was 97.6% (nonmatching/tu_0034B300/func_0034CC10.c, whose header
 * lists the older tries).
 * What it is: moves the pre-battle camera with pad k's right stick.
 * Left: `addiu v0, zero, 0x80` twice where the original has `daddiu` (0x34CF68, 0x34CFB0).
 * Solved here: the a0 / a1 swap of the pad pointer and k * 0x68. The pad test reads the pads
 * through a cast pointer (T34B_PAD, MotionManager.c's MMP_PAD) instead of padn_ok's local pd.
 * Tried in study 310 (2 forms, 37 versions; docs/notes/batch310.md, Part B):
 *  - func_001769A0's two-level pad test: 89.8% (10 insns more, and still `addiu 0x80`);
 *    D_0043FA00 without the cast: 83.3-88.7%;
 *  - #pragma opt_rebuildconditionals off with 7 spellings of the stage word and 3 of the MAX:
 *    71.2% at best, the stage-word block moves.
 * Next step (not tried): at codegen entry the matched func_00299650 has the arm as `addiu
 * 0x80; zext 8; dmove` (the extension inside each arm), this version `addiu 0x80; dmove` with
 * one zext after the join. The original has `daddiu` and also an `andi 0xFF` after the join, so
 * look for a form that extends in the arms and again after them: a stick inline inside a second
 * u8 inline, or its result kept in a u8 local, with this pad test and early returns.
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_0034B300.c --variants staging/improved/tu_0034B300__func_0034CC10.c --short
 */
typedef struct { u8 b[4]; u8 rx; u8 ry; u8 pad6[0x62]; } T34BRd; /* 0x68: pad k's record seen from its +4 (rd) */
/* the pads, read through a pointer (MotionManager.c's MMP_PAD) */
#define T34B_PAD ((Pad68 *)(u8 *)D_0043FA00)
static inline int t34b_ok(int k)
{
    if (T34B_PAD[k].f64 & 1) {
        return (T34B_PAD[k].f65 & 1) == 1;
    }
    return 0;
}
static inline u8 t34b_sx(int k)
{
    u8 r;
    if (t34b_ok(k) == 0) {
        r = 0x80;
    } else {
        r = ((T34BRd *)D_0043FA00[0].rd)[k].rx;
    }
    return r;
}
static inline u8 t34b_sy(int k)
{
    u8 r;
    if (t34b_ok(k) == 0) {
        r = 0x80;
    } else {
        r = ((T34BRd *)D_0043FA00[0].rd)[k].ry;
    }
    return r;
}
//@ func_0034CC10 0x34cc10
//== b310
void func_0034CC10(int k)
{
    T34BCam *o = (T34BCam *)&D_005F3C70;
    f32 h;
    int x;
    int z;
    QVec d;
    QVec e;

    h = MAX(D_00399710[t34b_dd()].y * D_00399DA0[t34b_dd()].f0,
            D_00399860[t34b_dd()].y * D_00399DA0[t34b_dd()].f4);
    x = -(t34b_sx(k) - 0x80);
    z = -(t34b_sy(k) - 0x80);
    if (func_0011BAB0(x) > 0x40) {
        QVec v = {0};
        v.x = (f32)x / 128.0f;
        func_002DBF60((T2DBCam *)o, &v);
    }
    if (func_0011BAB0(z) > 0x40) {
        QVec v = {0};
        T34BCam c = *o;
        v.z = (f32)z / 128.0f;
        vu0SubVector(&d, &o->at, &o->eye);
        if (!(vu0Distance2XZ(&v, (void *)0x700000C0) <= 0.0001f)) {
            func_002DBF60((T2DBCam *)&c, &v);
            vu0SubVector(&e, &c.at, &c.eye);
            if (!(d.x * e.x <= 0.0f) && !(e.y + h <= 0.0f)) {
                *o = c;
            }
        }
    }
}
