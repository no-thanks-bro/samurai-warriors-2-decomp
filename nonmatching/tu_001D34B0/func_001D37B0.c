/* func_001D37B0 (tu_001D34B0, 0x1850) - NON-MATCHING (batch 295 Part B): best 96.6% (57 bad of 1556)
 * against src/tu_001D34B0.c as it is now; the same 1556 instructions in the same order, class [regs].
 * The damage of attacker p's hit on o: func_0020E140's damage taken from the life of o's battle entry (and of
 * the officer entry e->f0C), the knock-down with its camera and messages, both characters' musou, the target
 * change, the effects and the counters. Returns the damage (an s16, copied without extension).
 *
 * WHAT IS LEFT - one register cycle, only in the second of the three expansions of t1d3_hit (on e->f0C, orig
 * 1D3CA0-1D3F28): the original has kill in v0, *dmg = v in v1, e->fB8 in a0, the entry in a1; ours a1 / v0 / v1 /
 * a0. The simplify order removes ascending numbers and colours backwards, so the original's kill is numbered
 * after the backend temp of (s16)v (r493), as the plain constant temp `addiu rN, 1` (r494) would be; ours folds that
 * temp into the 0 / 1 index temp k (r126), which is coloured last. In expansions 1 and 3 kill is the outer kill
 * (s2) and the copy `k = kill` stays - these match. So: something keeps kill (dead there) or the copy alive until
 * after the backend's copy propagation in expansion 2 only.
 * The unfilled `b; nop` at 1D3FBC says the dead result of that call is still a block there: (void)hit() or an
 * unused local gives it, a bare hit(); does not (66 bad).
 *
 * WHAT MADE THE REST MATCH: opt_rebuildconditionals off; kill = 0 before l = &e->f80; `-=` through *dmg; u8 n; the
 * product through an inline (operand order); the index's fB8 read through the Obj4F5940 view (the original loads
 * it again); int side passed as (u8)side; the declaration order kill, dmg, out, e, t.
 *
 * TRIED for the rest without effect (57 bad each): the result into a block local, a function local, has, k2,
 * a variable with an earlier web, kill with a save; kill through a pointer (inner local or directly); kill as a
 * parameter, enum / u32 kill and return type; k as ?:, if / else, an inline (4 forms), u32 / enum, kill instead of
 * 1 in either place; the record from an inline (6 forms); declaration, statement and init orders; e->fB8 in a
 * local; ~20 ways of using the dead result (if, switch, ?:, * 0); the full pragma sweep. Worse: s16 / s8 kill, dmg by
 * value, the setter outside the inline (its l is then spilled with sq), a wrapper inline (three levels: a call).
 * NEXT STEP: find what makes MWCC keep `dmove k, kill` in expansion 2 - with a miniature (t1d3_hit reduced to the
 * kill / k part, called three times, tools/od.sh and regwhatif.py --keep, stages 1 -> 2), not by more
 * variants of the whole function.
 * Re-run: tools/dk.sh python3 tools/mwcc_try.py src/tu_001D34B0.c --variants nonmatching/tu_001D34B0/func_001D37B0.c --short
 */
struct MotSet { u8 pad0[0x1C]; u8 f1C; /* 0x1C character id */ };
f32 func_0016BBE0(Chara *o);
int func_0016B680(Chara *o, f32 v);
void func_002EB0E0(u32 obj, int se);
void func_002DC6A0(Rec0F0 *r, Chara *a, Chara *b);
void func_0020DB80(T1D3E *e);
void func_0020EC00(T1D3E *e);
void func_003464E0(int k);
void func_00346390(int a, int b);
void func_0017D360(Unit88 *t, Unit88 *u, int a, int b, int c);
int func_0016B230(Chara *o);
void func_001692B0(Chara *o, QVec *v, int k);
void func_002AF8A0(QVec *p, int a, int b, f32 r);
void func_002690B0(int k);
void func_002691A0(int id);
void func_001A1CA0(int pl, int k);
void func_001A1E00(int pl, int k, int n);
void func_001A1F20(int a, int b);
extern int D_004FC4E8[];
typedef enum { T1D3_FALSE, T1D3_TRUE } T1D3Bool;
#define T1D3_288(o) (o)->m.fA8
#define T1D3_58(o) ((o)->f110->f1C == 0x3A)

