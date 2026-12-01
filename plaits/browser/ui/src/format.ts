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

export const pct = (v: number) => `${Math.round(v * 100)}%`
export const bip = (v: number) => `${v > 0 ? '+' : ''}${Math.round(v * 100)}`
export const ms = (v: number) => (v < 1000 ? `${v.toFixed(v < 10 ? 1 : 0)} ms` : `${(v / 1000).toFixed(2)} s`)
export const semis = (v: number) => `${v > 0 ? '+' : ''}${v} st`
export const cents = (v: number) => `${v > 0 ? '+' : ''}${Math.round(v)} ct`
export const decibels = (v: number) => (v <= 0 ? '-inf' : `${(20 * Math.log10(v)).toFixed(1)} dB`)
export const hz = (v: number) => `${v < 10 ? v.toFixed(2) : v.toFixed(1)} Hz`
export const degrees = (v: number) => `${Math.round(v * 360)}°`
export const outAux = (v: number) =>
  Math.abs(v) < 0.005 ? 'Both' : v < 0 ? `Out ${Math.round(-v * 100)}` : `Aux ${Math.round(v * 100)}`

/** Plain value with three significant figures and an optional unit. */
export function quantity(unit: string, stepped = false) {
  return (v: number) => {
    const a = Math.abs(v)
    const text = stepped ? v.toFixed(0)
      : a >= 100 ? v.toFixed(0) : a >= 10 ? v.toFixed(1) : a >= 1 ? v.toFixed(2) : v.toFixed(3)
    return unit ? `${text} ${unit}` : text
  }
}
