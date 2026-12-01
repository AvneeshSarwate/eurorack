#!/usr/bin/env bash
# Builds and verifies the Plaits browser engine.
#
#   plaits/browser/build.sh [output-dir]
#
# 1. native engine test (every engine sounds and frees its voice)
# 2. WebAssembly build with Emscripten
# 3. Node smoke test against the .wasm
# 4. package: <output>/package/ holds the files an app serves

set -euo pipefail

script_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
repo_root="$(cd "$script_dir/../.." && pwd)"
output_root="${1:-$repo_root/build/plaits-browser}"
native_dir="$output_root/native"
web_dir="$output_root/web"
package_dir="$output_root/package"

for command in clang++ em++ node git; do
  command -v "$command" >/dev/null || { echo "Required command is missing: $command" >&2; exit 1; }
done

source_id="$(git -C "$repo_root" rev-parse --short=12 HEAD)"
if [[ -n "$(git -C "$repo_root" status --porcelain -- plaits stmlib)" ]]; then
  source_id="$source_id-dirty"
fi

sources=(
  $(cd "$repo_root" && find plaits/dsp -name '*.cc' | sort)
  plaits/resources.cc
  stmlib/dsp/units.cc
  stmlib/utils/random.cc
  plaits/browser/src/params.cc
  plaits/browser/src/synth.cc
  plaits/browser/src/facade.cc
)
defines=(-DTEST -DPLAITS_PORTABLE "-DPLAITS_PORT_BUILD_ID=\"$source_id\"")

# ---- native test
mkdir -p "$native_dir"
native_flags=(-std=c++14 -O2 -Wall -Wno-unused-variable -Wno-unused-local-typedef
  -Wno-unused-private-field -Wno-unused-function -Wno-unused-but-set-variable)
if [[ "$(uname -s)" == "Darwin" ]]; then
  # Some Command Line Tools installs only ship libc++ inside the SDK.
  native_flags+=(-isystem "$(xcrun --sdk macosx --show-sdk-path)/usr/include/c++/v1")
fi
(cd "$repo_root" && clang++ "${native_flags[@]}" "${defines[@]}" -I. \
  "${sources[@]}" plaits/browser/tests/engine_test.cc -o "$native_dir/engine_test")
"$native_dir/engine_test"

# ---- WebAssembly
mkdir -p "$web_dir"
exported='["_pl_event_sizeof","_pl_param_info_sizeof","_pl_get_build_id","_pl_create","_pl_destroy","_pl_get_param_count","_pl_get_param_info","_pl_get_param_value","_pl_get_active_voice_count","_pl_process","_malloc","_free"]'
(cd "$repo_root" && em++ -std=c++14 -O3 -msimd128 "${defines[@]}" -I. \
  -Wno-unused-variable -Wno-unused-private-field \
  "${sources[@]}" -o "$web_dir/plaits.js" \
  -sMODULARIZE=1 -sEXPORT_ES6=1 \
  -sENVIRONMENT=web,worker,node,shell \
  -sFILESYSTEM=0 -sALLOW_MEMORY_GROWTH=1 -sINITIAL_MEMORY=33554432 \
  -sSTACK_SIZE=1048576 \
  "-sINCOMING_MODULE_JS_API=['wasmBinary']" \
  "-sEXPORTED_FUNCTIONS=$exported" \
  "-sEXPORTED_RUNTIME_METHODS=['HEAPU8','HEAPF32','UTF8ToString']")
printf '{\n  "name": "plaits-browser",\n  "sourceId": "%s",\n  "upstream": "https://github.com/pichenettes/eurorack"\n}\n' \
  "$source_id" > "$web_dir/plaits-build.json"

node "$script_dir/web/direct-wasm-smoke.mjs" "$web_dir/plaits.js"

# ---- package
rm -rf "$package_dir"
mkdir -p "$package_dir"
cp "$web_dir/plaits.js" "$web_dir/plaits.wasm" "$web_dir/plaits-build.json" \
  "$script_dir/web/plaits-worklet.js" "$script_dir/web/plaits-node.js" \
  "$script_dir/web/plaits-node.d.ts" "$script_dir/README.md" "$package_dir/"
node "$script_dir/web/write-schema.mjs" "$web_dir/plaits.js" "$package_dir/plaits-params.json"
echo "Verified Plaits browser build $source_id: $package_dir"
