/* vu0.h - the game's VU0 inline helpers, reconstructed (docs/notes/vu0_study.md).
 *
 * Every VU0 sequence in the game's MWCC code comes from a small library of inline asm
 * routines: Sony's libvu0 bodies (sceVu0*) re-registered to $vf1.. and written as
 * MWCC inline asm, plus distance helpers and calls into a VU0 micro program.
 *
 * THE RULE THAT MAKES THEM MATCH [V]: each asm body is bracketed by
 *     ".set noreorder" ... ".set reorder"
 * Inside such a block MWCC (b210, -O4,p) does not schedule, does not insert the
 * mfc1->qmtc2 hazard nop, and does not fold "addiu rX, base, off" into the memory
 * operands - exactly like the original. Without it: a nop after every mfc1, operands
 * folded to "lqc2 $vf1, 0x40($s0)", C code scheduled into the block.
 * The closing ".set reorder" is REQUIRED: without it noreorder leaks into the C code
 * after the block (no delay-slot filling; 7 of 26 test functions matched) [V].
 * No pragma is needed (#pragma peephole off / volatileasm are NOT needed and
 * peephole off must not be used). Never write the asm in a reorder block or as
 * CW-style asm {} (it reorders the mfc1). __volatile__ and the "memory" clobber made no
 * difference on 26 real functions [V]; keep them. Keep the helpers static inline
 * functions: the same body as a macro swaps operand registers (0x20D890) [V].
 *
 * Usage rules:
 *  - Arguments are evaluated (address arithmetic emitted) in operand order:
 *    destination first, then sources, as in Sony's libvu0 ("r"(d), "r"(a), "r"(b)).
 *    Pass plain addresses: &obj->pos, &local, D_xxx + i ... The compiler computes each
 *    into a register ("addiu v1, a0, 0x10") right before the block; a member at offset
 *    0 is passed in the base register itself.
 *  - Never pass a helper call as an argument of another helper: the inner one is then
 *    NOT inlined ("jal vu0Sqrt" in the output) [V]. Use a local.
 *  - Only the operand registers differ (v0/v1 swap, a1 vs a2)? Steer them like any MWCC
 *    colouring: a local pointer for one operand, or drop one, or reorder declarations.
 *  - Pointers are void * so any vector/matrix type can be passed without casts.
 *    Vectors must be 16-byte aligned: give vector structs
 *    __attribute__((aligned(16))) before the typedef name.
 *  - Float arguments are "f" operands; the helper moves them with mfc1 into the fixed
 *    GPR the original uses ($8 = t0 for one-off scalars, $9 = t1 for micro calls and
 *    returned scalars). Results come back with "mtc1 $9, %0" into an "=f" output.
 *  - The fixed registers are clobbered ("$6"/"$7"/"$8"/"$9"); "memory" is clobbered.
 *  - Unused helpers emit no code [V].
 *
 * Verdict per helper: SOLVED = a real game function using it matches (in src/ since
 * batch 10), BLOCK = byte-exact inside a real function whose C is not matched yet,
 * UNTESTED = written from the asm, no real-function proof yet.
 *
 * Counts below: occurrences in the 4,974 mwcc game functions / functions using it
 * (scratch_vu0/catalog.py, 2026-11-22).
 */
#ifndef VU0_H
#define VU0_H

#define VU0_NR ".set noreorder\n"
#define VU0_RE ".set reorder\n"

/* ---------------------------------------------------------------- copies ---- */

/* lq $a2, 0(s) ; sq $a2, 0(d)                      1024 / 259  (sceVu0CopyVector)
 * The single most frequent sequence. Fixed data register a2 ($6). Also in 156 functions
 * WITHOUT any COP2 instruction (267 sites): an adjacent "lq $a2 / sq $a2" pair is this
 * helper, never a C struct assignment (MWCC's own copy picks v1 etc.). */
/* SOLVED 0x1FA780 0x156350 0x1B4BD0 0x343BA0 0x16F6D0 */
static inline void vu0CopyVector(void *d, void *s)
{
    __asm__ __volatile__(VU0_NR
        "lq $6, 0x0(%1)\n"
        "sq $6, 0x0(%0)\n"
        VU0_RE : : "r"(d), "r"(s) : "memory", "$6");
}

/* ------------------------------------------------------- vector arithmetic ---- */

/* lqc2 vf1,(a); lqc2 vf2,(b); vadd.xyzw vf3,vf1,vf2; sqc2 vf3,(d)   310 / 157 */
/* SOLVED 0x300B40 0x1557E0 0x3004E0 0x343A10 0x17A890 0x155D60 0x1B4BD0 */
static inline void vu0AddVector(void *d, void *a, void *b)
{
    __asm__ __volatile__(VU0_NR
        "lqc2 $vf1, 0x0(%1)\n"
        "lqc2 $vf2, 0x0(%2)\n"
        "vadd.xyzw $vf3, $vf1, $vf2\n"
        "sqc2 $vf3, 0x0(%0)\n"
        VU0_RE : : "r"(d), "r"(a), "r"(b) : "memory");
}

/* lqc2 vf1,(a); lqc2 vf2,(b); vsub.xyzw vf3,vf1,vf2; sqc2 vf3,(d)   289 / 185 */
/* SOLVED 0x20D890 0x20D930 0x1E8B70 0x301AA0 0x301B30 0x1B4BD0 */
static inline void vu0SubVector(void *d, void *a, void *b)
{
    __asm__ __volatile__(VU0_NR
        "lqc2 $vf1, 0x0(%1)\n"
        "lqc2 $vf2, 0x0(%2)\n"
        "vsub.xyzw $vf3, $vf1, $vf2\n"
        "sqc2 $vf3, 0x0(%0)\n"
        VU0_RE : : "r"(d), "r"(a), "r"(b) : "memory");
}

/* lqc2 vf1,(a); lqc2 vf2,(b); vmul.xyzw vf3,vf1,vf2; sqc2 vf3,(d)   6 / 6 */
/* SOLVED 0x332E70 (batch 10) */
static inline void vu0MulVector(void *d, void *a, void *b)
{
    __asm__ __volatile__(VU0_NR
        "lqc2 $vf1, 0x0(%1)\n"
        "lqc2 $vf2, 0x0(%2)\n"
        "vmul.xyzw $vf3, $vf1, $vf2\n"
        "sqc2 $vf3, 0x0(%0)\n"
        VU0_RE : : "r"(d), "r"(a), "r"(b) : "memory");
}

/* lqc2 vf1,(a); mfc1 t0,f; qmtc2.ni t0,vf2; vmulx.xyzw vf3,vf1,vf2x; sqc2 vf3,(d)
 *                                                                   332 / 183 */
