#!/bin/sh
# Region-wise templates in one harness run (batch 89's idea, as a script in batch 93).
#
# usage (Git Bash, repo root):
#   tools/join_variants.sh T.c out.c "A:NAME=k1,k2 OTHER=*" "B:PERM=*" ...
#   tools/dk.sh python3 tools/mwcc_try.py src/<Unit>.c --variants out.c
#
# Each "TAG:SELECTION" is one tools/gen_variants.py selection of the template T.c (the
# selection as you would write it after T.c on gen_variants.py's command line; parts it does not
# name stay at their default key). The versions of all selections go into one --variants file,
# each version name prefixed with its TAG (A_..., B_...). Vary each region of a large function
# alone in its own selection, read the best key per region off one run, then combine them in the
# next run (StateShop 0x2E2980: 26 versions in run 3, the combination at 98.4% in run 4).
# Valid when T.c's shared head (the text before the first //%% line) has no @{...} placeholder:
# the head of the first selection's output is kept for all. out.c and T.c must be inside the repo
# (the container sees only the repo); the intermediate files go next to out.c (out.c.TAG).
t="$1"; out="$2"
[ -n "$t" ] && [ -n "$out" ] && [ $# -ge 3 ] || { sed -n '2,17p' "$0"; exit 2; }
shift 2
first=1
for spec in "$@"; do
    tag="${spec%%:*}"; sel="${spec#*:}"
    part="$out.$tag"
    # shellcheck disable=SC2086
    tools/dk.sh python3 tools/gen_variants.py "$t" $sel -o "$part" >/dev/null || { echo "join_variants: selection $tag failed" >&2; exit 1; }
    if [ $first = 1 ]; then
        sed "s|^//== |//== ${tag}_|" "$part" > "$out"; first=0
    else
        awk 'f{print} /^\/\/== /{if(!f){f=1; print}}' "$part" | sed "s|^//== |//== ${tag}_|" >> "$out"
    fi
    rm -f "$part"
done
echo "$out: $(grep -c '^//== ' "$out") versions"
