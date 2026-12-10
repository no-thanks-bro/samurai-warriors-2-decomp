#!/usr/bin/env bash
# One-command check of the project. Run from Git Bash on the host (it calls tools/dk.sh).
#
#   tools/verify.sh                      FULL check of the real build (a few minutes):
#                                        configure, ninja, the sha1 line, the progress line,
#                                        and mwcc_try.py --data on every src/*.c unit.
#   tools/verify.sh staging/Unit.c ...   HARNESS check of staging files only. No configure,
#                                        no ninja - safe for a harness-only agent.
#
# Last line of output: "VERIFY PASS ..." (exit 0) or "VERIFY FAIL" + the reasons (exit 1).
# tools/commit_batch.sh runs this and refuses to commit when it fails.
set -u
cd "$(dirname "${BASH_SOURCE[0]}")/.."

SHA='sha1 fbf675a6e7b35440f08999acb01f9b34c5cb0eb4 matches disc/SLUS_214.62 (2739504 bytes)'
tmp="$(mktemp)"
trap 'rm -f "$tmp"' EXIT
fail=()

finish() {
    if [ ${#fail[@]} -eq 0 ]; then
        echo "VERIFY PASS${1:+ | $1}"
        exit 0
    fi
    echo "VERIFY FAIL"
    printf '  - %s\n' "${fail[@]}"
    exit 1
}

# ---- harness mode: staging files only -------------------------------------------------
if [ $# -gt 0 ]; then
    for f in "$@"; do
        if [ ! -f "$f" ]; then fail+=("no such file: $f"); continue; fi
        if ! tools/dk.sh python3 tools/mwcc_try.py "$f" --short --data >"$tmp" 2>&1; then
            fail+=("compare tool failed (non-zero exit): $f")
        fi
        if grep -q 'DIFF\|MATCH\*' "$tmp"; then fail+=("DIFF or MATCH* in $f"); fi
        echo "$f: $(grep -m1 ' match' "$tmp" | tr -d '\r' | sed 's/.* \([0-9]*\/[0-9]* match\).*/\1/')"
        grep 'DIFF\|MATCH\*' "$tmp" | head -20
        grep 'WARNING:' "$tmp" | head -5     # batch 169: calls without a prototype (no failure)
    done
    finish "staging files: $*"
fi

# ---- full mode: the real build --------------------------------------------------------
tools/dk.sh python3 configure.py 2>&1 | tail -1 | tr -d '\r'
sha_line="$(tools/dk.sh ninja 2>&1 | tail -1 | tr -d '\r')"
echo "$sha_line"
case "$sha_line" in
    OK*"$SHA"*) ;;
    *) fail+=("build did not end with the sha1 OK line") ;;
esac

prog="$(tools/dk.sh python3 tools/progress.py 2>&1 | head -1 | tr -d '\r')"
echo "$prog"
case "$prog" in
    progress:*) ;;
    *) fail+=("no progress line from tools/progress.py") ;;
esac

units=0
for f in src/*.c; do
    units=$((units + 1))
    if ! tools/dk.sh python3 tools/mwcc_try.py "$f" --data >"$tmp" 2>&1; then
        fail+=("compare tool failed (non-zero exit): $f")
        echo "FAIL $f"
    fi
    if grep -q 'DIFF\|MATCH\*' "$tmp"; then
        fail+=("DIFF or MATCH* in $f")
        echo "DATA/STAR $f"
    fi
    grep 'WARNING:' "$tmp" | sed "s|^ *|WARN $f: |" | head -5   # batch 169 (no failure)
done
echo "src units=$units"
finish "$prog | $units C units"