/* SOLVED 0x217B20 0x1557E0 0x156350 0x17A890 0x155D60 0x1B4BD0 */
static inline void vu0ScaleVector(void *d, void *a, f32 f)
{
    __asm__ __volatile__(VU0_NR
        "lqc2 $vf1, 0x0(%1)\n"
        "mfc1 $8, %2\n"
        "qmtc2.ni $8, $vf2\n"
        "vmulx.xyzw $vf3, $vf1, $vf2x\n"
        "sqc2 $vf3, 0x0(%0)\n"
        VU0_RE : : "r"(d), "r"(a), "f"(f) : "memory", "$8");
}

/* lqc2 vf4,(a); mfc1 t0,f; qmtc2.ni t0,vf5; vmulx.xyz vf4,vf4,vf5x; sqc2 vf4,(d)
 * (Sony's own register set)                                          33 / 17 */
/* SOLVED 0x3004E0 */
static inline void vu0ScaleVectorXYZ(void *d, void *a, f32 f)
{
    __asm__ __volatile__(VU0_NR
        "lqc2 $vf4, 0x0(%1)\n"
        "mfc1 $8, %2\n"
        "qmtc2.ni $8, $vf5\n"
        "vmulx.xyz $vf4, $vf4, $vf5x\n"
        "sqc2 $vf4, 0x0(%0)\n"
        VU0_RE : : "r"(d), "r"(a), "f"(f) : "memory", "$8");
}

/* lqc2 vf1,(a); mfc1 t0,f; qmtc2.ni t0,vf2; vdiv Q,vf0w,vf2x; vwaitq;
 * vmulq.xyzw vf1,vf1,Q; sqc2 vf1,(d)                                 47 / 28 */
/* SOLVED 0x16F6D0 */
static inline void vu0DivVector(void *d, void *a, f32 f)
{
    __asm__ __volatile__(VU0_NR
        "lqc2 $vf1, 0x0(%1)\n"
        "mfc1 $8, %2\n"
        "qmtc2.ni $8, $vf2\n"
        "vdiv $Q, $vf0w, $vf2x\n"
        "vwaitq\n"
        "vmulq.xyzw $vf1, $vf1, $Q\n"
        "sqc2 $vf1, 0x0(%0)\n"
        VU0_RE : : "r"(d), "r"(a), "f"(f) : "memory", "$8");
}

/* lqc2 vf1,(a); vftoi4.xyzw vf2,vf1; sqc2 vf2,(d)                  300 / 56 */
/* SOLVED 0x1B4D70 */
static inline void vu0FTOI4Vector(void *d, void *a)
{
    __asm__ __volatile__(VU0_NR
        "lqc2 $vf1, 0x0(%1)\n"
        "vftoi4.xyzw $vf2, $vf1\n"
        "sqc2 $vf2, 0x0(%0)\n"
        VU0_RE : : "r"(d), "r"(a) : "memory");
}

/* lqc2 vf1,(a); vftoi0.xyzw vf2,vf1; sqc2 vf2,(d)       (batch 186 / 187, tu_00341060.c) */
/* SOLVED 0x342130 */
static inline void vu0FTOI0Vector(void *d, void *a)
{
    __asm__ __volatile__(VU0_NR
        "lqc2 $vf1, 0x0(%1)\n"
        "vftoi0.xyzw $vf2, $vf1\n"
        "sqc2 $vf2, 0x0(%0)\n"
        VU0_RE : : "r"(d), "r"(a) : "memory");
}

/* lqc2 vf1,(a); vmul.xyz vf2,vf1,vf1; vaddy.x; vaddz.x; vsqrt; vwaitq; vaddq.x;
 * vnop; vnop; vdiv Q,vf0w,vf2x; vsub.xyzw vf3,vf0,vf0; vwaitq; vmulq.xyz vf3,vf1,Q;
 * sqc2 vf3,(d)                                                      170 / 110 */
/* SOLVED 0x1E8B70 0x1B4BD0 */
static inline void vu0Normalize(void *d, void *a)
{
    __asm__ __volatile__(VU0_NR
        "lqc2 $vf1, 0x0(%1)\n"
        "vmul.xyz $vf2, $vf1, $vf1\n"
        "vaddy.x $vf2, $vf2, $vf2y\n"
        "vaddz.x $vf2, $vf2, $vf2z\n"
        "vsqrt $Q, $vf2x\n"
        "vwaitq\n"
        "vaddq.x $vf2, $vf0, $Q\n"
        "vnop\n"
        "vnop\n"
        "vdiv $Q, $vf0w, $vf2x\n"
        "vsub.xyzw $vf3, $vf0, $vf0\n"
        "vwaitq\n"
        "vmulq.xyz $vf3, $vf1, $Q\n"
        "sqc2 $vf3, 0x0(%0)\n"
        VU0_RE : : "r"(d), "r"(a) : "memory");
}

/* lqc2 vf1,(a); lqc2 vf2,(b); vmul.xyz vf2,vf1,vf2; vaddy.x; vaddz.x;
 * qmfc2.ni t1,vf2; mtc1 t1,result                                   67 / 39 */
/* SOLVED 0x3004E0 0x2BA210
 * r = 0.0f is part of the original [V 0x2BA210, batch 10]: the dead zero is kept when the
 * caller uses 0.0f later (CSE), so "mtc1 $zero" lands BEFORE the block; without a later
 * 0.0f it disappears (0x3004E0 matches both ways). */
static inline f32 vu0InnerProduct(void *a, void *b)
{
    f32 r = 0.0f;
    __asm__ __volatile__(VU0_NR
        "lqc2 $vf1, 0x0(%1)\n"
        "lqc2 $vf2, 0x0(%2)\n"
        "vmul.xyz $vf2, $vf1, $vf2\n"
        "vaddy.x $vf2, $vf2, $vf2y\n"
        "vaddz.x $vf2, $vf2, $vf2z\n"
        "qmfc2.ni $9, $vf2\n"
        "mtc1 $9, %0\n"
        VU0_RE : "=f"(r) : "r"(a), "r"(b) : "memory", "$9");
    return r;
}

/* lqc2 vf1,(a); lqc2 vf2,(b); vopmula.xyz ACC,vf1,vf2; vopmsub.xyz vf3,vf2,vf1;
 * vsub.w vf3,vf3,vf3; sqc2 vf3,(d)                                  74 / 46 */
/* SOLVED 0x300B40 0x3004E0 0x2BA170 */
static inline void vu0OuterProduct(void *d, void *a, void *b)
{
    __asm__ __volatile__(VU0_NR
        "lqc2 $vf1, 0x0(%1)\n"
        "lqc2 $vf2, 0x0(%2)\n"
        "vopmula.xyz $ACC, $vf1, $vf2\n"
        "vopmsub.xyz $vf3, $vf2, $vf1\n"
        "vsub.w $vf3, $vf3, $vf3\n"
        "sqc2 $vf3, 0x0(%0)\n"
        VU0_RE : : "r"(d), "r"(a), "r"(b) : "memory");
}

