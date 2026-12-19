/* func_0023C070 - NON-MATCHING (batch 258): best 89.4% (65 bad of 508) against
 * src/tu_0023BAE0.c as it is now (promoted in batch 253; 89.4% in staging too). Opens the message window of D_004C90A0's kind: kind 0
 * the plain frame (slot 2, frame f0 mapped from the second digit), kind 2 the event frame
 * (slot 2, layout 2 for voice 6 else 1, moved up for a two-line text), kind 1 the portrait
 * window (slot 4: the speaker's name pair and portrait), kind 3 slot 3's fields; then lays the
 * text out (func_001475B0 / func_001B5390) and shows the slot; play = start the voice.
 * Diff class: s-register rotation only, plus the schedule it causes - the original has the
 * block pointer m in s3, play s2, the case-2 voice id and the case-1 unit record u in s4; ours
 * m s4, play s3, id / u s2 (slot s0, skip s1, h s5 agree). The rest of the 65 bad lines: the
 * case-1 head (the record address computed in another order) and the case-3 stores
 * (the original loads in the order 11C 12E 12C 13C 140 138 144 130 128 but that source order
 * gives the base a3 instead of t0; the member order below gives t0 and the stores right
 * except 2ED / 2EA).
 * Found on the way (keep): slot 2's sub-record through `T23BS2 *const s = D_004E5600` inside
 * the inline (the original's addiu base + sb/lbu 1(base)), the layout as if / else-if
 * `f1 == 1 || f1 == 2` (addiu -1; sltiu 2), h set after func_001B57B0 (89.4 vs 85.1),
 * the '\n' scan as an index loop (the original reloads buf[i]), u->f2 read into a local
 * before the if, two const base pointers per case-1 arm, case 3 through a const base with
 * f2EC / f2F0 / f2EF written through the global.
 * Tried (12 runs): m as const / plain pointer / the global itself (#define), its place among
 * skip / slot (no effect), id block-local / at function scope / declared apart, case 1 as an
 * inline taking u as an argument expression (no effect), 5 case-3 store orders, a nested
 * case-3 block, the scan as for-pointer / while, the layout through a caller const pointer
 * (an inline in an inline is not expanded: 227 insns), and the full pragma sweep (no change).
 * Lead: the guide's "hoisted constant address takes the highest s-register" with block
 * locals above it fits the original exactly (h s5, id / u s4, m s3, play s2, skip s1,
 * slot s0) - find the spelling that makes MWCC hoist &D_004C90A0 itself.
 * Batch 253 (the lead, three runs as the queue allowed, 12 versions): m as the global itself
 * (#define, not hoisted: 531 insns, 74%), id block-local in case 2 (89.0%), m non-const
 * (87.5%), id and u at function scope declared before / after m, m declared last, play
 * copied into a local declared last - all 89.4%, the same rotation. Not hoisted by any
 * spelling tried; open.
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_0023BAE0.c --variants nonmatching/tu_0023BAE0/func_0023C070.c --short
 */
//@ func_0023C070 0x23C070
//== best
/* set slot 2's layout (0 one frame, 1 / 2 the event frames) and place it (two: the text has
   two lines) */
static inline void t23b_open(int lay, int two)
{
    T23BS2 *const s = D_004E5600;

    s->f1 = lay;
    if (s->f1 == 0) {
        func_001B57B0(2, 6, 2, 16, 16);
        if (D_004E5BD8[0] == 1) {
            func_001B5750(2, 0, 0xCC, 0);
        } else {
            func_001B5750(2, 0, 0x120, 0);
        }
        func_001B5780(2, 0x200, -1);
    } else if (s->f1 == 1 || s->f1 == 2) {
        int h;

        func_001B57B0(2, 4, 4, 10, 10);
        h = 0x1C;
        if (D_004E5BD8[0] == 1) {
            int y = 0xB4;

            if (two) {
                y -= 0x1A;
                h += 0x18;
            }
            func_001B5750(2, -14, y, 0);
        } else {
            int y = 0x100;

            if (two) {
                y -= 0x1A;
                h += 0x18;
            }
            func_001B5750(2, -14, y, 0);
        }
        func_001B5780(2, 0x21C, h);
    } else {
        func_001B57B0(2, 6, 2, 16, 16);
        if (D_004E5BD8[0] == 1) {
            func_001B5750(2, 0, 0xCC, 0);
        } else {
            func_001B5750(2, 0, 0x120, 0);
        }
        func_001B5780(2, 0x200, -1);
    }
}

void func_0023C070(int play)
{
    u8 buf[0x100];
    int id;
    T23BMsg *const m = &D_004C90A0;
    int skip = 0;
    int slot = 3;

    switch (m->f14C) {
    case 0:
        switch (m->f10C) {
        case 0:
            D_004E5600[0].f0 = 3;
            break;
        case 1:
            D_004E5600[0].f0 = 0;
            break;
        case 2:
            D_004E5600[0].f0 = 1;
            break;
        case 3:
            D_004E5600[0].f0 = 2;
            break;
        default:
            D_004E5600[0].f0 = 3;
            break;
        }
        t23b_open(0, 0);
        D_004E5600[0].f3 = m->f134;
        slot = 2;
        if (play) {
            func_00244430(m->f110);
        }
        break;
    case 2: {
        int two;
        u8 *p;
        int i;

        id = m->f110;
        func_001475B0(m->text, buf, 0x154, NULL, NULL);
        two = 0;
        for (i = 0; buf[i] != 0; i++) {
            if (buf[i] == '\n') {
                two = 1;
                break;
            }
        }
        if (id == 6) {
            t23b_open(2, two);
        } else {
            t23b_open(1, two);
        }
        slot = 2;
        if (play) {
            func_00244430(id);
        }
        break;
    }
    case 1: {
        int side = m->f118;
        T23BUb *u = &((T23BUb *)D_004C7850[0])[m->f114];
        u16 name;
        u16 w;

        D_004E55FC[0] = side;
        name = func_0019CDF0(u->f0);
        w = u->f2;
        if (side == 0) {
            T23BS4 *const s4 = &D_004E5030;
            u16 *const pf = &D_004E55F8[0];

            s4->f5C0 = w;
            s4->f5C2 = name;
            *pf = m->f11C + (m->f120 << 8);
            *pf &= 0x7FFF;
        } else {
            T23BS4 *const s4 = &D_004E5030;
            u16 *const pf = &D_004E55F8[1];

            s4->f5C4 = w;
            s4->f5C6 = name;
            *pf = m->f11C + (m->f120 << 8);
            *pf &= 0x7FFF;
        }
        slot = 4;
        if (play && m->f110 >= 0) {
            func_00244360(m->f110);
        }
        break;
    }
    case 3: {
        T23BS3 *const s3 = &D_004E4D30;

        D_004E4D30.f2EC = m->f11C;
        s3->f2ED = m->f128;
        s3->f2E8 = m->f12C;
        s3->f2EA = m->f12E;
        s3->f2EE = m->f130;
        s3->f2E0 = m->f138;
        s3->f2E4 = m->f13C;
        D_004E4D30.f2F0 = m->f140;
        D_004E4D30.f2EF = m->f144 / 50;
        skip = 1;
        break;
    }
    default:
        return;
    }
    if (skip) {
        func_001B6640(slot);
        func_001B68B0(slot);
    } else {
        if (m->f14C != 2) {
            func_001475B0(m->text, buf, 0x154, NULL, NULL);
        }
        func_001B5390(slot, buf, 0);
        func_001B6640(slot);
        func_001B68B0(slot);
        m->f148 = slot;
    }
}
