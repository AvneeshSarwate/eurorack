# Plaits browser engine

A headless, polyphonic MIDI/MPE synth built around Mutable Instruments Plaits
(`plaits::Voice`), compiled to WebAssembly and run in an AudioWorklet. The
layout mirrors the six-sines browser port: a C ABI, an Emscripten module, a
worklet, a small JS facade, and a separate webcomponent editor in `ui/`.

## Engine

- 16 voices of `plaits::Voice` at its native 48 kHz, resampled to the host rate
  (Kaiser windowed sinc, passthrough at 48 kHz).
- All 24 engines; one engine per instance (every note plays the selected engine).
- Strike/drone note modes, vactrol/clean/off low-pass gate, poly/mono/legato with glide.
- 3 envelopes (slopes; hold/trigger/loop), 2 LFOs (tempo sync, retrigger, skew, fade, S&H).
- 12 sources × 9 targets mod matrix: Amp, Env 2, Env 3, LFO 1/2, velocity, key,
  random, bend, pressure, slide, mod wheel → pitch, harmonics, timbre, morph,
  level, out/aux, accent, LPG colour, LPG decay.
  By default velocity drives both accent (+100) and level (+75, softest notes
  about -12 dB), as velocity into the hardware's LEVEL input drives both, so
  every engine is velocity sensitive.
- Accent reaches only the engines that read it (6-op FM, speech word banks,
  inharmonic string, modal, the three drums), and the low-pass gate only runs in
  Vactrol mode on engines without their own envelope. The editor greys out the
  knobs and matrix rows a patch leaves without effect (`ui/src/usage.ts`),
  Glide included outside Mono/Legato.
- Hover help: hovering a knob explains what it does on the current engine, in a
  text box under the engine knobs (engine and voice controls) and under the
  Internals knobs. The i next to the engine name, or hovering an engine button,
  summarises how that engine makes sound. The text lives in
  `ui/scripts/engine-info.json`, written from each engine's DSP source; after
  editing it, run `node ui/scripts/write-engine-info.mjs` to regenerate
  `ui/src/data/engineInfo.ts`. The script checks that every engine and internal
  is covered.
- MIDI 1 input in MPE (channel 1 master, 2–16 members) or standard mode; CLAP-style
  note events, note expressions (tuning, brightness, pressure) and per-note
  parameter offsets.

- Engine internals: up to 12 of each engine's firmware constants (222 in all) are
  per-voice parameters, defaulting to the firmware values. Four matrix targets,
  Internal A–D, drive whichever internals each engine's slots point at.

Plaits sources are patched under `PLAITS_PORTABLE` only (float output, accent and
LPG-bypass overrides); the firmware build is unchanged.

## Engine internals

Each engine declares its internals once, in `plaits/dsp/engine/internals/<engine>.h`
(see `plaits/dsp/engine/internals.h`). In the firmware build `PLAITS_INTERNAL(...)`
compiles to the original constant. `plaits/browser/tests/internals_check.sh` checks
that the firmware build compiles, that default internals render identically to the
unmodified engines (golden), and that every internal is bounded and audible.

## Build

Requires Emscripten (`em++`) and clang. Node is used for the smoke tests.

```sh
plaits/browser/build.sh
```

This runs the native engine test, builds `plaits.js`/`plaits.wasm`, checks the
Wasm directly from Node (every engine sounds and frees its voice; CPU headroom),
writes `plaits-params.json`, and packages everything into
`build/plaits-browser/package`.

AudioWorklet check in headless Chromium (Playwright):

```sh
node plaits/browser/web/browser-smoke.mjs build/plaits-browser/package [path/to/playwright]
```

## JS API

```js
import { PlaitsNode, PlaitsEventType } from "./plaits-node.js";

const synth = await PlaitsNode.create(audioContext, { state: { values: { 0: 21 } } });
synth.connect(audioContext.destination);
synth.midi1([0x90, 48, 100]);
synth.setParameters([{ id: 2, value: 0.7 }]);
```

Parameter ids: globals 0–20, envelopes `100 + 16·env + field`, LFOs
`200 + 16·lfo + field`, matrix `1000 + 16·target + source`, engine internals
`2000 + 16·engine + k` (k < 12; k = 12–15 select the internals for Internal A–D). The full table, with
ranges and defaults, is `plaits-params.json`.

## Editor

`ui/` holds the `<plaits-editor>` webcomponent (Vue, shadow DOM) and a dev page
with audio, Web MIDI and computer-keyboard input.

```sh
cd plaits/browser/ui && npm install
npm run dev                   # dev page (syncs the engine package first)
npm run build:webcomponent    # dist-webcomponent/plaits-editor.js
```

Controls: drag a dial or matrix cell vertically (200 px covers any control's
full range; Shift for 10× finer), double-click a dial, its value or a cell to type
a value (units optional: `250 ms`, `1.5 s`, `-6 dB`, `aux 30`, `1/8T`), Option/Alt-click
or Delete to reset, arrow keys to nudge.

The element edits values only; the host owns audio and persistence. It emits
`parameters-change` ({changes: [{id, value}]}) and `preset-change` ({state, values}),
and is hydrated silently with `loadState(state)` and `setParameters(changes)`.

**External undo.** The element keeps no history; a host's can drive it:

- `parameters-change` carries a `gesture` id, the same for every event of one
  knob or matrix drag and new for each discrete edit. Make one undo step per
  gesture. Each `preset-change` is a step of its own.
- Cmd/Ctrl-Z, Shift-Cmd/Ctrl-Z and Ctrl-Y inside the element (outside its text
  fields) dispatch `history-request` ({action: "undo" | "redo"}) and prevent
  the key's default, so a page-level shortcut can skip `defaultPrevented` keys.
- Setting `editor.historyState = {canUndo, canRedo, undoLabel?, redoLabel?}`
  shows undo/redo buttons in its title bar, which dispatch the same event.
  `null` (the default) hides them.
- After an undo, hydrate the element with `loadState()` as for any host change.
