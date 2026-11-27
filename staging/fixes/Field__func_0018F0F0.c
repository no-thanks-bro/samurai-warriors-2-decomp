/* FIX for func_0018F0F0 (Field.c) - reread study, 2026-11-28 (docs/notes/reread_study.md).
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py src/Field.c --variants staging/fixes/Field__func_0018F0F0.c --short
 * Score: MATCH (0 bad, 114/114 insns; whole unit with this substituted: every tagged function
 * MATCH, --data clean). Was 93.9% (parked nonmatching/Field/func_0018F0F0.c).
 * Cause of the stack re-read of c[1] inside fld_cell(h, c): the caller's n[1] sum reads c[1]
 * through a POINTER to the local array (`u8 *q = c; ... q[1]`), c[0] directly. A load through a
 * pointer is killed by any later store (here the stores n[0] / n[1] to the other local array);
 * a load of the named array element is not, so fld_cell reuses c[0] (t0) and reloads c[1].
 * (c[0] and c[1] both through q reloads both: 115 insns; stores through q do not matter -
 * q[0] = p[8]; q[1] = p[9]; with n[0] = c[0] ...; n[1] = q[1] ... matches too.)
 * To apply: replace the INCLUDE_ASM line of func_0018F0F0 in src/Field.c with everything after
 * the //== line, INCLUDING the #pragma push / opt_rebuildconditionals off / pop around it.
 * No shared declaration changes.
 */
//@ func_0018F0F0 0x18f0f0
//== fix
#pragma push
#pragma opt_rebuildconditionals off
int func_0018F0F0(u8 *p)
{
    StageHdr *h = D_0039C4E8;
    u8 fl = p[0xA];
    int s = (fl & 0x80) != 0;
    int d;
    u8 c[2], n[2];
    u8 *q = c;
    FldCell *a, *b;
    int r;
    if (!(fl & 1)) {
        d = 0;
    } else {
        d = 2;
    }
    c[0] = p[8];
    c[1] = p[9];
    n[0] = c[0] + D_003772E0[d];
    n[1] = q[1] + D_00377300[d];
    a = fld_cell(h, c);
    b = fld_cell(h, n);
    if (a == NULL || b == NULL) {
        return 0;
    }
    {
        u32 x = a->f10 & b->f10;
        u32 o = a->f10 | b->f10;
        if (o & 0x2000000) {
            return 0;
        }
        if ((x & 0x40) && !(o & 0x1000000)) {
            return 0;
        }
    }
    r = func_0018FAC0(h, c, d, 0);
    return s ? r : !(r != 0);
}
#pragma pop
