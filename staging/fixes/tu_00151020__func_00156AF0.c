/* func_00156AF0 (tu_00151020, 0x3C0) - batch 326 Part F: MATCH (was 99.6%).
 * What it is: One step after a character's action change: the speed and the callbacks of the old and new action's flags, the players' looped sound, and a clone called up by the action's attack.
 *
 * What fixed it: the clone's address comes from the unit's own inline side_ch() (defined above
 * func_00153B50 since batch 293), which leaves `addiu a1, v0, 0x89` behind the symbol's %lo.
 * No edit outside the function: the head holds its one inline, five prototypes and that of the static
 * func_00158D40 that is defined further down. */
void func_001D5000(Chara *o);                  /* tu_001D34B0.c */
void func_001D5150(Chara *o);                  /* tu_001D34B0.c */
void func_001D51D0(Chara *o);                  /* tu_001D34B0.c */
void func_00148DC0(void *inst, void *mdl);     /* tu_00147B30.c */
void func_002DCC40(Chara *o);                  /* tu_002DC670.c */
inline void set_b19F_3(Chara *o, int v) {
    o->b19F_3 = v;
}
static void func_00158D40(Chara *o, u8 kind, u8 k);

//@ func_00156AF0 0x156af0
//== fix
void func_00156AF0(Chara *o) {
    Mov *mv = &o->m;
    Act *b = o->m.f34;
    Act *a = o->m.f30;
    Atk *q = a->f14;
    Atk *bq;
    if (q && (b->f18 & 0x20)) {
        if (q->f28 & 1) {
            mv->f44 = 0.0f;
        } else if (q->f28 & 0x80) {
            if (!(mv->f44 <= 0.0f)) {
                mv->f44 *= 0.5f;
            } else {
                mv->f44 = 0.0f;
            }
        }
    }
    bq = b->f14;
    if (q && bq && (bq->f28 & 0x80) && (q->f28 & 1)) {
        mv->f44 = 0.0f;
    }
    if (!(b->f18 & 0x40) && (a->f18 & 0x40)) {
        mv->f4C = 0.0f;
        func_001D5000(o);
    }
    if (!(b->f18 & 0x200000) && (a->f18 & 0x200000)) {
        func_001D5150(o);
    }
    if ((b->f18 & 0x200000) && !(a->f18 & 0x200000)) {
        func_001D51D0(o);
    }
    if (o->f14E < 2) {
        if (o->f128 == -1) {
            if ((u32)(a->f00 - 0x6D) < 2) {
                int id = func_002EACD0(0x23A, 0, &o->f40);
                o->f128 = id;
                if (id != 0x107) {
                    func_002E9E20(id, 270.0f, 600.0f, 2000.0f, 2250.0f, 1.0f);
                }
            }
        } else if (a->f00 != 0x6D && a->f00 != 0x6E) {
            if (o->f128 != 0x107) {
                func_002E9ED0(o->f128);
            }
            o->f128 = -1;
        }
        if (o->f11C) {
            if (b && b->f14 && (b->f14->f1C & 1)) {
                func_00148DC0((void *)o->f11C, *(void **)(o->f11C + 0x1E8));
            }
            if (b && (b->f1C & 0x20000)) {
                func_00148DC0((void *)o->f11C, *(void **)(o->f11C + 0x1E8));
            }
        }
    }
    if (q && !o->b19C_7) {
        if (q->f2C & 0x1000000) {
            func_002EB0E0(o->f14E, 0x239);
        }
        if (o->f14E < 2) {
            if (q->f2C & 0x40000000) {
                int i;
                for (i = 0; i < 3; i++) {
                    Chara *c = side_ch(o->f14E, i);
                    if (c && !c->b198_1) {
                        func_00158D40(o, 2, i);
                        o->f196 = 1;
                        break;
                    }
                }
            }
            if (q->f2C & 0x40) {
                o->f157 = 0;
                o->f194 = 0;
            }
        }
    }
    if (!(a->f18 & 0x800)) {
        set_b19F_3(o, 0);
    }
    func_002DCC40(o);
}
