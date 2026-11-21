/* func_001FA780 (0x1fa780, SecretsScene) - MATCH with staging/vu0/vu0.h
 * Harness: func_001FA780 MATCH 0 bad orig 27 comp 27 100.0%
 *   (tools/dk.sh python3 tools/mwcc_try.py staging/vu0/SecretsScene__func_001FA780.c --data)
 * VU0 helpers: vu0CopyVector x2 (scratchpad 0x700000C0 / 0x70000130).
 * What must change in the unit's source: src/SecretsScene.c: add #include "vu0.h" after the includes, replace INCLUDE_ASM(...,
 * func_001FA780) by the function below (unit's HitObj/Vec4s); delete
 * nonmatching/SecretsScene/func_001FA780.c (pattern 7 of research1 = vu0CopyVector).
 * Checked in place: unit copy 18/18 MATCH, data OK.
 */
#include "common.h"
#include "vu0.h"

typedef struct { float v[4]; } __attribute__((aligned(16))) Vec4s;
typedef struct {
    u8 pad0[4];
    u8 f4;      /* 0x04 */
    u8 f5;      /* 0x05 */
    u8 pad6[0xA];
    Vec4s v10;  /* 0x10 */
    u8 pad20[0x10];
    Vec4s v30;  /* 0x30 */
} HitObj;
extern void func_00341520(HitObj *);
extern void func_002121D0(HitObj *);

//@ func_001FA780 0x1fa780
void func_001FA780(HitObj *p) {
    p->f4 = 12;
    p->f5 = 0xFF;
    vu0CopyVector(&p->v10, (Vec4s *)0x700000C0);
    vu0CopyVector(&p->v30, (Vec4s *)0x70000130);
    func_00341520(p);
    p->v10.v[1] = p->v10.v[0];
    func_002121D0(p);
}