/* d = a*t + b*(1-t):  lqc2 vf1,(a); lqc2 vf2,(b); mfc1 t0,t; qmtc2.ni t0,vf3;
 * vaddw.x vf4,vf0,vf0w; vsub.x vf5,vf4,vf3; vmulax.xyzw ACC,vf1,vf3x;
 * vmaddx.xyzw vf6,vf2,vf5x; sqc2 vf6,(d)                            25 / 19 */
/* BLOCK (exact inside 0x308030, and twice inside 0x1FE330, batch 10) */
static inline void vu0InterVector(void *d, void *a, void *b, f32 t)
{
    __asm__ __volatile__(VU0_NR
        "lqc2 $vf1, 0x0(%1)\n"
        "lqc2 $vf2, 0x0(%2)\n"
        "mfc1 $8, %3\n"
        "qmtc2.ni $8, $vf3\n"
        "vaddw.x $vf4, $vf0, $vf0w\n"
        "vsub.x $vf5, $vf4, $vf3\n"
        "vmulax.xyzw $ACC, $vf1, $vf3x\n"
        "vmaddx.xyzw $vf6, $vf2, $vf5x\n"
        "sqc2 $vf6, 0x0(%0)\n"
        VU0_RE : : "r"(d), "r"(a), "r"(b), "f"(t) : "memory", "$8");
}

/* Same, xyz only, w of a kept (Sony registers vf4..vf9)                13 / 13 */
/* SOLVED 0x33F680 and the other eleven side tests of tu_0033F050 (batch 183; C since batch 184) */
static inline void vu0InterVectorXYZ(void *d, void *a, void *b, f32 t)
{
    __asm__ __volatile__(VU0_NR
        "lqc2 $vf4, 0x0(%1)\n"
        "lqc2 $vf5, 0x0(%2)\n"
        "mfc1 $8, %3\n"
        "qmtc2.ni $8, $vf6\n"
        "vmove.w $vf9, $vf4\n"
        "vaddw.x $vf7, $vf0, $vf0w\n"
        "vsub.x $vf8, $vf7, $vf6\n"
        "vmulax.xyz $ACC, $vf4, $vf6x\n"
        "vmaddx.xyz $vf9, $vf5, $vf8x\n"
        "sqc2 $vf9, 0x0(%0)\n"
        VU0_RE : : "r"(d), "r"(a), "r"(b), "f"(t) : "memory", "$8");
}

/* ------------------------------------------------------------- matrices ---- */

/* lqc2 vf1..vf4,0x0..0x30(m); lqc2 vf5,(v); vmulax.xyzw ACC,vf1,vf5x;
 * vmadday.xyzw ACC,vf2,vf5y; vmaddaz.xyzw ACC,vf3,vf5z; vmaddw.xyzw vf6,vf4,vf5w;
 * sqc2 vf6,(d)                                                      273 / 140 */
/* SOLVED 0x157BF0 0x343A10 0x16F6D0 0x1B4D70 */
static inline void vu0ApplyMatrix(void *d, void *m, void *v)
{
    __asm__ __volatile__(VU0_NR
        "lqc2 $vf1, 0x0(%1)\n"
        "lqc2 $vf2, 0x10(%1)\n"
        "lqc2 $vf3, 0x20(%1)\n"
        "lqc2 $vf4, 0x30(%1)\n"
        "lqc2 $vf5, 0x0(%2)\n"
        "vmulax.xyzw $ACC, $vf1, $vf5x\n"
        "vmadday.xyzw $ACC, $vf2, $vf5y\n"
        "vmaddaz.xyzw $ACC, $vf3, $vf5z\n"
        "vmaddw.xyzw $vf6, $vf4, $vf5w\n"
        "sqc2 $vf6, 0x0(%0)\n"
        VU0_RE : : "r"(d), "r"(m), "r"(v) : "memory");
}

/* vsub.xyzw vf1,vf0,vf0; vadd.w vf1,vf1,vf0; vmr32.xyzw x3;
 * sqc2 vf1,0x30(m); vf2,0x20; vf3,0x10; vf4,0x0                       61 / 54 */
/* SOLVED 0x14FC20 0x343BA0 */
static inline void vu0UnitMatrix(void *m)
{
    __asm__ __volatile__(VU0_NR
        "vsub.xyzw $vf1, $vf0, $vf0\n"
        "vadd.w $vf1, $vf1, $vf0\n"
        "vmr32.xyzw $vf2, $vf1\n"
        "vmr32.xyzw $vf3, $vf2\n"
        "vmr32.xyzw $vf4, $vf3\n"
        "sqc2 $vf1, 0x30(%0)\n"
        "sqc2 $vf2, 0x20(%0)\n"
        "sqc2 $vf3, 0x10(%0)\n"
        "sqc2 $vf4, 0x0(%0)\n"
        VU0_RE : : "r"(m) : "memory");
}

/* Sony's sceVu0MulMatrix text, a loop inside the asm (local label "1:"; the vnop in
 * the bne delay slot is written by hand - only possible because of .set noreorder):
 * lqc2 vf4..vf7,0x0..0x30(a); addi a3,zero,4; 1: lqc2 vf8,(b); vmulax.xyzw ACC,vf4,vf8x;
 * vmadday; vmaddaz; vmaddw.xyzw vf9,vf7,vf8w; sqc2 vf9,(d); addi a3,a3,-1;
 * addi b,b,0x10; addi d,d,0x10; bne zero,a3,1b; vnop                    65 / 47
 * d and b are advanced inside the asm (as in Sony's code). When d and b are the same
 * expression MWCC copies it into a second register first (daddu v0,v1,zero) [V].
 * Operand list in Sony's order ("r"(d), "r"(b), "r"(a): %1 = b, %2 = a), changed in batch 13:
 * MWCC evaluates the operands in list order, and MotionManager 0x17A1F0 computes b before
 * a ("daddu a0,s0; addiu v1,s0,0x40"); 0x3334C0 / 0x173EB0 / Stage 0x193990 match either way. */
