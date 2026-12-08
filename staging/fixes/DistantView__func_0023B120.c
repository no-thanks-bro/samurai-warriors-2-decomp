/* Fix file, batch 138 (study: optimizer pragmas and const tables over the parked functions).
   func_0023B120 (0x23b120, DistantView) -- NOT A MATCH. Parked attempt: nonmatching/DistantView/func_0023B120.c (standalone form, best `standalone`), plain 42.6% (325 bad).
   47.9% (opt_treetransformation off 45.5%). A far draft; the same hint as its sibling 0x23B820 (post-increments).
   Versions: `fix` = #pragma opt_movepostops off; `plain` = the parked best unchanged.
   Each pragma version is the function between `#pragma push` / `#pragma <name> <value>` /
   `#pragma pop` (the setting only for this function).
   Check (against the standalone parked file, whose //@-tagged definition each version replaces):
     tools/dk.sh python3 tools/mwcc_try.py nonmatching/DistantView/func_0023B120.c --variants staging/fixes/DistantView__func_0023B120.c
     -> fix   diff   303 bad  comp 451   47.9%
     -> plain diff   325 bad  comp 451   42.6%
   Apply (NOT A MATCH): make `fix` the parked file's `//== best` (or the standalone file's
   definition) with its new score, keep the old best as another version; delete this file. */
//@ func_0023B120 0x23b120
//== fix
#pragma push
#pragma opt_movepostops off
void func_0023B120(void) {
    DvPkt3 *pk = &D_00599CF0[SPR(int, 0x150)];
    u32 *q = SPR(u32 *, 0x158);
    f32 dt = func_00100FA0();
    DvVec m[4];
    DvVec vt[18];
    DvVec d;
    DvVec e;
    f32 yaw;
    f32 pitch;
    u32 i;
    f32 a, u0, v0;
    u8 *rgb;
    u8 *cam;
    u32 r;
    DvVec *p;
    DvST *st;

    if (D_004E2DC0[0] == 2) {
        return;
    }
    if (D_004E2F70[0] & 0x100000) {
        D_0039C650 = 2;
    } else if (D_004E2F70[0] & 2) {
        D_0039C650 = 2;
    } else {
        D_0039C650 = 0;
    }
    Q32(0x30000003);
    Q32(D_00599380);
    Q32(0x13000000);
    Q32(0x51000003);
    Q32(0x10000002);
    Q32(0);
    Q32(0x11000000);
    Q32(0x50000002);
    Q64(((u64)0x10000000 << 32) | 0x8001);
    Q64(0xE);
    r = func_00100FB0();
    Q64((u64)r | 0x3A000000 | ((u64)1 << 32));
    Q64(0x4E);
    func_0023ABD0(&yaw, &pitch);
    for (i = 0, p = vt; i < 18; i++, p++) {
        vu0CopyVector(p, (void *)0x700000C0);
    }
    vt[1].x = -64.0f;
    vt[0].x = -64.0f;
    for (i = 2, p = &vt[2]; i < 18; i++, p++) {
        p->x = 16.0f + vt[i - 2].x;
    }
    a = 4.0f * yaw;
    if (!(dv_fabs(a) <= 6.2831855f)) {
        a = a - 6.2831855f * (int)(a / 6.2831855f);
    }
    a = dv_wrap(a);
    u0 = 0.5f + 0.5f * (a / 3.1415927f);
    cam = D_0039C4C0;
    vu0CopyVector(&e, cam + 0x1C0);
    vu0SubVector(&d, cam + 0x1D0, cam + 0x1C0);
    d.y = 0.0f;
    vu0Normalize(&d, &d);
    vu0ScaleVector(&d, &d, 30000.0f);
    vu0AddVector(&e, &d, &d);
    vu0ApplyMatrix(&e, cam + 0x100, &e);
    vu0DivVector(&e, &e, e.w);
    vt[0].y = -59.136f;
    vt[1].y = 59.136f;
    v0 = 1.0f - (e.y - (2048.0f - 0.5f * dt)) / dt;
    for (i = 2, p = &vt[2]; i < 18; i++, p++) {
        p->y = vt[i - 2].y;
    }
    vu0Micro80(m, (void *)0x70000000, -1.0f * *(f32 *)(cam + 0x220));
    for (i = 0, p = vt, st = (DvST *)pk->v[0].stq; i < 18; i++, p++, st = (DvST *)((u8 *)st + 0x30)) {
        vu0ApplyMatrix(p, m, p);
        p->x *= *(f32 *)(cam + 0x224) / 0.2617994f;
        p->x /= 256.0f;
        p->y /= 128.0f;
        p->x += u0;
        p->y += v0;
        *st = *(DvST *)p;
    }
    a = D_0039C648[0];
    rgb = func_002211D0(7, 0);
    pk->v[0].xyz[3] = pk->v[1].xyz[3] = (int)dv_max(0.0f, dv_min(255.0f, 255.0f * (1.0f - a))) << 4;
    for (i = 0; i < 18; i += 2) {
        pk->v[i].xyz[3] = pk->v[0].xyz[3];
        pk->v[i + 1].xyz[3] = pk->v[1].xyz[3];
    }
    Q32(0x10000002);
    Q32(0);
    Q32(0x11000000);
    Q32(0x50000002);
    Q64(((u64)0x10000000 << 32) | 0x8001);
    Q64(0xE);
    Q64((u64)rgb[0] | ((u64)rgb[1] << 8) | ((u64)rgb[2] << 16));
    Q64(0x3D);
    Q32(0x30000039);
    Q32(pk);
    Q32(0x13000000);
    Q32(0x51000039);
    Q32(0x10000002);
    Q32(0);
    Q32(0x11000000);
    Q32(0x50000002);
    Q64(((u64)0x10000000 << 32) | 0x8001);
    Q64(0xE);
    r = func_00100FB0();
    Q64((u64)r | 0x3A000000);
    Q64(0x4E);
    SPR(u32 *, 0x158) = q;
    func_001D0060(0);
}
#pragma pop

