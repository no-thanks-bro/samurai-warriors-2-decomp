#!/usr/bin/env bash
# Verify a finished batch and commit it - the ONLY way an agent commits.
# It refuses to commit when the check fails. Run from Git Bash on the host.
#
#   tools/commit_batch.sh build   <N> "<what was done>" [extra paths...]
#       Real-build agent. Runs the FULL tools/verify.sh, writes the progress line into
#       STATE.md, updates the README's progress display (its sentence and the row of
#       blocks, docs/progress-*.svg), ticks item N in docs/queue.md, and commits:
#       STATE.md README.md docs/progress-*.svg docs/queue.md config include src nonmatching tools configure.py
#       docs/decomp_guide.md docs/guide docs/build.md docs/notes/batchN.md + the extra paths
#       (e.g. staging files a promotion deleted or moved).
#
#   tools/commit_batch.sh staging <N> "<what was done>" staging/Unit.c [extra paths...]
#       Harness-only agent. Checks each staging/<Unit>.c given with tools/verify.sh (no build;
#       staging/fixes/*.c and other paths below staging/<dir>/ are only committed),
#       ticks item N in docs/queue.md, and commits only: docs/queue.md
#       docs/notes/batchN.md, the given paths, and staging/nonmatching/<Unit>/.
#
#   tools/commit_batch.sh study   <N> "<what was done>" [staging/fixes/... paths]
#       Harness-only STUDY batch. No check is run (the agent checks its fix files itself
#       and says so in the notes). Ticks item N and commits only: docs/queue.md,
#       docs/notes/batchN.md and the given paths (never src/, include/, config/, tools/).
#
# After the commit, every mode pushes `main` to the published repo with tools/push.sh
# (it prints "PUSH: OK ..." or "PUSH: FAILED - ..." above the RESULT line). A failed push
# does not undo the commit.
#
# Env: COAUTHOR="Co-Authored-By: Name <mail>"  trailer for the commit message
#      DRY_RUN=1                               check and print, change and commit nothing
#
# Last line: "RESULT: COMMITTED <hash> | <message>" (exit 0)
#         or "RESULT: NOT COMMITTED - <why>"        (exit 1)
# Never run `git commit`, `git push`, `git reset`, `git checkout --` or `--amend` by hand.
set -u
cd "$(dirname "${BASH_SOURCE[0]}")/.."

no() { echo "RESULT: NOT COMMITTED - $*"; exit 1; }

[ $# -ge 3 ] || no "usage: tools/commit_batch.sh build|staging <N> \"<what>\" [paths...]"
mode="$1"; n="$2"; what="$3"; shift 3
case "$n" in ''|*[!0-9]*) no "batch number must be a number, got '$n'" ;; esac
notes="docs/notes/batch$n.md"
[ -f "$notes" ] || no "$notes does not exist - write the notes first"

paths=()
case "$mode" in
build)
    out="$(tools/verify.sh)"; rc=$?
    echo "$out"
    [ $rc -eq 0 ] || no "tools/verify.sh failed (fix it, or put the function back to INCLUDE_ASM and park the attempt)"
    # The idioms index must still point at its idioms (batch 275). Report only: a stale
    # index does not stop the commit, but the note says how to repair it.
    gi="$(tools/dk.sh python3 tools/guide_index.py --check 2>&1 | tail -1)"
    case "$gi" in "INDEX OK"*) ;; *) echo "note: docs/guide/index.md: $gi" ;; esac
    prog="$(echo "$out" | grep '^progress:' | tail -1)"
    pct="$(echo "$prog" | sed 's/^progress: *\([0-9.]*%\).*/\1/')"
    funcs="$(echo "$prog" | sed 's/.*; *\([0-9]*\) *\/ *[0-9]* functions.*/\1/')"
    units="$(ls src/*.c | wc -l | tr -d ' ')"
    msg="Batch $n: $what — progress $pct ($funcs functions, $units C units), sha1 OK"
    paths=(STATE.md README.md docs/progress-dark.svg docs/progress-light.svg docs/queue.md
           config include src nonmatching tools configure.py
           docs/decomp_guide.md docs/guide docs/build.md "$notes" "$@")
    ;;