/* SOLVED 0x3334C0 0x173EB0 0x17A1F0 */
static inline void vu0MulMatrix(void *d, void *a, void *b)
{
    __asm__ __volatile__(VU0_NR
        "lqc2 $vf4, 0x0(%2)\n"
        "lqc2 $vf5, 0x10(%2)\n"
        "lqc2 $vf6, 0x20(%2)\n"
        "lqc2 $vf7, 0x30(%2)\n"
        "addi $7, $0, 4\n"
        "1:\n"
        "lqc2 $vf8, 0x0(%1)\n"
        "vmulax.xyzw $ACC, $vf4, $vf8x\n"
        "vmadday.xyzw $ACC, $vf5, $vf8y\n"
        "vmaddaz.xyzw $ACC, $vf6, $vf8z\n"
        "vmaddw.xyzw $vf9, $vf7, $vf8w\n"
        "sqc2 $vf9, 0x0(%0)\n"
        "addi $7, $7, -1\n"
        "addi %1, %1, 0x10\n"
        "addi %0, %0, 0x10\n"
        "bne $0, $7, 1b\n"
        "vnop\n"
        VU0_RE : : "r"(d), "r"(b), "r"(a) : "memory", "$7");
}

/* vu0MulMatrix with three rows of b, then row 3 of a (vf7) stored as row 3 of d (a
 * rotation times a full matrix that keeps a's translation): the text above with
 * "addi a3,zero,3" and, after the loop, "sqc2 vf7,0x0(d)"              (batch 168 / 167) */
/* SOLVED 0x205970 0x205DE0 0x2061D0; also exact inside 0x204C50 */
static inline void vu0MulMatrix3(void *d, void *a, void *b)
{
    __asm__ __volatile__(VU0_NR
        "lqc2 $vf4, 0x0(%2)\n"
        "lqc2 $vf5, 0x10(%2)\n"
        "lqc2 $vf6, 0x20(%2)\n"
        "lqc2 $vf7, 0x30(%2)\n"
        "addi $7, $0, 3\n"
        "1:\n"
        "lqc2 $vf8, 0x0(%1)\n"
        "vmulax.xyzw $ACC, $vf4, $vf8x\n"
        "vmadday.xyzw $ACC, $vf5, $vf8y\n"
        "vmaddaz.xyzw $ACC, $vf6, $vf8z\n"
        "vmaddw.xyzw $vf9, $vf7, $vf8w\n"
        "sqc2 $vf9, 0x0(%0)\n"
        "addi $7, $7, -1\n"
        "addi %1, %1, 0x10\n"
        "addi %0, %0, 0x10\n"
        "bne $0, $7, 1b\n"
        "vnop\n"
        "sqc2 $vf7, 0x0(%0)\n"
        VU0_RE : : "r"(d), "r"(b), "r"(a) : "memory", "$7");
}

/* d = min(a, b) per element: lqc2 vf4,(a); lqc2 vf5,(b); vmini.xyzw vf6,vf4,vf5;
 * sqc2 vf6,(d)                                                          (batch 168 / 167) */
/* BLOCK 0x204C50 */
static inline void vu0MinVector(void *d, void *a, void *b)
{
    __asm__ __volatile__(VU0_NR
        "lqc2 $vf4, 0x0(%1)\n"
        "lqc2 $vf5, 0x0(%2)\n"
        "vmini.xyzw $vf6, $vf4, $vf5\n"
        "sqc2 $vf6, 0x0(%0)\n"
        VU0_RE : : "r"(d), "r"(a), "r"(b) : "memory");
}

/* box d = {min(a, b)@0, max(a, b)@0x10}: lqc2 vf4,(a); lqc2 vf5,(b); vmini.xyzw vf6,vf4,vf5;
 * vmax.xyzw vf7,vf4,vf5; sqc2 vf6,0(d); sqc2 vf7,0x10(d)   (batch 186 / 187, tu_00341060.c) */
/* SOLVED 0x342130 */
static inline void vu0MinMaxVector(void *d, void *a, void *b)
{
    __asm__ __volatile__(VU0_NR
        "lqc2 $vf4, 0x0(%1)\n"
        "lqc2 $vf5, 0x0(%2)\n"
        "vmini.xyzw $vf6, $vf4, $vf5\n"
        "vmax.xyzw $vf7, $vf4, $vf5\n"
        "sqc2 $vf6, 0x0(%0)\n"
        "sqc2 $vf7, 0x10(%0)\n"
        VU0_RE : : "r"(d), "r"(a), "r"(b) : "memory");
}

/* Sony's sceVu0TransMatrix text (vf1/vf2, GPRs a3/t0/t1 fixed):
 * lqc2 vf1,(v); lqc2 vf2,0x30(m); lq a3,0x0(m); lq t0,0x10(m); lq t1,0x20(m);
 * vadd.xyz vf2,vf2,vf1; sq a3,0x0(d); sq t0,0x10(d); sq t1,0x20(d); sqc2 vf2,0x30(d)
 *                                                                    54 / 34 */
/* SOLVED 0x301A30 0x1CE720 0x1FD330 0x332E70 0x335920 */
static inline void vu0TransMatrix(void *d, void *m, void *v)
{
    __asm__ __volatile__(VU0_NR
        "lqc2 $vf1, 0x0(%2)\n"
        "lqc2 $vf2, 0x30(%1)\n"
        "lq $7, 0x0(%1)\n"
        "lq $8, 0x10(%1)\n"
        "lq $9, 0x20(%1)\n"
        "vadd.xyz $vf2, $vf2, $vf1\n"
        "sq $7, 0x0(%0)\n"
        "sq $8, 0x10(%0)\n"
        "sq $9, 0x20(%0)\n"
        "sqc2 $vf2, 0x30(%0)\n"
        VU0_RE : : "r"(d), "r"(m), "r"(v) : "memory", "$7", "$8", "$9");
}

/* vu0MulMatrixUnrolled (below) as a statement macro: inside another inline that a large function expands many
 * times the helper became a call (`jal`), the macro does not. */
/* SOLVED 0x149B00 (tu_00147B30, batch 309: 60 times, inside the static inline t147_mtx) */
#define VU0_MULMATRIXUNROLLED(d, a, b) __asm__ __volatile__(VU0_NR \
        "lqc2 $vf1, 0x0(%1)\n" \
        "lqc2 $vf2, 0x10(%1)\n" \
        "lqc2 $vf3, 0x20(%1)\n" \
        "lqc2 $vf4, 0x30(%1)\n" \
        "lqc2 $vf5, 0x0(%2)\n" \
        "lqc2 $vf6, 0x10(%2)\n" \
        "lqc2 $vf7, 0x20(%2)\n" \
        "lqc2 $vf8, 0x30(%2)\n" \
        "vmulax.xyzw $ACC, $vf1, $vf5x\n" \
        "vmadday.xyzw $ACC, $vf2, $vf5y\n" \
        "vmaddaz.xyzw $ACC, $vf3, $vf5z\n" \
        "vmaddw.xyzw $vf9, $vf4, $vf5w\n" \
        "vmulax.xyzw $ACC, $vf1, $vf6x\n" \
        "vmadday.xyzw $ACC, $vf2, $vf6y\n" \
        "vmaddaz.xyzw $ACC, $vf3, $vf6z\n" \
        "vmaddw.xyzw $vf10, $vf4, $vf6w\n" \
        "vmulax.xyzw $ACC, $vf1, $vf7x\n" \
        "vmadday.xyzw $ACC, $vf2, $vf7y\n" \
        "vmaddaz.xyzw $ACC, $vf3, $vf7z\n" \
        "vmaddw.xyzw $vf11, $vf4, $vf7w\n" \
        "vmulax.xyzw $ACC, $vf1, $vf8x\n" \
        "vmadday.xyzw $ACC, $vf2, $vf8y\n" \
        "vmaddaz.xyzw $ACC, $vf3, $vf8z\n" \
        "vmaddw.xyzw $vf12, $vf4, $vf8w\n" \
        "sqc2 $vf9, 0x0(%0)\n" \
        "sqc2 $vf10, 0x10(%0)\n" \
        "sqc2 $vf11, 0x20(%0)\n" \
        "sqc2 $vf12, 0x30(%0)\n" \
        VU0_RE : : "r"((void *)(d)), "r"((void *)(a)), "r"((void *)(b)) : "memory")

