/* func_001E9A80 (0x1E9A80, 0x600, tu_001E2F60) - PARKED, batch 177: 85.2% (66 bad, 392 / 384 insns).
 * Check: tools/dk.sh python3 tools/mwcc_try.py src/tu_001E2F60.c --variants nonmatching/tu_001E2F60/func_001E9A80.c
 * The event's draw (caller tu_001DEA00 func_001E1490): the packet head (as ItemModel.c), the
 * side's camera D_00581E90[side] (0x240) around a first loop that puts every shown model (f24
 * bit 2, id not 61..63) on the ground (func_001E86F0's body: apply m1A0, func_001FA780, lights
 * func_001E4920 / func_001E8020, the linked models for f24 bit 0x10, the shadow func_0014F880 /
 * func_001E8290 unless f24 bit 4 or 8), then a second loop that draws them: D_0039C4F4[id].f99
 * to func_001504B0, the frame min(func_001F8190(f20[k]), D_0051F8A0[f18[k]].f1A - 1), model 60
 * through func_001E8540, the others func_001E8640 (+ func_001E8840 between func_001504B0(0) /
 * (100) for bit 0x10), and a 0x10000000 / 0x13000000 packet.
 * Found in batch 177 (in src now, the unit still matches): the probe's normal is E2Gnd.f30
 * (sp+0xB0 = g + 0x30, so no third local); E2Res.f1A (u16 at 0x1A inside o10).
 * What helped (73.8% -> 85.2%, 4 runs, 52 forms): E2_VALID (the macro) in both loops; the clamp
 * as `a = E2_SET->f18[k]` in an int, `fr = fr < lim ? fr : lim` (one saved register: the
 * original's s4 holds a, then the result).
 * Residual: (1) the id range test: the original `addiu -61; sltiu at, 3; bnez` (the first loop
 * keeps -61 in s1), ours `sltiu v1` (`x - 61u >= 3`, `!(x - 61u < 3)`, a u32 cast; `x < 61 ||
 * x > 63` and a switch with case 61-63: worse); (2) the loop test's E2_SET->n value is reused
 * at the top of the body in the original (`slt at, k, a0`), ours reuses its address and reloads;
 * (3) the second loop's `== 60` test keeps f00[k] (a1) for the func_001E8640 call and k * 4 in
 * s1; ours reloads both (the macro form changes nothing). */
typedef struct {
    u8 pad00[0x99];
    u8 f99;             /* 0x99 */
    u8 pad9A[6];
} E2Par;
typedef struct {
    u8 b[0x240];
} E2Cam;
extern E2Par *D_0039C4F4;
extern E2Cam D_00581E90[];
void func_00150080(void *cam);
void func_00150280(void);
void func_00150590(void);
void func_00150330(void *cam);
void func_001504B0(int n);
int func_001F8190(int a);
//@ func_001E9A80 0x1E9A80
//== best
void func_001E9A80(E2Scr *s) {
    QVec v;
    E2Gnd g;
    u16 k;
    u32 *q;
    func_001E7A80();
    q = PKT_SP;
    *q++ = 0x10000001;
    *q++ = 0;
    PKT_SP = q;
    PKT32(0);
    PKT32(0x6C010001);
    D_00484300.w = 255.0f;
    vu0FTOI4Vector(PKT_SP, &D_00484300);
    PKT_SP += 4;
    func_00150080(&D_00581E90[D_0039C5C0]);
    func_00150280();
    func_00150590();
    for (k = 0; k < E2_SET->n; k++) {
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 0.0f;
        v.w = 1.0f;
        if (E2_VALID(k) ? (E2_SET->f24[k] & 2) : 0) {
            if (E2_SET->f18[k] - 61u >= 3) {
                E2Mi *m = E2_SET->f00[k];
                vu0ApplyMatrix(&v, m->m1A0, &v);
                vu0ScaleVector(&v, &v, 1.0f / v.w);
                g.pos = &v;
                func_001FA780(&g);
                v.y = g.h - 1.0f;
                func_001E4920(m, &v, g.f1D);
                func_001E8020(k, g.f1D);
                if (E2_SET->f24[k] & 0x10) {
                    func_001E86F0(k);
                }
                if (!(E2_SET->f24[k] & 4) && !(E2_SET->f24[k] & 8)) {
                    func_0014F880(m, (QVec *)&D_00582660, &g.f30, &v, D_0039C5C8);
                    func_001E8290(k, (QVec *)&D_00582660, &g.f30, &v, D_0039C5C8);
                }
            }
        }
    }
    func_00150330(&D_00581E90[D_0039C5C0]);
    for (k = 0; k < E2_SET->n; k++) {
        if (E2_VALID(k) ? (E2_SET->f24[k] & 2) : 0) {
            u16 id = E2_SET->f18[k];
            if (id - 61u >= 3) {
                int fr;
                int a;
                int lim;
                func_001504B0(D_0039C4F4[id].f99);
                a = E2_SET->f18[k];
                fr = func_001F8190(E2_SET->f20[k]);
                lim = D_0051F8A0[a].f1A - 1;
                fr = fr < lim ? fr : lim;
                if (e2_valid(k) ? E2_SET->f18[k] == 60 : 0) {
                    func_001E8540(k);
                } else {
                    func_001E8640(k, E2_SET->f00[k], (void *)fr, 0x80);
                    if (E2_SET->f24[k] & 0x10) {
                        func_001504B0(0);
                        func_001E8840(k, (void *)fr);
                        func_001504B0(100);
                    }
                }
                q = PKT_SP;
                *q++ = 0x10000000;
                *q++ = 0;
                PKT_SP = q;
                PKT32(0x13000000);
                PKT32(0);
            }
        }
    }
    func_001E3970();
}
