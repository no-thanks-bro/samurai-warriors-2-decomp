/* func_0034CC10 - NON-MATCHING: best 97.6% (version b296, study 296 Part B: 9 bad of 372, [code]
 * `addiu v0, zero, 0x80` x2 where the original has `daddiu`, and the [regs] swap a0 / a1 of the
 * pad pointer and k * 0x68) against src/tu_0034B300.c; 96.0% (19 bad, [flow], the second version,
 * batch 269); 94.9% (23 bad) in batch 278 against the staging file.
 * func_0034CC10 - 97.6%, no gain (study 302 Part C: pragma sweep; rebuildconditionals off + 4
 * stage-word spellings 67-69%; an offset local for the a0 / a1 swap 95.5-97.6%). The `daddiu
 * 0x80` = a select MWCC's opt_rebuildconditionals did not rebuild (`#pragma
 * opt_rebuildconditionals off` gives it, but moves the stage word D_004E2DC0 and its selects:
 * 69.4%); the a0 / a1 swap is independent of it (docs/notes/batch302.md, Part C).
 * Study 296 Part B (3 forms, 55 versions; PCode of tools/regwhatif.py --keep):
 *  - the stick address (solved): the read as `((T34BRd *)D_0043FA00[0].rd)[k].rx` (T34BRd = the
 *    0x68-byte pad record seen from its +4, rx / ry at +4 / +5; also `((u8 (*)[0x68])
 *    D_0043FA00[0].rd)[k][4]` or through `&...rd`): the base is the address of the rd member
 *    (folded into %lo(D_0043FA04)), the index 4 stays in the load - the original's `lbu 4` /
 *    `lbu 5` from %lo(D_0043FA04) + k * 0x68. `D_0043FA00[k].rd[4]`, the T34BPad view and
 *    `(rd + k * 0x68)[4]` all fold the whole 8 into the load (96.0%).
 *  - the select (solved): `if (padn_ok(k) == 0) { r = 0x80; } else { r = <read>; }` gives the
 *    original's `bnez ok -> load; b; 0x80` (every other shape - `if (padn_ok(k))`, `!padn_ok(k)`,
 *    a ternary, an early return - gives `beqz`).
 *  - left: (1) the 0x80 is `daddiu` in the original, `addiu` in ours with a u8 / int inline
 *    result, u8 locals in the function (declared first or last), a ternary; a miniature gives
 *    `addiu` for u8, u64 and s64 locals too - not the local's type. (2) regwhatif: "renumber:
 *    swap the numbers of r57 and r172" - padn_ok's local pd (a declared local, numbered before
 *    the temporaries) must come after the k * 0x68 temporary; a padn_ok copy without the pd
 *    pointer loses the CSE of the pad address (84.1%). Not tried: the pragma sweep on b296.
 * Older header (batch 269 / 278):
 * func_0034CC10 - NON-MATCHING: 96.0% (19 bad, orig 372 / compiled 372 insns, [flow])
 * against src/tu_0034B300.c (batch 269); 94.9% (23 bad) in batch 278 against the staging file.
 * A --variants file: the version below replaces the function's INCLUDE_ASM line there;
 * T34BCam, T34BPad, t34b_rx / t34b_ry and t34b_dd stay in the unit. One diff class left,
 * everything else is the original's:
 * 1. (solved in batch 269) The stage tables' .y: the original folds the member offset into
 *    the symbol (%lo(D_00399710 + 0x4), D_00399864), which MWCC does only for a struct-typed
 *    array symbol; types.h declares D_00399710 / D_00399860 as `QVec []` since batch 269
 *    (the users pass &D_00399710[k]), and `D_00399710[k].y` gives the original's code.
 * 2. The stick bytes (19 lines): the original reads them as %lo(D_0043FA04) + k * 0x68 and
 *    `lbu 4` / `lbu 5` (rd's offset folded, the byte index in the load), keeps k * 0x68 in a1
 *    and the pad pointer in a0, and its select is `bnez ok -> load; b; daddiu 0x80` (daddiu:
 *    a u8 value, guide section on addiu / daddiu); ours folds the whole offset (lbu 0 from
 *    D_0043FA08) and branches `beqz ok -> 0x80`.
 * Tried (9 runs + the full pragma sweep, none better): the tables as (QVec *)[k].y,
 * (*(QVec (*)[]))[k].y, *(f32 *)(t[k] + 4), ((f32 *)(t[0] + 4))[k * 4] (82.0%),
 * ((f32 *)t)[k * 4 + 1]; the stick as StateBattle.c's btl_lx shape, a nested-struct pad view
 * (T34BPad, by pointer and by array cast), D_0043FA00[k].rd[i] with i an inline parameter,
 * a u8 *r = ...rd local before / inside the test (92.7% / 91.1%), the test inverted, a
 * ternary, a u8 result local (four shapes), the two reads written out in the function.
 * Lead: find the original's pad-stick helper (a pointer to rd computed after padn_ok?) in
 * another unit's matched stick read with `%lo(D_0043FA04)`.
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_0034B300.c --variants nonmatching/tu_0034B300/func_0034CC10.c --short
 */
typedef struct { u8 b[4]; u8 rx; u8 ry; u8 pad6[0x62]; } T34BRd; /* 0x68: pad k's record seen from its +4 (rd) */
static inline u8 t34b_sx(int k)
{
    u8 r;
    if (padn_ok(k) == 0) {
        r = 0x80;
    } else {
        r = ((T34BRd *)D_0043FA00[0].rd)[k].rx;
    }
    return r;
}
static inline u8 t34b_sy(int k)
{
    u8 r;
    if (padn_ok(k) == 0) {
        r = 0x80;
    } else {
        r = ((T34BRd *)D_0043FA00[0].rd)[k].ry;
    }
    return r;
}
//@ func_0034CC10 0x34cc10
//== b296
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
//== best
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
    x = -(t34b_rx(k) - 0x80);
    z = -(t34b_ry(k) - 0x80);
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
