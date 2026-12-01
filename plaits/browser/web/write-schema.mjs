// Writes the engine's parameter table as JSON, for editors that need it
// without instantiating the engine.
//
//   node write-schema.mjs <plaits.js> <out.json>
import { writeFileSync } from "node:fs";
import { createRenderer, loadEngine, parameterInfo } from "./wasm-harness.mjs";

const [modulePath, outPath] = process.argv.slice(2);
const wasm = await loadEngine(modulePath);
const renderer = createRenderer(wasm, 48000);
const parameters = parameterInfo(wasm, renderer.handle);
renderer.destroy();
writeFileSync(outPath, JSON.stringify({
  buildId: wasm.UTF8ToString(wasm._pl_get_build_id()),
  parameters,
}, null, 2) + "\n");
