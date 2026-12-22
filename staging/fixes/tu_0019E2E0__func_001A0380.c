/* Player pl's four item timers (ItemModel.c's items 8 .. 12) run for at least 300 frames, longer by his item kind 0x26.
   func_001A0380 (tu_0019E2E0, 0x1A0380, 0x200) -- MATCH, batch 318 Part E.
   Check: tools/dk.sh python3 tools/check_fixes.py staging/fixes/tu_0019E2E0__func_001A0380.c
   Before it goes in: nothing in config/units.csv; the function stays global (its prototype is in the unit).
   D_0037A34F has a local extern in src/ItemModel.c too (the same type): it belongs in one header.
   What decided it: ItemModel.c's IM_TIMER form, the flag word through the global view (T19E_GS->pl[pl].f1C)
   and the timer through the player pointer (q->f20[k]); the item byte through T19EChr, not GameChara
   (docs/notes/batch318.md, Part E). */
void func_001D7F30(Chara *o);    /* tu_001D5740.c */
extern u8 D_0037A34F[];     /* .rodata, one byte: the rate of item kind 0x26 */

/* timer k of player pl runs for at least t frames (ItemModel.c's IM_TIMER) */
#define T19E_TIMER(k, t)                                \
    {                                                   \
        u32 *tm;                                        \
        u32 v;                                          \
        T19E_GS->pl[pl].f1C |= 1 << (k);                \
        tm = &q->f20[k];                                \
        v = t;                                          \
        if (*tm < v) {                                  \
            *tm = v;                                    \
        }                                               \
    }
//@ func_001A0380 0x1a0380
//== fix
void func_001A0380(int pl)
{
    T19EPl *q = &T19E_GS->pl[pl];
    u8 x = T19E_GS->chr[q->chara].bon[0x26];
    f32 m = 1.0f;

    if (t19e_on(x)) {
        m += (f32)(u8)(x & ~0x80) / (f32)D_0037A34F[0];
    }
    T19E_TIMER(1, 300.0f * m)
    T19E_TIMER(2, 300.0f * m)
    T19E_TIMER(4, 300.0f * m)
    T19E_TIMER(3, 300.0f * m)
    func_001D7F30(&D_00484350[pl]);
}