/* d = a x b fully unrolled: a in vf1..vf4, b columns vf5..vf8, result vf9..vf12
 *                                                    62 / 2 (tu_00147B30 only) */
/* SOLVED 0x14EAC0 (tu_00147B30, batch 309: twice) */
static inline void vu0MulMatrixUnrolled(void *d, void *a, void *b)
{
    VU0_MULMATRIXUNROLLED(d, a, b);
}

/* ApplyMatrix with Sony's own registers (vf4..vf9), only in Sony-derived code
 * (tu_001145F0, 0x149B00):                                            ~15 / 14 */
/* UNTESTED */
static inline void vu0ApplyMatrixSony(void *d, void *m, void *v)
{
    __asm__ __volatile__(VU0_NR
        "lqc2 $vf4, 0x0(%1)\n"
        "lqc2 $vf5, 0x10(%1)\n"
        "lqc2 $vf6, 0x20(%1)\n"
        "lqc2 $vf7, 0x30(%1)\n"
        "lqc2 $vf8, 0x0(%2)\n"
        "vmulax.xyzw $ACC, $vf4, $vf8x\n"
        "vmadday.xyzw $ACC, $vf5, $vf8y\n"
        "vmaddaz.xyzw $ACC, $vf6, $vf8z\n"
        "vmaddw.xyzw $vf9, $vf7, $vf8w\n"
        "sqc2 $vf9, 0x0(%0)\n"
        VU0_RE : : "r"(d), "r"(m), "r"(v) : "memory");
}

/* ------------------------------ second family: mfc1 FIRST, $9, vf4..vf6 ---- */
/* Recognise: "mfc1 $t1, $fN" BEFORE the lqc2s and qmtc2.ni $t1 after them (21 sites in
 * Stage.c, StgTexture.c, tu_00212E40, tu_00341D40 ...). This is NOT the compiler
 * hoisting the mfc1: the asm text itself starts with mfc1, still noreorder [V 0x194760;
 * a reorder-mode block with the Sony order gives "mfc1; nop" and loses the delay slot]. */

/* d = max(min(a, b), f):  mfc1 t1,f; lqc2 vf4,(a); lqc2 vf5,(b); qmtc2.ni t1,vf6;
 * vmini.xyzw vf4,vf4,vf5; vmaxx.xyzw vf4,vf4,vf6x; sqc2 vf4,(d)          1 / 1 */
/* SOLVED 0x194760 */
static inline void vu0ClampVector(void *d, void *a, void *b, f32 f)
{
    __asm__ __volatile__(VU0_NR
        "mfc1 $9, %3\n"
        "lqc2 $vf4, 0x0(%1)\n"
        "lqc2 $vf5, 0x0(%2)\n"
        "qmtc2.ni $9, $vf6\n"
        "vmini.xyzw $vf4, $vf4, $vf5\n"
        "vmaxx.xyzw $vf4, $vf4, $vf6x\n"
        "sqc2 $vf4, 0x0(%0)\n"
        VU0_RE : : "r"(d), "r"(a), "r"(b), "f"(f) : "memory", "$9");
}

/* box {min@0, max@0x10}: d.min.xz = s.min.xz - f, d.max.xz = s.max.xz + f
 * mfc1 t1,f; lqc2 vf4,0(s); lqc2 vf5,0x10(s); qmtc2.ni t1,vf6; vsubx.xz vf4,vf4,vf6x;
 * vaddx.xz vf5,vf5,vf6x; sqc2 vf4,0(d); sqc2 vf5,0x10(d)                19 / 17
 * (block exact inside 0x2138E0 [V]; that function's C is not matched yet) */
/* SOLVED 0x1FD490 (batch 10); also exact inside 0x2138E0, 0x1FE330 */
static inline void vu0GrowBoxXZ(void *d, void *s, f32 f)
{
    __asm__ __volatile__(VU0_NR
        "mfc1 $9, %2\n"
        "lqc2 $vf4, 0x0(%1)\n"
        "lqc2 $vf5, 0x10(%1)\n"
        "qmtc2.ni $9, $vf6\n"
        "vsubx.xz $vf4, $vf4, $vf6x\n"
        "vaddx.xz $vf5, $vf5, $vf6x\n"
        "sqc2 $vf4, 0x0(%0)\n"
        "sqc2 $vf5, 0x10(%0)\n"
        VU0_RE : : "r"(d), "r"(s), "f"(f) : "memory", "$9");
}

/* a rectangle (x0, x1, z0, z1) in one vector grown by f: d.xz = s.xz - f, d.yw = s.yw + f
 * mfc1 t1,f; lqc2 vf4,(s); qmtc2.ni t1,vf5; vsubx.xz vf4,vf4,vf5x; vaddx.yw vf4,vf4,vf5x;
 * sqc2 vf4,(d)                                            (batch 186 / 187, tu_00341060.c) */
/* SOLVED 0x342130 */
static inline void vu0GrowRectXZ(void *d, void *s, f32 f)
{
    __asm__ __volatile__(VU0_NR
        "mfc1 $9, %2\n"
        "lqc2 $vf4, 0x0(%1)\n"
        "qmtc2.ni $9, $vf5\n"
        "vsubx.xz $vf4, $vf4, $vf5x\n"
        "vaddx.yw $vf4, $vf4, $vf5x\n"
        "sqc2 $vf4, 0x0(%0)\n"
        VU0_RE : : "r"(d), "r"(s), "f"(f) : "memory", "$9");
}

/* -------------------------------------------- distances (vf31 = (1,1,1,1)) ---- */
/* Hand-padded with vnop (no vwaitq). vf31 is set up elsewhere; the second point is
 * very often the scratchpad vector at 0x700000C0. Result = |b - a| or |b - a|^2. */

