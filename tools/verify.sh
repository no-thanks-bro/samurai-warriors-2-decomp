#!/usr/bin/env bash
# One-command check of the project. Run from Git Bash on the host (it calls tools/dk.sh).
#
#   tools/verify.sh                      FULL check of the real build (two to three minutes):
#                                        configure, ninja, the sha1 line, the progress line,
#                                        and mwcc_try.py --data on every src/*.c unit (all
#                                        units in parallel, then each unit that was not
#                                        clean again on its own - see "every src/*.c unit").
#   tools/verify.sh --clean              the same FULL check from nothing (batch 271): asm/,
#                                        assets/, build/ and ninja's logs are deleted first,
#                                        then a fresh configure (no split skipped) and a full
#                                        build - nothing of an earlier run is reused. The main
#                                        session runs this one at each checkpoint (about four
#                                        minutes); the commit script keeps the incremental check.
#   tools/verify.sh staging/Unit.c ...   HARNESS check of staging files only. No configure,
#                                        no ninja - safe for a harness-only agent. Also fails
#                                        when a file's //@ tags and placeholders are not in
#                                        address order (tools/staging_order.py, batch 283).
#
# Last line of output: "VERIFY PASS ..." (exit 0) or "VERIFY FAIL" + the reasons (exit 1).
# tools/commit_batch.sh runs this and refuses to commit when it fails.
set -u
export DK_DOCKER_ARGS="${DK_DOCKER_ARGS:-} --cpu-shares=1024"   # before the sweeps (tools/dk.sh)
cd "$(dirname "${BASH_SOURCE[0]}")/.."

SHA='sha1 fbf675a6e7b35440f08999acb01f9b34c5cb0eb4 matches disc/SLUS_214.62 (2739504 bytes)'
tmp="$(mktemp)"
trap 'rm -f "$tmp"' EXIT
fail=()

clean=0
if [ "${1:-}" = "--clean" ]; then
    clean=1
    shift
    [ $# -eq 0 ] || { echo "VERIFY FAIL"; echo "  - --clean takes no staging files"; exit 1; }
fi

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
    # batch 283: the //@ tags and the asm placeholders in address order (promote.py refuses
    # a file that is not - found here while it is a staging file)
    if ! tools/dk.sh python3 tools/staging_order.py "$@" >"$tmp" 2>&1; then
        fail+=("functions out of address order (tools/staging_order.py)")
    fi
    tr -d '\r' <"$tmp"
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
# A "timing:" line before "src units=" gives the seconds of each phase (batch 259; report
# only): a commit after a header change rebuilds every C unit in its ninja phase.
# configure.py skips the split when nothing it reads changed (batch 271, its stamp); the
# split itself runs in the container and rewrites only the files that differ, so ninja
# rebuilds only what changed. --clean starts from nothing instead.
t0=$SECONDS
conf_args=()
tag=""
if [ $clean -eq 1 ]; then
    echo "clean check: asm/ assets/ build/ .ninja_log .ninja_deps deleted, fresh configure + full build"
    rm -f .ninja_log .ninja_deps
    conf_args=(--clean)
    tag=" (clean)"
fi
if tools/dk.sh python3 configure.py "${conf_args[@]}" >"$tmp" 2>&1; then
    grep '^configure.py: \(split \|wrote\|WARNING\)' "$tmp" | tr -d '\r'
else
    tail -5 "$tmp" | tr -d '\r'
    fail+=("configure.py failed")
fi
t1=$SECONDS
sha_line="$(tools/dk.sh ninja 2>&1 | tail -1 | tr -d '\r')"
t2=$SECONDS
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

# ---- every src/*.c unit against the original bytes ---------------------------------------
# One unit, checked on its own: the rule of this script since its first version. Only this
# function can add a unit to the failures.
check_unit() {
    local f="$1"
    if ! tools/dk.sh python3 tools/mwcc_try.py "$f" --data >"$tmp" 2>&1; then
        fail+=("compare tool failed (non-zero exit): $f")
        echo "FAIL $f"
    fi
    if grep -q 'DIFF\|MATCH\*' "$tmp"; then
        fail+=("DIFF or MATCH* in $f")
        echo "DATA/STAR $f"
    fi
    grep 'WARNING:' "$tmp" | sed "s|^ *|WARN $f: |" | head -5   # batch 169 (no failure)
}

# All units at once first: tools/harness_all.py runs the same mwcc_try.py --data on every
# unit in parallel inside ONE container (about half a minute for 186 units; one container
# per unit, one after another, took about six minutes). It calls a unit clean by the same
# rule as check_unit (exit 0, no DIFF, no MATCH*) and is stricter on a compile error.
#   - a unit it calls clean has passed;
#   - a unit it calls BAD is checked again on its own with check_unit, which decides
#     (so a hiccup of the parallel run can never fail the check by itself);
#   - when its answer is not complete (no result line, another unit count than src/*.c,
#     a BAD line that names no file), every unit is checked on its own, as before.
# Serial and parallel output were compared unit by unit on 2026-12-19 (186 units, three
# parallel runs, one on a cold compiler cache): no difference.
units="$(ls src/*.c | wc -l | tr -d ' ')"
par="$(mktemp)"
trap 'rm -f "$tmp" "$par"' EXIT
tools/dk.sh python3 tools/harness_all.py 2>&1 | tr -d '\r' >"$par"
bad_n="$(tail -1 "$par" | sed -n "s/^units $units, bad \([0-9][0-9]*\)$/\1/p")"
mapfile -t bad_files < <(awk '$1 == "BAD" { print $2 }' "$par")
complete=1
[ -n "$bad_n" ] && [ "$bad_n" -eq "${#bad_files[@]}" ] || complete=0
for f in "${bad_files[@]}"; do
    case "$f" in src/*.c) [ -f "$f" ] || complete=0 ;; *) complete=0 ;; esac
done
if [ $complete -eq 1 ]; then
    grep '^WARN \|^LABEL ' "$par"                # no failure (batch 169)
    for f in "${bad_files[@]}"; do
        echo "RECHECK $f (not clean in the parallel run: $(grep -m1 "^BAD  *$f " "$par" | cut -c1-160))"
        check_unit "$f"
    done
else
    echo "note: the parallel run gave no complete answer - every unit is checked on its own"
    tail -3 "$par"
    for f in src/*.c; do check_unit "$f"; done
fi
t3=$SECONDS
echo "timing$tag: configure $((t1 - t0)) s, ninja $((t2 - t1)) s, progress + units $((t3 - t2)) s, total $((t3 - t0)) s"
echo "src units=$units"
finish "$prog | $units C units${tag:+ |$tag}"
