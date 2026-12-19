/* func_0034CC10 - NON-MATCHING (batch 278): best 94.9% (23 bad, orig 372 / compiled 372 insns)
 * against staging/tu_0034B300.c (a --variants file: the version below replaces the
 * function's placeholder there; T34BCam, T34BPad, t34b_rx / t34b_ry and t34b_dd stay in the
 * staging file). Two diff classes, everything else is the original's:
 * 1. The stage tables' .y (4 lines): the original folds the member offset into the symbol
 *    (%lo(D_00399710 + 0x4), D_00399864) and loads at 0; types.h declares D_00399710 /
 *    D_00399860 as u8[][16], and no cast (QVec *, (*(QVec (*)[])), f32 * + 4, [k][4]) folds
 *    it. With the two tables declared `extern QVec D_00399710[]; extern QVec D_00399860[];`
 *    (and `D_00399710[k].y`; func_0034BED0's argument becomes &D_00399710[k]) the function
 *    is 96.0% (19 bad): a header decision for the promotion (StatePreBattle.c and
 *    tu_0023C8C0.c read them too).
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
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/tu_0034B300.c --variants staging/nonmatching/tu_0034B300/func_0034CC10.c --short
 */
//@ func_0034CC10 0x34cc10
//== best
void func_0034CC10(int k)
{
    T34BCam *o = (T34BCam *)&D_005F3C70;
    f32 h;
    int x;
    int z;
    QVec d;
    QVec e;

    h = MAX((*(QVec (*)[])D_00399710)[t34b_dd()].y * D_00399DA0[t34b_dd()].f0,
            (*(QVec (*)[])D_00399860)[t34b_dd()].y * D_00399DA0[t34b_dd()].f4);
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
