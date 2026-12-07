/* func_00257A50 (0x257A50, 0xB20, tu_00257480) -- PARKED, batch 98: best 99.4% (4 bad,
   710 = 710 insns), 12 runs (templates scratch_98/ta50*.c, hand variants scratch_98/v*.c).
   Hit / weapon effect by table: for character o (player flag pl from func_0016B230, level byte
   0xD4) and id 0..0x82 it checks func_001CF3D0 for non-players, starts record a from
   D_00389D80[id].a / D_0038A1A0[id].a (a slot of group D_0038ACB0[id] when that is not 0x10:
   the group record D_005A42E0[grp] is created once, the slot gets pos / dir, a tu_002ECBE0
   handle for kind 0xD and a pooled copy of dir for id 0x75), record b from the .b columns, then
   culls pos against camera 0 (and camera 1 when chara 1 is active) and starts the third effect
   D_0038A5C0[id] (ids 0x65 / 0x69: three copies 120 degrees apart around dir), then
   func_00222FF0(D_0038AB90[id], pos) unless 7 and, for players on screen,
   func_00235B70(D_0038AC20[id]) unless 0x1F or camera 1's flag bit is set.
   Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_00257480.c --variants nonmatching/tu_00257480/func_00257A50.c --diff
   Exact: all code and registers. Left (diff class: stack slot only): the parameter pb is spilled
   to its 4-byte home at 0xEC (top of its 16-byte area); the original has a 16-byte slot at 0xE0
   (the docs/notes/research1.md section 8 residual).
   Keys found (each one run): int (not u8) kind / grp / lv (no andi re-masks); e declared before
   fl and grp before lv (s1 / s0, fp / s7); ok declared before pl (spill order); the camera
   matrix through a block-local pointer (HX_APPLY: the matrix address before &t); chara 1's
   flag through a block-local `Chara *c1` and camera 1's through `HxCam *c2` declared inside
   the `pl && !out && ...` test (lui / addiu / lb 0x198 and 0x230 unfolded at the use); the
   group-record create through a block-local `u32 f = D_0038A1A0[id].a;` (table address
   before the 0x20000000 constant); and for pl's slot: `int p = func_0016B230(o);` in the
   o block with `else pl = p;` after the fAC test - a copy between two named variables at a
   merge puts the spill in a 16-byte slot at +0 (pl alone gets a 4-byte home at 0xCC).
   Tried for pb (no change, all 0xEC): `register`, a function-scope copy `HxFx **q = pb`, the
   pb path through an inline taking `HxFx **out`, `pa = pb` reused for the b stores, one local
   `pp` set to pa then pb. Next idea: the same two-named-variables-at-a-merge shape for pb.
   Batch 115: effect.h's func_001CECA0 takes `void *b` now - `(int)dir` became `dir`, same score. */
