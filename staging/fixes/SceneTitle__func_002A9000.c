/* Unpacks an LZ stream with a window of 2048 bytes.
   func_002A9000 (SceneTitle, 0xF0): MATCH, study 328 Part D (was 56.7%). The four unpackers func_002A8F10 /
   9000 / 90F0 / 91E0 are one macro, ST_UNLZ(name, B) with B = 10 / 11 / 12 / 13.
   What did it (numbering, docs/notes/batch328.md Part D): p and the copy length declared before start and lit,
   the length in its own variable, and the first statements in the order code, lit, f, m, n, start.
   In the macro: a set flag bit = a literal byte, else a code: its low B bits the position in the window
   (0 = end), the rest the length - 3. Static, as func_002A9360 needs it (none of them writes v0).
   Nothing else in the unit has to change (the old extern prototypes become static). */
#define ST_UNLZ(name, B) \
static void name(StLz *h, u8 *dst) \
{ \
    u64 m; \
    u64 *f; \
    int n; \
    u16 *code; \
    int w; \
    int pos; \
    int len; \
    u8 *p; \
    u8 *start; \
    u8 *lit; \
\
    code = (u16 *)((u8 *)h + (h->code & ~3)); \
    lit = (u8 *)h + (h->lit & ~3); \
    f = (u64 *)h + 1; \
    m = 0; \
    n = 0; \
    start = dst; \
    for (;;) { \
        m >>= 1; \
        if (m == 0) { \
            m = 0x8000000000000000; \
            f++; \
        } \
        if (*f & m) { \
            *dst++ = *lit++; \
            n++; \
        } else { \
            w = *code; \
            pos = w & ((1 << (B)) - 1); \
            if (pos == 0) { \
                return; \
            } \
            p = start + ((n & -(1 << (B))) + pos - 1); \
            if ((n & ((1 << (B)) - 1)) < pos) { \
                p -= 1 << (B); \
            } \
            len = (w >> (B)) + 3; \
            code++; \
            n += len; \
            for (; len != 0; len--) { \
                *dst++ = *p++; \
            } \
        } \
    } \
}

//@ func_002A9000 0x2a9000
//== fix
ST_UNLZ(func_002A9000, 11)
