/* func_0025F040 (0x25F040, 0xE70): mode 2's step of SecretsScene, the two-character duel
   (a = s->p28, b = s->p2C).
   Cameras 0 / 1 from the keys while step < 5 (b's key from the motion type's set
   T25CFile.mkeys when b is no player), then two 8-case switches: s->step drives a
   (jtbl_0038BC20), s->f20 drives b (jtbl_0038BC00); the tail runs both characters and, when one
   has motion type 4, its three companion objects D_00484350[0x89 + side * 3 + i].

   TWO EDITS OUTSIDE THE FUNCTION (without the first one this file scores 98.3%):
   1. src/tu_0025CDA0.c, the declaration above T25C_CAM becomes const:
        extern const u8 D_00378000[];       (now: extern u8 D_00378000[];)
      Its other user, func_0025E8B0, still matches with it.
   2. config/units.csv, the .rodata range of tu_0025CDA0: 0x38BBE0-0x38BC40 (now ..-0x38BC00),
      for the jump tables of the two switches.
   The function stays global (SecretsScene.c's func_001FA370 calls it).

   MATCH (batch 306 Part A, 921 / 921). What decided it:
   - `s->f45 = 1; if (D_00378000[ch])` with the table const: the load may then pass the byte
     store, which goes into the branch's delay slot, and the load is numbered after the 1. With
     a plain u8 table the store stays in front (98.3%); a local read before the store swaps
     v0 / v1 (99.2%); the comma condition costs a 16-byte stack home (99.8%);
   - `#pragma opt_rebuildconditionals off` around the function for the `daddiu v0, zero, 0x3E` of
     b's motion-type fallback, with the tail's two motion types as a written `?:` (t25c_mt);
   - from batch 287: `int cb = pl[b->f14E].chara;` as its own statement, `int i;` before
     `Chara *c;`, the motion type mapped by the u8 inline t25c_mk, the int `side` local, e2 / e1
     as int locals, camera 0's eye as `&D_004C42F0`. */

