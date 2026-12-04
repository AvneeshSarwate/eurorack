// Which controls the current patch leaves without effect, so the editor can
// grey them out instead of offering knobs that do nothing. Mirrors the
// engine (src/synth.cc, dsp/voice.cc):
//   - Accent is read only by struck/plucked models, 6-op FM (as DX7
//     velocity) and the speech word banks (engines.ts `accent`);
//   - the low-pass gate (Colour, Decay) runs only in Vactrol mode, and never
//     on self-enveloped engines (6-op FM, string, modal, drums), which
//     bypass it as on the hardware;
//   - Glide applies only to Mono and Legato voicing.
import { ENGINES } from './engines'
import { P } from './model'

/** synth.cc SelfEnveloped(): engines that make their own amplitude envelope. */
export const selfEnveloped = (engine: number) => (engine >= 2 && engine <= 4) || engine >= 19

/** Matrix target rows, as in TARGETS. */
const TGT_ACCENT = 6
const TGT_LPG_COLOUR = 7
const TGT_LPG_DECAY = 8

export interface Unused {
  /** Why a parameter has no effect now, by parameter id. */
  params: Map<number, string>
  /** Why a matrix target row has no effect now, by target index. */
  targets: Map<number, string>
}

export function unusedControls(values: Record<number, number>): Unused {
  const engine = values[P.engine]
  const meta = ENGINES[engine]
  const params = new Map<number, string>()
  const targets = new Map<number, string>()

  if (meta && !meta.accent) {
    const why = `${meta.short} ignores Accent. It shapes struck engines (drums, modal, string), 6-op FM velocity and the speech word banks.`
    params.set(P.accent, why)
    targets.set(TGT_ACCENT, why)
  }

  const lpgWhy = values[P.lpgMode] !== 0
    ? 'The low-pass gate runs only in Vactrol mode.'
    : selfEnveloped(engine)
      ? `${meta?.short ?? 'This engine'} makes its own envelope and bypasses the low-pass gate.`
      : null
  if (lpgWhy) {
    params.set(P.lpgColour, lpgWhy)
    params.set(P.lpgDecay, lpgWhy)
    targets.set(TGT_LPG_COLOUR, lpgWhy)
    targets.set(TGT_LPG_DECAY, lpgWhy)
  }

  if (values[P.voiceMode] === 0) params.set(P.glide, 'Glide applies to Mono and Legato voicing.')

  return { params, targets }
}
