/* FIX (batch 68 study, docs/notes/batch68.md): func_001589F0 (0x1589F0, 0x350, VU0) MATCHES.
   Replaces the parked nonmatching/tu_00151020/func_001589F0.c (86.3%).
   Checked against src/tu_00151020.c (its INCLUDE_ASM line at 0x1589F0, unit unchanged):
     tools/dk.sh python3 tools/mwcc_try.py src/tu_00151020.c --variants staging/fixes/tu_00151020__func_001589F0.c
       ->  extern_tmpl  MATCH    0 bad  comp 212  100.0%
   What made it match:
   - the two local vectors are the 3-member union TuVU3 (f32[4] first, then two 4-float
     structs): copying it gives the original's lq/sq + two lwc1/swc1 copies of the template
     (one copy per member; guide section 6 "template double copy");
   - they are copied from the .data templates as externs of that union type (D_00362E50 /
     D_00362E60, used only here), so the C emits no .data (an initialiser `= {0, 0, 1, 0}`
     gives the same code but puts both templates into the C object's .data);
   - the record pointer through the unit's own inline: s = fx(FXT, a1 + k) (base + 0x10 first,
     then + i * 0x48; &FXT[a1 + k] folds the 0x10 after the multiply, 4 bad).
   To apply: put the text below (from the typedefs on) in place of the INCLUDE_ASM line; the
   names TuV4u / TuVU3 / cid / cid_2C / cid_2D are new in the unit and in include/. */
//@ func_001589F0 0x1589f0
typedef struct { f32 x, y, z, w; } TuV4u;
typedef union { f32 a[4]; Vec q; TuV4u s; } TuVU3;  /* 16-aligned through Vec */
extern TuVU3 D_00362E50;    /* .data template {0, 0, 1, 0} (only user: this function) */
extern TuVU3 D_00362E60;    /* .data template {120, 0, 5, 1} (only user: this function) */
static inline u8 cid(Chara *o) {
    if (o->f110) {
        return o->f110->f1C;
    }
    return 0x3E;
}
static inline int cid_2C(Chara *o) { u8 id = cid(o); return id == 0x2C || id == 0x1F; }
static inline int cid_2D(Chara *o) { u8 id = cid(o); return id == 0x2D || id == 0x1E; }
//== extern_tmpl
void func_001589F0(Chara *o, int a1) {
    Mat m;
    Vec p;
    TuVU3 v = D_00362E50;
    int k;
    Rec48 *s;
    Eff *e;
    if (cid_2C(o)) {
        k = 0;
    } else if (cid_2D(o)) {
        k = 1;
    } else {
        k = 2;
    }
    s = fx(FXT, a1 + k);
    if (o->f11C) {
        if (k == 0) {
            vu0ApplyMatrix(&p, func_00169350(o, 0x13), (void *)0x70000030);
        } else if (k == 1) {
            TuVU3 w = D_00362E60;
            vu0ApplyMatrix(&p, func_00169350(o, 0x14), &w);
        } else {
            vu0ApplyMatrix(&p, func_00169350(o, 0x12), (void *)0x70000030);
        }
        vu0DivVector(&p, &p, p.w);
    } else {
        vu0CopyVector(&p, &o->f40);
        p.y -= o->f114->f80.x;
    }
    vu0Micro60(&m, (void *)0x70000000, o->m.f60);
    vu0Micro70(&m, &m, o->f50.y);
    vu0ApplyMatrix(&v, &m, &v);
    e = func_001776A0();
    func_001B3410(e, s, &p, (Vec *)&v, o);
}
