# Prepended by mwccgap to every INCLUDE_ASM / INCLUDE_RODATA .s file (configure.py:
# --macro-inc-path). splat's per-function files carry no .set lines, and gas must
# not reorder or fill delay slots (the bytes would change).
.set noat
.set noreorder
.include "macro.inc"
