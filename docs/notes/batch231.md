# Batch 231 (real build): study 232's fix files, then leads and large functions

## Summary

- **Part 1 (study 232's fix files): two functions MATCH in the build** (0x260 + 0x3C0 = 0x620
  bytes), sha1 OK at the first build:
  - tu_001E2F60 **func_001E44D0** (0x260): the two arms' instance pointers declared at the head
    before the counter (study 232 idiom 1);
  - tu_0033BE60 **func_0033D680** (0x3C0): sq[i] in a local defined first, the f11[k] byte read
    through a volatile pointer (study 232 idiom 3 = the brief's pin).
  Both applied with `tools/apply_variant.py` (the fix file's long header replaced by a short
  comment above each function); their parked files and the fix files are deleted
  (`staging/fixes/` is empty and gone). Every other parked file of the two units keeps its score
  (`tools/check_parked.sh`: 14 OK, scores = headers). Study 232's idioms are in guide section 6,
  "Register numbering" (after study 224's block), and the open-class line of guide section 8 is
  updated (the counter in the HIGHER register is only open without arm pointers, func_00168AD0).
- **Part 2 lead**: tu_00348540 func_00348540's parked file now has study 232's 97.8% form as its
  best (`//== best`; the older form kept as `//== b178`, 94.3%); the unit's comment says 97.8%.

## Per function

| unit | function | size | runs | what made it match |
|---|---|---|---|---|
| tu_001E2F60 | func_001E44D0 | 0x260 | 1 (harness --data) | study 232's fix file as it was |
| tu_0033BE60 | func_0033D680 | 0x3C0 | 1 (harness --data) | study 232's fix file as it was |
| tu_00348540 | func_00348540 | 0x3A0 | 1 | parked: 94.3% -> 97.8% (study 232's form written in) |

## For the next review

- (filled in at the end of the batch)
