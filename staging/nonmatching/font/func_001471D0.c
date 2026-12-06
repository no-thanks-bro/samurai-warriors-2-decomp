/* func_001471D0 (0x1471D0, 0x2E8, font.c) -- PARKED, batch 94: best 93.1% (13 bad, comp 188 vs
   orig 186 insns), 8 runs. Diff class: one load's addressing (+ the branch offsets it moves).
   The original tests the width table as `lw v0,0x18(s4)` (s4 = rec = D_00361E40, kept in a
   register across the loop; reloaded after each func_00146370 call), ours as lui + lw
   %lo(D_00361E40+0x18) and one more nop. Everything else is exact: the switch order
   ('\n', '\t', '[', ']' = the original's compare chain reversed), MAX(), the `<=` Shift-JIS
   ranges, `code = (u8)c`, the float temp t, `rec` declared before x / max / h and assigned
   just before the loop. The `rec->wtab` spellings tried give no reload or another register.
   Idea not tried (batch 94 found it on func_00146630 after this one was parked): the
   original's loads go through the context member - there `c.rec->cw` instead of a local
   `rec->cw` fixed the schedule; try spellings that read the table through a member /
   pointer expression rather than the local, e.g. `((FontRec *)D_00361E40)->wtab`.
   Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/font.c --variants staging/nonmatching/font/func_001471D0.c --short
   What it does: the width (returned, and *pw) and height (*ph) of text str at the current
   size (lines split at '\n', the widest line counts; "[nn" colour codes skipped; 0xF0 icons
   count the cell width). */
//@ func_001471D0 0x1471D0
//== best
int func_001471D0(void *str, int *pw, int *ph) {
    u8 *s = str;
    FontRec *rec;
    int x = 0;
    int max = 0;
    int h = 0;
    f32 fw = D_0047C0A0.w;
    FontState *fs = &D_0047C0A0;
    int c;
    int code;
    f32 t;

    if (*s != 0) {
        h = fs->h;
    }
    rec = D_00361E40;
    while ((c = *s) != 0) {
        switch (c) {
        case '\n':
            x = MAX(x, max);
            max = x;
            x = 0;
            h += fs->lh;
            break;
        case '\t':
            break;
        case '[':
            s += 2;
            break;
        case ']':
            break;
        default:
            if (c >= 0x20 && c < 0x7F) {
                code = (u8)c;
            } else if (FN_SJIS(c)) {
                s++;
                code = 0x40;
            } else {
                if (c == 0xF0) {
                    s++;
                    x += (int)fw;
                }
                break;
            }
            if (D_00361E40[0].wtab == NULL || D_0047C0A0.b0) {
                x += (int)((f32)rec->cw * fw / 20.0f);
            } else if (D_0047C0A0.b1) {
                x += 12;
            } else {
                t = (f32)(rec->cw * rec->wtab[func_00146370(rec, code)] / rec->gw);
                x += (int)(t * fw / 20.0f);
            }
            break;
        }
        s++;
    }
    x = MAX(x, max);
    if (pw != NULL) {
        *pw = x;
    }
    if (ph != NULL) {
        *ph = h;
    }
    return x;
}
