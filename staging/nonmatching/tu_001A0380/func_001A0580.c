/* func_001A0580 - NON-MATCHING (batch 268): best 71.1% (orig 360 insns; `#pragma
 * opt_arithtransformation off` - without it 66.9%, 340 insns) against staging/tu_001A0380.c
 * (a --variants file: the version below replaces the function's placeholder there).
 * What it is: give player p n experience points (f = 1: no item message, no level-up effects;
 * StatePostBattle.c 0x22B490 and ItemModel.c call it); returns 1 on a level-up.
 * Right already: the item-0x13 level switch (cases 1..4 written ascending), the message switch
 * on n (50 / 100 / 200 / 300), the three clamped 64-bit sums (pool 99999, +0x3E 5000, the
 * character's exp 99999 with n as u32), MAX((u64)x, (u64)k) - k twice, the max-level branch,
 * the level-up calls.
 * Diff class: (1) the original keeps the level copy l on the stack (`sq` at 0xA0, frame 0xB0;
 * ours keeps it in a register, frame 0xA0) - one more live value somewhere; (2) the item byte
 * fC5[0x13] is read through a fresh `D_004DEAB0 + chara * 0xEC` each time in the original
 * (4 reads, no CSE; the switch byte through c); ours shares some of these; (3) p ? 1 : 0 is
 * branchy in the original (an if / else gives it).
 * Tried (3 runs + the full pragma sweep): the item byte through GameState / the T1A0Gs view /
 * a T1A0Ch cast (16 combinations), the player fields through q or T1A0_GS->pl[p] (the latter
 * is right: the original addresses them from base + p * 0x48), p ? 1 : 0 as if / else or ?:.
 * Lead: an inline taking (chara, kind) for the item byte may stop the CSE; the extra live
 * value may be q kept to the end.
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/tu_001A0380.c --variants staging/nonmatching/tu_001A0380/func_001A0580.c --short --timeout 60
 */
//@ func_001A0580 0x1A0580
//== best
#pragma push
#pragma opt_arithtransformation off
int func_001A0580(int p, int n, int f)
{
    T1A0Pl *q = &T1A0_GS->pl[p];
    T1A0Ch *c = &T1A0_GS->chara[q->chara];
    u8 lv = c->lv;
    int next;
    u8 l;
    int old;
    int r;
    int k;
    T1A0Hp *h;

    if (lv >= 0x31) {
        next = 100000;
    } else {
        next = ((T1A0Tbl *)D_00378680)->next[(u8)(lv + 1)];
    }
    l = lv;
    if (D_004E2F70[0] & 0x18) {
        return 0;
    }
    if (!f) {
        k = 6;
        if (t1a0_on(T1A0_GS->chara[q->chara].fC5[0x13])) {
            switch ((u8)(c->fC5[0x13] & ~0x80)) {
            case 1:
                k = 1;
                break;
            case 2:
                k = 3;
                break;
            case 3:
                k = 4;
                break;
            case 4:
                k = 5;
                break;
            }
        }
        switch (n) {
        case 50:
            func_002513E0((u8)p, 0x17, k);
            break;
        case 100:
            func_002513E0((u8)p, 0x18, k);
            break;
        case 200:
            func_002513E0((u8)p, 0x19, k);
            break;
        case 300:
            func_002513E0((u8)p, 0x1A, k);
            break;
        }
    }
    if (t1a0_on(T1A0_GS->chara[q->chara].fC5[0x13])) {
        n += (int)(0.1f * (n * (f32)(u32)((u8)(D_004DEAB0.chara[q->chara].fC5[0x13] & ~0x80) * D_0037A2B7[0])));
    }
    {
        u64 s = (u64)T1A0_GS->pl[p].f10 + n;
        if (s > 99999) {
            s = 99999;
        }
        T1A0_GS->pl[p].f10 = s;
    }
    {
        u64 s = (u64)T1A0_GS->pl[p].f3E + n;
        if (s > 5000) {
            s = 5000;
        }
        T1A0_GS->pl[p].f3E = s;
    }
    {
        u64 s = (u64)c->exp + (u32)n;
        if (s > 99999) {
            s = 99999;
        }
        c->exp = s;
    }
    if (lv >= 0x31) {
        int half = (((T1A0Tbl *)D_00378680)->next[0x31] - ((T1A0Tbl *)D_00378680)->next[0x30]) >> 1;
        if (T1A0_GS->pl[p].f10 < half) {
            return 0;
        }
        T1A0_GS->pl[p].f10 = MAX((u64)T1A0_GS->pl[p].f10, (u64)half) - half;
        if (!f) {
            func_001A0380(p);
        }
        return 0;
    }
    if (c->exp < next) {
        return 0;
    }
    l = (u8)(l + 1);
    r = func_0019F230(q->chara, l, 1);
    if (f) {
        return 1;
    }
    if (p) {
        k = 1;
    } else {
        k = 0;
    }
    h = T1A0_HP(k);
    old = h->f6 / T1A0_GS->pl[p].f3C;
    func_0019DA50(p, 1);
    if (old < h->f6 / T1A0_GS->pl[p].f3C) {
        func_00262740(p);
    }
    func_0019E2E0(p);
    func_001A0380(p);
    T1A0_GS->pl[p].f10 = MAX((u64)T1A0_GS->pl[p].f10, (u64)next) - next;
    k = 0;
    if ((u8)l % 3 == 0 && (u8)l < 0x13) {
        k = 1;
    }
    func_00201470(p, l, k, r);
    SPR(int, 0xD60) = 0;
    func_001CEF70(0x25, &D_00484350[p], 0, 0x204);
    return 1;
}
#pragma pop