static inline void t25c_b19D_5(Chara *c, int v) {
    c->b19D_5 = v;
}
/* the motion type's key set: 0x1A..0x23 = 0..9, 0x26 = 10, 0x2A = 11 */
static inline u8 t25c_mk(u8 m) {
    if (m >= 0x1A && m <= 0x23) {
        m -= 0x1A;
    } else if (m == 0x26) {
        m = 10;
    } else if (m == 0x2A) {
        m = 11;
    }
    return m;
}
extern QVec D_004C42F0;             /* .bss camera 0's eye (T25C_CAM[0].eye) */
/* the motion type as a conditional expression (tu_00240CE0.c's t240_id form) */
static inline u8 t25c_mt(Chara *c) {
    return c->f110 ? ((T25CMot *)c->f110)->f1C : 0x3E;
}
//@ func_0025F040 0x25f040
//== fix
#pragma push
#pragma opt_rebuildconditionals off
int func_0025F040(T25CScene *s) {
    QVec pos;
    Chara *a;
    Chara *b;
    int ch;
    int k;
    int side;
    int d;
    int e2;
    int e1;
    int fl;
    int i;
    Chara *c;
    f32 spa;
    f32 spb;
    f32 sp;
    a = s->p28;
    b = s->p2C;
    ch = ((GameState *)&D_004DEAB0)->pl[a->f14E].chara;
    if (s->step < 5) {
        T25CKey *key;
        s->f04 = 0;
        key = (T25CKey *)((u8 *)s->buf + s->buf->keys + ch * 0x140 + s->f04 * 0x20);
        func_0025CF00(func_0025CDA0(0), key, a, &a->f40);
        s->f04 = 1;
        if (b->f14E <= 1) {
            int cb = ((GameState *)&D_004DEAB0)->pl[b->f14E].chara;
            key = (T25CKey *)((u8 *)s->buf + s->buf->keys + cb * 0x140 + s->f04 * 0x20);
        } else {
            u8 t;
            if (b->f110) {
                t = ((T25CMot *)b->f110)->f1C;
            } else {
                t = 0x3E;
            }
            key = (T25CKey *)((u8 *)s->buf + s->buf->mkeys + t25c_mk(t) * 0x40 + s->f04 * 0x20);
        }
        func_0025CF00(func_0025CDA0(1), key, b, &b->f40);
    }
    spa = s->dt;
    k = a->f182;
    spb = spa;
    if (k == 2) {
        d = 0x15B;
    } else if (k == 1) {
        d = 0x156;
    } else {
        d = 0x151;
    }
    e2 = 0x142;
    e1 = 0x161;
    if (s->f44) {
        s->f20 = 0;
        s->f44 = 0;
    }
    s->f04 = 0;
    side = a->f14E;
    if (side == 0) {
        fl = 0x40;
    } else {
        fl = 0x80;
    }
    switch (s->step) {
    case 0:
        s->step++;
        s->t0 = 0.0f;
        break;
    case 1:
        if (25.0f <= s->t0) {
            s->step++;
            s->t0 = 0.0f;
        }
        break;
    case 2:
        if (b->f14E <= 1) {
            SPR(int, 0xD60) = 7;
            func_001CEE10((struct FxN2 *)&s->fx0, 0x161, &T25C_CAM[a->f14E].eye, (int)&D_0036C7A0[s->f04], fl | 0x221);
            SPR(int, 0xD60) = 8;
            func_001CEE10((struct FxN2 *)&D_0057E7D0[a->f14E], 0x142, &T25C_CAM[a->f14E].eye, 0, fl | 0x324);
        } else {
            SPR(int, 0xD60) = 7;
            func_001CEE10((struct FxN2 *)&s->fx0, 0x161, &D_004C42F0, (int)&D_0036C7A0[s->f04], 0x40 | 0x221);
            SPR(int, 0xD60) = 8;
            func_001CEE10((struct FxN2 *)&D_0057E7D0[0], 0x142, &D_004C42F0, 0, 0x40 | 0x324);
        }
        s->step++;
        s->t0 = 0.0f;
        break;
    case 3:
        spa *= 0.054545455f;
        func_00217B20(&s->e[0], s->dt);
        if (55.0f <= s->t0) {
            s->step++;
            s->t0 = 0.0f;
        }
        break;
    case 4:
        spa = 0.0f;
        if (s->f20 == 4) {
            s->f3C = func_0025CFE0(a);
            s->f40 = func_0025CFE0(b);
            func_0025D480(a, b);
            func_0025D680(s, T25C_CAM);
            s->f45 = 1;
            if (D_00378000[ch]) {
                QVec *m7 = func_00169350(a, 7);
                QVec *m6 = func_00169350(a, 6);
                vu0SubVector(&pos, &m6[3], &m7[3]);
                vu0ScaleVector(&pos, &pos, 0.5f);
                vu0AddVector(&pos, &pos, &m7[3]);
                SPR(int, 0xD60) = 9;
                func_001CE720(D_00377F90[ch], &pos, NULL, 0x220);
                m7 = func_00169350(b, 7);
                m6 = func_00169350(b, 6);
                vu0SubVector(&pos, &m6[3], &m7[3]);
                vu0ScaleVector(&pos, &pos, 0.5f);
                vu0AddVector(&pos, &pos, &m7[3]);
                func_001CE720(D_00377F90[ch], &pos, NULL, 0x220);
            } else {
                SPR(int, 0xD60) = 9;
                func_001CEB30(D_00377F90[ch], &D_004C42F0, NULL, 0x228);
            }
            s->step++;
            s->t0 = 0.0f;
        } else if (25.0f <= s->t0 && s->f20 == 8) {
            t25c_b19D_5(a, 0);
            s->step++;
            s->t0 = 0.0f;
            s->step++;
            s->t0 = 0.0f;
        }
        break;
    case 5:
        spa = 0.0f;
        if (60.0f <= s->t0) {
            s->step++;
            s->t0 = 0.0f;
        }
        break;
    case 6:
        s->tend = 15.0f + s->t2;
        if (D_004E2F70[0] & 2) {
            func_0017A020((MmCam *)T25C_CAM, 0);
        } else {
            func_00179EC0((MmCam *)T25C_CAM);
        }
        t25c_load(&T25C_CAM[0], &D_005BDC20[0]);
        s->f45 = 0;
        D_0039BF80 = 8;
        func_0025D030(a, s->f34);
        SPR(int, 0xD60) = 0;
        func_001CEF70(d, a, 10, fl | 0x208);
        func_0025C020(4, a);
        if (k == 2) {
            int g = fl | 0x325;
            SPR(int, 0xD60) = 9;
            D_0057E0A0[a->f14E][0] = func_001CEB30(0x163, (u8 *)D_0039C4C0 + 0x1C0, 0, g);
            D_0057E0A0[a->f14E][1] = func_001CEB30(0x163, (u8 *)D_0039C4C0 + 0x1C0, 0, g);
        } else if (k == 1) {
            SPR(int, 0xD60) = 9;
            D_0057E0A0[a->f14E][0] = func_001CEB30(0x162, (u8 *)D_0039C4C0 + 0x1C0, 0, fl | 0x325);
            D_0057E0A0[a->f14E][1] = 0;
        }
        s->step++;
        s->t0 = 0.0f;
        D_004E2F70[0] &= ~0x200;
        break;
    case 7:
        func_001645D0((T161Rec *)&D_004C3F50[side], s->dt, 60.0f);
        break;
    }
    s->f04 = 1;
    side = b->f14E;
    if (side == 0) {
        fl = 0x40;
    } else {
        fl = 0x80;
    }
    switch (s->f20) {
    case 0:
        s->f20++;
        s->t1 = 0.0f;
        break;
    case 1:
        if (25.0f <= s->t1) {
            s->f20++;
            s->t1 = 0.0f;
        }
        break;
    case 2:
        if (side <= 1) {
            SPR(int, 0xD60) = 7;
            func_001CEE10((struct FxN2 *)&s->fx1, e1, &T25C_CAM[b->f14E].eye, (int)&D_0036C7A0[s->f04], fl | 0x221);
            SPR(int, 0xD60) = 8;
            func_001CEE10((struct FxN2 *)&D_0057E7D0[b->f14E], e2, &T25C_CAM[b->f14E].eye, 0, fl | 0x324);
        } else {
            SPR(int, 0xD60) = 7;
            func_001CEE10((struct FxN2 *)&s->fx1, e1, &D_004C42F0, (int)&D_0036C7A0[s->f04], 0x80 | 0x221);
            SPR(int, 0xD60) = 8;
            func_001CEE10((struct FxN2 *)&D_0057E7D0[1], e2, &D_004C42F0, 0, 0x80 | 0x324);
        }
        s->f20++;
        s->t1 = 0.0f;
        break;
    case 3:
        spb *= 0.054545455f;
        func_00217B20(&s->e[1], s->dt);
        if (s->e[1].t <= 0.0f) {
            D_004E2F70[0] |= 0x200;
        }
        if (55.0f <= s->t1) {
            s->f20++;
            s->t1 = 0.0f;
        }
        break;
    case 4:
        s->f20++;
        s->t1 = 0.0f;
        spb = 0.0f;
        break;
    case 5:
        spb = 0.0f;
        if (60.0f <= s->t1) {
            s->f20++;
            s->t1 = 0.0f;
        }
        break;
    case 6:
        SPR(int, 0xD60) = 0;
        func_001CEF70(d, b, 10, fl | 0x208);
        func_0025C020(4, b);
        if (b->f14E <= 1) {
            if (k == 2) {
                int g = fl | 0x325;
                SPR(int, 0xD60) = 9;
                D_0057E0A0[b->f14E][0] = func_001CEB30(0x163, (u8 *)D_0039C4C0 + 0x1C0, 0, g);
                D_0057E0A0[b->f14E][1] = func_001CEB30(0x163, (u8 *)D_0039C4C0 + 0x1C0, 0, g);
            } else if (k == 1) {
                SPR(int, 0xD60) = 9;
                D_0057E0A0[b->f14E][0] = func_001CEB30(0x162, (u8 *)D_0039C4C0 + 0x1C0, 0, fl | 0x325);
                D_0057E0A0[b->f14E][1] = 0;
            }
        }
        func_0025D030(b, s->f38);
        s->f20++;
        s->t1 = 0.0f;
        break;
    case 7:
        if (side <= 1) {
            func_001645D0((T161Rec *)&D_004C3F50[side], s->dt, 60.0f);
        }
        break;
    default:
        spb = 0.0f;
        break;
    }
    func_00150660(a, (QVec *)0x700000C0, 0);
    func_0015EE50(a, spa, 1.0f);
    if (b->f14E <= 1) {
        func_001769A0(b->f14E);
        b->f13C &= 4;
    }
    func_0015EE50(b, spb, 1.0f);
    if (t25c_mt(a) == 4) {
        sp = spa;
        c = a;
    } else if (t25c_mt(b) == 4) {
        sp = spb;
        c = b;
    } else {
        c = NULL;
    }
    if (c != NULL) {
        for (i = 0; i < 3; i++) {
            Chara *o = &D_00484350[i + (c->f14E * 3 + 0x89)];
            if (o != NULL && o->b198_1 && o->f15A == 3) {
                func_0015EE50(o, sp, 1.0f);
            }
        }
    }
    func_00217B70(&s->e[0], func_0025CDA0(0), a->f14E, 1);
    func_00217B70(&s->e[1], func_0025CDA0(1), b->f14E, 1);
    func_001CF1F0();
    return 1;
}
#pragma pop
