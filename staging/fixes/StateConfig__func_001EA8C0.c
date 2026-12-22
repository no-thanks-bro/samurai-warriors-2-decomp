/* Writes the pad set-up work copy w back: the two flags and the eight buttons of player pl in the
   game state, and the first flag to func_001036C0 for the player's pad.
   func_001EA8C0 (StateConfig, 0x1EA8C0, 0x1F0) -- MATCH, batch 322 Part F (was parked at 82.1%,
   batch 17).
   Check: tools/dk.sh python3 tools/check_fixes.py staging/fixes/StateConfig__func_001EA8C0.c
   Edits outside the function: none (the head's types and the inline padp_ok come with it). `on` is an
   enum (an int is folded into a sltu, 87.0%), the flags are stored with `? 1 : 0` through GSPAD(pl)
   each time (a PadFlags pointer 77.2%, `!= 0` 78.9%); no pragma. */
typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 rest : 4;
} PadBits;
/* the pads at 0x43FA00: types.h Pad68 D_0043FA00[] (batch 60) */
typedef Pad68 PadPort; /* 0x68 */
void func_001036C0(int port, int on);
inline int padp_ok(PadPort *p) {
    if (p->f64 & 1) {
        return (p->f65 & 1) == 1;
    }
    return 0;
}
typedef enum { CFG_OFF, CFG_ON } CfgSw;
//@ func_001EA8C0 0x1ea8c0
//== fix
void func_001EA8C0(int pl, PadW *w)
{
    u8 *k;
    int port;
    CfgSw on;
    int a, b;
    PadPort *pp;
    PadBits *pb;

    if (w->f20 == 0) on = CFG_OFF; else on = CFG_ON;
    a = w->f20 == 0;
    b = w->f21 == 0;
    if (pl == 0) port = 0;
    if (pl == 1) port = 4;
    GSPAD(pl).fl.b1 = a ? 1 : 0;
    func_001036C0(port, on);
    GSPAD(pl).fl.b2 = b ? 1 : 0;
    pp = &D_0043FA00[port];
    pb = (PadBits *)&pp->f64;
    if (padp_ok(pp)) pb->b3 = b ? 1 : 0;
    k = GSPAD(pl).key;
    *(u8 *)(D_003690F0[0] + (u32)k) = w->key[0];
    *(u8 *)(D_003690F0[1] + (u32)k) = w->key[1];
    *(u8 *)(D_003690F0[2] + (u32)k) = w->key[2];
    *(u8 *)(D_003690F0[3] + (u32)k) = w->key[3];
    *(u8 *)(D_003690F0[4] + (u32)k) = w->key[4];
    *(u8 *)(D_003690F0[5] + (u32)k) = w->key[5];
    *(u8 *)(D_003690F0[6] + (u32)k) = w->key[6];
    *(u8 *)(D_003690F0[7] + (u32)k) = w->key[7];
}
