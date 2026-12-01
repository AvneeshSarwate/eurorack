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

async function run() {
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
