# Batch 305 (real build): study 318's fix files, then tu_002691D0

## Part A

### Summary

Study 318's seven fix files (Parts A-E), one commit per group. Group 1: SceneTitle func_002A1970, with
the unit's new `.sdata` range 0x39C190-0x39C198.
Group 2: tu_001FEBA0 func_001FF360 (its `#include "vu0.h"` moved to the head of the file).
Group 3: tu_002EC250 func_002EC600, tu_00147B30 func_00147B90 and func_0014DBB0, with the two units'
`.rodata` ranges (0x38F4F0-0x38F510, 0x376D50-0x376DB0).
