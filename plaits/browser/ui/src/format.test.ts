import { describe, expect, it } from 'vitest'
import { bip, cents, decibels, degrees, division, hz, ms, outAux, pct, quantity, semis } from './format'

describe('typed entry parses what the knob shows', () => {
  const cases: [string, { format: (v: number) => string; parse: (t: string) => number }, number[]][] = [
    ['pct', pct, [0, 0.25, 1]],
    ['bip', bip, [-1, 0, 0.6]],
    ['ms', ms, [2, 300, 1500, 20000]],
    ['semis', semis, [-48, 0, 12]],
    ['cents', cents, [-100, 0, 37]],
    ['decibels', decibels, [0.5, 0.8, 1]],
    ['hz', hz, [0.25, 2.2, 40]],
    ['degrees', degrees, [0, 0.25, 0.5]],
    ['outAux', outAux, [-1, -0.3, 0, 0.4]],
    ['division', division, [0, 6, 10]],
    ['quantity', quantity('ms'), [0.2, 1, 12.5]],
  ]
  for (const [name, d, values] of cases) {
    it(name, () => {
      for (const v of values) expect(d.parse(d.format(v))).toBeCloseTo(v, 2)
    })
  }

  it('accepts bare numbers and alternative units', () => {
    expect(pct.parse('40')).toBeCloseTo(0.4)
    expect(ms.parse('250')).toBe(250)
    expect(ms.parse('1.5s')).toBe(1500)
    expect(ms.parse('1.5 sec')).toBe(1500)
    expect(decibels.parse('-6 dB')).toBeCloseTo(0.501, 3)
    expect(decibels.parse('-inf')).toBe(0)
    expect(outAux.parse('both')).toBe(0)
    expect(outAux.parse('-50')).toBe(-0.5)
    expect(quantity('Hz').parse('2.5k')).toBe(2500)
    expect(division.parse('1/16t')).toBe(1)
    expect(Number.isNaN(pct.parse('abc'))).toBe(true)
  })
})
