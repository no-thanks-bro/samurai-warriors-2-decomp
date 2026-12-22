#!/usr/bin/env bash
# Run a command inside the decomp toolchain container, with the repo mounted at /work.
#
#   tools/dk.sh --build [docker build args...]   build/rebuild the image
#   tools/dk.sh --versions                       print tool versions in the image
#   tools/dk.sh --shell                          interactive bash in the container
#   tools/dk.sh <cmd> [args...]                  run one command, e.g.
#   tools/dk.sh mips-linux-gnu-objdump -d build/foo.o
#   tools/dk.sh splat split config/sw2.yaml
#   tools/dk.sh bash -c 'ls -l "/work/Samurai Warriors 2 (USA).iso"'
#   tools/dk.sh --build-study                    build the study image (docker/Dockerfile.study:
#                                                the toolchain image + GDB + the pinned debugger)
#   tools/dk.sh --study <cmd> [args...]          run one command in the study image, with the
#                                                ptrace permissions GDB needs (tools/regwhatif.py)
#
# Works from Git Bash (MSYS) on Windows, WSL and plain Linux. The working
# directory inside the container mirrors your current directory if it is inside
# the repo (otherwise /work).
#
# Env overrides: SW2_IMAGE (image tag), SW2_STUDY_IMAGE (study image tag), DK_TTY=0|1
#                (force tty off/on), DK_DOCKER_ARGS (extra args for `docker run`, word-split).
set -euo pipefail

IMAGE="${SW2_IMAGE:-sw2-decomp-toolchain:latest}"
STUDY_IMAGE="${SW2_STUDY_IMAGE:-sw2-decomp-study:latest}"
REPO_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd -P)"
STUDY_ARGS=()

# Docker for Windows wants C:/... paths, not MSYS /c/... paths.
to_host_path() {
    if command -v cygpath >/dev/null 2>&1; then cygpath -m "$1"; else printf '%s\n' "$1"; fi
}
HOST_ROOT="$(to_host_path "$REPO_ROOT")"

# Stop MSYS from rewriting arguments that look like paths (/work/... would
# otherwise become C:/Program Files/Git/work/...).
export MSYS_NO_PATHCONV=1
export MSYS2_ARG_CONV_EXCL='*'

case "${1:-}" in
    --build)
        shift
        exec docker build -t "$IMAGE" -f "$HOST_ROOT/docker/Dockerfile" "$@" "$HOST_ROOT/docker"
        ;;
    --build-study)
        shift
        if ! docker image inspect "$IMAGE" >/dev/null 2>&1; then
            echo "dk.sh: the study image is built FROM '$IMAGE' - run: tools/dk.sh --build" >&2
            exit 1
        fi
        exec docker build -t "$STUDY_IMAGE" -f "$HOST_ROOT/docker/Dockerfile.study" "$@" "$HOST_ROOT/docker"
        ;;
    --study)
        # GDB needs ptrace and a seccomp profile that allows personality() / ptrace()
        shift
        IMAGE="$STUDY_IMAGE"
        STUDY_ARGS=(--cap-add=SYS_PTRACE --security-opt seccomp=unconfined)
        if ! docker image inspect "$IMAGE" >/dev/null 2>&1; then
            echo "dk.sh: image '$IMAGE' not found - run: tools/dk.sh --build-study" >&2
            exit 1
        fi
        [[ $# -gt 0 ]] || { echo "usage: tools/dk.sh --study <command> [args...]" >&2; exit 2; }
        ;;
    --versions)
        set -- cat /opt/toolchain-versions.txt
        ;;
    --shell)
        shift
        set -- bash "$@"
        DK_TTY="${DK_TTY:-1}"
        ;;
    -h|--help)
        sed -n '2,23p' "${BASH_SOURCE[0]}" | sed 's/^# \{0,1\}//'
        exit 0
        ;;
    "")
        echo "usage: tools/dk.sh --build | --build-study | --versions | --shell | [--study] <command> [args...]" >&2
        exit 2
        ;;
esac

if ! docker image inspect "$IMAGE" >/dev/null 2>&1; then
    echo "dk.sh: image '$IMAGE' not found - run: tools/dk.sh --build" >&2
    exit 1
fi

# Map the current directory to the same place under /work when inside the repo.
CWD="$(pwd -P)"
WORKDIR=/work
case "$CWD/" in
    "$REPO_ROOT"/*) rel="${CWD#"$REPO_ROOT"}"; WORKDIR="/work${rel}" ;;
esac

# -i always, so piped stdin reaches the container (echo x | tools/dk.sh cat).
RUN_ARGS=(run --rm --init -i -v "$HOST_ROOT:/work" -w "$WORKDIR" -e TERM="${TERM:-xterm}" ${STUDY_ARGS[@]+"${STUDY_ARGS[@]}"})

# TTY handling: only ask for a tty when we really have one. Under mintty (Git
# Bash's default terminal) docker.exe cannot see the console, so use winpty.
PREFIX=()
want_tty="${DK_TTY:-}"
if [[ -z "$want_tty" ]]; then
    if [[ -t 0 && -t 1 ]]; then want_tty=1; else want_tty=0; fi
fi
if [[ "$want_tty" == 1 ]]; then
    RUN_ARGS+=(-t)
    if [[ "${TERM_PROGRAM:-}" == mintty || -n "${MINTTY_SHORTCUT:-}" ]] && command -v winpty >/dev/null 2>&1; then
        PREFIX=(winpty)
    fi
fi

# Low CPU priority by default: many agents sweep at once, and the full check
# (tools/verify.sh sets 1024) and other containers on the PC go first. A later flag wins.
RUN_ARGS+=(--cpu-shares=256)

if [[ -n "${DK_DOCKER_ARGS:-}" ]]; then
    # shellcheck disable=SC2206
    RUN_ARGS+=($DK_DOCKER_ARGS)
fi

exec "${PREFIX[@]}" docker "${RUN_ARGS[@]}" "$IMAGE" "$@"
