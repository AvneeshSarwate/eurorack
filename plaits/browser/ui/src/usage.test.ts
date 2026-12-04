import { describe, expect, it } from 'vitest'
import { defaultValues, matrixParam, P, TARGETS } from './model'
import { unusedControls } from './usage'

const with_ = (changes: Record<number, number>) => ({ ...defaultValues(), ...changes })

describe('unusedControls', () => {
  it('matrix target indices match TARGETS', () => {
    expect(TARGETS[6].name).toMatch(/Accent/)
    expect(TARGETS[7].name).toMatch(/Colour/)
    expect(TARGETS[8].name).toMatch(/Decay/)
  })
  it('VA pair in Vactrol, poly: only Accent and Glide are off', () => {
    const u = unusedControls(with_({ [P.engine]: 8, [P.lpgMode]: 0, [P.voiceMode]: 0 }))
    expect([...u.params.keys()].sort()).toEqual([P.accent, P.glide].sort())
    expect([...u.targets.keys()]).toEqual([6])
  })
  it('struck engines keep Accent but bypass the LPG', () => {
    for (const engine of [2, 3, 4, 19, 20, 21, 22, 23]) {
      const u = unusedControls(with_({ [P.engine]: engine, [P.lpgMode]: 0 }))
      expect(u.params.has(P.accent)).toBe(false)
      expect(u.params.has(P.lpgColour)).toBe(true)
      expect(u.targets.has(8)).toBe(true)
    }
  })
  it('speech keeps Accent (word banks)', () => {
    expect(unusedControls(with_({ [P.engine]: 15 })).params.has(P.accent)).toBe(false)
  })
  it('Clean VCA and Off leave the LPG knobs off', () => {
    for (const lpgMode of [1, 2]) {
      expect(unusedControls(with_({ [P.engine]: 8, [P.lpgMode]: lpgMode })).params.has(P.lpgDecay)).toBe(true)
    }
  })
  it('Glide is on in Mono and Legato', () => {
    for (const voiceMode of [1, 2]) expect(unusedControls(with_({ [P.voiceMode]: voiceMode })).params.has(P.glide)).toBe(false)
  })
  it('velocity drives level by default', () => {
    expect(defaultValues()[matrixParam(4, 5)]).toBe(0.75)
    expect(defaultValues()[matrixParam(6, 5)]).toBe(1)
  })
})
