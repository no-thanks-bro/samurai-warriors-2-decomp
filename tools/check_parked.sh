#!/usr/bin/env bash
# Compile every parked attempt (nonmatching/**/*.c) the way its header's re-run line says and
# print one line per file - "OK <score>" or "BROKEN <first error>" - and a count. Report only:
# it changes nothing and always exits 0; it is NOT part of tools/verify.sh (too slow for every
# batch). Run it after changing a shared header, and repair what it reports broken.
#
#   tools/check_parked.sh                         every nonmatching/**/*.c (~1 min)
#   tools/check_parked.sh nonmatching/sc_ctrl     one unit's folder (or single files;
#                                                 staging/nonmatching/<Unit> works too)
#   tools/check_parked.sh --unit MiniMap staging/improved/MiniMap__func_002191D0.c
#                                                 a parked file outside nonmatching/<Unit>/ (a
#                                                 study's staging/improved/ file; batch 283) -
#                                                 a `<Unit>__func_X.c` name says its unit alone
#   tools/check_parked.sh --unit MiniMap          no file named: the unit's own folders (batch 303)
#   tools/check_parked.sh --triage               rebuild docs/parked_triage.md: every parked
#                                                 file of nonmatching/ and staging/nonmatching/
#                                                 by mechanical class (tools/wall.py, ~35 s)
#
# The work is done by tools/check_parked.py inside the toolchain container (details there).
set -u
cd "$(dirname "${BASH_SOURCE[0]}")/.."
if [ "${1:-}" = "--triage" ]; then
    shift
    tools/dk.sh python3 tools/wall.py --md docs/parked_triage.md "$@"
    exit 0
fi
tools/dk.sh python3 tools/check_parked.py "$@"
exit 0
