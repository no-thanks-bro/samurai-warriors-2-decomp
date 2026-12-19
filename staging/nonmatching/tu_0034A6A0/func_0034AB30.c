/* func_0034AB30 - NON-MATCHING: best 99.4% (4 bad, orig 338 / compiled 338 insns; batch 288,
 * version `best`); batch 278 (version `b278`): 97.9% (7 bad).
 * Batch 288 (3 forms, 33 versions + the pragma sweep): `for (k = 0, q = &v; k < 4; k++)` and
 * `vu0ApplyMatrix(q, ...)` (q = the packet pointer reused: not substituted, numbered as a
 * declared local) gives the matrix a1 and &v a2 - every register right. Left: an order
 * question (tools/regwhatif.py) - the original issues `lw v1, D_0039C4C0` before `addiu a2,
 * sp, 0x110` (&v), ours after; q = &v before the loop / in the other for-init order /
 * between the m[] stores / in the body gave 97.9-99.1%; a typed camera view for the matrix
 * and argument-order wrappers changed nothing (wrappers of vu0 inlines become calls).
 * (batch 278's text:)
 * against staging/tu_0034A6A0.c (a --variants file: the version below replaces the
 * function's placeholder there; t34a_w2 / t34a_out stay in the staging file). Diff class:
 * registers - the two loop-invariant arguments of the clip loop's vu0ApplyMatrix: the
 * original has the matrix (D_0039C4C0 + 0x180) in a1 and &v in a2, ours the other way round.
 * Everything else is the original's: the packet words through effect.c's pk_w2 shape
 * (t34a_w2), the constants hoisted and spilled by MWCC (sq / lq of 0x30000003 ...), the clip
 * test as an if-return inline (t34a_out), m[] and v's slots (m declared first), the strip's
 * address read before the first store of the inner loop (pk, through a T34ASub local: the
 * addu operand order), the header matrix through a post-incremented matrix pointer.
 * Tried (9 runs + the full pragma sweep, none better): declaration orders of e / i / ok / a /
 * p (120), the matrix pointer as (QVec *) + 0x18, (u32) + 0x180, &((QVec *)..)[0x18], a block
 * local w (97.0%), &v through a local pointer (97.9%), the loop as an inline t34a_clip
 * (82.0%), a found-index loop with `if (k < 4)` (95.0%), an ApplyMatrix copy with its asm
 * operands in (m, v, d) order (97.9%), v in a block of its own (97.9%).
 * Lead: the two invariants are hoisted by MWCC; their order may follow how the original
 * named the camera block (a typed D_0039C4C0 view with the matrix at 0x180?).
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py staging/tu_0034A6A0.c --variants staging/nonmatching/tu_0034A6A0/func_0034AB30.c --short
 */