/* ... vsqrt Q,vf4x; vwaitq; cfc2.ni t1,vi22; mtc1 t1,r   (xyz)          59 / 45 */
/* SOLVED 0x301AA0 */
static inline f32 vu0Distance(void *a, void *b)
{
    f32 r;
    __asm__ __volatile__(VU0_NR
        "lqc2 $vf1, 0x0(%1)\n"
        "lqc2 $vf2, 0x0(%2)\n"
        "vsub.xyzw $vf3, $vf2, $vf1\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "vmuly.x $vf5, $vf31, $vf3y\n"
        "vmulz.x $vf6, $vf31, $vf3z\n"
        "vnop\n"
        "vmulax.x $ACC, $vf3, $vf3x\n"
        "vmadday.x $ACC, $vf5, $vf3y\n"
        "vmaddz.x $vf4, $vf6, $vf3z\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "vsqrt $Q, $vf4x\n"
        "vwaitq\n"
        "cfc2.ni $9, $vi22\n"
        "mtc1 $9, %0\n"
        VU0_RE : "=f"(r) : "r"(a), "r"(b) : "memory", "$9");
    return r;
}

/* ... qmfc2.ni t1,vf4; mtc1 t1,r   (xyz, squared)                         40 / 34 */
/* SOLVED 0x17A890 */
static inline f32 vu0Distance2(void *a, void *b)
{
    f32 r;
    __asm__ __volatile__(VU0_NR
        "lqc2 $vf1, 0x0(%1)\n"
        "lqc2 $vf2, 0x0(%2)\n"
        "vsub.xyzw $vf3, $vf2, $vf1\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "vmuly.x $vf5, $vf31, $vf3y\n"
        "vmulz.x $vf6, $vf31, $vf3z\n"
        "vnop\n"
        "vmulax.x $ACC, $vf3, $vf3x\n"
        "vmadday.x $ACC, $vf5, $vf3y\n"
        "vmaddz.x $vf4, $vf6, $vf3z\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "qmfc2.ni $9, $vf4\n"
        "mtc1 $9, %0\n"
        VU0_RE : "=f"(r) : "r"(a), "r"(b) : "memory", "$9");
    return r;
}

/* ... xz only, sqrt                                                       28 / 26 */
/* SOLVED 0x239460 */
static inline f32 vu0DistanceXZ(void *a, void *b)
{
    f32 r;
    __asm__ __volatile__(VU0_NR
        "lqc2 $vf1, 0x0(%1)\n"
        "lqc2 $vf2, 0x0(%2)\n"
        "vsub.xyzw $vf3, $vf2, $vf1\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "vmulz.x $vf6, $vf31, $vf3z\n"
        "vnop\n"
        "vnop\n"
        "vmulax.x $ACC, $vf3, $vf3x\n"
        "vmaddz.x $vf4, $vf6, $vf3z\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "vsqrt $Q, $vf4x\n"
        "vwaitq\n"
        "cfc2.ni $9, $vi22\n"
        "mtc1 $9, %0\n"
        VU0_RE : "=f"(r) : "r"(a), "r"(b) : "memory", "$9");
    return r;
}

/* ... xz only, squared                                                    84 / 54 */
/* SOLVED 0x155D60 */
static inline f32 vu0Distance2XZ(void *a, void *b)
{
    f32 r;
    __asm__ __volatile__(VU0_NR
        "lqc2 $vf1, 0x0(%1)\n"
        "lqc2 $vf2, 0x0(%2)\n"
        "vsub.xyzw $vf3, $vf2, $vf1\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "vmulz.x $vf6, $vf31, $vf3z\n"
        "vnop\n"
        "vnop\n"
        "vmulax.x $ACC, $vf3, $vf3x\n"
        "vmaddz.x $vf4, $vf6, $vf3z\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "qmfc2.ni $9, $vf4\n"
        "mtc1 $9, %0\n"
        VU0_RE : "=f"(r) : "r"(a), "r"(b) : "memory", "$9");
    return r;
}

/* ... xy only, squared (vu0Distance2XZ with y for z; batch 82)         84 / 54 */
/* SOLVED 0x16C420 (three times) */
static inline f32 vu0Distance2XY(void *a, void *b)
{
    f32 r;
    __asm__ __volatile__(VU0_NR
        "lqc2 $vf1, 0x0(%1)\n"
        "lqc2 $vf2, 0x0(%2)\n"
        "vsub.xyzw $vf3, $vf2, $vf1\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "vmuly.x $vf6, $vf31, $vf3y\n"
        "vnop\n"
        "vnop\n"
        "vmulax.x $ACC, $vf3, $vf3x\n"
        "vmaddy.x $vf4, $vf6, $vf3y\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "qmfc2.ni $9, $vf4\n"
        "mtc1 $9, %0\n"
        VU0_RE : "=f"(r) : "r"(a), "r"(b) : "memory", "$9");
    return r;
}

/* mfc1 t0,x; qmtc2.ni t0,vf1; vsqrt Q,vf1x; vwaitq; cfc2.ni t0,vi22; mtc1 t0,r
 *                                                                    21 / 18 */
/* SOLVED 0x3358B0 */
static inline f32 vu0Sqrt(f32 x)
{
    f32 r;
    __asm__ __volatile__(VU0_NR
        "mfc1 $8, %1\n"
        "qmtc2.ni $8, $vf1\n"
        "vsqrt $Q, $vf1x\n"
        "vwaitq\n"
        "cfc2.ni $8, $vi22\n"
        "mtc1 $8, %0\n"
        VU0_RE : "=f"(r) : "f"(x) : "$8");
    return r;
}

/* ------------------------------------------------- VU0 micro-program calls ---- */
/* The micro program (uploaded elsewhere) has entry points 0x00..0x80. Scalars go in
 * through t1 ($9) into vf1(/vf2).x, "qmfc2.i" waits for the program, results come
 * back from vf1(/vf2).x or the matrix in vf16..vf19. The entry address is part of
 * the asm text, so there is one helper per entry used (a "vcallms " #addr string
 * built by a macro does not compile: MWCC rejects the stringised piece [V]).
 * Meaning of the entries is a guess from the call sites (sin/cos/atan2/rotations). */

/* mfc1 t1,x; qmtc2.ni t1,vf1; vcallms 0x0; qmfc2.i t1,vf1; mtc1 t1,r
 * 0x00: 38 sites (1 more with a second mtc1)                                    */
/* SOLVED 0x228290 0x2236C0 */
static inline f32 vu0Micro00(f32 x)
{
    f32 r;
    __asm__ __volatile__(VU0_NR
        "mfc1 $9, %1\n"
        "qmtc2.ni $9, $vf1\n"
        "vcallms 0x0\n"
        "qmfc2.i $9, $vf1\n"
        "mtc1 $9, %0\n"
        VU0_RE : "=f"(r) : "f"(x) : "$9");
    return r;
}