static inline void t1d3_life(T1D3Life *l, s16 n) {
    l->f2 = (s16)MIN(l->f0, n) > 0 ? (s16)MIN(l->f0, n) : 0;
    if (l->f4 < l->f2) {
        l->f4 = l->f2;
    }
}
//== best
typedef struct { u8 pad0[0x4384]; u8 b0 : 1; } T1D3Gr;
typedef struct { u8 b[0x48]; } T1D348;
#pragma push
#pragma opt_rebuildconditionals off
static inline int t1d3_shr(int a, int b) { return a * b / 10; }
static inline int t1d3_hit(T1D3E *e, Chara *o, Chara *p, T1D3Mot *m, int h, s16 *dmg) {
    T1D3Life *l;
    int kill;
    u8 n;
    s16 v;
    kill = 0;
    l = &e->f80;
    v = e->f80.f2;
    if (v != 0) {
        if (h && T1D3_58(o)) {
            if (o->f1B8 > *dmg) {
                o->f1B8 -= *dmg;
            } else {
                o->f1B8 = 0;
            }
        } else if (v > *dmg) {
            v -= *dmg;
        } else if ((e->fB8 & 0x400) && !(e->fB8 & 0x800)) {
            v = 0;
            kill = 1;
        } else if (!p || p->f118 >= 0x3C) {
            *dmg = v > 0 ? v - 1 : 0;
            v = 1;
        } else if ((m->f28 & 0x100000) || T1D3_58(o)) {
            *dmg = v > 0 ? v - 1 : 0;
            v = 1;
        } else {
            *dmg = v;
            kill = 1;
            v = 0;
            if (e->fB8 & 0xC) {
                if (D_004E2F70[0] & 0x10) {
                    v = 1;
                    kill = 0;
                } else {
                    int k = (*(u32 *)(((Obj4F5940 *)e)->data + 0xB8) & 4) ? 0 : 1;
                    T1D3Gr *r = (T1D3Gr *)&((T1D348 *)&D_004DEAB0)[k];
                    if (!r->b0) {
                        r->b0 = 1;
                        n = e->fB1;
                        if (n > 0) {
                            func_002EB0E0(o->f14E, 6);
                            v = t1d3_shr(n * n + 1, l->f0);
                            kill = 0;
                        }
                    }
                }
            } else if (e->fB8 & 0x80) {
                T1D3E *pe = T1D3_E(p->f178);
                Unit88 *q = pe->f10;
                Unit88 *u = e->f10;
                u8 x;
                if (q && u && (u->flags & 0x2000) && (x = u->f79, q->f79 == x)) {
                    v = 1;
                    if (*dmg > 0) {
                        *dmg -= 1;
                    }
                    kill = 0;
                }
            }
        }
    }
    t1d3_life(l, v);
    return kill;
}
static inline void t1d3_target(T1D3E *e, T1D3E *t) {
    if (e->f08 != t) {
        e->fBC &= ~2;
    }
    e->f08 = t;
}
static inline void t1d3_cnt(int v) {
    u64 s = (u64)v + D_004E2FC8[0];
    if (s > 9999999) {
        s = 9999999;
    }
    D_004E2FC8[0] = s;
}
static inline void t1d3_cntdn(void) {
    u64 s = D_004E2FC8[0];
    D_004E2FC8[0] = (s > 1 ? s : 1) - 1;
}
static inline void t1d3_b3(Chara *o, int v) { o->b19C_3 = v; }
static inline int t1d3_fx(Chara *o, int i, int j, int kill) {
    if (i == 1) {
        func_0025C020((j >= 3) + 0xD, o);
    } else if (i == 3) {
        int fl = func_0016B230(o) ? 0x200 : 0;
        SPR(int, 0xD60) = 0;
        func_001CEF70((j >= 3) + 0x4D, o, 0, fl | 8);
    } else if (i == 4) {
        if (!kill) {
            SPR(int, 0xD60) = 1;
            func_001CE920((j >= 3) + 0x53, &o->f90, NULL, 8, o->f14E);
        }
    } else if (i == 5) {
        SPR(int, 0xD60) = 1;
        func_001CE920(0x56, &o->f90, NULL, 8, o->f14E);
    }
    return 1;
}