//@ func_00257A50 0x257A50
#define HX_APPLY(i) { QVec *cm = ((HxCam *)D_004C4130)[i].mC0; vu0ApplyMatrix(&t, cm, pos); }
//== best
void func_00257A50(int id, HxFx **pa, HxFx **pb, HxSlot **ps, QVec *pos, QVec *dir, Chara *o) {
    QVec rm[4];
    QVec mt[4];
    QVec off;
    QVec t;
    int ok;
    int pl;
    int kind;
    int e;
    int fl;
    int grp;
    int lv;
    int out;
    f32 r;
    if (o != NULL) {
        int p = func_0016B230(o);
        lv = HX_D4(o);
        if (id == 0x45 || id == 0x48) {
            id += o->f182;
        }
        if (o->f118 == 0x3C && o->m.fAC != NULL) {
            pl = func_0016B230(o->m.fAC);
        } else {
            pl = p;
        }
    } else {
        pl = 0;
        lv = 0xF;
    }
    if (id < 0x83 && id < 0xFF) {
        if (pl == 0) {
            ok = func_001CF3D0(D_0038AA70[id], pos);
        } else {
            ok = 1;
        }
        if (ok) {
            if (pl) {
                fl = 0x200;
            } else {
                fl = 0;
            }
            kind = D_0038AB00[id];
            SPR(int, 0xD60) = kind;
            e = D_00389D80[id].a;
            if (e != 0x17E) {

                grp = D_0038ACB0[id];
                if (grp != 0x10) {
                    if (D_005A42E0[grp] == NULL) {
                        u32 f = D_0038A1A0[id].a;
                        D_005A42E0[grp] = (HxFx *)func_001CECA0(e, pos, dir, fl | 0x20000000 | f);
                    }
                    if (D_005A42E0[grp] != NULL) {
                        if ((*ps = func_00257520()) != NULL) {
                            (*ps)->pos = pos;
                            (*ps)->dir = dir;
                            (*ps)->grp = grp;
                            ok = 0;
                            if (kind == 0xD) {
                                vu0UnitMatrix(rm);
                                vu0CopyVector(&rm[3], pos);
                                (*ps)->snd = func_002ECC40(0x10, rm);
                            }
                            if (id == 0x75) {
                                if (D_0039C6DC > 1) {
                                    QVec *v = func_00257480(&(*ps)->vdir);
                                    vu0CopyVector(v, (*ps)->dir);
                                    (*ps)->dir = v;
                                } else {
                                    func_00257590(*ps);
                                    *ps = NULL;
                                }
                            }
                        }
                    }
                }
                if (ok) {
                    u32 f = D_0038A1A0[id].a;
                    if (f & 1) {
                        *pa = (HxFx *)func_001CECA0(e, pos, dir, fl | f);
                        if (id == 0x75) {
                            if (D_0039C6DC > 1) {
                                QVec *v = func_00257480(&(*pa)->f114);
                                vu0CopyVector(v, (*pa)->fF8);
                                (*pa)->fF8 = v;
                            } else {
                                (*pa)->f38 |= 8;
                                *pa = NULL;
                            }
                        }
                    } else {
                        func_001CECA0(e, pos, dir, fl | f);
                        *pa = NULL;
                    }
                } else {
                    *pa = NULL;
                }
            } else {
                *pa = NULL;
            }
            SPR(int, 0xD60) = 0;
            e = D_00389D80[id].b;
            if (e != 0x17E) {
                u32 f = D_0038A1A0[id].b;
                if (f & 1) {
                    *pb = (HxFx *)func_001CECA0(e, pos, dir, fl | f);
                } else {
                    func_001CECA0(e, pos, dir, fl | f);
                    *pb = NULL;
                }
            } else {
                *pb = NULL;
            }
            HX_APPLY(0);
            out = hx_clip_out(&t);
            {
                Chara *c1 = &D_00484350[1];
                if (c1->b198_1) {
                    HX_APPLY(1);
                    out = out && hx_clip_out(&t);
                }
            }
            if (kind == 0xD && (D_004E2F70[0] & 2)) {
                out = 1;
            }
            if (!out && (e = D_0038A5C0[id]) != 0x17E) {
                if (id == 0x64 || id == 9) {
                    if (lv == 5 || lv == 0xB) {
                        e = 0x68;
                    }
                } else if (id == 0xA) {
                    if (lv == 5 || lv == 0xB) {
                        e = 0x69;
                    }
                } else if (id == 0xB) {
                    if (lv == 5 || lv == 0xB) {
                        e = 0x6A;
                    }
                } else if (id == 0x1D) {
                    if (lv == 5 || lv == 0xB) {
                        e = 0x7D;
                    }
                } else if (id == 0x60) {
                    func_001CE7B0(0xBD, pos, dir, fl | D_0038A7D0[id]);
                } else if (id == 0x65 || id == 0x69) {
                    if (id == 0x65) {
                        r = 150.0f;
                    } else {
                        r = 130.0f;
                    }
                    vu0Normalize(&mt[2], dir);
                    vu0CopyVector(&mt[1], &D_00377170);
                    vu0OuterProduct(&mt[0], &mt[2], &mt[1]);
                    vu0Normalize(&mt[0], &mt[0]);
                    vu0CopyVector(&mt[3], (void *)0x70000030);
                    off.x = 0.0f;
                    off.y = 0.0f;
                    off.z = r;
                    off.w = 0.0f;
                    vu0Micro70(rm, (void *)0x70000000, 2.0943951f);
                    vu0MulMatrix(rm, rm, mt);
                    vu0ApplyMatrix(&off, rm, &off);
                    vu0AddVector(&off, pos, &off);
                    func_001CE7B0(e, &off, NULL, fl | D_0038A7D0[id]);
                    off.x = 0.0f;
                    off.y = 0.0f;
                    off.z = r;
                    off.w = 0.0f;
                    vu0Micro70(rm, (void *)0x70000000, -2.0943951f);
                    vu0MulMatrix(rm, rm, mt);
                    vu0ApplyMatrix(&off, rm, &off);
                    vu0AddVector(&off, pos, &off);
                    func_001CE7B0(e, &off, NULL, fl | D_0038A7D0[id]);
                    off.x = 0.0f;
                    off.y = 0.0f;
                    off.z = r;
                    off.w = 0.0f;
                    vu0ApplyMatrix(&off, mt, &off);
                    vu0AddVector(&off, pos, &off);
                    pos = &off;
                }
                if (D_0038A9E0[id]) {
                    func_001CE7B0(e, pos, dir, fl | D_0038A7D0[id]);
                } else {
                    func_001CE7B0(e, pos, NULL, fl | D_0038A7D0[id]);
                }
            }
            if (D_0038AB90[id] != 7) {
                func_00222FF0(D_0038AB90[id], pos);
            }
            if (pl && !out && D_0038AC20[id] != 0x1F) {
                HxCam *c2 = &((HxCam *)D_004C4130)[1];
                if (!c2->b230_0) {
                    func_00235B70(D_0038AC20[id]);
                }
            }
        }
    }
}
