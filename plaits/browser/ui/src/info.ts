// Hover help: what each control does on the current engine. Engine-specific
// text (algorithm, macros, Out/Aux, Accent, internals) comes from
// data/engineInfo.ts, written from each engine's DSP source; the rest is the
// same on every engine.
import { ENGINES } from './engines'
import { ENGINE_INFO } from './data/engineInfo'
import { INTERNAL_PARAM_BASE, P } from './model'
import type { HoverTarget } from './store'
import { unusedControls } from './usage'

export interface InfoText {
  title: string
  text: string
  /** Why the control does nothing on this patch, if it does not. */
  inactive?: string
}

const GENERIC: Record<number, string> = {
  [P.coarse]: 'Transposes the engine in semitones (±48), on top of the played note and pitch modulation.',
  [P.fine]: 'Fine tuning in cents (±100), for detuning instances against each other.',
  [P.level]: 'Output level of each voice. Velocity scales it too, through the matrix\'s Vel → Level route.',
  [P.lpgColour]: 'How the low-pass gate closes: at 0 it acts as a filter (darker as it closes), at 100% as a plain VCA (only quieter).',
  [P.lpgDecay]: 'How long the low-pass gate\'s vactrol takes to close after each strike or release: short and plucky to long and ringing.',
  [P.glide]: 'Portamento time between notes in Mono and Legato voicing.',
}

/** Info for a hovered control on an engine, or null for controls without text. */
export function infoFor(target: HoverTarget, values: Record<number, number>): InfoText | null {
  const engine = target.kind === 'algorithm' ? target.engine : values[P.engine]
  const meta = ENGINES[engine]
  const info = ENGINE_INFO[engine]
  if (target.kind === 'algorithm') {
    if (!meta || !info) return null
    const note = info.perEngine?.[engine]
    return { title: `${engine} · ${meta.short}`, text: note ? `${info.algorithm} ${note}` : info.algorithm }
  }
  const { id, name } = target
  let text: string | undefined
  if (id >= INTERNAL_PARAM_BASE) {
    const k = (id - INTERNAL_PARAM_BASE) % 16
    text = info?.internals[k]
  } else if (id === P.harmonics) text = info?.harmonics
  else if (id === P.timbre) text = info?.timbre
  else if (id === P.morph) text = info?.morph
  else if (id === P.outAux) text = info?.outAux
  else if (id === P.accent) text = info?.accent
  else text = GENERIC[id]
  if (!text) return null
  const inactive = unusedControls(values).params.get(id)
  return { title: name, text, inactive }
}
