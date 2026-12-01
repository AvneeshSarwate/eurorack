// Drives the Wasm build directly from Node: every engine at 44.1 kHz must sound,
// stay finite and free its voice after release; then checks real-time headroom.
//
//   node direct-wasm-smoke.mjs build/plaits-browser/web/plaits.js
import { createRenderer, loadEngine, parameterInfo } from "./wasm-harness.mjs";

const modulePath = process.argv[2];
if (!modulePath) throw new Error("usage: direct-wasm-smoke.mjs <plaits.js>");
const wasm = await loadEngine(modulePath);
const rate = 44100;
const renderer = createRenderer(wasm, rate);
const params = parameterInfo(wasm, renderer.handle);
if (params.length < 100 || params[0].name !== "Engine") throw new Error("parameter table");

function run(seconds, first = []) {
  let peak = 0;
  for (let q = 0; q < Math.ceil(seconds * rate / 128); ++q) {
    const [left, right] = renderer.render(128, q === 0 ? first : []);
    for (let i = 0; i < 128; ++i) {
      if (!Number.isFinite(left[i]) || left[i] !== right[i]) throw new Error("bad sample");
      peak = Math.max(peak, Math.abs(left[i]));
    }
  }
  return peak;
}

for (let engine = 0; engine < 24; ++engine) {
  const peak = run(0.5, [
    { type: 8 },
    { type: 4, paramId: 0, value: engine },
    { type: 1, key: 48, value: 0.9 },
  ]);
  if (!(peak > 1e-3)) throw new Error(`engine ${engine} silent`);
  run(4, [{ type: 2, key: 48 }]);
  if (renderer.activeVoices() !== 0) throw new Error(`engine ${engine} kept its voice`);
}

// Headroom: 8 voices of the heaviest engines, measured against real time.
const heavy = [2, 6, 14, 19];
for (const engine of heavy) {
  const notes = Array.from({ length: 8 }, (_, k) => ({ type: 1, key: 40 + 5 * k, value: 0.8 }));
  const start = performance.now();
  run(2, [{ type: 8 }, { type: 4, paramId: 0, value: engine }, ...notes]);
  const elapsed = (performance.now() - start) / 1000;
  console.log(`engine ${engine}: 8 voices at ${(100 * elapsed / 2).toFixed(1)}% of real time`);
  run(4, [{ type: 6 }]);
}

renderer.destroy();
console.log(`Plaits Wasm smoke passed (${params.length} parameters, build ${wasm.UTF8ToString(wasm._pl_get_build_id())})`);
