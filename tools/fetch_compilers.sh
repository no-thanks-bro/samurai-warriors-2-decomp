#!/usr/bin/env bash
# Download Metrowerks CodeWarrior for PS2 (mwccps2) builds from the decomp
# community's standard compiler set (github.com/decompme/compilers) into
# tools/compilers/<id>/ and verify them against tools/compilers.sha256.
#
#   tools/fetch_compilers.sh                 fetch + verify every build in the manifest
#   tools/fetch_compilers.sh <id> [<id>...]  only these builds
#   tools/fetch_compilers.sh --record ...    (maintainers) download builds whose sha256 is
#                                            '-' in the manifest and write their sha256 in
#   tools/fetch_compilers.sh --list          print the manifest
#
# Works on the host (Git Bash: curl, sha256sum, tar, python) and in the toolchain
# container (tools/dk.sh bash tools/fetch_compilers.sh). Needs network access.
#
# Sources:
#   release  https://github.com/decompme/compilers/releases/download/compilers/<id>.tar.gz
#   oci      ghcr.io/decompme/compilers/ps2/<id> -- the single image layer (a tar.gz),
#            pinned by its blob digest (the manifest stores that digest as the sha256)
#
# Archives land in tools/downloads/ (git-ignored), unpacked builds in
# tools/compilers/<id>/ (git-ignored). Compiler binaries must never be committed.
# A downloaded archive is only unpacked after its sha256 matches the manifest.
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd -P)"
MANIFEST="$ROOT/tools/compilers.sha256"
DL="$ROOT/tools/downloads"
OUT="$ROOT/tools/compilers"
REL_BASE="https://github.com/decompme/compilers/releases/download/compilers"
OCI_REPO="decompme/compilers/ps2"
PY="$(command -v python3 || command -v python || true)"

record=0
ids=()
for a in "$@"; do
    case "$a" in
        --record) record=1 ;;
        --list) grep -v '^#' "$MANIFEST" | sed '/^$/d'; exit 0 ;;
        -h|--help) sed -n '2,22p' "${BASH_SOURCE[0]}" | sed 's/^# \{0,1\}//'; exit 0 ;;
        -*) echo "unknown option $a" >&2; exit 2 ;;
        *) ids+=("$a") ;;
    esac
done

mkdir -p "$DL" "$OUT"

sha_of() { sha256sum "$1" | awk '{print $1}'; }

oci_token() {
    curl -fsS -m 60 "https://ghcr.io/token?scope=repository:$OCI_REPO/$1:pull" |
        "$PY" -c 'import sys,json;print(json.load(sys.stdin)["token"])'
}

# Print the digest of the single layer of ghcr.io/<repo>/<id>:latest (amd64).
oci_layer_digest() {
    local id="$1" tok idx man
    tok="$(oci_token "$id")"
    idx="$(curl -fsS -m 60 -H "Authorization: Bearer $tok" \
        -H 'Accept: application/vnd.oci.image.index.v1+json, application/vnd.oci.image.manifest.v1+json' \
        "https://ghcr.io/v2/$OCI_REPO/$id/manifests/latest")"
    man="$(printf '%s' "$idx" | "$PY" -c '
import sys, json
d = json.load(sys.stdin)
if "layers" in d:
    print("SELF")
else:
    for m in d["manifests"]:
        if m.get("platform", {}).get("architecture") == "amd64":
            print(m["digest"]); break')"
    if [[ "$man" != SELF ]]; then
        idx="$(curl -fsS -m 60 -H "Authorization: Bearer $tok" \
            -H 'Accept: application/vnd.oci.image.manifest.v1+json' \
            "https://ghcr.io/v2/$OCI_REPO/$id/manifests/$man")"
    fi
    printf '%s' "$idx" | "$PY" -c '
import sys, json
L = json.load(sys.stdin)["layers"]
assert len(L) == 1, "expected exactly one layer, got %d" % len(L)
print(L[0]["digest"])'
}

