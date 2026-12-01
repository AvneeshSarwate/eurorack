// Editor state. The host owns audio and persistence: user edits go out through
// the callbacks, host updates come in silently through loadState/setParameters.
import { reactive, ref, type InjectionKey } from 'vue'
import {
  P, SOURCES, clampValue, defaultValues, matrixParam, parameterById, stateFromValues, valuesFromState,
  type ParameterChange, type PlaitsState,
} from './model'

export interface EditorCallbacks {
  parameters: (changes: ParameterChange[]) => void
  preset: (state: PlaitsState) => void
}

export type EditorStore = ReturnType<typeof createEditorStore>
export const editorKey: InjectionKey<EditorStore> = Symbol('plaits-editor')

export function createEditorStore(callbacks: EditorCallbacks) {
  const values = reactive<Record<number, number>>(defaultValues())
  const presetName = ref('Init')
  const activity = ref(0)
  const tab = ref<'matrix' | 'mod' | 'int'>('matrix')
  const pending = new Map<number, number>()
  let flushQueued = false

  function flush() {
    flushQueued = false
    if (!pending.size) return
    const changes = [...pending].map(([id, value]) => ({ id, value }))
    pending.clear()
    callbacks.parameters(changes)
  }

  function replaceValues(next: Record<number, number>) {
    for (const [id, v] of Object.entries(next)) values[Number(id)] = v
  }

  return {
    values,
    presetName,
    activity,
    tab,

    get(id: number): number {
      return values[id]
    },

    /** A user edit: stored and reported to the host (batched per task). */
    set(id: number, value: number) {
      const v = clampValue(id, value)
      if (Number.isNaN(v) || values[id] === v) return
      values[id] = v
      pending.set(id, v)
      if (!flushQueued) {
        flushQueued = true
        queueMicrotask(flush)
      }
    },

    /** Total matrix depth on a target row, for the knob rings. */
    targetDepth(target: number): number {
      let sum = 0
      for (let s = 0; s < SOURCES.length; ++s) sum += Math.abs(values[matrixParam(target, s)])
      return sum * values[P.modAmount]
    },

    /** A user-chosen whole patch: replaces everything and reports it. */
    applyPreset(state: PlaitsState) {
      pending.clear()
      replaceValues(valuesFromState(state))
      presetName.value = state.name ?? 'Untitled'
      callbacks.preset(stateFromValues(values, presetName.value))
    },

    // Host-facing, silent.
    loadState(input: PlaitsState | Record<string, number> | string) {
      replaceValues(valuesFromState(input))
      const parsed = typeof input === 'string' ? JSON.parse(input) : input
      presetName.value = parsed && typeof parsed.name === 'string' ? parsed.name : 'Untitled'
    },
    setParameters(changes: ParameterChange[]) {
      for (const { id, value } of changes) {
        if (!parameterById.has(id)) continue
        const v = clampValue(id, value)
        if (!Number.isNaN(v)) values[id] = v
      }
    },
    getState(): PlaitsState {
      return stateFromValues(values, presetName.value)
    },
    getParameterValues(): Record<string, number> {
      const out: Record<string, number> = {}
      for (const [id, v] of Object.entries(values)) out[id] = v
      return out
    },
  }
}
