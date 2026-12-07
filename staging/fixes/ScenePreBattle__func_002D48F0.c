/* func_002D48F0 (0x3F0) -- MATCH (batch 108 study: the 4 x 4 matrix template copy; was parked
   at 72.7% by batch 68, 49.8% in nonmatching/ScenePreBattle/func_002D48F0.c).
   Needs one change in src/ScenePreBattle.c first: delete the line
       extern int D_0036D450[];        (.data matrix template (func_002D48F0))
   (this function is its only user, tools/refs.py D_0036D450) - the head below declares the
   template as an extern of the matrix union (no .data from C, no data range needed).
   Check (batch 108, against src/ScenePreBattle.c with only that line deleted):
     tools/dk.sh python3 tools/mwcc_try.py src/ScenePreBattle.c --variants staging/fixes/ScenePreBattle__func_002D48F0.c
     -> best  MATCH  0 bad  comp 249  100.0%
   Apply: tools/dk.sh python3 tools/apply_variant.py src/ScenePreBattle.c <this file> best, move
   the three typedefs and the extern to the unit's type / data lists, delete
   nonmatching/ScenePreBattle/func_002D48F0.c.
   What makes it match (docs/notes/batch108.md):
   - the template copy (4 x lq/sq, sq of row 0 again, rows 1-3 word-copied with fresh loads,
     then all 16 words element-copied with fresh loads) is MWCC's member-by-member union copy of
     PbMU: the array m -> lq/sq; the row struct r: r0 sits at offset 0 and gets the object's
     16-byte alignment (one sq), r1-r3 are 4-aligned array structs at offsets 16 / 32 / 48 ->
     word copies whose loads are never shared; the scalar view v -> element copies, fresh
     because word-copy loads are not CSE'd;
   - row 3 of each copy in the loops as four scalar assignments (lwc1 / swc1 through one FPR,
     strictly serial); a struct assignment of the row (PbV4u or PbRow) schedules the four loads
     first (92.8%). */
//@ func_002D48F0 0x2d48f0
typedef struct { f32 v[4]; } PbRow;                 /* a matrix row as a 4-aligned array */
typedef struct { f32 x, y, z, w; } PbV4u;           /* a matrix row as scalars */
typedef union {
    f32 m[4][4];
    struct { PbRow r0, r1, r2, r3; } r;
    struct { PbV4u x, y, z, w; } v;
} PbMU;                                             /* the marker matrix (no aligned attribute needed) */
extern PbMU D_0036D450;                             /* .data matrix template */
//== best
void func_002D48F0(int unused, PbSide *s)
{
    PbPt t;
    PbMat a[6];
    PbMat b[6];
    PbMU m = D_0036D450;
    int i;
    func_00205D80();
    for (i = 0; i < s->n1B8; i++) {
        a[i] = *(PbMat *)&m;
        a[i].v[3].x = ((PbMat *)s)->v[i].x;
        a[i].v[3].y = ((PbMat *)s)->v[i].y;
        a[i].v[3].z = ((PbMat *)s)->v[i].z;
        a[i].v[3].w = ((PbMat *)s)->v[i].w;
    }
    for (i = 0; i < s->n1B9; i++) {
        b[i] = *(PbMat *)&m;
        b[i].v[3].x = ((PbMat *)s)->v[12 + i].x;
        b[i].v[3].y = ((PbMat *)s)->v[12 + i].y;
        b[i].v[3].z = ((PbMat *)s)->v[12 + i].z;
        b[i].v[3].w = ((PbMat *)s)->v[12 + i].w;
    }
    for (i = 0; i < s->n1B8; i++) {
        if (func_002D2CF0(s->f180[i], &t) == 0) {
            if (s->f180[i]->flags & 0x400000) {
                func_00205BD0(8, &a[i]);
            } else if (s->f180[i]->flags & 0x200) {
                func_00205BD0(0, &a[i]);
            } else {
                func_00205BD0(3, &a[i]);
            }
        }
    }
    for (i = 0; i < s->n1B9; i++) {
        if (func_002D2CF0(s->f198[i], &t) == 0) {
            PbUnit *u = s->f198[i];
            if (u->flags & 0x400000) {
                func_00205BD0(u->f79 + 8, &b[i]);
            } else if (u->flags & 0x200) {
                func_00205BD0(u->f79, &b[i]);
            } else {
                func_00205BD0(u->f79 + 3, &b[i]);
            }
        }
    }
    func_00205DC0();
}
