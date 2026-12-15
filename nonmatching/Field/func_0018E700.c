/* func_0018E700 (0x18E700, 0x370, Field) -- PARKED, batch 219: best 91.7% (18 bad, 216 of 218 insns).
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/Field.c --variants nonmatching/Field/func_0018E700.c --short
   (Field.c has the prototypes of func_0018EA70 / func_0018F0F0 above it; only func_0018FF00 calls
   it, so it can be static once it matches).
   The stage objects (h->f10C entries with fB 0xFF, fA bit 0x40 clear) on the side between cell c
   and its neighbour m in direction k (k >= 4: the neighbour's side (k + 4) & 7), side 0 or 2 only,
   with the side's cell word in t: re-tested through func_0018F0F0 as func_0018EE10 does for all.
   Diff class: stack slots + branch form, the rest (loop, body) matches.
   What got it from 80.7% to 91.7%: t as `union { u16 w; u8 b[2]; }` - the original hoists the
   loads of t.b[0] / t.b[1] into s5 / s6 before the loop (a u8[2] array or a u16 viewed through
   a cast is re-read in every iteration).
   Left (not tried - the run cap was reached):
   1. m and t swap their stack slots (orig m 0x88, t 0x8C; ours m 0x8C, t 0x88): declare t
      before m (the first declared local gets the higher slot here).
   2. The NULL tests: the original has `beqz a, epilogue; bnez b, +3; b epilogue; ld ra` - the
      shape of `if (a == NULL || b == NULL) return;` (the || form's return block is a bare jump,
      so the a test is threaded to the epilogue); ours are two direct branches (two ifs).
   3. The switch's default `b epilogue` has a nop in its delay slot in the original, ld ra in
      ours (`default: return;`); `goto end` instead is threaded into the compare chain (worse,
      85.3%). Check this again after 2.
   Also tried: the a / b tests nested (`if (a != NULL) { if (b == NULL) return; ... }`): same. */
//@ func_0018E700 0x18e700
//== best
void func_0018E700(u8 *c, int k)
{
    StageHdr *h = D_0039C4E8;
    u32 n = h->f10A;
    u8 m[2];
    union { u16 w; u8 b[2]; } t;
    FldCell *a, *b;
    u8 d;
    int i;
    a = fld_cell(h, c);
    m[0] = c[0] + D_003772E0[k];
    m[1] = c[1] + D_00377300[k];
    b = fld_cell(h, m);
    if (a == NULL) {
        return;
    }
    if (b == NULL) {
        return;
    }
    if (k < 4) {
        t.w = *(u16 *)c;
    } else {
        k = (k + 4) & 7;
        t.w = *(u16 *)m;
    }
    switch (k) {
    case 0:
        d = 0;
        break;
    case 2:
        d = 1;
        break;
    default:
        return;
    }
    for (i = 0; i < n; i++) {
        StageHdrEnt *e = &h->f10C[i];
        if (e->fB == 0xFF && !(e->fA & 0x40) && (e->fA & 1) == d && e->f8 == t.b[0] && e->f9 == t.b[1]) {
            int r = func_0018F0F0((u8 *)e);
            if (D_0039C4E8->f10C[(u32)i].fA & 0x20) {
                if ((D_0058DBA0[0x278 + (i >> 3)] & (u8)(1 << (i % 8))) ? !(r != 0) : r) {
                    func_0018EA70(r);
                }
            } else if (r) {
                D_0058DBA0[0x278 + (i >> 3)] |= (u8)(1 << (i % 8));
                D_0058DBA0[0x508 + (i >> 3)] |= (u8)(1 << (i % 8));
            } else {
                D_0058DBA0[0x278 + (i >> 3)] &= (u8)~(u8)(1 << (i % 8));
                D_0058DBA0[0x508 + (i >> 3)] &= (u8)~(u8)(1 << (i % 8));
            }
        }
    }
}
