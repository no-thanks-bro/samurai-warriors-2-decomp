/* Fix file, batch 138 (study: optimizer pragmas and const tables over the parked functions).
   func_0018D8E0 (0x18d8e0, Field) -- NOT A MATCH. Parked attempt: nonmatching/Field/func_0018D8E0.c (standalone form, best `standalone`), plain 96.6% (12 bad).
   Both pragmas give 99.3% (4 bad); a second pragma on top of either (57 tried) changes nothing. Left: the last call func_0018D6C0(f, s, hit) - the original puts the `dsra32 a2` of the long argument in the jal delay slot, ours before `daddu a1` (six call spellings: (long) / (s64) casts, a long local, a pointer copy, a volatile read - no change).
   Versions: `fix` = #pragma opt_treetransformation off; `addconst` = #pragma opt_addtogetherconstantpartsoftreeexpressions off; `plain` = the parked best unchanged.
   Each pragma version is the function between `#pragma push` / `#pragma <name> <value>` /
   `#pragma pop` (the setting only for this function).
   Check (against the standalone parked file, whose //@-tagged definition each version replaces):
     tools/dk.sh python3 tools/mwcc_try.py nonmatching/Field/func_0018D8E0.c --variants staging/fixes/Field__func_0018D8E0.c
     -> fix      diff     4 bad  comp 297   99.3%
     -> addconst diff     4 bad  comp 297   99.3%
     -> plain    diff    12 bad  comp 297   96.6%
   Apply (NOT A MATCH): make `fix` the parked file's `//== best` (or the standalone file's
   definition) with its new score, keep the old best as another version; delete this file. */
//@ func_0018D8E0 0x18d8e0
//== fix
#pragma push
#pragma opt_treetransformation off
int func_0018D8E0(FField *f, FSeg *s) {
    u8 c0[2];
    u8 c1[2];
    int hit;
    FVec a;
    FVec b;
    FVec c;
    FVec h;
    FVec e;
    FVec g;
    int flag2 = (s->f8 & 2) != 0;
    f32 *p0;
    f32 *p1;
    FCell *k0;
    FCell *k1;
    int i0;
    u8 i1;
    FVec *pa;
    FVec *pb;
    FVec *src;
    FVec *hi;
    f32 d2, d;

    if (flag2 && func_0018D560(f, s, &hit)) {
        return hit;
    }
    p0 = s->f0;
    p1 = s->f4;
    c0[0] = (int)p0[0] / 5000;
    c0[1] = (int)p0[1] / 5000;
    c1[0] = (int)p1[0] / 5000;
    c1[1] = (int)p1[1] / 5000;
    k0 = fd_cell(f, c0);
    if (k0 == NULL) {
        return 0;
    }
    k1 = fd_cell(f, c1);
    if (k1 == NULL) {
        return 0;
    }
    i0 = k0->f0->f9;
    i1 = k1->f0->f9;
    a.x = p0[0] - f->e[i0].x;
    a.y = 0.0f;
    a.z = p0[1] - f->e[i0].z;
    a.w = 1.0f;
    a.y = func_00193780(i0);
    a.w = 1.0f;
    b.x = p1[0] - f->e[i1].x;
    b.y = 0.0f;
    b.z = p1[1] - f->e[i1].z;
    b.w = 1.0f;
    b.y = func_00193780(i1);
    b.w = 1.0f;
    if (i0 == i1) {
        pa = &a;
        pb = &b;
    } else {
        if (i1 < i0) {
            src = &b;
            hi = &a;
            pa = hi;
            pb = &c;
        } else if (i0 < i1) {
            src = &a;
            hi = &b;
            pa = &c;
            pb = hi;
        }
        vu0CopyVector(&c, src);
        c.y = hi->y;
        if (func_001FA700(&c) <= hi->y) {
            return 0;
        }
    }
    d2 = vu0Distance2XZ(pa, pb);
    if (d2 < 0.1f * 0.1f) {
        return 1;
    }
    if (!(s->f8 & 1)) {
        hit = func_001FC110(pa, pb);
    } else {
        d = vu0Sqrt(d2);
        if (d - s->fC < 0.1f) {
            hit = func_001FB880(pa, pb);
        } else {
            vu0SubVector(&e, pb, pa);
            vu0ScaleVector(&g, &e, (d - s->fC) / d);
            vu0AddVector(&h, pa, &g);
            hit = func_001FC110(pa, &h) && func_001FB880(&h, pb);
        }
    }
    if (flag2) {
        func_0018D6C0(f, s, hit);
    }
    return hit;
}
#pragma pop

