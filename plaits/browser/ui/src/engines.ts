// Engine names, macro labels and the hardcoded-constant reference per engine.
import internals from './data/engine-internals.json'

export interface EngineMeta {
  short: string
  description: string
  harmonics: string
  timbre: string
  morph: string
}

export interface EngineConstant {
  n: string
  loc: string
  v: string
  what: string
  range: string
}

export const ENGINES: EngineMeta[] = [
  { short: 'VA + VCF', description: 'Classic waveshapes through a resonant filter', harmonics: 'Resonance', timbre: 'Cutoff', morph: 'Shape / sub' },
  { short: 'Phase dist.', description: 'CZ-style phase distortion', harmonics: 'Mod ratio', timbre: 'Amount', morph: 'Asymmetry' },
  { short: '6-op FM A', description: 'DX7-style 6-operator FM, patch bank 1', harmonics: 'Patch', timbre: 'Mod level', morph: 'Env stretch' },
  { short: '6-op FM B', description: 'DX7-style 6-operator FM, patch bank 2', harmonics: 'Patch', timbre: 'Mod level', morph: 'Env stretch' },
  { short: '6-op FM C', description: 'DX7-style 6-operator FM, patch bank 3', harmonics: 'Patch', timbre: 'Mod level', morph: 'Env stretch' },
  { short: 'Wave terrain', description: 'Orbit through a 2D terrain function', harmonics: 'Terrain', timbre: 'Path radius', morph: 'Path offset' },
  { short: 'String machine', description: 'Divide-down string ensemble playing chords', harmonics: 'Chord', timbre: 'Chorus / filter', morph: 'Registration' },
  { short: 'Chiptune', description: 'Square chords, NES triangle bass, arpeggiator on strike', harmonics: 'Chord', timbre: 'Arp / voicing', morph: 'Pulse / sync' },
  { short: 'VA pair', description: 'Two virtual-analog oscillators with detune', harmonics: 'Detune', timbre: 'Square PW / sync', morph: 'Saw shape' },
  { short: 'Waveshaper', description: 'Waveshaping and wavefolding', harmonics: 'Shaper', timbre: 'Fold', morph: 'Asymmetry' },
  { short: '2-op FM', description: 'Two-operator phase modulation with feedback', harmonics: 'Ratio', timbre: 'Index', morph: 'Feedback' },
  { short: 'Grain / formant', description: 'Formant and grainlet oscillators', harmonics: 'Formant ratio', timbre: 'Formant freq', morph: 'Width / shape' },
  { short: 'Additive', description: 'Harmonic oscillator with spectral bumps', harmonics: 'Bumps', timbre: 'Peak harmonic', morph: 'Bump shape' },
  { short: 'Wavetable', description: '8×8 wavetable banks, scanned in 2D', harmonics: 'Bank', timbre: 'Row', morph: 'Column' },
  { short: 'Chords', description: 'Four-note chords from string or organ waves', harmonics: 'Chord', timbre: 'Inversion', morph: 'Waveform' },
  { short: 'Speech', description: 'Formant, SAM and LPC speech synthesis', harmonics: 'Synth / bank', timbre: 'Formant shift', morph: 'Phoneme / word' },
  { short: 'Swarm', description: 'Eight detuned grains of saw or sine', harmonics: 'Pitch spread', timbre: 'Density', morph: 'Grain length' },
  { short: 'Filtered noise', description: 'Clocked noise through resonant filters', harmonics: 'LP · BP · HP', timbre: 'Clock rate', morph: 'Resonance' },
  { short: 'Particle', description: 'Random impulses through resonant filters and reverb', harmonics: 'Freq spread', timbre: 'Density', morph: 'Reverb ↔ reso' },
  { short: 'Inharmonic string', description: 'Karplus-Strong strings with dispersion', harmonics: 'Inharmonicity', timbre: 'Brightness', morph: 'Decay' },
  { short: 'Modal', description: '24-mode resonator struck by a mallet', harmonics: 'Material', timbre: 'Brightness', morph: 'Decay' },
  { short: 'Bass drum', description: 'OUT: analog 808-style · AUX: synthetic 909-style', harmonics: 'Attack / drive', timbre: 'Tone', morph: 'Decay' },
  { short: 'Snare drum', description: 'OUT: analog 808-style · AUX: synthetic 909-style', harmonics: 'Tone ↔ noise', timbre: 'Mode balance', morph: 'Decay' },
  { short: 'Hi-hat', description: 'Metallic square/ring-mod noise through filters', harmonics: 'Metal ↔ noise', timbre: 'HP cutoff', morph: 'Decay' },
]

/** Firmware bank order: classic pitched, noise/percussion, firmware 1.2. */
export const BANKS = [
  { label: 'Pitched', engines: [8, 9, 10, 11, 12, 13, 14, 15] },
  { label: 'Perc', engines: [16, 17, 18, 19, 20, 21, 22, 23] },
  { label: 'FW 1.2', engines: [0, 1, 2, 3, 4, 5, 6, 7] },
]

const table = internals as Record<string, { name: string; hidden: EngineConstant[] }>

export function engineConstants(engine: number): EngineConstant[] {
  const key = engine >= 2 && engine <= 4 ? '2–4' : String(engine)
  return table[key]?.hidden ?? []
}
