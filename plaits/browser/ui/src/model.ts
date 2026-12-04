// Parameter ids and patch helpers shared by the editor and the dev app.
// The ids and ranges come from the engine (src/data/plaits-params.json,
// written by plaits/browser/build.sh).
import schema from './data/plaits-params.json'

export interface ParameterInfo {
  id: number
  flags: number
  minValue: number
  maxValue: number
  defaultValue: number
  name: string
}

export interface ParameterChange {
  id: number
  value: number
}

/** A patch: plain parameter values by id. Missing ids take their defaults. */
export interface PlaitsState {
  format: 'plaits-browser'
  version: 1
  name?: string
  values: Record<string, number>
}

export const parameters: ParameterInfo[] = schema.parameters
export const parameterById = new Map(parameters.map((p) => [p.id, p]))

export const P = {
  engine: 0,
  harmonics: 1,
  timbre: 2,
  morph: 3,
  coarse: 4,
  fine: 5,
  outAux: 6,
  level: 7,
  noteMode: 8,
  lpgMode: 9,
  lpgColour: 10,
  lpgDecay: 11,
  accent: 12,
  voiceMode: 13,
  voices: 14,
  glide: 15,
  modTime: 16,
  modAmount: 17,
  bendRange: 18,
  tempo: 19,
  midiMode: 20,
} as const

export const ENV = {
  attack: 0,
  decay: 1,
  sustain: 2,
  release: 3,
  attackSlope: 4,
  decaySlope: 5,
  releaseSlope: 6,
  loop: 7,
} as const

export const LFO = {
  shape: 0,
  rate: 1,
  sync: 2,
  amount: 3,
  skew: 4,
  phase: 5,
  fadeIn: 6,
  retrigger: 7,
  division: 8,
} as const

export const FLAG_STEPPED = 1
export const FLAG_PER_NOTE = 2
export const FLAG_LOG = 4

export const envParam = (env: number, field: number) => 100 + 16 * env + field
export const lfoParam = (lfo: number, field: number) => 200 + 16 * lfo + field
export const matrixParam = (target: number, source: number) => 1000 + 16 * target + source

export const SOURCES = [
  { name: 'Amp', group: 'Env' },
  { name: 'Env 2', group: 'Env' },
  { name: 'Env 3', group: 'Env' },
  { name: 'LFO 1', group: 'LFO' },
  { name: 'LFO 2', group: 'LFO' },
  { name: 'Vel', group: 'Note' },
  { name: 'Key', group: 'Note' },
  { name: 'Rand', group: 'Note' },
  { name: 'Bend', group: 'Expr' },
  { name: 'Press', group: 'Expr' },
  { name: 'Slide', group: 'Expr' },
  { name: 'ModW', group: 'Expr' },
] as const

export const TARGETS = [
  { name: 'Pitch', unit: '±48 st' },
  { name: 'Harmonics' },
  { name: 'Timbre' },
  { name: 'Morph' },
  { name: 'Level', unit: '×' },
  { name: 'Out ⇄ Aux' },
  { name: 'Accent' },
  { name: 'LPG Colour' },
  { name: 'LPG Decay' },
  { name: 'Internal A', slot: 0 },
  { name: 'Internal B', slot: 1 },
  { name: 'Internal C', slot: 2 },
  { name: 'Internal D', slot: 3 },
] as const

// Engine internals: 2000 + 16 * engine + k (k < 12), slots A..D at k = 12..15.
export const SLOT_NAMES = ['A', 'B', 'C', 'D'] as const
/** First engine-internal parameter id: 2000 + 16·engine + k. */
export const INTERNAL_PARAM_BASE = 2000
export const internalParam = (engine: number, k: number) => INTERNAL_PARAM_BASE + 16 * engine + k
export const slotParam = (engine: number, slot: number) => internalParam(engine, 12 + slot)
export const INTERNAL_TARGET_BASE = 9

export interface EngineInternal {
  k: number
  id: number
  name: string
  unit: string
  info: ParameterInfo
}

/** The internals an engine exposes, with "Name (unit)" split apart. */
export function engineInternals(engine: number): EngineInternal[] {
  const out: EngineInternal[] = []
  for (let k = 0; k < 12; k++) {
    const info = parameterById.get(internalParam(engine, k))
    if (!info) continue
    const m = /^(.*?)(?: \((.+)\))?$/.exec(info.name)!
    out.push({ k, id: info.id, name: m[1], unit: m[2] ?? '', info })
  }
  return out
}

export const LFO_DIVISIONS = ['1/32', '1/16T', '1/16', '1/8T', '1/8', '1/4T', '1/4', '1/2', '1 bar', '2 bar', '4 bar']
export const LFO_SHAPES = ['Sine', 'Triangle', 'Saw', 'Square', 'Random']

export function defaultValues(): Record<number, number> {
  const values: Record<number, number> = {}
  for (const p of parameters) values[p.id] = p.defaultValue
  return values
}

export function clampValue(id: number, value: number): number {
  const p = parameterById.get(id)
  if (!p || !Number.isFinite(value)) return NaN
  let v = Math.min(p.maxValue, Math.max(p.minValue, value))
  if (p.flags & 1) v = Math.round(v)
  return v
}

/** Accepts a PlaitsState, a bare value map, or JSON text of either. */
export function valuesFromState(input: PlaitsState | Record<string, number> | string): Record<number, number> {
  const parsed = typeof input === 'string' ? JSON.parse(input) : input
  const raw: Record<string, unknown> = parsed && typeof parsed === 'object' && 'values' in parsed
    ? (parsed as PlaitsState).values
    : (parsed as Record<string, unknown>)
  if (!raw || typeof raw !== 'object') throw new Error('Plaits state must be an object of parameter values')
  const values = defaultValues()
  for (const [key, value] of Object.entries(raw)) {
    const v = clampValue(Number(key), Number(value))
    if (!Number.isNaN(v)) values[Number(key)] = v
  }
  return values
}

/** Only values that differ from the defaults, keyed by id. */
export function stateFromValues(values: Record<number, number>, name?: string): PlaitsState {
  const out: Record<string, number> = {}
  for (const p of parameters) {
    const v = values[p.id]
    if (v !== undefined && v !== p.defaultValue) out[String(p.id)] = v
  }
  return { format: 'plaits-browser', version: 1, ...(name ? { name } : {}), values: out }
}
