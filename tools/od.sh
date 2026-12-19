#!/usr/bin/env bash
# Compile a minimal-test C file with the build's MWCC (through mwcc_try.py --keep) and print the
# disassembly of every function, one instruction per line (batch 76's scratch_sched/od.sh, moved
# here in batch 77). One compile answers several "what does MWCC do with form X" questions
# without a real function to compare against (docs/guide/idioms.md, "Scheduling order of
# independent chains").
#   tools/od.sh scratch_x/m2.c [func ...]
# Git Bash, repo root. The file must be inside the repo (the container sees only the repo) and
# needs one `//@ name 0xADDR` tag line (any address; the comparison result is ignored). The
# object and the full disassembly are kept in scratch_od/k_<file>/ (git-ignored).
set -e
cd "$(dirname "$0")/.."
src="$1"; shift
k="scratch_od/k_$(basename "$src" .c)"
rm -rf "$k"; mkdir -p "$k"
tools/dk.sh python3 tools/mwcc_try.py "$src" --keep "$k" -q > "$k/log.txt" 2>&1 || true
if ! ls "$k"/*.o >/dev/null 2>&1; then cat "$k/log.txt"; exit 1; fi
tools/dk.sh mips-linux-gnu-objdump -dr --no-show-raw-insn -M no-aliases "$k"/*.o > "$k/dis.txt"
if [ $# -gt 0 ]; then
  for f in "$@"; do awk -v f="<$f>:" '$2==f{p=1;print;next} /^[0-9a-f]+ </{p=0} p&&NF' "$k/dis.txt"; done
else
  grep -v "^$\|file format\|Disassembly of" "$k/dis.txt"
fi
