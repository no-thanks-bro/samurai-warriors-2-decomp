/* Fix file (study 296 Part C): func_002CBBD0 (tu_002C2160, 0x2CBBD0, 0xC40) MATCHES.
 * Unit: src/tu_002C2160.c; function: func_002CBBD0 (replaces its INCLUDE_ASM line and the
 * "NON-MATCHING ..." comment above it; nonmatching/tu_002C2160/func_002CBBD0.c goes).
 * Edits outside the function: the head lines below (the typedef T2C2Rect, the macro T2C2_LS,
 * the view T2C2Dig with its macro T2C2_LP) go into the unit above the function, as they were in
 * the parked file's version; nothing else (the prototype at line 366 stays).
 * What made it match (99.9% -> MATCH): in the W.f364 == 2 arm the four r[] stores from a lerp's
 * target written as ONE 8-byte struct copy, `*(T2C2Rect *)r = *(T2C2Rect *)T2C2_LP(23, i)->tgt;`
 * (T2C2Rect = four s16 with 2-byte alignment, so MWCC copies it with four lh / sh pairs - the
 * same instructions). Four separate `r[j] = tgt[j]` stores came out the same, but the
 * post-allocation scheduler then put the digit index's `subu` above the first `lh`; the copy's
 * loads and stores are scheduled with the original's priorities (miniature
 * scratch_b296/pc/m2.c of study 296 Part C: m_scopy against m_base). The lerp[21] read before
 * the loop is the same copy (it matches either way; the same form as the loop's).
 * Check: tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_002C2160__func_002CBBD0.c
 */
typedef struct { s16 v[4]; } T2C2Rect;   /* a lerp's x, y, w, h copied as one 8-byte block */
#define T2C2_LS(A1, N) do { t2c_put(&W.lerp[17], r[0], r[1], r[2], r[3], al); t2c_to(&W.lerp[17], r[0], r[1] - 2, r[2], 0x1C, A1, N); } while (0)
typedef struct {
    u8 pad0[0x1FC];
    T2C2Lerp d23[3];    /* 0x1FC = lerp[23] */
    T2C2Lerp d26[3];    /* 0x238 = lerp[26] */
} T2C2Dig;
#define T2C2_LP(b, i) (&((T2C2Dig *)&D_005C4D50)->d##b[i])

//@ func_002CBBD0 0x2CBBD0
//== fix
/* the number page of func_002C5FC0 (W.f364 1 = roll in, 2 = still): the value v as digits
   d[1..n] (lowest first), W.f383 counts the frames of the roll-in - the banner lerp[20]
   (image 0x65; at frames 9 and 14 lerp[17] is set up from it), then the label 0x83 at lerp[21]
   / [22] (x moved by the digit count) and the digits 0x84 + d at lerp[23 + i] / [26 + i];
   at frame 0x1A W.f364 = 2 and sound 7. W.f364 2: the label and the digits at their targets. */
