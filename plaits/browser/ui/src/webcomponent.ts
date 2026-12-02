// <plaits-editor>: patch editor for the Plaits browser engine.
//
// The element only edits parameter values. The host owns audio, persistence
// and undo: user edits arrive as `parameters-change` (individual values) and
// `preset-change` (whole-patch replacement) events, and the host hydrates the
// element silently with loadState() / setParameters().
//
// Hooking up an external undo history:
//   - `parameters-change` carries a `gesture` id, the same for every event of
//     one knob or matrix drag and new for each discrete edit: one gesture is
//     one undo step. A `preset-change` is always a step of its own.
//   - Cmd/Ctrl-Z, Shift-Cmd/Ctrl-Z and Ctrl-Y pressed inside the element
//     (outside its text fields) are not acted on; it dispatches
//     `history-request` with `{ action: 'undo' | 'redo' }` and prevents the
//     key's default, so a page-level shortcut can skip it (defaultPrevented).
//   - Setting `historyState` ({ canUndo, canRedo, undoLabel?, redoLabel? })
//     shows undo/redo buttons in the title bar that dispatch the same event;
//     null (the default) hides them.
//   - After an undo, hydrate the element with loadState() as on any host change.
import { createApp, h, type App } from 'vue'
import css from './editor.css?inline'
import type { ParameterChange, PlaitsState } from './model'
import PlaitsEditor from './PlaitsEditor.vue'
import { createEditorStore, editorKey, type HistoryState } from './store'

export type { ParameterChange, PlaitsState } from './model'

export type { HistoryState } from './store'

export interface ParametersChangeDetail {
  changes: ParameterChange[]
  /** Shared by every event of one drag; a new id for each discrete edit. */
  gesture: number
}
export interface HistoryRequestDetail {
  action: 'undo' | 'redo'
}
export interface PresetChangeDetail {
  state: PlaitsState
  values: Record<string, number>
}

export class PlaitsEditorElement extends HTMLElement {
  private app?: App
  private store = createEditorStore({
    parameters: (changes, gesture) =>
      this.dispatchEvent(new CustomEvent<ParametersChangeDetail>('parameters-change', {
        detail: { changes, gesture }, bubbles: true, composed: true,
      })),
    history: (action) =>
      this.dispatchEvent(new CustomEvent<HistoryRequestDetail>('history-request', {
        detail: { action }, bubbles: true, composed: true,
      })),
    preset: (state) =>
      this.dispatchEvent(new CustomEvent<PresetChangeDetail>('preset-change', {
        detail: { state, values: this.store.getParameterValues() }, bubbles: true, composed: true,
      })),
  })

  constructor() {
    super()
    this.attachShadow({ mode: 'open' })
  }

  connectedCallback() {
    if (this.app) return
    const style = document.createElement('style')
    style.textContent = css
    const mount = document.createElement('div')
    this.shadowRoot!.replaceChildren(style, mount)
    const store = this.store
    this.app = createApp({ render: () => h(PlaitsEditor) })
    this.app.provide(editorKey, store)
    this.app.mount(mount)
  }

  disconnectedCallback() {
    // Moving the element within a document keeps the mounted UI.
    queueMicrotask(() => {
      if (!this.isConnected) {
        this.app?.unmount()
        this.app = undefined
      }
    })
  }

  getState(): PlaitsState {
    return this.store.getState()
  }

  getParameterValues(): Record<string, number> {
    return this.store.getParameterValues()
  }

  /** Silent hydration. Accepts a PlaitsState, a value map, or JSON text. Throws on bad input without mutating. */
  loadState(input: PlaitsState | Record<string, number> | string): void {
    this.store.loadState(input)
  }

  /** Silent value updates; unknown ids and non-finite values are ignored. */
  setParameters(changes: ParameterChange[]): void {
    this.store.setParameters(changes)
  }

  /** A host history's availability: shows undo/redo buttons in the title bar; null hides them. */
  set historyState(state: HistoryState | null) {
    this.store.history.value = state ? { ...state } : null
  }
  get historyState(): HistoryState | null {
    return this.store.history.value
  }

  /** Number of sounding voices, shown in the title bar. */
  set voiceActivity(count: number) {
    this.store.activity.value = count
  }
  get voiceActivity(): number {
    return this.store.activity.value
  }
}

/** Safe to call repeatedly, including after another copy registered the tag. */
export function registerPlaitsEditor(): CustomElementConstructor {
  const existing = customElements.get('plaits-editor')
  if (existing) return existing
  customElements.define('plaits-editor', PlaitsEditorElement)
  return PlaitsEditorElement
}

declare global {
  interface HTMLElementTagNameMap {
    'plaits-editor': PlaitsEditorElement
  }
  interface HTMLElementEventMap {
    'parameters-change': CustomEvent<ParametersChangeDetail>
    'preset-change': CustomEvent<PresetChangeDetail>
    'history-request': CustomEvent<HistoryRequestDetail>
  }
}