download() {  # id kind dest
    local id="$1" kind="$2" dest="$3" tmp="$3.part"
    rm -f "$tmp"
    case "$kind" in
        release)
            curl -fsSL -m 600 --retry 3 -o "$tmp" "$REL_BASE/$id.tar.gz" ;;
        oci)
            local dig tok
            dig="$(oci_layer_digest "$id")"
            tok="$(oci_token "$id")"
            curl -fsSL -m 600 --retry 3 -H "Authorization: Bearer $tok" -o "$tmp" \
                "https://ghcr.io/v2/$OCI_REPO/$id/blobs/$dig" ;;
        *) echo "bad kind $kind" >&2; return 1 ;;
    esac
    mv "$tmp" "$dest"
}

unpack() {  # archive dest_dir
    local arc="$1" dir="$2" bad
    # refuse absolute paths, '..' components and links before unpacking
    bad="$(tar tzf "$arc" | grep -E '(^/|(^|/)\.\.(/|$))' || true)"
    if [[ -n "$bad" ]]; then echo "refusing $arc: unsafe member names: $bad" >&2; return 1; fi
    if tar tzvf "$arc" | grep -qE '^[lh]'; then echo "refusing $arc: contains links" >&2; return 1; fi
    rm -rf "$dir.tmp"; mkdir -p "$dir.tmp"
    tar xzf "$arc" -C "$dir.tmp" --no-same-owner --no-same-permissions
    # OCI layers may wrap the files in a directory; flatten to the dir holding mwccps2.exe
    local exe
    exe="$(find "$dir.tmp" -iname 'mwcc*.exe' | head -n1)"
    if [[ -z "$exe" ]]; then echo "no mwcc*.exe in $arc" >&2; rm -rf "$dir.tmp"; return 1; fi
    rm -rf "$dir"
    if [[ "$(dirname "$exe")" == "$dir.tmp" ]]; then mv "$dir.tmp" "$dir"
    else mv "$(dirname "$exe")" "$dir"; rm -rf "$dir.tmp"; fi
}

fail=0
updated=0
tmpman="$(mktemp)"
while IFS= read -r line || [[ -n "$line" ]]; do
    if [[ -z "$line" || "$line" == \#* ]]; then printf '%s\n' "$line" >>"$tmpman"; continue; fi
    read -r sha id kind <<<"$line"
    if [[ ${#ids[@]} -gt 0 ]] && ! printf '%s\n' "${ids[@]}" | grep -qxF "$id"; then
        printf '%s\n' "$line" >>"$tmpman"; continue
    fi
    arc="$DL/$id.tar.gz"
    if [[ ! -f "$arc" ]] || { [[ "$sha" != - ]] && [[ "$(sha_of "$arc")" != "$sha" ]]; }; then
        echo "[get ] $id ($kind)"
        download "$id" "$kind" "$arc"
    fi
    got="$(sha_of "$arc")"
    if [[ "$sha" == - ]]; then
        if [[ $record == 1 ]]; then
            echo "[rec ] $id $got"; sha="$got"; updated=1
        else
            echo "[FAIL] $id: no sha256 in manifest (run with --record to pin it)" >&2
            fail=1; printf '%s\n' "$line" >>"$tmpman"; continue
        fi
    elif [[ "$got" != "$sha" ]]; then
        echo "[FAIL] $id: sha256 mismatch: got $got, manifest $sha" >&2
        fail=1; printf '%s\n' "$line" >>"$tmpman"; continue
    fi
    printf '%s  %s  %s\n' "$sha" "$id" "$kind" >>"$tmpman"
    stamp="$OUT/$id/.sha256"
    if [[ -f "$stamp" && "$(cat "$stamp")" == "$sha" ]]; then
        echo "[ ok ] $id"
    else
        unpack "$arc" "$OUT/$id"
        printf '%s\n' "$sha" >"$stamp"
        echo "[ ok ] $id unpacked -> tools/compilers/$id/"
    fi
done <"$MANIFEST"

if [[ $updated == 1 ]]; then cp "$tmpman" "$MANIFEST"; echo "manifest updated: $MANIFEST"; fi
rm -f "$tmpman"
exit $fail
