// In-page AudioWorklet check, rendered offline in a real browser.
import { PlaitsEventType, PlaitsNode } from "./plaits-node.js";

const resultElement = document.querySelector("#result");

function peak(signal, begin, end) {
  let p = 0;
  for (let i = begin; i < end; ++i) p = Math.max(p, Math.abs(signal[i]));
  return p;
}

async function render(engine, sampleRate) {
  const seconds = 1.5;
  const context = new OfflineAudioContext(2, Math.round(seconds * sampleRate), sampleRate);
  const synth = await PlaitsNode.create(context, {
    state: { values: { 0: engine } },
  });
  synth.connect(context.destination);
  const params = await synth.getParameterInfo();
  await synth.schedule([
    { time: 0.05, type: PlaitsEventType.noteOn, key: 48, value: 0.9 },
    { time: 0.25, type: PlaitsEventType.paramMod, key: 48, paramId: 2, value: 0.3 },
    { time: 0.6, type: PlaitsEventType.noteOff, key: 48 },
  ]);
  const buffer = await context.startRendering();
  const left = buffer.getChannelData(0);
  const right = buffer.getChannelData(1);
  for (let i = 0; i < left.length; ++i) {
    if (!Number.isFinite(left[i]) || left[i] !== right[i]) throw new Error("bad sample");
  }
  const at = (t) => Math.round(t * sampleRate);
  return {
    engine,
    sampleRate,
    parameters: params.length,
    buildId: synth.readyInfo.buildId,
    before: peak(left, 0, at(0.04)),
    held: peak(left, at(0.06), at(0.6)),
    tail: peak(left, at(1.3), left.length),
  };
}

// A scheduled note cleared before it starts must never sound.
async function clearScheduledCheck() {
  const sampleRate = 48000;
  const context = new OfflineAudioContext(2, sampleRate, sampleRate);
  const synth = await PlaitsNode.create(context);
  synth.connect(context.destination);
  await synth.schedule([{ time: 0.5, type: PlaitsEventType.noteOn, key: 60, value: 1 }]);
  const cleared = await synth.clearScheduled([{ type: PlaitsEventType.allNotesOff }]);
  if (cleared.dropped !== 1) throw new Error(`clearScheduled dropped ${cleared.dropped}`);
  await synth.schedule([{ time: 0.1, type: PlaitsEventType.noteOn, key: 48, value: 1 },
    { time: 0.3, type: PlaitsEventType.noteOff, key: 48 }]);
  const left = (await context.startRendering()).getChannelData(0);
  const early = peak(left, Math.round(0.11 * sampleRate), Math.round(0.3 * sampleRate));
  const late = peak(left, Math.round(0.5 * sampleRate), Math.round(0.55 * sampleRate));
  const releasedBy = peak(left, Math.round(0.45 * sampleRate), Math.round(0.5 * sampleRate));
  if (!(early > 1e-3)) throw new Error("note scheduled after clearScheduled did not sound");
  if (late > releasedBy + 1e-4) throw new Error("cleared note sounded");
}

async function run() {
  await clearScheduledCheck();
  const results = [];
  for (const [engine, rate] of [[8, 48000], [21, 44100], [20, 44100], [2, 48000], [15, 44100]]) {
    const r = await render(engine, rate);
    if (r.before > 1e-6) throw new Error(`engine ${engine}: sound before the note`);
    if (!(r.held > 1e-3)) throw new Error(`engine ${engine}: silent note`);
    results.push(r);
  }
  return { ok: true, test: "plaits-audio-worklet-offline", results };
}

run().then(
  (result) => { resultElement.textContent = JSON.stringify(result); },
  (error) => { resultElement.textContent = JSON.stringify({ ok: false, error: String(error?.stack ?? error) }); },
);