staging)
    # Only staging/<Unit>.c files are units to check; a fix file (staging/fixes/*.c) or a
    # parked file (staging/nonmatching/...) is committed as a plain extra path (batch 203).
    cfiles=()
    for p in "$@"; do
        case "$p" in
            staging/*/*) ;;
            staging/*.c) [ -f "$p" ] && cfiles+=("$p") ;;
        esac
    done
    [ ${#cfiles[@]} -gt 0 ] || no "staging mode needs at least one existing staging/<Unit>.c"
    out="$(tools/verify.sh "${cfiles[@]}")"; rc=$?
    echo "$out"
    [ $rc -eq 0 ] || no "tools/verify.sh failed on the staging file (park the failing function and retry)"
    msg="Batch $n: $what (staging, not in the build yet)"
    paths=(docs/queue.md "$notes" "$@")
    for f in "${cfiles[@]}"; do
        u="$(basename "$f" .c)"
        paths+=("staging/nonmatching/$u")
    done
    ;;
study)
    # Harness-only STUDY batch: notes plus fix files / other given paths. Nothing is built
    # and nothing is checked here - the agent checks each fix file with mwcc_try.py and
    # writes the command and its result into the notes; the real build verifies a fix
    # when a later real-build batch applies it.
    for p in "$@"; do
        case "$p" in src/*|include/*|config/*|tools/*|nonmatching/*|STATE.md|CLAUDE.md)
            no "study mode commits only notes, staging/fixes and scratch-free paths, not '$p'" ;;
        esac
    done
    msg="Batch $n: $what (study, nothing in the build changed)"
    paths=(docs/queue.md "$notes" "$@")
    ;;
*)
    no "first argument must be 'build', 'staging' or 'study', got '$mode'"
    ;;
esac

# Keep only paths git can commit: on disk, in the index, or in HEAD (a deleted file).
keep=()
for p in "${paths[@]}"; do
    if [ -e "$p" ] || git ls-files --error-unmatch -- "$p" >/dev/null 2>&1 \
       || git cat-file -e "HEAD:$p" 2>/dev/null; then
        keep+=("$p")
    fi
done

if [ "${DRY_RUN:-0}" = "1" ]; then
    echo "DRY RUN - would commit: ${keep[*]}"
    other=()
    while IFS= read -r f; do
        ok=0
        for p in "${keep[@]}"; do
            p="${p%/}"
            case "$f" in "$p"|"$p"/*) ok=1; break ;; esac
        done
        [ $ok -eq 1 ] || other+=("$f")
    done < <(git diff --cached --name-only --no-renames)
    [ ${#other[@]} -eq 0 ] || echo "DRY RUN - staged by someone else, stays out of the commit: ${other[*]}"
    echo "DRY RUN - message: $msg"
    echo "RESULT: NOT COMMITTED - dry run"
    exit 0
fi

# One committer at a time (two agents may finish together).
lock=".git/batch_commit.lock"
i=0
until mkdir "$lock" 2>/dev/null; do
    i=$((i + 1))
    [ $i -le 60 ] || no "could not get $lock after 2 minutes (remove it if no other commit is running)"
    sleep 2
done
trap 'rmdir "$lock" 2>/dev/null' EXIT

if [ "$mode" = "build" ]; then
    line="**Progress: ${prog#progress: }, $units C units, sha1 OK** — written by \`tools/commit_batch.sh\` after batch $n ($(date +%F))."
    awk -v line="$line" '
        /<!-- progress:begin -->/ { print; print line; skip = 1; next }
        /<!-- progress:end -->/   { skip = 0 }
        !skip { print }
    ' STATE.md > STATE.md.tmp && mv STATE.md.tmp STATE.md
    # README.md shows the same numbers, so that every pushed state is current: the row
    # of blocks (docs/progress-*.svg) and the sentence under it, both written by
    # tools/progress_svg.py.
    tools/dk.sh python3 tools/progress_svg.py "$prog" \
        || no "could not update the README's progress display (tools/progress_svg.py); nothing was committed"
fi

# An item with parts ("- [ ] Part A: ..." lines; each session ticks its own) is ticked only
# when no part is open any more.
open_parts="$(awk -v n="$n" '/^### \[.\] /{p = ($0 ~ ("^### \\[.\\] " n " \\|"))} p && /^- \[ \] Part /{c++} END{print c + 0}' docs/queue.md 2>/dev/null)"
if grep -q "^### \[ \] $n |" docs/queue.md 2>/dev/null && [ "${open_parts:-0}" -gt 0 ]; then
    echo "note: item $n has $open_parts open part(s) in docs/queue.md (the item is ticked with its last part)"
elif grep -q "^### \[ \] $n |" docs/queue.md 2>/dev/null; then
    sed -i "s/^### \[ \] $n |/### [x] $n |/" docs/queue.md
else
    echo "note: no open item '### [ ] $n |' in docs/queue.md (nothing ticked)"
fi

for p in "${keep[@]}"; do
    if [ -e "$p" ] || git ls-files --error-unmatch -- "$p" >/dev/null 2>&1; then
        git add -A -- "$p" 2>/dev/null || true    # an empty directory adds nothing
    fi
done
# Commit only what git now knows (index or HEAD); an empty directory is dropped here.
final=()
for p in "${keep[@]}"; do
    if git ls-files --error-unmatch -- "$p" >/dev/null 2>&1 || git cat-file -e "HEAD:$p" 2>/dev/null; then
        final+=("$p")
    fi
done

args=(-m "$msg")
[ -n "${COAUTHOR:-}" ] && args+=(-m "$COAUTHOR")
# The dates are given in UTC here, so the post-commit hook has nothing to fix: its amend
# (`git commit --amend`) used to commit the whole real index, i.e. also what another agent
# had staged outside this batch's paths (batch 91; the hook now amends from a temporary
# index too).
now="$(date +%s) +0000"
if ! GIT_AUTHOR_DATE="$now" GIT_COMMITTER_DATE="$now" \
        git commit -q --only "${args[@]}" -- "${final[@]}"; then
    no "git commit failed (see the message above; nothing was lost, the files are still on disk). If it says PERSONAL CHECK FAIL, remove what it names from the file or the description and run this again"
fi
# The commit must hold only this batch's paths (each changed path equal to or below one of
# them). If not, it is not pushed: the main session looks at it first.
foreign=()
while IFS= read -r f; do
    [ -n "$f" ] || continue
    ok=0
    for p in "${final[@]}"; do
        p="${p%/}"
        case "$f" in "$p"|"$p"/*) ok=1; break ;; esac
    done
    [ $ok -eq 1 ] || foreign+=("$f")
done < <(git diff-tree --no-commit-id --name-only -r --no-renames HEAD)
if [ ${#foreign[@]} -gt 0 ]; then
    echo "WARNING: the commit holds paths outside this batch's list: ${foreign[*]}"
    echo "note: not pushed - report 'NEEDS FABLE: yes — commit holds foreign paths'"
else
    # Every batch commit is pushed at once (user rule, CLAUDE.md section 9). A push that
    # fails does not undo the commit: the batch is done, and the next push carries it.
    tools/push.sh || echo "note: the commit is safe, only the push failed - do not push by hand; report 'NEEDS FABLE: yes — push failed'"
fi
echo "RESULT: COMMITTED $(git rev-parse --short HEAD) | $msg"
