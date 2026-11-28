#!/usr/bin/env bash
# Compile every parked attempt (nonmatching/**/*.c) the way its header's re-run line says and
# print one line per file - "OK <score>" or "BROKEN <first error>" - and a count. Report only:
# it changes nothing and always exits 0; it is NOT part of tools/verify.sh (too slow for every
# batch). Run it after changing a shared header, and repair what it reports broken.
#
#   tools/check_parked.sh                         every nonmatching/**/*.c (~1 min)
#   tools/check_parked.sh nonmatching/sc_ctrl     one unit's folder (or single files;
#                                                 staging/nonmatching/<Unit> works too)
#
# The work is done by tools/check_parked.py inside the toolchain container (details there).
set -u
cd "$(dirname "${BASH_SOURCE[0]}")/.."
tools/dk.sh python3 tools/check_parked.py "$@"
exit 0