void func_002CBBD0(CpBuf *b, int v, int k)
{
    s16 r[4];
    u8 d[3];
    u8 al;
    u8 n;
    int i;
    u64 *g;
    n = 1;
    while (v / 10 > 0) {
        d[n++ - 1] = v % 10;
        v /= 10;
    }
    d[n - 1] = v % 10;
    if (W.f364 == 0) {
        return;
    }
    if (W.f364 == 1) {
        W.f383++;
        if (W.f383 < 9) {
            func_001B4EF0(&W.lerp[20], r, &al, 0, 1.0f);
            g = func_001051D0();
            g[2] = 0x48;
            g[3] = 0x43;
            func_00105310(g, k);
            func_001B1890(b, 0x65, r[0], r[1], 0, r[2], r[3], al, k, 0);
        } else if (W.f383 == 9) {
            func_001B4EF0(&W.lerp[20], r, &al, 0, 1.0f);
            g = func_001051D0();
            g[2] = 0x48;
            g[3] = 0x43;
            func_00105310(g, k);
            func_001B1890(b, 0x65, r[0], r[1], 0, r[2], r[3], al, k, 0);
            T2C2_LS(al, 5);
        } else if (W.f383 < 0xE) {
            func_001B4EF0(&W.lerp[20], r, &al, 0, 1.0f);
            g = func_001051D0();
            g[2] = 0x48;
            g[3] = 0x43;
            func_00105310(g, k);
            func_001B1890(b, 0x65, r[0], r[1], 0, r[2], r[3], al, k, 0);
        } else if (W.f383 == 0xE) {
            func_001B4EF0(&W.lerp[20], r, &al, 0, 1.0f);
            g = func_001051D0();
            g[2] = 0x48;
            g[3] = 0x43;
            func_00105310(g, k);
            func_001B1890(b, 0x65, r[0], r[1], 0, r[2], r[3], al, k, 0);
            T2C2_LS(0, 7);
        } else if (W.f383 < 0x10) {
            func_001B4EF0(&W.lerp[20], r, &al, 0, 1.0f);
            g = func_001051D0();
            g[2] = 0x48;
            g[3] = 0x43;
            func_00105310(g, k);
            func_001B1890(b, 0x65, r[0], r[1], 0, r[2], r[3], al, k, 0);
            func_001B4EF0(&W.lerp[21], r, &al, 0, 1.0f);
            func_001B1890(b, 0x83, r[0] + (n - 1) * 0x18, r[1], 0, r[2], r[3], al, k, 0);
            for (i = 0; i < n; i++) {
                func_001B4EF0(T2C2_LP(23, i), r, &al, 0, 1.0f);
                func_001B1890(b, d[n - i - 1] + 0x84, r[0], r[1], 0, r[2], r[3], al, k, 0);
            }
        } else if (W.f383 < 0x15) {
            func_001B4EF0(&W.lerp[20], r, &al, 0, 1.0f);
            g = func_001051D0();
            g[2] = 0x48;
            g[3] = 0x43;
            func_00105310(g, k);
            func_001B1890(b, 0x65, r[0], r[1], 0, r[2], r[3], al, k, 0);
            func_001B4EF0(&W.lerp[22], r, &al, 0, 1.0f);
            func_001B1890(b, 0x83, r[0] + (n - 1) * 0x18, r[1], 0, r[2], r[3], al, k, 0);
            for (i = 0; i < n; i++) {
                func_001B4EF0(T2C2_LP(26, i), r, &al, 0, 1.0f);
                func_001B1890(b, d[n - i - 1] + 0x84, r[0], r[1], 0, r[2], r[3], al, k, 0);
            }
            func_001B4EF0(&W.lerp[21], r, &al, 0, 1.0f);
            func_001B1890(b, 0x83, r[0] + (n - 1) * 0x18, r[1], 0, r[2], r[3], al, k, 0);
            for (i = 0; i < n; i++) {
                func_001B4EF0(T2C2_LP(23, i), r, &al, 0, 1.0f);
                func_001B1890(b, d[n - i - 1] + 0x84, r[0], r[1], 0, r[2], r[3], al, k, 0);
            }
        } else if (W.f383 < 0x1A) {
            func_001B4EF0(&W.lerp[22], r, &al, 0, 1.0f);
            func_001B1890(b, 0x83, r[0] + (n - 1) * 0x18, r[1], 0, r[2], r[3], al, k, 0);
            for (i = 0; i < n; i++) {
                func_001B4EF0(T2C2_LP(26, i), r, &al, 0, 1.0f);
                func_001B1890(b, d[n - i - 1] + 0x84, r[0], r[1], 0, r[2], r[3], al, k, 0);
            }
            func_001B4EF0(&W.lerp[21], r, &al, 0, 1.0f);
            func_001B1890(b, 0x83, r[0] + (n - 1) * 0x18, r[1], 0, r[2], r[3], al, k, 0);
            for (i = 0; i < n; i++) {
                func_001B4EF0(T2C2_LP(23, i), r, &al, 0, 1.0f);
                func_001B1890(b, d[n - i - 1] + 0x84, r[0], r[1], 0, r[2], r[3], al, k, 0);
            }
        } else if (W.f383 == 0x1A) {
            func_001B4EF0(&W.lerp[22], r, &al, 0, 1.0f);
            func_001B1890(b, 0x83, r[0] + (n - 1) * 0x18, r[1], 0, r[2], r[3], al, k, 0);
            for (i = 0; i < n; i++) {
                func_001B4EF0(T2C2_LP(26, i), r, &al, 0, 1.0f);
                func_001B1890(b, d[n - i - 1] + 0x84, r[0], r[1], 0, r[2], r[3], al, k, 0);
            }
            func_001B4EF0(&W.lerp[21], r, &al, 0, 1.0f);
            func_001B1890(b, 0x83, r[0] + (n - 1) * 0x18, r[1], 0, r[2], r[3], al, k, 0);
            W.f364 = 2;
            for (i = 0; i < n; i++) {
                func_001B4EF0(T2C2_LP(23, i), r, &al, 0, 1.0f);
                func_001B1890(b, d[n - i - 1] + 0x84, r[0], r[1], 0, r[2], r[3], al, k, 0);
            }
            func_00244890(7, 0, 0x2CDC, 0x2CDC, 0x1000);
        }
    } else {
        *(T2C2Rect *)r = *(T2C2Rect *)W.lerp[21].tgt;
        func_001B1890(b, 0x83, r[0] + (n - 1) * 0x18, r[1], 0, r[2], r[3], W.lerp[21].a1, k, 0);
        for (i = 0; i < n; i++) {
            *(T2C2Rect *)r = *(T2C2Rect *)T2C2_LP(23, i)->tgt;
            func_001B1890(b, d[n - i - 1] + 0x84, r[0], r[1], 0, r[2], r[3], T2C2_LP(23, i)->a1, k, 0);
        }
    }
    g = func_001051D0();
    g[2] = 0x44 | ((u64)0x80 << 32);
    g[3] = 0x43;
    func_00105310(g, k);
}
