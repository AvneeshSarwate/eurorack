// Copies the packaged engine (plaits/browser/build.sh) into the UI: runtime
// files for the dev app under public/engine, the parameter table under src/data.
import { copyFileSync, existsSync, mkdirSync } from "node:fs";
import { dirname, join, resolve } from "node:path";
import { fileURLToPath } from "node:url";

const ui = resolve(dirname(fileURLToPath(import.meta.url)), "..");
const packageDir = resolve(process.env.PLAITS_PACKAGE ?? join(ui, "../../../build/plaits-browser/package"));
if (!existsSync(join(packageDir, "plaits.wasm"))) {
  console.error(`No engine package at ${packageDir}; run plaits/browser/build.sh first.`);
  process.exit(1);
}
mkdirSync(join(ui, "public/engine"), { recursive: true });
for (const name of ["plaits.js", "plaits.wasm", "plaits-worklet.js", "plaits-node.js",
  "plaits-node.d.ts", "plaits-build.json"]) {
  copyFileSync(join(packageDir, name), join(ui, "public/engine", name));
}
copyFileSync(join(packageDir, "plaits-params.json"), join(ui, "src/data/plaits-params.json"));
console.log(`Synced engine from ${packageDir}`);