//@ func_0034AB30 0x34ab30
typedef struct { QVec r[4]; } T34AMat;
//== best
void func_0034AB30(void)
{
    int done;
    Chara *b;
    T34AEnt *e;
    u32 i;
    int ok;
    Chara *a;
    u32 *p;
    u32 j;
    u32 k;
    void *m[4];
    QVec v;
    QVec *q;

    p = SPR(u32 *, 0x158);
    done = 0;
    for (i = 0; i < 2; i++) {
        e = &D_005F3480[(int)i];
        a = &D_00484350[(int)i];
        if (a->b198_1) {
            b = e->f08;
            ok = b != NULL && a->f11C != 0 && b->f11C != 0 && func_00278060(a) != 0 &&
                 !a->b19C_1 && !b->b19C_1 && !(a->m.f30->f18 & 0x8000000) &&
                 !(b->m.f30->f18 & 0x8000000) && (a->m.f30->f18 & 0x400000) &&
                 (b->m.f30->f18 & 0x400000);
            if (ok) {
                m[0] = (u8 *)func_00169350(a, 0x13) + 0x30;
                m[1] = (u8 *)func_00169350(a, 0x12) + 0x30;
                m[3] = (u8 *)func_00169350(e->f08, 0x13) + 0x30;
                m[2] = (u8 *)func_00169350(e->f08, 0x12) + 0x30;
                for (k = 0, q = &v; k < 4; k++) {
                    vu0ApplyMatrix(q, (u8 *)D_0039C4C0 + 0x180, m[k]);
                    if (t34a_out(&v)) {
                        ok = 0;
                        break;
                    }
                }
            }
        } else {
            ok = 0;
        }
        if (!ok) {
            func_0034A960(e);
        }
        if (e->f00 != 0) {
            if (!done) {
                done = 1;
                p = t34a_w2(p, 0x30000003, (u32)D_005F3B80);
                p = t34a_w2(p, 0x13000000, 0x51000003);
                p = t34a_w2(p, 0x50000000, (u32)D_0035C750);
                p = t34a_w2(p, 0x11000000, 0);
                p = t34a_w2(p, 0x10000000, 0);
                p = t34a_w2(p, 0, 0x14000000);
                p = t34a_w2(p, 0x10000004, 0);
                p = t34a_w2(p, 0x11000000, 0x6C040000);
                {
                    T34AMat *mm = (T34AMat *)p;
                    vu0CopyMatrix(mm++, (u8 *)D_0039C4C0 + 0x100);
                    p = (u32 *)mm;
                }
            }
            for (j = 0; j < 2; j++) {
                T34ASub *ss = &e->s[(int)j];
                T34APkt *pk = &ss->p[SPR(int, 0x150)];

                p = t34a_w2(p, 0x10000002, 0);
                p = t34a_w2(p, 0x11000000, 0x6C028000);
                q = (QVec *)p;
                if (j == 0) {
                    vu0CopyVector(q++, m[0]);
                    vu0CopyVector(q++, m[2]);
                } else {
                    vu0CopyVector(q++, m[1]);
                    vu0CopyVector(q++, m[3]);
                }
                p = (u32 *)q;
                p = t34a_w2(p, 0x3000000D, (u32)pk);
                p = t34a_w2(p, 0x11000000, 0x6C0D8002);
                p = t34a_w2(p, 0x10000000, 0);
                p = t34a_w2(p, 0, 0x17000000);
            }
        }
    }
    SPR(u32 *, 0x158) = p;
}
//== b278
void func_0034AB30(void)
{
    int done;
    Chara *b;
    T34AEnt *e;
    u32 i;
    int ok;
    Chara *a;
    u32 *p;
    u32 j;
    u32 k;
    void *m[4];
    QVec v;
    QVec *q;

    p = SPR(u32 *, 0x158);
    done = 0;
    for (i = 0; i < 2; i++) {
        e = &D_005F3480[(int)i];
        a = &D_00484350[(int)i];
        if (a->b198_1) {
            b = e->f08;
            ok = b != NULL && a->f11C != 0 && b->f11C != 0 && func_00278060(a) != 0 &&
                 !a->b19C_1 && !b->b19C_1 && !(a->m.f30->f18 & 0x8000000) &&
                 !(b->m.f30->f18 & 0x8000000) && (a->m.f30->f18 & 0x400000) &&
                 (b->m.f30->f18 & 0x400000);
            if (ok) {
                m[0] = (u8 *)func_00169350(a, 0x13) + 0x30;
                m[1] = (u8 *)func_00169350(a, 0x12) + 0x30;
                m[3] = (u8 *)func_00169350(e->f08, 0x13) + 0x30;
                m[2] = (u8 *)func_00169350(e->f08, 0x12) + 0x30;
                for (k = 0; k < 4; k++) {
                    vu0ApplyMatrix(&v, (u8 *)D_0039C4C0 + 0x180, m[k]);
                    if (t34a_out(&v)) {
                        ok = 0;
                        break;
                    }
                }
            }
        } else {
            ok = 0;
        }
        if (!ok) {
            func_0034A960(e);
        }
        if (e->f00 != 0) {
            if (!done) {
                done = 1;
                p = t34a_w2(p, 0x30000003, (u32)D_005F3B80);
                p = t34a_w2(p, 0x13000000, 0x51000003);
                p = t34a_w2(p, 0x50000000, (u32)D_0035C750);
                p = t34a_w2(p, 0x11000000, 0);
                p = t34a_w2(p, 0x10000000, 0);
                p = t34a_w2(p, 0, 0x14000000);
                p = t34a_w2(p, 0x10000004, 0);
                p = t34a_w2(p, 0x11000000, 0x6C040000);
                {
                    T34AMat *mm = (T34AMat *)p;
                    vu0CopyMatrix(mm++, (u8 *)D_0039C4C0 + 0x100);
                    p = (u32 *)mm;
                }
            }
            for (j = 0; j < 2; j++) {
                T34ASub *ss = &e->s[(int)j];
                T34APkt *pk = &ss->p[SPR(int, 0x150)];

                p = t34a_w2(p, 0x10000002, 0);
                p = t34a_w2(p, 0x11000000, 0x6C028000);
                q = (QVec *)p;
                if (j == 0) {
                    vu0CopyVector(q++, m[0]);
                    vu0CopyVector(q++, m[2]);
                } else {
                    vu0CopyVector(q++, m[1]);
                    vu0CopyVector(q++, m[3]);
                }
                p = (u32 *)q;
                p = t34a_w2(p, 0x3000000D, (u32)pk);
                p = t34a_w2(p, 0x11000000, 0x6C0D8002);
                p = t34a_w2(p, 0x10000000, 0);
                p = t34a_w2(p, 0, 0x17000000);
            }
        }
    }
    SPR(u32 *, 0x158) = p;
}