//@ func_001D37B0 0x1d37b0
s16 func_001D37B0(Chara *o, Chara *p, T1D3Mot *m, QVec *d, QVec *pos, u32 f, int g, int h, int i, int j) {
    int kill = 0;
    s16 dmg = 0;
    int out = 0;
    T1D3E *e = T1D3_E(o->f178);
    T1D3E *t;
    int fx = 0;
    int big = 0;
    int k2;
    int side;
    T1D3Bool has;
    if (p) {
        t = T1D3_E(p->f178);
    } else {
        t = NULL;
    }
    if (m->f2C & 0x200000) {
        o->b19F_0 = 1;
    }
    if (!(e->fB8 & 2)) {
        dmg = func_0020E140(t, e, m, f, g, i, j, &out);
        if (p && p->b19C_7) {
            dmg = dmg * func_0016BBE0(p);
        }
        {
            s16 dmg2 = dmg;
            has = e->f0C != NULL;
            if (has && !(e->fB8 & 0x800)) {
                kill = t1d3_hit(e, o, p, m, h, &dmg);
                if (T1D3_288(o) && T1D3_288(o)->f180 != 0xF) {
                    T1D3E *c = e->f0C;
                    if (o->f14E >= 2 || (m->f28 & 0x1000000)) {
                        dmg2 = c->f80.f0;
                    }
                    (void)t1d3_hit(c, o, p, m, h, &dmg2);
                }
            } else {
                kill = t1d3_hit(e, o, p, m, h, &dmg);
            }
        }
        if (kill) {
            if (p && p->f14E < 2 && !D_0039C4A8 && !(D_004E2F70[0] & 4) && !(D_004E2F70[0] & 2) && (e->fB8 & 0x80000)) {
                D_0039C4A8 = 0x78;
                func_0025CCE0();
                func_002DC6A0(&D_004C3F50[p->f14E], p, o);
                D_004FC4E8[0] = e->f10 - D_004E5BE0.unit;
            }
            o->b19F_4 = 1;
            if (o->f118 < 0x3C && p && p->b19E_3 && !o->b19E_4) {
                o->b19E_4 = 1;
            }
        }
        if (!(h && T1D3_58(o)) && f < 3) {
            Unit88 *u = e->f10;
            if (!p->b19C_1) {
                if (u && u->f7A == 3) {
                    func_0016B680(p, 1.0f);
                } else {
                    func_0016B680(p, dmg / 13.0f);
                }
            }
        }
        {
            T1D3E *q = T1D3_E(o->f178);
            T1D3Life *l = &q->f80;
            has = l->f2 < MIN(l->f0 / 4, 50);
            if (has) {
                func_0016B680(o, dmg / 0.8f);
            } else {
                has = l->f2 < MIN(l->f0 / 2, 100);
                if (has) {
                    func_0016B680(o, dmg / 1.6f);
                } else {
                    func_0016B680(o, dmg / 2.4f);
                }
            }
        }
        if (e->fB8 & 0x2000) {
            if (e->fB8 & 0x180) {
                func_0020DB80(e);
            } else {
                e->fB8 &= ~0x2000;
                e->fB8 |= 0x4000;
                func_0020EC00(e);
            }
        }
        if (t && (f == 0 || f == 2 || f == 3) && e->f10 && e->f10->f7A == 2 && !(e->f10->f84 & 0x200)) {
            has = e->f08 != NULL;
            if (has) {
                if (!(e->f08->fB8 & 0xC) || t1d3_rand() % 100 < 25) {
                    t1d3_target(e, t);
                }
            } else if (t->fB8 & 0x200) {
                t1d3_target(e, t);
            }
        }
        if ((e->fB8 & 0x10) && (D_004E2F70[0] & 8) && D_004E2DC8[0] == 2) {
            func_003464E0((e->fB8 & 4) ? 0 : 1);
        }
    }
    if (kill) {
        func_001D36F0(o);
        if (t && f != 4 && f != 5) {
          Unit88 *a = t->f10;
          Unit88 *u = e->f10;
          if (a && u) {
            if (D_004E2F70[0] & 8) {
                if (a->flags & 0x30) {
                    int b = 0;
                    switch (D_004E2DC8[0]) {
                    case 0:
                        b = 1;
                        break;
                    case 5:
                        b = e->f68 - D_004C7850[0] == 0x1FC;
                        break;
                    case 3:
                        b = e->f68 - D_004C7850[0] == 0x1FA;
                        break;
                    }
                    if (b) {
                        func_00346390((a->flags & 0x10) ? 0 : 1, 1);
                    }
                }
            } else {
                T1D3Bool z = T1D3_FALSE;
                if ((a->flags & 0x1800) && (t->fB8 & 0x80)) {
                    z = T1D3_TRUE;
                }
                func_0017D360(a, u, 1, e->fB8 & 0x80, z);
            }
        }
        }
        if (e->fB8 & 0x8000) {
            o->b19C_2 = 1;
            t1d3_b3(o, 0);
            *(s16 *)&o->pad12C[0] = 1;
            *(s16 *)&o->pad12C[2] = 1;
        }
    }
    if (i > 0 && j > 0) {
        if (i == 5) {
            if (out) {
                fx = t1d3_fx(o, i, j, kill);
            }
            big = 1;
        } else if (i != 2) {
            fx = t1d3_fx(o, i, j, kill);
        }
    }
    k2 = out ? 0 : kill;
    if (o->f118 == 0x3D || o->f118 == 0x3E || o->f118 == 0x3F) {
        pos = pos ? pos : &o->f90;
    } else {
        pos = &o->f90;
    }
    SPR(int, 0xD60) = 1;
    side = o->f14E;
    if ((side < 2 && D_004E2FC1[0]) || (p && p->f14E < 2 && D_004E2FC2[0])) {
        if (D_004E2F70[0] & 4) {
            func_001CE920(0xED, pos, d, 4, (u8)side);
            if (o->f14E < 2) {
                t1d3_cntdn();
            } else {
                t1d3_cnt(1);
            }
        }
    } else if (k2) {
        func_001CE920(3, pos, d, 0, (u8)side);
    } else if (h && T1D3_58(o) && o->f1B8 > 0) {
        SPR(int, 0xD60) = 1;
        func_001CE920(5, &o->f90, NULL, 8, o->f14E);
    } else if (!fx) {
        if (g == 1) {
            func_001CE920(4, pos, NULL, 8, (u8)side);
        } else if (g == 2) {
            func_001CE920(4, pos, NULL, 8, (u8)side);
        } else if (h) {
            if (T1D3_58(o)) {
                QVec a;
                QVec b;
                func_001692B0(o, &a, 0x15);
                vu0ScaleVector(&b, d, -1.0f);
                func_001CE920(1, &a, &b, 0, o->f14E);
            } else {
                func_001CE920(1, pos, d, 0, (u8)side);
            }
        } else if (big) {
            func_001CE920(0x55, pos, d, 0, (u8)side);
        } else {
            func_001CE920(2, pos, d, 0, (u8)side);
        }
    }
    if (!h) {
        func_002AF8A0(&o->f90, 4, 0x10, 500.0f);
    }
    if (f < 4 && p && p->f14E < 2) {
        int k = o->f178;
        func_002690B0(k);
        if (p->f14E == 0) {
            func_001A1CA0(0, k);
        } else {
            func_001A1CA0(1, k);
        }
    }
    if (p) {
        if (o->f14E < 2) {
            if (o->f14E == 0) {
                func_001A1E00(0, p->f178, dmg);
            } else {
                func_001A1E00(1, p->f178, dmg);
            }
        }
        if (kill) {
            func_001A1F20(o->f178, p->f178);
        }
    }
    if (kill) {
        func_002691A0(e->f68 - D_004C7850[0]);
    }
    return dmg;
}
#pragma pop
