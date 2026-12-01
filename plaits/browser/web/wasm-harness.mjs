// Node helpers for driving the Plaits Wasm module directly (no AudioWorklet).
import { readFileSync } from "node:fs";
import { pathToFileURL } from "node:url";

export const EVENT_SIZE = 40;

export async function loadEngine(modulePath) {
  const { default: createPlaitsModule } = await import(pathToFileURL(modulePath).href);
  const wasmBinary = readFileSync(modulePath.replace(/\.js$/, ".wasm"));
  return createPlaitsModule({ wasmBinary });
}

export function parameterInfo(wasm, handle) {
  const size = wasm._pl_param_info_sizeof();
  const pointer = wasm._malloc(size);
  const result = [];
  try {
    const count = wasm._pl_get_param_count(handle);
    for (let index = 0; index < count; ++index) {
      if (!wasm._pl_get_param_info(handle, index, pointer)) {
        throw new Error(`pl_get_param_info failed at ${index}`);
      }
      const view = new DataView(wasm.HEAPU8.buffer, pointer, size);
      result.push({
        id: view.getUint32(0, true),
        flags: view.getUint32(4, true),
        minValue: view.getFloat64(8, true),
        maxValue: view.getFloat64(16, true),
        defaultValue: view.getFloat64(24, true),
        name: wasm.UTF8ToString(pointer + 32),
      });
    }
  } finally {
    wasm._free(pointer);
  }
  return result;
}

export function createRenderer(wasm, sampleRate, maxFrames = 128, maxEvents = 512) {
  const handle = wasm._pl_create(sampleRate);
  if (!handle) throw new Error("pl_create failed");
  const left = wasm._malloc(maxFrames * 4);
  const right = wasm._malloc(maxFrames * 4);
  const events = wasm._malloc(maxEvents * EVENT_SIZE);
  return {
    handle,
    render(frames, eventList = []) {
      const view = new DataView(wasm.HEAPU8.buffer, events, maxEvents * EVENT_SIZE);
      eventList.forEach((e, i) => {
        const at = i * EVENT_SIZE;
        view.setUint32(at, e.frame ?? 0, true);
        view.setUint32(at + 4, e.type, true);
        view.setInt32(at + 8, e.noteId ?? -1, true);
        view.setInt16(at + 12, e.port ?? 0, true);
        view.setInt16(at + 14, e.channel ?? 0, true);
        view.setInt16(at + 16, e.key ?? -1, true);
        view.setUint32(at + 20, e.paramId ?? 0, true);
        view.setInt32(at + 24, e.expressionId ?? 0, true);
        view.setFloat64(at + 32, e.value ?? 0, true);
      });
      if (!wasm._pl_process(handle, frames, left, right, events, eventList.length)) {
        throw new Error("pl_process failed");
      }
      const heap = wasm.HEAPF32;
      return [heap.slice(left >> 2, (left >> 2) + frames), heap.slice(right >> 2, (right >> 2) + frames)];
    },
    activeVoices: () => wasm._pl_get_active_voice_count(handle),
    value: (id) => wasm._pl_get_param_value(handle, id),
    destroy() {
      wasm._free(left);
      wasm._free(right);
      wasm._free(events);
      wasm._pl_destroy(handle);
    },
  };
}
