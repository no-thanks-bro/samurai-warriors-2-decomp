# Batch 334 - study, fast lane: 22 parked functions in 13 units (harness-only)

## Part A (sc_ctrl)

**Summary.** All three functions MATCH (0x520 bytes), three fix files; nothing in the build changed.

| function | address | size | was | what made it match |
| --- | --- | --- | --- | --- |
| func_001898D0 | 0x1898D0 | 0x110 | 90.8% | the first three of four early-return flag tests in one `if (a \|\| b \|\| c) return;`, the fourth an `if` of its own |
| func_001894D0 | 0x1894D0 | 0xC0 | 95.7% | func_00190B60 has a fifth parameter `on`: the flag lives in `$t0` as that argument |
| func_00183A20 | 0x183A20 | 0x350 | 91.0% | the random-digit loop: the store through a pointer stepped with the count, the counter = the first loop's `i` reused |

Fix files: `staging/fixes/sc_ctrl__func_001898D0.c`, `staging/fixes/sc_ctrl__func_001894D0.c`,
`staging/fixes/sc_ctrl__func_00183A20.c` (all static: each has one caller, in the unit).

### New idioms

- *[code] A value computed into `$t0`, copied with `daddu a3, t0` for one call and not used by the other call*: the other
  callee has a fifth parameter that the draft misses (`$t0` = argument 5) - func_001894D0.
- *[flow] One test in a row of early returns kept as `beqz v, next; nop; b epilogue+4; ld ra`*: it is the last operand of an
  `||` condition; split the row after it (`if (a || b || c) return; if (d) return;`) - func_001898D0.
- *[regs] A loop's base address is loaded into the register the store then steps (`lui t4; addiu t4; daddu a2, t4`), ours
  loads the base into another register and copies it to the store pointer*: the store goes through a C pointer stepped with
  the count (`w[OFF] = v; i++; w++;`), the reads stay indexed on the symbol - func_00183A20.
- *[regs] A loop counter numbered after the loop's strength-reduced pointers*: it is a variable used earlier in the function
  (its later web is numbered last), not a local of the block - func_00183A20.

### Leads for others

- tu_00190780 func_00190B60 (Part I): `bits` is an `int` parameter for the caller func_001894D0 (a u8 adds an andi there).

### Check

`tools/dk.sh python3 tools/check_fixes.py staging/fixes/sc_ctrl__*.c` -> `MATCH 212/212`, `47/47`, `65/65`; `unit sc_ctrl: 129/129 MATCH, data OK`.
Left in sc_ctrl: func_00183F40 (Part B). For the next review: nothing.
