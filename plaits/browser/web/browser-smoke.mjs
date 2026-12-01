// Serves a packaged engine plus the in-page test and runs it in headless
// Chromium through Playwright.
//
//   node browser-smoke.mjs <package-dir> [path/to/playwright]
import { createServer } from "node:http";
import { readFileSync, existsSync } from "node:fs";
import { extname, join, resolve, dirname } from "node:path";
import { createRequire } from "node:module";
import { fileURLToPath } from "node:url";

const here = dirname(fileURLToPath(import.meta.url));
const [packageDir, playwrightPath] = process.argv.slice(2);
if (!packageDir) throw new Error("usage: browser-smoke.mjs <package-dir> [playwright]");
const require = createRequire(import.meta.url);
const { chromium } = require(playwrightPath ?? process.env.PLAYWRIGHT_MODULE ?? "playwright");

const types = { ".js": "text/javascript", ".mjs": "text/javascript", ".html": "text/html",
  ".wasm": "application/wasm", ".json": "application/json" };
const server = createServer((request, response) => {
  const name = decodeURIComponent(new URL(request.url, "http://x").pathname).slice(1) ||
    "browser-smoke.html";
  const file = [join(resolve(packageDir), name), join(here, name)].find(existsSync);
  if (!file) {
    response.writeHead(404).end();
    return;
  }
  response.writeHead(200, { "content-type": types[extname(file)] ?? "application/octet-stream" });
  response.end(readFileSync(file));
});
await new Promise((ok) => server.listen(0, "127.0.0.1", ok));
const url = `http://127.0.0.1:${server.address().port}/browser-smoke.html`;

// CHROMIUM_PATH points at an installed browser when Playwright's own
// download does not match its version.
const browser = await chromium.launch(
  process.env.CHROMIUM_PATH ? { executablePath: process.env.CHROMIUM_PATH } : {});
try {
  const page = await browser.newPage();
  page.on("console", (message) => console.log(`[page] ${message.text()}`));
  await page.goto(url);
  const handle = await page.waitForFunction(
    () => document.querySelector("#result")?.textContent || undefined, undefined,
    { timeout: 60_000 });
  const result = JSON.parse(await handle.jsonValue());
  console.log(JSON.stringify(result, null, 2));
  if (!result.ok) process.exitCode = 1;
} finally {
  await browser.close();
  server.close();
}
