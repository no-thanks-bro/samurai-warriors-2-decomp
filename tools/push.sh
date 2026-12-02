#!/usr/bin/env bash
# Push the branch `main` to the published repo (remote `origin`) - the ONLY way anything
# is pushed here. tools/commit_batch.sh runs it after every batch commit; the main
# session runs it after its own commits (checkpoint, handoff). Run from Git Bash.
#
#   tools/push.sh
#
# A plain push: never --force, nothing is rewritten. The local pre-push hook runs the
# full tools/check_personal.sh first and stops the push when that fails. Nothing is asked
# on the keyboard: when the saved GitHub login no longer works the push fails, and the
# user signs in again by running `git push origin main` once in their own terminal.
# A failed push loses nothing - the commits stay local and the next push carries them.
#
# Last line: "PUSH: OK <hash> is on origin/main"  (exit 0)
#         or "PUSH: FAILED - <why>"               (exit 1)
set -u
cd "$(dirname "${BASH_SOURCE[0]}")/.."

no() { echo "PUSH: FAILED - $*"; exit 1; }

git remote get-url origin >/dev/null 2>&1 \
    || no "this clone has no remote 'origin' (docs/playbook.md section 1)"
br="$(git rev-parse --abbrev-ref HEAD)"
[ "$br" = "main" ] || no "the current branch is '$br', not 'main'"
[ -f .git/hooks/pre-push ] \
    || no "the pre-push hook is missing (run tools/check_personal.sh --install-hooks)"

run=(git push origin main)
command -v timeout >/dev/null 2>&1 && run=(timeout 300 "${run[@]}")
out="$(GIT_TERMINAL_PROMPT=0 GCM_INTERACTIVE=never "${run[@]}" 2>&1)"; rc=$?
echo "$out"

if [ $rc -eq 0 ] && [ "$(git rev-parse HEAD)" = "$(git rev-parse origin/main 2>/dev/null)" ]; then
    echo "PUSH: OK $(git rev-parse --short HEAD) is on origin/main"
    exit 0
fi
case "$out" in
*"PERSONAL CHECK FAIL"*)
    no "the personal check refused it (see above); the commits are still local" ;;
*"non-fast-forward"*|*"fetch first"*|*"[rejected]"*)
    no "origin has commits this clone does not have; do NOT force - the main session decides with the user" ;;
esac
[ $rc -eq 124 ] && no "no answer from the remote after 5 minutes; the commits are still local"
no "git push did not go through (network or GitHub login; see above); the commits are still local"