//== addconst
#pragma push
#pragma opt_addtogetherconstantpartsoftreeexpressions off
int func_0018D8E0(FField *f, FSeg *s) {
    u8 c0[2];
    u8 c1[2];
    int hit;
    FVec a;
    FVec b;
    FVec c;
    FVec h;
    FVec e;
    FVec g;
    int flag2 = (s->f8 & 2) != 0;
    f32 *p0;
    f32 *p1;
    FCell *k0;
    FCell *k1;
    int i0;
    u8 i1;
    FVec *pa;
    FVec *pb;
    FVec *src;
    FVec *hi;
    f32 d2, d;

    if (flag2 && func_0018D560(f, s, &hit)) {
        return hit;
    }
    p0 = s->f0;
    p1 = s->f4;
    c0[0] = (int)p0[0] / 5000;
    c0[1] = (int)p0[1] / 5000;
    c1[0] = (int)p1[0] / 5000;
    c1[1] = (int)p1[1] / 5000;
    k0 = fd_cell(f, c0);
    if (k0 == NULL) {
        return 0;
    }
    k1 = fd_cell(f, c1);
    if (k1 == NULL) {
        return 0;
    }
    i0 = k0->f0->f9;
    i1 = k1->f0->f9;
    a.x = p0[0] - f->e[i0].x;
    a.y = 0.0f;
    a.z = p0[1] - f->e[i0].z;
    a.w = 1.0f;
    a.y = func_00193780(i0);
    a.w = 1.0f;
    b.x = p1[0] - f->e[i1].x;
    b.y = 0.0f;
    b.z = p1[1] - f->e[i1].z;
    b.w = 1.0f;
    b.y = func_00193780(i1);
    b.w = 1.0f;
    if (i0 == i1) {
        pa = &a;
        pb = &b;
    } else {
        if (i1 < i0) {
            src = &b;
            hi = &a;
            pa = hi;
            pb = &c;
        } else if (i0 < i1) {
            src = &a;
            hi = &b;
            pa = &c;
            pb = hi;
        }
        vu0CopyVector(&c, src);
        c.y = hi->y;
        if (func_001FA700(&c) <= hi->y) {
            return 0;
        }
    }
    d2 = vu0Distance2XZ(pa, pb);
    if (d2 < 0.1f * 0.1f) {
        return 1;
    }
    if (!(s->f8 & 1)) {
        hit = func_001FC110(pa, pb);
    } else {
        d = vu0Sqrt(d2);
        if (d - s->fC < 0.1f) {
            hit = func_001FB880(pa, pb);
        } else {
            vu0SubVector(&e, pb, pa);
            vu0ScaleVector(&g, &e, (d - s->fC) / d);
            vu0AddVector(&h, pa, &g);
            hit = func_001FC110(pa, &h) && func_001FB880(&h, pb);
        }
    }
    if (flag2) {
        func_0018D6C0(f, s, hit);
    }
    return hit;
}
#pragma pop

//== plain
int func_0018D8E0(FField *f, FSeg *s) {
    u8 c0[2];
    u8 c1[2];
    int hit;
    FVec a;
    FVec b;
    FVec c;
    FVec h;
    FVec e;
    FVec g;
    int flag2 = (s->f8 & 2) != 0;
    f32 *p0;
    f32 *p1;
    FCell *k0;
    FCell *k1;
    int i0;
    u8 i1;
    FVec *pa;
    FVec *pb;
    FVec *src;
    FVec *hi;
    f32 d2, d;

    if (flag2 && func_0018D560(f, s, &hit)) {
        return hit;
    }
    p0 = s->f0;
    p1 = s->f4;
    c0[0] = (int)p0[0] / 5000;
    c0[1] = (int)p0[1] / 5000;
    c1[0] = (int)p1[0] / 5000;
    c1[1] = (int)p1[1] / 5000;
    k0 = fd_cell(f, c0);
    if (k0 == NULL) {
        return 0;
    }
    k1 = fd_cell(f, c1);
    if (k1 == NULL) {
        return 0;
    }
    i0 = k0->f0->f9;
    i1 = k1->f0->f9;
    a.x = p0[0] - f->e[i0].x;
    a.y = 0.0f;
    a.z = p0[1] - f->e[i0].z;
    a.w = 1.0f;
    a.y = func_00193780(i0);
    a.w = 1.0f;
    b.x = p1[0] - f->e[i1].x;
    b.y = 0.0f;
    b.z = p1[1] - f->e[i1].z;
    b.w = 1.0f;
    b.y = func_00193780(i1);
    b.w = 1.0f;
    if (i0 == i1) {
        pa = &a;
        pb = &b;
    } else {
        if (i1 < i0) {
            src = &b;
            hi = &a;
            pa = hi;
            pb = &c;
        } else if (i0 < i1) {
            src = &a;
            hi = &b;
            pa = &c;
            pb = hi;
        }
        vu0CopyVector(&c, src);
        c.y = hi->y;
        if (func_001FA700(&c) <= hi->y) {
            return 0;
        }
    }
    d2 = vu0Distance2XZ(pa, pb);
    if (d2 < 0.1f * 0.1f) {
        return 1;
    }
    if (!(s->f8 & 1)) {
        hit = func_001FC110(pa, pb);
    } else {
        d = vu0Sqrt(d2);
        if (d - s->fC < 0.1f) {
            hit = func_001FB880(pa, pb);
        } else {
            vu0SubVector(&e, pb, pa);
            vu0ScaleVector(&g, &e, (d - s->fC) / d);
            vu0AddVector(&h, pa, &g);
            hit = func_001FC110(pa, &h) && func_001FB880(&h, pb);
        }
    }
    if (flag2) {
        func_0018D6C0(f, s, hit);
    }
    return hit;
}