/* same with vcallms 0x10                                                12 sites */
/* SOLVED 0x2236C0 */
static inline f32 vu0Micro10(f32 x)
{
    f32 r;
    __asm__ __volatile__(VU0_NR
        "mfc1 $9, %1\n"
        "qmtc2.ni $9, $vf1\n"
        "vcallms 0x10\n"
        "qmfc2.i $9, $vf1\n"
        "mtc1 $9, %0\n"
        VU0_RE : "=f"(r) : "f"(x) : "$9");
    return r;
}

/* mfc1 t1,a; qmtc2.ni t1,vf1; mfc1 t1,b; qmtc2.ni t1,vf2; vcallms 0x30;
 * qmfc2.i t1,vf1; mtc1 t1,r   (atan2-like)                           78 / 44 */
/* SOLVED 0x161790 0x3358B0 */
static inline f32 vu0Micro30(f32 a, f32 b)
{
    f32 r;
    __asm__ __volatile__(VU0_NR
        "mfc1 $9, %1\n"
        "qmtc2.ni $9, $vf1\n"
        "mfc1 $9, %2\n"
        "qmtc2.ni $9, $vf2\n"
        "vcallms 0x30\n"
        "qmfc2.i $9, $vf1\n"
        "mtc1 $9, %0\n"
        VU0_RE : "=f"(r) : "f"(a), "f"(b) : "$9");
    return r;
}

/* mfc1 t1,x; qmtc2.ni t1,vf1; vcallms 0x20; qmfc2.i t1,vf1; mtc1 t1,r0;
 * qmfc2.ni t1,vf2; mtc1 t1,r1   (sin/cos pair)                         28 / ? */
/* SOLVED 0x19A780 0x171860 (batch 10) */
static inline void vu0Micro20(f32 x, f32 *r0, f32 *r1)
{
    f32 a, b;
    __asm__ __volatile__(VU0_NR
        "mfc1 $9, %2\n"
        "qmtc2.ni $9, $vf1\n"
        "vcallms 0x20\n"
        "qmfc2.i $9, $vf1\n"
        "mtc1 $9, %0\n"
        "qmfc2.ni $9, $vf2\n"
        "mtc1 $9, %1\n"
        VU0_RE : "=f"(a), "=f"(b) : "f"(x) : "$9");
    *r0 = a;
    *r1 = b;
}

/* lqc2 vf16..vf19,0x0..0x30(m); mfc1 t1,x; qmtc2.ni t1,vf1; vcallms ADDR;
 * qmfc2.i t1,vf1; sqc2 vf16..vf19,0x0..0x30(d)   (rotate matrix by angle x)
 * 0x70: 68 sites, 0x80: 10, 0x60: 4                                          */
/* CALL is a complete string literal such as "vcallms 0x70\n" */
/* vu0Micro70: SOLVED 0x343BA0; vu0Micro80: SOLVED 0x17A1F0 (batch 13); vu0Micro60: UNTESTED (same text) */
#define VU0_MICRO_ROT_ASM(d, m, x, CALL)                                           \
    __asm__ __volatile__(VU0_NR                                                    \
        "lqc2 $vf16, 0x0(%1)\n"                                                    \
        "lqc2 $vf17, 0x10(%1)\n"                                                   \
        "lqc2 $vf18, 0x20(%1)\n"                                                   \
        "lqc2 $vf19, 0x30(%1)\n"                                                   \
        "mfc1 $9, %2\n"                                                            \
        "qmtc2.ni $9, $vf1\n"                                                      \
        CALL                                                                       \
        "qmfc2.i $9, $vf1\n"                                                       \
        "sqc2 $vf16, 0x0(%0)\n"                                                    \
        "sqc2 $vf17, 0x10(%0)\n"                                                   \
        "sqc2 $vf18, 0x20(%0)\n"                                                   \
        "sqc2 $vf19, 0x30(%0)\n"                                                   \
        VU0_RE : : "r"(d), "r"(m), "f"(x) : "memory", "$9")
static inline void vu0Micro60(void *d, void *m, f32 x) { VU0_MICRO_ROT_ASM(d, m, x, "vcallms 0x60\n"); }
static inline void vu0Micro70(void *d, void *m, f32 x) { VU0_MICRO_ROT_ASM(d, m, x, "vcallms 0x70\n"); }
static inline void vu0Micro80(void *d, void *m, f32 x) { VU0_MICRO_ROT_ASM(d, m, x, "vcallms 0x80\n"); }

/* lqc2 vf1,(a); lqc2 vf2,(b); vcallms 0x50; qmfc2.i t1,vf1;
 * sqc2 vf16..vf19,0x0..0x30(d)   (matrix from two vectors)             28 / 22 */
/* SOLVED 0x148DC0 0x1B4D70 0x1CE720 */
static inline void vu0Micro50(void *d, void *a, void *b)
{
    __asm__ __volatile__(VU0_NR
        "lqc2 $vf1, 0x0(%1)\n"
        "lqc2 $vf2, 0x0(%2)\n"
        "vcallms 0x50\n"
        "qmfc2.i $9, $vf1\n"
        "sqc2 $vf16, 0x0(%0)\n"
        "sqc2 $vf17, 0x10(%0)\n"
        "sqc2 $vf18, 0x20(%0)\n"
        "sqc2 $vf19, 0x30(%0)\n"
        VU0_RE : : "r"(d), "r"(a), "r"(b) : "memory", "$9");
}

/* lqc2 vf1,(a); vcallms 0x40; qmfc2.i t1,vf1; sqc2 vf16..vf19,(d)       8 / ? */
/* SOLVED 0x305610 (batch 105; 8 sites) */
static inline void vu0Micro40(void *d, void *a)
{
    __asm__ __volatile__(VU0_NR
        "lqc2 $vf1, 0x0(%1)\n"
        "vcallms 0x40\n"
        "qmfc2.i $9, $vf1\n"
        "sqc2 $vf16, 0x0(%0)\n"
        "sqc2 $vf17, 0x10(%0)\n"
        "sqc2 $vf18, 0x20(%0)\n"
        "sqc2 $vf19, 0x30(%0)\n"
        VU0_RE : : "r"(d), "r"(a) : "memory", "$9");
}

/* --------------------------------------------- added in batch 10 (at the end) ---- */

/* sceVu0CopyMatrix: lq a2,0x0(s); lq a3,0x10(s); lq t0,0x20(s); lq t1,0x30(s);
 * sq a2,0x0(d); sq a3,0x10(d); sq t0,0x20(d); sq t1,0x30(d)  (no COP2 at all)      */
