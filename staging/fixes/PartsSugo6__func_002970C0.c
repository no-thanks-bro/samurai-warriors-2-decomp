/* func_002970C0 (PartsSugo6, 0x750) - MATCH, batch 288 Part C (study): the parked best with the two XYZ words of the wobble sprite (PS_WOB) built from an s64 y word already shifted, _y0 = (u64)(_sy * 8 + 0x7900) << 16; and the x word in an int local, _a = (int)_x * 16 + 0x7000; _p[6] = (u64)_a | _y0 | ((u64)0xFFFE << 32); (the same for _p[8] with _a reused) - the or then takes the x word as rs (orig or v0, x, y). tools/regwhatif.py: operand order only. The form of RelayCamera func_00343710 (batch 288 Part C). With the x word as (int)_x in the local and * 16 + 0x7000 at the store the first or stays swapped; a second int local for the other store matches too. Check: tools/dk.sh python3 tools/mwcc_try.py src/PartsSugo6.c --variants staging/fixes/PartsSugo6__func_002970C0.c */
/* func_002970C0 (0x2970C0, 0x750) -- PARKED, batch 241: best 99.1% (4 bad, orig 465 / comp 465,
   version `best` below; 6 runs + the pragma sweep, which gave nothing better).
   Re-run (against the INCLUDE_ASM line of src/PartsSugo6.c):
     tools/dk.sh python3 tools/mwcc_try.py src/PartsSugo6.c --variants nonmatching/PartsSugo6/func_002970C0.c --short
   The two dice of the dice screen (image 0xE9, 96 x 124 at x 212, y 18 and y 246): a die still
   rolling (D_005C1290.f78 / f79 == 10) is drawn with frame 0 plus a fading, sliding copy (alpha
   128 (1 - f), shifted by 64 f, f = 1 - (rand % 10) / 10 - the second die's rand + 5), a stopped
   one with frame 1 (v 124); then the face numbers: a rolling die gets picture a + 0xDD / b + 0xDD
   (48 x 48) and the pad icon func_001AB080, a stopped one picture f78 + 0xCE (0x50 x 0x70).
   Certain: the y words of both XYZ before the float x (the y values as int locals first: 88.8%
   -> 99.1%, the float x computed at the XYZ store or as a local gives 88.8%), the CSE of 64 f
   for x and y, the float `96 + x` of the second vertex, PS_SPR for the plain frames.
   Residual: the operand order of the two `or` per wobble sprite (orig `or v0, x, y`, ours
   `or v0, y, x`) - (u64)y << 16 first, a u64 shifted local, or x | (y | z) do not change it
   (x | (y | z): 94.0%). Next: a GS-word helper whose XYZ macro puts y in a separate
   statement, or an inline for the wobble sprite.
   Batch 247 (4 runs, nothing better): the x word as an int local (before or after the y
   locals), an inline `ps_xyz(x, y)` (one expression or a `v = x; v |= y << 16; v |= z` chain)
   and the `|=` chain written out all compute x before y: 88.8%; `(u64)(s64)x | y << 16 | z`,
   z before y in the `|` chain, and the y locals as u64 / s64 (unshifted) keep the 4 swapped
   `or` operands (99.1%). The operand order does not follow the source order here. */
//@ func_002970C0 0x2970C0
//== fix
/* the swaying copy of a die picture: alpha 128 * (1 - f), shifted by 64 * f */
#define PS_WOB(YF)                                                                        \
    {                                                                                     \
        u64 *_p = func_00105980(tex, 0);                                                  \
        int _sy;                                                                          \
        f32 _x;                                                                           \
        s64 _y0, _y1; int _a;                                                                    \
        _p[4] = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, (int)(128.0f * (1.0f - f)), 0x3F800000); \
        _p[5] = SCE_GS_SET_UV(PS_UV(0), PS_UV(0));                                        \
        _p[7] = SCE_GS_SET_UV(PS_UV(96), PS_UV(124));                                     \
        _sy = PS_SY((int)(YF));                                                           \
        _y0 = (u64)(_sy * 8 + 0x7900) << 16;                                                           \
        _y1 = (u64)((_sy + PS_SY(124)) * 8 + 0x7900) << 16;                                            \
        _x = 212.0f + 64.0f * f;                                                          \
        _a = (int)_x * 16 + 0x7000; _p[6] = (u64)_a | _y0 | ((u64)0xFFFE << 32);                       \
        _a = (int)(96.0f + _x) * 16 + 0x7000; _p[8] = (u64)_a | _y1 | ((u64)0xFFFE << 32);             \
        func_00105A20(_p, 0);                                                             \
    }

void func_002970C0(int a, int b) {
    PsWork *w = &D_005C1290;
    u64 tex = func_0028D1C0(0xE9, 0);
    s16 r[4];
    f32 f;
    if (D_005C1290.f78 == 10) {
        PS_SPR(tex, 212, 18, 96, 124, 0, 0, 96, 124, 0xFFFE)
        f = 1.0f - (f32)((u32)func_00102090() % 10) / 10.0f;
        PS_WOB(18.0f + 64.0f * f)
    } else {
        PS_SPR(tex, 212, 18, 96, 124, 0, 124, 96, 124, 0xFFFE)
    }
    if (w->f79 == 10) {
        PS_SPR(tex, 212, 246, 96, 124, 0, 0, 96, 124, 0xFFFE)
        f = 1.0f - (f32)(((u32)func_00102090() + 5) % 10) / 10.0f;
        PS_WOB(246.0f - 64.0f * f)
    } else {
        PS_SPR(tex, 212, 246, 96, 124, 0, 124, 96, 124, 0xFFFE)
    }
    if (w->f78 == 10) {
        r[0] = 0xE8;
        r[1] = 0x34;
        r[2] = 0x30;
        r[3] = 0x30;
        func_0028CD90(a + 0xDD, r, 0x80, 0, 0);
        func_001AB080(0xF7, 0x43, 0, 0x80, 0, 0x14, 0x14);
    } else {
        r[0] = 0xD8;
        r[1] = 0x16;
        r[2] = 0x50;
        r[3] = 0x70;
        func_0028CD90(w->f78 + 0xCE, r, 0x80, 0, 0);
    }
    if (w->f79 == 10) {
        r[0] = 0xE8;
        r[1] = 0x118;
        r[2] = 0x30;
        r[3] = 0x30;
        func_0028CD90(b + 0xDD, r, 0x80, 0, 0);
        func_001AB080(0xF7, 0x127, 0, 0x80, 0, 0x14, 0x14);
    } else {
        r[0] = 0xD8;
        r[1] = 0xFA;
        r[2] = 0x50;
        r[3] = 0x70;
        func_0028CD90(w->f79 + 0xCE, r, 0x80, 0, 0);
    }
}