//== plain
void func_0023B120(void) {
    DvPkt3 *pk = &D_00599CF0[SPR(int, 0x150)];
    u32 *q = SPR(u32 *, 0x158);
    f32 dt = func_00100FA0();
    DvVec m[4];
    DvVec vt[18];
    DvVec d;
    DvVec e;
    f32 yaw;
    f32 pitch;
    u32 i;
    f32 a, u0, v0;
    u8 *rgb;
    u8 *cam;
    u32 r;
    DvVec *p;
    DvST *st;

    if (D_004E2DC0[0] == 2) {
        return;
    }
    if (D_004E2F70[0] & 0x100000) {
        D_0039C650 = 2;
    } else if (D_004E2F70[0] & 2) {
        D_0039C650 = 2;
    } else {
        D_0039C650 = 0;
    }
    Q32(0x30000003);
    Q32(D_00599380);
    Q32(0x13000000);
    Q32(0x51000003);
    Q32(0x10000002);
    Q32(0);
    Q32(0x11000000);
    Q32(0x50000002);
    Q64(((u64)0x10000000 << 32) | 0x8001);
    Q64(0xE);
    r = func_00100FB0();
    Q64((u64)r | 0x3A000000 | ((u64)1 << 32));
    Q64(0x4E);
    func_0023ABD0(&yaw, &pitch);
    for (i = 0, p = vt; i < 18; i++, p++) {
        vu0CopyVector(p, (void *)0x700000C0);
    }
    vt[1].x = -64.0f;
    vt[0].x = -64.0f;
    for (i = 2, p = &vt[2]; i < 18; i++, p++) {
        p->x = 16.0f + vt[i - 2].x;
    }
    a = 4.0f * yaw;
    if (!(dv_fabs(a) <= 6.2831855f)) {
        a = a - 6.2831855f * (int)(a / 6.2831855f);
    }
    a = dv_wrap(a);
    u0 = 0.5f + 0.5f * (a / 3.1415927f);
    cam = D_0039C4C0;
    vu0CopyVector(&e, cam + 0x1C0);
    vu0SubVector(&d, cam + 0x1D0, cam + 0x1C0);
    d.y = 0.0f;
    vu0Normalize(&d, &d);
    vu0ScaleVector(&d, &d, 30000.0f);
    vu0AddVector(&e, &d, &d);
    vu0ApplyMatrix(&e, cam + 0x100, &e);
    vu0DivVector(&e, &e, e.w);
    vt[0].y = -59.136f;
    vt[1].y = 59.136f;
    v0 = 1.0f - (e.y - (2048.0f - 0.5f * dt)) / dt;
    for (i = 2, p = &vt[2]; i < 18; i++, p++) {
        p->y = vt[i - 2].y;
    }
    vu0Micro80(m, (void *)0x70000000, -1.0f * *(f32 *)(cam + 0x220));
    for (i = 0, p = vt, st = (DvST *)pk->v[0].stq; i < 18; i++, p++, st = (DvST *)((u8 *)st + 0x30)) {
        vu0ApplyMatrix(p, m, p);
        p->x *= *(f32 *)(cam + 0x224) / 0.2617994f;
        p->x /= 256.0f;
        p->y /= 128.0f;
        p->x += u0;
        p->y += v0;
        *st = *(DvST *)p;
    }
    a = D_0039C648[0];
    rgb = func_002211D0(7, 0);
    pk->v[0].xyz[3] = pk->v[1].xyz[3] = (int)dv_max(0.0f, dv_min(255.0f, 255.0f * (1.0f - a))) << 4;
    for (i = 0; i < 18; i += 2) {
        pk->v[i].xyz[3] = pk->v[0].xyz[3];
        pk->v[i + 1].xyz[3] = pk->v[1].xyz[3];
    }
    Q32(0x10000002);
    Q32(0);
    Q32(0x11000000);
    Q32(0x50000002);
    Q64(((u64)0x10000000 << 32) | 0x8001);
    Q64(0xE);
    Q64((u64)rgb[0] | ((u64)rgb[1] << 8) | ((u64)rgb[2] << 16));
    Q64(0x3D);
    Q32(0x30000039);
    Q32(pk);
    Q32(0x13000000);
    Q32(0x51000039);
    Q32(0x10000002);
    Q32(0);
    Q32(0x11000000);
    Q32(0x50000002);
    Q64(((u64)0x10000000 << 32) | 0x8001);
    Q64(0xE);
    r = func_00100FB0();
    Q64((u64)r | 0x3A000000);
    Q64(0x4E);
    SPR(u32 *, 0x158) = q;
    func_001D0060(0);
}
