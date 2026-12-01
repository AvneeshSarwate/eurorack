#!/usr/bin/env bash
# Golden check for engine internals.
#
#   plaits/browser/tests/internals_golden.sh [engine...]
#
# Builds internals_golden on the base commit (unmodified engines) once, caches
# its render, then builds it on the working tree and compares.
set -euo pipefail
repo_root="$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)"
base="${INTERNALS_BASE:-05dc877}"
work="$repo_root/build/internals-golden"
mkdir -p "$work"

flags=(-std=c++14 -O2 -DTEST -DPLAITS_PORTABLE -w)
if [[ "$(uname -s)" == "Darwin" ]]; then
  flags+=(-isystem "$(xcrun --sdk macosx --show-sdk-path)/usr/include/c++/v1")
fi
build() {  # <tree> <out>
  (cd "$1" && clang++ "${flags[@]}" -I. \
    $(find plaits/dsp -name '*.cc' | sort) plaits/resources.cc \
    stmlib/dsp/units.cc stmlib/utils/random.cc \
    "$repo_root/plaits/browser/tests/internals_golden.cc" -o "$2")
}

golden="$work/golden-$base-$(shasum "$repo_root/plaits/browser/tests/internals_golden.cc" | cut -c1-8).bin"
if [[ ! -f "$golden" ]]; then
  tree="$work/base-$base"
  if [[ ! -d "$tree" ]]; then
    mkdir -p "$tree"
    git -C "$repo_root" archive "$base" plaits | tar -x -C "$tree"
    ln -s "$repo_root/stmlib" "$tree/stmlib"  # submodule, unchanged by the port
  fi
  build "$tree" "$work/golden-base"
  "$work/golden-base" write "$golden"
fi
build "$repo_root" "$work/golden-check"
"$work/golden-check" check "$golden" "$@"
