// Factory patches. Each lists only what differs from the defaults.
import { ENV, LFO, P, envParam, lfoParam, matrixParam, type PlaitsState } from './model'

const S = { amp: 0, env2: 1, env3: 2, lfo1: 3, lfo2: 4, vel: 5, key: 6, rand: 7, bend: 8, press: 9, slide: 10, modw: 11 }
const T = { pitch: 0, harmonics: 1, timbre: 2, morph: 3, level: 4, outAux: 5, accent: 6, colour: 7, decay: 8 }
type Routes = [keyof typeof T, keyof typeof S, number][]

function patch(name: string, values: Record<number, number>, routes: Routes = []): PlaitsState {
  const out: Record<string, number> = {}
  for (const [id, v] of Object.entries(values)) out[id] = v
  // Every factory patch keeps velocity on accent unless it says otherwise.
  out[String(matrixParam(T.accent, S.vel))] = 1
  for (const [t, s, amount] of routes) out[String(matrixParam(T[t], S[s]))] = amount
  return { format: 'plaits-browser', version: 1, name, values: out }
}

const amp = (a: number, d: number, s: number, r: number) => ({
  [envParam(0, ENV.attack)]: a,
  [envParam(0, ENV.decay)]: d,
  [envParam(0, ENV.sustain)]: s,
  [envParam(0, ENV.release)]: r,
})

const OFF = 2 // LPG mode: engine envelope only

export const FACTORY_PRESETS: PlaitsState[] = [
  patch('Init', {}),
  patch('Wood Block', { [P.engine]: 20, [P.harmonics]: 0.3, [P.timbre]: 0.7, [P.morph]: 0.35, [P.lpgMode]: OFF },
    [['harmonics', 'key', 0.25], ['harmonics', 'rand', 0.12], ['timbre', 'vel', 0.35], ['timbre', 'slide', 0.4], ['morph', 'press', 0.45]]),
  patch('Kick', { [P.engine]: 21, [P.harmonics]: 0.35, [P.timbre]: 0.4, [P.morph]: 0.45, [P.lpgMode]: OFF, [P.coarse]: -12 },
    [['harmonics', 'vel', 0.3]]),
  patch('Snare', { [P.engine]: 22, [P.harmonics]: 0.55, [P.timbre]: 0.5, [P.morph]: 0.4, [P.lpgMode]: OFF },
    [['harmonics', 'slide', 0.45], ['timbre', 'rand', 0.2]]),
  patch('Hat', { [P.engine]: 23, [P.harmonics]: 0.7, [P.timbre]: 0.65, [P.morph]: 0.2, [P.lpgMode]: OFF, [P.coarse]: 24 },
    [['morph', 'press', 0.6], ['morph', 'vel', 0.15], ['timbre', 'lfo1', 0.12]]),
  patch('Pluck', { [P.engine]: 19, [P.harmonics]: 0.6, [P.timbre]: 0.55, [P.morph]: 0.5, [P.lpgMode]: OFF },
    [['harmonics', 'slide', 0.6]]),
  patch('FM Blip', { [P.engine]: 10, [P.harmonics]: 0.62, [P.timbre]: 0.4, [P.morph]: 0.3, [P.lpgColour]: 0.3,
    [P.lpgDecay]: 0.25, ...amp(2, 150, 0, 100) },
    [['timbre', 'env2', 0.7], ['timbre', 'vel', 0.25], ['pitch', 'env2', 0.5], ['harmonics', 'rand', 0.3]]),
  patch('Rain', { [P.engine]: 18, [P.harmonics]: 0.5, [P.timbre]: 0.35, [P.morph]: 0.7, [P.lpgColour]: 0.7 },
    [['timbre', 'press', 0.7], ['morph', 'lfo2', 0.2]]),
  patch('String Pad', { [P.engine]: 6, [P.harmonics]: 0.2, [P.timbre]: 0.5, [P.morph]: 0.4, ...amp(400, 800, 0.8, 1200),
    [lfoParam(0, LFO.rate)]: 0.3 },
    [['morph', 'lfo1', 0.2], ['timbre', 'press', 0.4]]),
  patch('Talker', { [P.engine]: 15, [P.harmonics]: 0.75, ...amp(2, 400, 0, 150) },
    [['morph', 'rand', 1], ['timbre', 'slide', 0.4]]),
  patch('Mono Bass', { [P.engine]: 0, [P.harmonics]: 0.4, [P.timbre]: 0.35, [P.morph]: 0.2, [P.voiceMode]: 2,
    [P.glide]: 60, [P.coarse]: -12, [P.lpgMode]: 1 },
    [['timbre', 'env2', 0.4], ['timbre', 'vel', 0.2]]),
  patch('DX Bell', { [P.engine]: 2, [P.harmonics]: 0.2, [P.timbre]: 0.5, [P.morph]: 0.5, [P.lpgMode]: OFF }),
]
