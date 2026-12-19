# Conventions (guide §4 before batch 275, without the headers table)

Reference file of the guide. The core `docs/decomp_guide.md` has the short form of these rules (section "Conventions every function needs"); this is the full text, unchanged. The headers table is `docs/guide/headers.md`.

Old section numbers (`guide §N`, `section N` in notes, tools and this text) point here:
§0–§3, §8, §9 = the core `docs/decomp_guide.md` (long form: `docs/guide/procedure.md`);
§4 = `docs/guide/conventions.md` + `docs/guide/headers.md`; §5 = `docs/guide/data.md`;
§6 = `docs/guide/idioms.md` (by symptom: `docs/guide/index.md`); §7 = `docs/guide/vu0.md`.

---

## 4. Conventions

**Files.** One C file per unit: `src/<unit>.c` (name from `file_map.csv`, see section 2).
Shared declarations go to `include/`:

(The headers table that stood here is `docs/guide/headers.md`.)

The rule: a declaration lives in the C file that uses it while only that file uses it
(unit-private: `static` functions, the unit's own structs, externs only it needs). As soon
as a second C file needs the same type, prototype or extern, move it to the header of the
unit that defines the object/function (or `types.h` if that unit is unknown or still asm)
and include that header in both - never two copies of one declaration (MWCC rejects
conflicting ones, and a copy with a different size silently changes gp-relative access).
Before declaring a `func_`/`D_` symbol, `grep -n NAME include/` - it may be there already.
Never put game data or asm under `include/` or `src/`; only our own C.

**File names in strings.** `__FILE__` is the basename, but for a C unit that still has
`INCLUDE_ASM` lines mwccgap compiles a temporary copy (`src/tmpXXXX.c`), so `__FILE__`
would be wrong there: write the name and line as literals (`"file.c", 61`), as the
matched units do.

**Types.** MWCC PS2: `int` 4, `long` **8**, `long long` 8, pointer 4, `short` 2, `enum` 4
bytes; plain `char` is signed. `u64`/`s64` are `long`.

**Names.** Unknown functions are `func_XXXXXXXX`, data `D_XXXXXXXX`, jump tables
`jtbl_XXXXXXXX` (upper-case hex, the address). To give something a real name, add
`RealName = 0xADDR; // type:func` (or without `type:func` for data) to
`config/symbol_addrs.txt`, re-run configure.py (the next `ninja` does it by itself),
and rename it in every C file that uses it (`grep -rn func_XXXXXXXX src include`).
Names found by the segment map are copied in with
`.venv/Scripts/python -I tools/import_names.py` (between markers at the end of the file).
Keep the `//@` tag line in sync with the name.

**Externs and gp-relative access.** MWCC accesses an `extern` object with
`%gp_rel` (one instruction, `$gp`) if its declared size is **8 bytes or less**, and with
`lui`+`%lo` otherwise. So every extern must have the right size:

```c
extern s32 D_0039C5A0;          /* 4 bytes  -> gp-relative (asm shows %gp_rel(D_0039C5A0)) */
extern Big_597ab0 D_00597AB0;   /* 64 bytes -> lui/addiu  (asm shows %hi/%lo)            */
extern u8 D_005C1280[16];       /* size unknown but > 8: give it a size > 8               */
extern void *D_004C784C[];      /* 4-byte object the original reaches with lui: use [0]  */
```

`tools/funcasm.py ADDR --refs` marks which symbols the original reads gp-relative.
A struct declared too small silently turns an absolute access into a gp-relative one
(mwcc_try then shows a mismatch at that instruction). Objects in `.sdata`/`.sbss`
(0x39BF00-0x39C880) are the gp-relative ones; a small object elsewhere (`.bss`, or a word
inside a big block) that the original reaches with `lui` is declared as an incomplete array
(unless the original reloads it after pointer stores: §6 "Re-reads").

**Prototypes.** Declare every called function with the right parameter types; a `u8`/`s16`
parameter makes the *callee* zero/sign-extend it (`andi 0xff` at the top of the
function), and the *caller* masks the argument (`andi 0xFF`) when calling it.
