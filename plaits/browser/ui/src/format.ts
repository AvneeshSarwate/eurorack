// Knob geometry, curves and value formatting.

export const A0 = -135
export const A1 = 135

export function polar(cx: number, cy: number, r: number, deg: number): [number, number] {
  const a = ((deg - 90) * Math.PI) / 180
  return [cx + r * Math.cos(a), cy + r * Math.sin(a)]
}

export function arc(cx: number, cy: number, r: number, d0: number, d1: number): string {
  if (d1 < d0) [d0, d1] = [d1, d0]
  if (d1 - d0 < 0.5) d1 = d0 + 0.5
  const [x0, y0] = polar(cx, cy, r, d0)
  const [x1, y1] = polar(cx, cy, r, d1)
  return `M${x0.toFixed(2)} ${y0.toFixed(2)}A${r} ${r} 0 ${d1 - d0 > 180 ? 1 : 0} 1 ${x1.toFixed(2)} ${y1.toFixed(2)}`
}

/** Envelope segment shape; matches the engine's Curve(). */
export function segmentCurve(u: number, slope: number): number {
  u = Math.min(1, Math.max(0, u))
  return slope >= 0 ? 1 - Math.pow(1 - u, 1 + 3 * slope) : Math.pow(u, 1 - 3 * slope)
}

// ---------------------------------------------------------------- displays
// Each display formats a parameter value for its knob and parses what the
// user types into the value box (in the same units, unit text optional).

import { LFO_DIVISIONS } from './model'

export interface Display {
  format: (value: number) => string
  parse: (text: string) => number
}

/** First number in the text; a trailing k multiplies by 1000. */
function number(text: string): number {
  const m = /[-+]?(?:\d+\.?\d*|\.\d+)(?:e[-+]?\d+)?/i.exec(text.replace(',', '.'))
  if (!m) return NaN
  const v = Number(m[0])
  return /^\s*k/i.test(text.slice(m.index + m[0].length)) ? v * 1000 : v
}

export const pct: Display = {
  format: (v) => `${Math.round(v * 100)}%`,
  parse: (t) => number(t) / 100,
}
export const bip: Display = {
  format: (v) => `${v > 0 ? '+' : ''}${Math.round(v * 100)}`,
  parse: (t) => number(t) / 100,
}
export const ms: Display = {
  format: (v) => (v < 1000 ? `${v.toFixed(v < 10 ? 1 : 0)} ms` : `${(v / 1000).toFixed(2)} s`),
  // "250", "250 ms", "1.5 s"
  parse: (t) => {
    const unit = t.replace(/[-+\d.,\s]/g, '').toLowerCase()
    return unit === 's' || unit === 'sec' ? number(t) * 1000 : number(t)
  },
}
export const semis: Display = { format: (v) => `${v > 0 ? '+' : ''}${v} st`, parse: number }
export const cents: Display = { format: (v) => `${v > 0 ? '+' : ''}${Math.round(v)} ct`, parse: number }
export const decibels: Display = {
  format: (v) => (v <= 0 ? '-inf' : `${(20 * Math.log10(v)).toFixed(1)} dB`),
  parse: (t) => (/inf/i.test(t) ? 0 : Math.pow(10, number(t) / 20)),
}
export const hz: Display = { format: (v) => `${v < 10 ? v.toFixed(2) : v.toFixed(1)} Hz`, parse: number }
export const degrees: Display = { format: (v) => `${Math.round(v * 360)}°`, parse: (t) => number(t) / 360 }
export const outAux: Display = {
  format: (v) => (Math.abs(v) < 0.005 ? 'Both' : v < 0 ? `Out ${Math.round(-v * 100)}` : `Aux ${Math.round(v * 100)}`),
  // "both", "out 30", "aux 30", or a signed -100..100
  parse: (t) => {
    if (/both/i.test(t)) return 0
    const v = Math.abs(number(t)) / 100
    if (/out/i.test(t)) return -v
    if (/aux/i.test(t)) return v
    return number(t) / 100
  },
}
export const division: Display = {
  format: (v) => LFO_DIVISIONS[v] ?? '',
  parse: (t) => {
    const key = t.replace(/\s+/g, '').toLowerCase()
    const i = LFO_DIVISIONS.findIndex((d) => d.replace(/\s+/g, '').toLowerCase() === key)
    return i < 0 ? NaN : i
  },
}

/** Plain value with three significant figures and an optional unit. */
export function quantity(unit: string, stepped = false): Display {
  return {
    format: (v) => {
      const a = Math.abs(v)
      const text = stepped ? v.toFixed(0)
        : a >= 100 ? v.toFixed(0) : a >= 10 ? v.toFixed(1) : a >= 1 ? v.toFixed(2) : v.toFixed(3)
      return unit ? `${text} ${unit}` : text
    },
    parse: number,
  }
}
