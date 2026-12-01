#!/usr/bin/env bash
# Verification for engine-internals work:
#   1. the firmware build (no PLAITS_PORTABLE) still compiles
#   2. golden: default internals reproduce the unmodified engines
#   3. engine_test: every internal is bounded and audible, slots work
#
#   plaits/browser/tests/internals_check.sh [engine...]   (engines for step 2)
set -euo pipefail
repo_root="$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)"
cd "$repo_root"
flags=(-std=c++14 -w -DTEST)
if [[ "$(uname -s)" == "Darwin" ]]; then
  flags+=(-isystem "$(xcrun --sdk macosx --show-sdk-path)/usr/include/c++/v1")
fi

echo "== firmware build (syntax only)"
for f in $(find plaits/dsp -name '*.cc' | sort); do
  clang++ "${flags[@]}" -fsyntax-only -I. "$f"
done

echo "== golden"
plaits/browser/tests/internals_golden.sh "$@"

echo "== engine_test"
mkdir -p build
clang++ "${flags[@]}" -O2 -DPLAITS_PORTABLE '-DPLAITS_PORT_BUILD_ID="dev"' -I. \
  $(find plaits/dsp -name '*.cc' | sort) plaits/resources.cc stmlib/dsp/units.cc \
  stmlib/utils/random.cc plaits/browser/src/params.cc plaits/browser/src/synth.cc \
  plaits/browser/src/facade.cc plaits/browser/tests/engine_test.cc -o build/engine_test
build/engine_test | grep -v "^rate "