/* SOLVED 0x335920 */
static inline void vu0CopyMatrix(void *d, void *s)
{
    __asm__ __volatile__(VU0_NR
        "lq $6, 0x0(%1)\n"
        "lq $7, 0x10(%1)\n"
        "lq $8, 0x20(%1)\n"
        "lq $9, 0x30(%1)\n"
        "sq $6, 0x0(%0)\n"
        "sq $7, 0x10(%0)\n"
        "sq $8, 0x20(%0)\n"
        "sq $9, 0x30(%0)\n"
        VU0_RE : : "r"(d), "r"(s) : "memory", "$6", "$7", "$8", "$9");
}

/* --------------------------------------------- added in batch 13 (at the end) ---- */

/* sceVu0InversMatrix (inverse of a rotation + translation matrix: transpose the 3x3 with
 * the EE 128-bit ops, new translation = -(R^T t)); GPRs t0..t7 fixed:
 * lq t0,0x0(s); lq t1,0x10(s); lq t2,0x20(s); lqc2 vf1,0x30(s); vmove.xyzw vf2,vf1;
 * vsub.xyz vf1,vf1,vf1; vmove.xyzw vf6,vf1; qmfc2.ni t3,vf1; pextlw t4,t1,t0;
 * pextuw t5,t1,t0; pextlw t6,t3,t2; pextuw t7,t3,t2; pcpyld t0,t6,t4; pcpyud t1,t4,t6;
 * pcpyld t2,t7,t5; qmtc2.ni t0/t1/t2,vf3/vf4/vf5; vmulax.xyz ACC,vf3,vf2x;
 * vmadday.xyz ACC,vf4,vf2y; vmaddz.xyz vf1,vf5,vf2z; vsub.xyz vf1,vf6,vf1;
 * sq t0/t1/t2,0x0/0x10/0x20(d); sqc2 vf1,0x30(d)                       2 functions */
/* SOLVED 0x179D50 (MotionManager, batch 13) */
static inline void vu0InversMatrix(void *d, void *s)
{
    __asm__ __volatile__(VU0_NR
        "lq $8, 0x0(%1)\n"
        "lq $9, 0x10(%1)\n"
        "lq $10, 0x20(%1)\n"
        "lqc2 $vf1, 0x30(%1)\n"
        "vmove.xyzw $vf2, $vf1\n"
        "vsub.xyz $vf1, $vf1, $vf1\n"
        "vmove.xyzw $vf6, $vf1\n"
        "qmfc2.ni $11, $vf1\n"
        "pextlw $12, $9, $8\n"
        "pextuw $13, $9, $8\n"
        "pextlw $14, $11, $10\n"
        "pextuw $15, $11, $10\n"
        "pcpyld $8, $14, $12\n"
        "pcpyud $9, $12, $14\n"
        "pcpyld $10, $15, $13\n"
        "qmtc2.ni $8, $vf3\n"
        "qmtc2.ni $9, $vf4\n"
        "qmtc2.ni $10, $vf5\n"
        "vmulax.xyz $ACC, $vf3, $vf2x\n"
        "vmadday.xyz $ACC, $vf4, $vf2y\n"
        "vmaddz.xyz $vf1, $vf5, $vf2z\n"
        "vsub.xyz $vf1, $vf6, $vf1\n"
        "sq $8, 0x0(%0)\n"
        "sq $9, 0x10(%0)\n"
        "sq $10, 0x20(%0)\n"
        "sqc2 $vf1, 0x30(%0)\n"
        VU0_RE : : "r"(d), "r"(s)
        : "memory", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15");
}

/* EE FPU, not VU0 (same recipe): |x| by clearing the sign bit in a fixed GPR:
 * mfc1 t2,x; lui t1,0x7FFF; ori t1,t1,0xFFFF; and t2,t2,t1; mtc1 t2,r
 * The same five instructions appear in im_manager 0x227BD0 (via near1()) and in 4 other
 * functions, e.g. DistantView 0x23B120 (batch 14 count). */
/* SOLVED 0x227BD0 (im_manager, batch 12; moved here in batch 18) */
static inline f32 fabs_bits(f32 x)
{
    f32 r;
    __asm__ __volatile__(VU0_NR
        "mfc1 $t2, %1\n"
        "lui $t1, 0x7FFF\n"
        "ori $t1, $t1, 0xFFFF\n"
        "and $t2, $t2, $t1\n"
        "mtc1 $t2, %0\n"
        VU0_RE : "=f"(r) : "f"(x) : "t1", "t2");
    return r;
}

/* EE FPU, plain C (no asm): angle wrap into -pi..pi with the original's "b join" after the
 * last arm, straight-line code (docs/notes/wrap_study.md): an if-return, then a ternary whose
 * plain `: a` arm is a copy the register allocator deletes only after branch optimisation;
 * `-pi >= a` = "c.lt.s -pi,a; bc1t". Asm: c.lt.s pi,a; bc1f ... b J; sub.s ... c.lt.s -pi,a;
 * bc1t J ... mtc1; b J; add.s a,2pi,a  (J right after that delay slot).
 * SOLVED tu_00151020 0x152DA0, MotionManager 0x17A530 (moved here in batch 26). The in-loop
 * form with a dead nop after every arm is wrap_pi (src/ModelManager.c). */
static inline f32 wrap_h(f32 a)
{
    if (3.1415927f < a) {
        return a - 6.2831855f;
    }
    return (-3.1415927f >= a) ? 6.2831855f + a : a;
}

/* vu0Distance2XZ as a statement macro (r = result lvalue). A helper with an "=f" output
 * (every float-returning helper, also one returning through a pointer) is NEVER inlined when it
 * is called from inside another inline function, static or not (`jal vu0Distance2XZ`; batch
 * 20 test: vu0Sqrt the same, vu0AddVector - no output - is inlined). Inside such a wrapper
 * write the block with this macro instead. */
/* SOLVED 0x155830 (tu_00151020, batch 20: inside the static inline jump_v) */
#define VU0_DISTANCE2XZ(r, a, b) __asm__ __volatile__(VU0_NR \
        "lqc2 $vf1, 0x0(%1)\n" \
        "lqc2 $vf2, 0x0(%2)\n" \
        "vsub.xyzw $vf3, $vf2, $vf1\n" \
        "vnop\n" \
        "vnop\n" \
        "vnop\n" \
        "vmulz.x $vf6, $vf31, $vf3z\n" \
        "vnop\n" \
        "vnop\n" \
        "vmulax.x $ACC, $vf3, $vf3x\n" \
        "vmaddz.x $vf4, $vf6, $vf3z\n" \
        "vnop\n" \
        "vnop\n" \
        "vnop\n" \
        "qmfc2.ni $9, $vf4\n" \
        "mtc1 $9, %0\n" \
        VU0_RE : "=f"(r) : "r"(a), "r"(b) : "memory", "$9")

#endif /* VU0_H */
