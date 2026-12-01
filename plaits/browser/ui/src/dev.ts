// Dev host: the editor element wired to the engine, Web MIDI and the computer keyboard.
import { registerPlaitsEditor } from './webcomponent'

interface Synth {
  connect(node: AudioNode): void
  send(events: object[]): Promise<unknown>
  setParameters(changes: { id: number; value: number }[]): Promise<unknown>
  loadState(state: object): Promise<unknown>
  midi1(bytes: ArrayLike<number>): Promise<unknown>
  noteOn(e: { key: number; velocity?: number }): Promise<unknown>
  noteOff(e: { key: number }): Promise<unknown>
  allNotesOff(): Promise<unknown>
  stats(): Promise<Record<string, number | string>>
}

registerPlaitsEditor()
const editor = document.querySelector('plaits-editor')!
const audioButton = document.querySelector<HTMLButtonElement>('#audio')!
const midiSelect = document.querySelector<HTMLSelectElement>('#midi')!
const stat = document.querySelector('#stat')!
const err = document.querySelector('#err')!
let synth: Synth | undefined
let context: AudioContext | undefined

const STORAGE = 'plaits-dev-state'
try {
  const saved = localStorage.getItem(STORAGE)
  if (saved) editor.loadState(saved)
} catch { /* fresh patch */ }
const save = () => {
  try { localStorage.setItem(STORAGE, JSON.stringify(editor.getState())) } catch { /* ignore */ }
}

editor.addEventListener('parameters-change', (e) => {
  void synth?.setParameters(e.detail.changes)
  save()
})
editor.addEventListener('preset-change', (e) => {
  void synth?.loadState(e.detail.state)
  save()
})

audioButton.addEventListener('click', async () => {
  try {
    if (!context) {
      context = new AudioContext({ latencyHint: 'interactive' })
      const engineUrl = new URL('./engine/plaits-node.js', document.baseURI).href
      const { PlaitsNode } = await import(/* @vite-ignore */ engineUrl)
      synth = await PlaitsNode.create(context, {
        wasmUrl: new URL('./engine/plaits.wasm', document.baseURI),
        workletUrl: new URL('./engine/plaits-worklet.js', document.baseURI),
        state: editor.getState(),
      }) as Synth
      synth.connect(context.destination)
      setInterval(async () => {
        if (!synth) return
        const s = await synth.stats()
        editor.voiceActivity = Number(s.activeVoiceCount ?? 0)
        stat.textContent = `${context!.sampleRate} Hz · voices ${s.activeVoiceCount}`
      }, 100)
    }
    if (context.state === 'running' && audioButton.textContent === 'Stop audio') {
      await context.suspend()
      audioButton.textContent = 'Start audio'
    } else {
      await context.resume()
      audioButton.textContent = 'Stop audio'
    }
    err.textContent = ''
  } catch (error) {
    err.textContent = String(error)
  }
})

// Web MIDI: raw channel messages straight to the engine (MPE handled there).
let midiAccess: MIDIAccess | undefined
let midiInput: MIDIInput | undefined
async function refreshMidi() {
  if (!navigator.requestMIDIAccess) return
  midiAccess ??= await navigator.requestMIDIAccess({ sysex: false })
  midiAccess.onstatechange = () => void refreshMidi()
  const current = midiSelect.value
  midiSelect.replaceChildren(new Option('MIDI: none', ''),
    ...[...midiAccess.inputs.values()].map((i) => new Option(i.name ?? i.id, i.id)))
  midiSelect.value = current
}
midiSelect.addEventListener('focus', () => void refreshMidi().catch((e) => { err.textContent = String(e) }))
midiSelect.addEventListener('change', () => {
  if (midiInput) midiInput.onmidimessage = null
  void synth?.allNotesOff()
  midiInput = midiAccess?.inputs.get(midiSelect.value)
  if (midiInput) {
    midiInput.onmidimessage = (e) => {
      const bytes = e.data
      if (bytes && bytes[0] >= 0x80 && bytes[0] < 0xf0) void synth?.midi1(bytes)
    }
  }
})
void refreshMidi().catch(() => {})

// Computer keyboard: two rows from C3, z/x shift octave.
const ROW = 'awsedftgyhujkolp;'
let octave = 0
const held = new Map<string, number>()
window.addEventListener('keydown', (e) => {
  if (e.repeat || e.metaKey || e.ctrlKey || (e.target as HTMLElement).tagName === 'INPUT') return
  if (e.key === 'z') { octave = Math.max(-3, octave - 1); return }
  if (e.key === 'x') { octave = Math.min(3, octave + 1); return }
  const i = ROW.indexOf(e.key)
  if (i < 0 || held.has(e.key)) return
  const key = 48 + 12 * octave + i
  held.set(e.key, key)
  void synth?.noteOn({ key, velocity: 0.8 })
})
window.addEventListener('keyup', (e) => {
  const key = held.get(e.key)
  if (key === undefined) return
  held.delete(e.key)
  void synth?.noteOff({ key })
})
window.addEventListener('blur', () => {
  held.clear()
  void synth?.allNotesOff()
})
