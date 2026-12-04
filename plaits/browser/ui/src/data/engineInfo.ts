// Hover help per engine, written from each engine's DSP source
// (scripts/write-engine-info.mjs). Indexed by engine; internals by k.
export interface EngineInfo {
  algorithm: string
  harmonics: string
  timbre: string
  morph: string
  outAux: string
  accent: string
  /** By internal index k. */
  internals: string[]
  /** Extra sentence for engine slots sharing this implementation. */
  perEngine?: Record<number, string>
}

export const ENGINE_INFO: Record<number, EngineInfo> = {
  "0": {
    "algorithm": "A classic subtractive voice: one virtual-analog oscillator that morphs between saw, square and narrow pulse, plus a square-wave sub oscillator, both mixed and soft-saturated into a resonant state-variable filter. The filter is two stacked stages, so it can act as a steep 4-pole or a gentler 2-pole lowpass, and its cutoff follows the played note.",
    "harmonics": "Sets filter resonance and slope, with no resonance in the middle. Left adds resonance with a steep 4-pole lowpass and less drive, while right adds resonance with a gentler 2-pole slope.",
    "timbre": "Filter cutoff, which tracks the note and sits at its pitch around 20% of the knob. Turning down closes it to two octaves below the note, and turning up opens it up to eight octaves higher.",
    "morph": "Waveform and sub level, from saw with a loud sub on the left through pure saw, square at noon and a thin pulse at 75%. Full right widens back to square as the sub fades back in.",
    "outAux": "OUT is the lowpass-filtered signal, 4-pole or 2-pole depending on Harmonics. AUX is a saturated 2-pole highpass taken from the same first filter stage, which gives a thin, buzzy version of the same sound.",
    "accent": "This engine doesn't read accent directly. Velocity still shapes the note's level (and brightness, depending on the low-pass gate mode) through the gate that follows the engine.",
    "internals": [
      "How many semitones Timbre sweeps the cutoff across, pivoting at the note's pitch. Lower values give a narrower, finer sweep, and higher values reach darker lows and brighter highs.",
      "How much resonance the filter reaches at either end of Harmonics. Lower values keep the peak gentle, and higher values give a sharp, whistling peak near self-oscillation.",
      "Gain into the soft-clipping stages around the filter, on both OUT and AUX. Below 1 is cleaner and quieter, and above 1 saturates harder for a thicker, grittier tone.",
      "Sub oscillator pitch relative to the main one. The default is one octave down with slow beating, 0.25 is two octaves down, and values near 1 are in unison.",
      "A ceiling on the filter cutoff in Hz, however far Timbre is turned up or however high the note is. Lowering it tames brightness on high notes and at the top of the sweep.",
      "Width of the resonance-free band around noon on Harmonics. Widening it enlarges the clean zone but lowers peak resonance, and zero brings resonance in as soon as you leave noon.",
      "Resonance of the second filter stage relative to the first, active only on the 4-pole left side of Harmonics. Raising it adds a second, sharper resonant emphasis.",
      "How far Morph must move from noon before the sub starts to sound, by default only in the outer fifth at each end. Lowering it brings the sub in sooner and louder at the extremes.",
      "How narrow the pulse gets at its thinnest, around 75% of Morph. Values near 1 give a very thin, nasal pulse, and 0.5 keeps the right half of Morph a plain square.",
      "Where on Harmonics the 4-pole slope starts fading to 2-pole. Raising it keeps the steep slope across more of the knob, and lowering it makes the filter mostly 2-pole."
    ]
  },
  "1": {
    "algorithm": "A sine is read through a phase bent by a second oscillator, warping the waveform the way Casio CZ synths did. On OUT the modulator is synced to each pitch cycle, so the result stays harmonic and sweeps like a resonant filter. On AUX it runs freely, giving plain phase modulation that turns bell-like or clangorous at non-integer ratios.",
    "harmonics": "Modulator frequency relative to the note, from 0.5x to 8x, sticking briefly at useful ratios. On OUT this moves a resonant peak up the spectrum, and on AUX off-integer settings sound metallic.",
    "timbre": "Amount of phase distortion, from a pure sine fully down to brighter, buzzier harmonics as you turn up. Most of the brightness arrives near the top of the knob.",
    "morph": "Skews the modulating triangle from symmetric at the minimum to a steep ramp at the maximum, so the tone gets more lopsided and nasal. On OUT it also bends the main sine's phase, so it changes the tone slightly even when Timbre is at zero.",
    "outAux": "OUT is CZ-style phase distortion with the modulator synced to the note, staying harmonic like a resonant sweep. AUX frees the modulator for plain phase modulation that can beat, ring or go inharmonic.",
    "accent": "This engine ignores Accent, so velocity only affects it through the level and low-pass gate stage after the engine.",
    "internals": [
      "Sets how strong the phase distortion is with Timbre fully up. Lower values keep the top of the Timbre range mellow, and higher values (up to 24) make it far harsher and noisier.",
      "Modulator waveform, from triangle at 0 (the smoothest default) through sawtooth at the middle to square at 1. Toward square the sound gets more hollow and edgy.",
      "Sets how far Morph skews the modulator. At the default 0.49 Morph covers nearly the whole range, smaller values narrow it, 0 turns Morph off, and negative values skew in the opposite direction.",
      "Shifts the modulator up or down by up to 12 semitones on top of Harmonics. On OUT this moves the resonant peak without detuning, and on AUX it adds beating and inharmonic tones.",
      "Shapes how Timbre maps to distortion amount: 1 is linear, 2 (default) is squared and 3 is cubic. Higher values keep more of the knob's travel soft and push the bright part toward the top.",
      "Reduces distortion as the modulator frequency rises, to limit harshness and aliasing. At 0 high notes are as bright as low ones, and raising it makes the top of the keyboard purer."
    ]
  },
  "2": {
    "algorithm": "A DX7-style synth where six sine operators modulate each other in one of 32 routings, each with its own envelope and ratio, loaded from a DX7 patch bank. Harmonics picks one of 32 patches, which play their own envelopes, so the Plaits low-pass gate is skipped. Two voices alternate so release tails can overlap.",
    "harmonics": "Selects which of the 32 patches in the bank plays, in 32 steps from left to right (with a little hysteresis so it doesn't flicker between neighbours). A new patch takes effect on the next note.",
    "timbre": "Raises or lowers the level of every modulator operator together, like a brightness control. The centre keeps the patch as stored, turning it down makes the sound softer and purer, and turning it up makes it brighter and harsher.",
    "morph": "Rescales the patch's envelope times, with low values snappier and high values stretched out. With no trigger it instead scrubs to a fixed point along the envelope and LFO.",
    "outAux": "OUT and AUX carry the same signal, the soft-clipped FM voice mix, so the Out/Aux knob makes no difference for this engine.",
    "accent": "Accent works as DX7 key velocity and is read when each note starts. It changes each operator's level by that operator's velocity sensitivity in the patch, so a harder hit usually sounds brighter or louder, depending on the patch.",
    "internals": [
      "Overall speed of all operator and pitch envelopes. Above 1x every envelope stage runs faster (shorter, plucky sounds), and below 1x they run slower, stretching attacks, decays and releases.",
      "Bends the ratios of keyboard-tracking operators, leaving fixed-frequency ones alone. At 1x ratios are as stored, and moving away turns clean harmonic tones bell-like or metallic.",
      "Added to the patch's operator feedback amount (0-7). Negative values reduce or remove the self-modulation for a cleaner tone, and positive values push it toward buzzy, noisy saw-like timbres.",
      "Sets how far the Timbre knob can move the modulator levels away from the patch's stored levels. At 0 Timbre does nothing, and higher values make Timbre sweep from very dull to very harsh.",
      "How far each step of the patch's per-operator detune setting moves that operator's pitch. At 0 all detune is removed for a static, pure sound, and raising it exaggerates the detuning into a wider chorus-like beating.",
      "Gain into the output soft clipper. Low values keep the FM sound clean and quieter, and turning it up makes it louder and adds saturation and distortion on loud patches.",
      "Only matters in drone mode (no trigger). It sets how many seconds of the envelope the Morph knob scrubs across: short spans keep Morph near the attack, and long spans let it reach far into the decay.",
      "Scales how strongly Accent (velocity) changes operator levels through the patch's velocity sensitivities. 16 matches the original DX7 response, 0 makes every note sound the same, and higher values make soft and hard notes differ much more.",
      "How far, in octaves of envelope speed, the Morph knob can speed up or slow down attacks and decays. At 0 Morph leaves them as stored (release is still affected), and larger values give Morph a more extreme range from snappy to very slow."
    ]
  },
  "3": {
    "algorithm": "A DX7-style synth where six sine operators modulate each other in one of 32 routings, each with its own envelope and ratio, loaded from a DX7 patch bank. Harmonics picks one of 32 patches, which play their own envelopes, so the Plaits low-pass gate is skipped. Two voices alternate so release tails can overlap.",
    "harmonics": "Selects which of the 32 patches in the bank plays, in 32 steps from left to right (with a little hysteresis so it doesn't flicker between neighbours). A new patch takes effect on the next note.",
    "timbre": "Raises or lowers the level of every modulator operator together, like a brightness control. The centre keeps the patch as stored, turning it down makes the sound softer and purer, and turning it up makes it brighter and harsher.",
    "morph": "Rescales the patch's envelope times, with low values snappier and high values stretched out. With no trigger it instead scrubs to a fixed point along the envelope and LFO.",
    "outAux": "OUT and AUX carry the same signal, the soft-clipped FM voice mix, so the Out/Aux knob makes no difference for this engine.",
    "accent": "Accent works as DX7 key velocity and is read when each note starts. It changes each operator's level by that operator's velocity sensitivity in the patch, so a harder hit usually sounds brighter or louder, depending on the patch.",
    "internals": [
      "Overall speed of all operator and pitch envelopes. Above 1x every envelope stage runs faster (shorter, plucky sounds), and below 1x they run slower, stretching attacks, decays and releases.",
      "Bends the ratios of keyboard-tracking operators, leaving fixed-frequency ones alone. At 1x ratios are as stored, and moving away turns clean harmonic tones bell-like or metallic.",
      "Added to the patch's operator feedback amount (0-7). Negative values reduce or remove the self-modulation for a cleaner tone, and positive values push it toward buzzy, noisy saw-like timbres.",
      "Sets how far the Timbre knob can move the modulator levels away from the patch's stored levels. At 0 Timbre does nothing, and higher values make Timbre sweep from very dull to very harsh.",
      "How far each step of the patch's per-operator detune setting moves that operator's pitch. At 0 all detune is removed for a static, pure sound, and raising it exaggerates the detuning into a wider chorus-like beating.",
      "Gain into the output soft clipper. Low values keep the FM sound clean and quieter, and turning it up makes it louder and adds saturation and distortion on loud patches.",
      "Only matters in drone mode (no trigger). It sets how many seconds of the envelope the Morph knob scrubs across: short spans keep Morph near the attack, and long spans let it reach far into the decay.",
      "Scales how strongly Accent (velocity) changes operator levels through the patch's velocity sensitivities. 16 matches the original DX7 response, 0 makes every note sound the same, and higher values make soft and hard notes differ much more.",
      "How far, in octaves of envelope speed, the Morph knob can speed up or slow down attacks and decays. At 0 Morph leaves them as stored (release is still affected), and larger values give Morph a more extreme range from snappy to very slow."
    ]
  },
  "4": {
    "algorithm": "A DX7-style synth where six sine operators modulate each other in one of 32 routings, each with its own envelope and ratio, loaded from a DX7 patch bank. Harmonics picks one of 32 patches, which play their own envelopes, so the Plaits low-pass gate is skipped. Two voices alternate so release tails can overlap.",
    "harmonics": "Selects which of the 32 patches in the bank plays, in 32 steps from left to right (with a little hysteresis so it doesn't flicker between neighbours). A new patch takes effect on the next note.",
    "timbre": "Raises or lowers the level of every modulator operator together, like a brightness control. The centre keeps the patch as stored, turning it down makes the sound softer and purer, and turning it up makes it brighter and harsher.",
    "morph": "Rescales the patch's envelope times, with low values snappier and high values stretched out. With no trigger it instead scrubs to a fixed point along the envelope and LFO.",
    "outAux": "OUT and AUX carry the same signal, the soft-clipped FM voice mix, so the Out/Aux knob makes no difference for this engine.",
    "accent": "Accent works as DX7 key velocity and is read when each note starts. It changes each operator's level by that operator's velocity sensitivity in the patch, so a harder hit usually sounds brighter or louder, depending on the patch.",
    "internals": [
      "Overall speed of all operator and pitch envelopes. Above 1x every envelope stage runs faster (shorter, plucky sounds), and below 1x they run slower, stretching attacks, decays and releases.",
      "Bends the ratios of keyboard-tracking operators, leaving fixed-frequency ones alone. At 1x ratios are as stored, and moving away turns clean harmonic tones bell-like or metallic.",
      "Added to the patch's operator feedback amount (0-7). Negative values reduce or remove the self-modulation for a cleaner tone, and positive values push it toward buzzy, noisy saw-like timbres.",
      "Sets how far the Timbre knob can move the modulator levels away from the patch's stored levels. At 0 Timbre does nothing, and higher values make Timbre sweep from very dull to very harsh.",
      "How far each step of the patch's per-operator detune setting moves that operator's pitch. At 0 all detune is removed for a static, pure sound, and raising it exaggerates the detuning into a wider chorus-like beating.",
      "Gain into the output soft clipper. Low values keep the FM sound clean and quieter, and turning it up makes it louder and adds saturation and distortion on loud patches.",
      "Only matters in drone mode (no trigger). It sets how many seconds of the envelope the Morph knob scrubs across: short spans keep Morph near the attack, and long spans let it reach far into the decay.",
      "Scales how strongly Accent (velocity) changes operator levels through the patch's velocity sensitivities. 16 matches the original DX7 response, 0 makes every note sound the same, and higher values make soft and hard notes differ much more.",
      "How far, in octaves of envelope speed, the Morph knob can speed up or slow down attacks and decays. At 0 Morph leaves them as stored (release is still affected), and larger values give Morph a more extreme range from snappy to very slow."
    ]
  },
  "5": {
    "algorithm": "A circle traced at the note's pitch is used as a path across a 2D terrain of hills and valleys, and the output is the terrain's height along that path. A bigger orbit crosses more of the landscape and adds harmonics. There are eight terrains, five mathematical and three built from Plaits' wavetables, with smooth blending between neighbours.",
    "harmonics": "Chooses the terrain, crossfading smoothly between neighbours. The lower range covers five mathematical landscapes, and the last three positions are wavetable banks read as terrains.",
    "timbre": "Size of the orbit, from a small circle with a soft, nearly pure tone up to a wide sweep with more harmonics. High notes are kept smaller so they don't get harsh.",
    "morph": "Slides the orbit's centre from the terrain's left edge to near the right edge, squashing it into an ellipse near either edge. The middle of the knob gives a centred, full circle.",
    "outAux": "OUT is the raw terrain height read along the orbit. AUX feeds that output, plus the orbit's own vertical motion, into the phase of a sine wave, so it is an FM-like variant that turns brighter and more metallic as Aux PM Depth goes up.",
    "accent": "This engine ignores accent in its sound. Velocity only sets loudness through the level/LPG stage.",
    "internals": [
      "How tightly packed the hills of the five mathematical terrains are, with the wavetable terrains unaffected. Above 1x the tone gets busier and brighter, and below 1x it smooths out.",
      "Rounds off the sharp peaks in mathematical terrains 2 to 5 (the first terrain and the wavetable terrains are unaffected). Lowering it makes the peaks steeper, with buzzier, harsher spikes, and raising it gives a smoother, mellower tone.",
      "How far Morph moves the orbit from the left edge. The default reaches almost to the right edge, 1.0 stops at the centre, and 0 keeps the orbit pinned to the left edge.",
      "Sets how strongly the AUX sine is phase-modulated by the terrain signal. At 0 AUX is silent, low values give a gentle sine-like tone, and higher values give a brighter, more clangorous FM sound.",
      "The orbit size when Timbre is at zero. Raising it keeps some harmonic content even at minimum Timbre, and at 0 the orbit shrinks to a point and the output goes static (silent apart from any DC offset).",
      "How much Timbre can grow the orbit on top of Min Radius (the total is capped at the terrain's edge). Raising it makes Timbre reach full size sooner and then flatten out, and lowering it limits how bright Timbre can get.",
      "Shrinks the orbit as notes get higher, to keep upper notes from getting harsh or aliasing. At 0 every note gets the same brightness, and raising it darkens high notes more."
    ]
  },
  "6": {
    "algorithm": "An emulation of a 1970s string machine: four chord notes each come from a divide-down organ oscillator stacking saw and square waves at several octaves. Two notes go left and two right, each side through a pitch-tracking low-pass filter. The result runs through a stereo ensemble chorus.",
    "harmonics": "Picks the chord from 11 shapes in steps: octave, fifth, sus4, minor, minor 7, minor 9, minor 11, 6/9, major 9, major 7 and major. Small hysteresis keeps it from flickering between neighbouring chords.",
    "timbre": "Opens the low-pass filter from dark (left) to bright (right) while setting the chorus. The chorus is off in the middle and stronger toward both ends, deepest at the right.",
    "morph": "Crossfades through 11 organ-stop mixes, from plain sawtooth (left) through saw-and-square blends to plain square (right). Middle settings add brighter upper octaves.",
    "outAux": "OUT carries the first and third chord notes and AUX the second and fourth, partly mixed and spread by the chorus. Together they form a stereo pair, and either alone is a thinner partial chord.",
    "accent": "This engine ignores Accent. Velocity only changes the loudness through the level and low-pass gate path.",
    "internals": [
      "Sets the filter cutoff as a multiple of the played pitch, so the whole Timbre sweep moves with it. Raise it for a brighter sound at every Timbre setting, or lower it for a darker, more muffled sound.",
      "Sets the resonance of the two low-pass filters. The default of 1 is smooth and resonance-free, and raising it adds a growing peak at the cutoff that whistles as you sweep Timbre.",
      "Scales the speed of both chorus LFOs, which default to about 0.75 Hz (slow sweep) and 6.6 Hz (fast shimmer). Lower values give a slow, lazy swirl, and higher values give a faster, more seasick warble.",
      "Scales how far the chorus delay times swing. At 0 the ensemble is a static, unmodulated doubling, and above the default of 1 the pitch wobble becomes more pronounced and detuned.",
      "Adds a sawtooth three octaves above each note (the 1-foot stop) on top of every registration. At the default of 0 it is off, and turning it up adds a bright, glassy top that Morph does not otherwise provide.",
      "Sets the cutoff of the AUX-side filter as a multiple of the OUT-side filter, so the two halves of the chord have different brightness. At 1 both sides match, above 1 the AUX side is brighter, and below 1 it is darker.",
      "Sets how much of each filtered side bleeds into the other before the chorus. At 0 OUT and AUX each hold only their own two chord notes for the widest stereo split, and at the maximum both sides carry the full chord almost equally.",
      "Sets a minimum chorus amount, so the dry zone around the centre of Timbre still gets some ensemble. At 0 the centre is completely dry, and at 1 the chorus is at full strength across the whole Timbre range.",
      "Sets how many semitones the filter cutoff travels over the full Timbre range (default 120, about ten octaves). Lower it for a narrower, finer sweep around the Cutoff Offset, or raise it for a more extreme range.",
      "Sets how quickly the registration follows the Morph knob. Low values make stop changes glide in slowly like a smooth crossfade, and high values make them follow almost instantly."
    ]
  },
  "7": {
    "algorithm": "Game-console pulse waves from hard-synced oscillator pairs, with a stepped NES-style triangle bass on the chord root. In gate mode, Harmonics picks a chord played as a five-voice block. In strike mode, each note-on steps a built-in arpeggiator through that chord, one voice at a time.",
    "harmonics": "Picks the chord in 11 steps: octave, fifth, sus4, minor, minor 7th, minor 9th, minor 11th, 6/9, major 9th, major 7th and major. In strike mode a new chord is picked up on the next note-on.",
    "timbre": "In gate mode it sets the voicing, moving notes into higher inversions as you turn it up. In strike mode it picks one of 12 arpeggio patterns (up, down, up-down, random) over 1, 2 or 4 octaves.",
    "morph": "Sets the pulse waveshape, with a plain pulse at the middle. Turning down makes it thinner and more nasal, and turning up adds a rising hard sync for a bright, buzzy, vocal tone.",
    "outAux": "OUT carries the pulse-wave chord or arpeggio, and AUX carries only the stepped triangle bass. Mix them for lead plus bass, or split them to process each separately.",
    "accent": "This engine ignores Accent; velocity only changes the overall voice level.",
    "internals": [
      "Sets the duty cycle of every pulse voice. The default 0.5 is a hollow square, and moving toward either end gives a thinner, more nasal pulse.",
      "Sets how far hard sync sweeps as Morph goes from the middle to the top. Lower values make the top half of Morph milder, and higher values make a wilder, screaming sweep.",
      "Sets how thin the pulse gets with Morph at the bottom, with the default giving an almost needle-thin pulse. Raising it makes the bottom half of Morph gentler, and lowering it more drastic.",
      "Sets the triangle bass resolution from 2 to 8 bits, with the default 5 matching the NES staircase. Fewer bits sound grittier and squarer, and more bits give a smoother triangle.",
      "Transposes the triangle bass in octaves from 3 down to 1 up, defaulting to one below. In strike mode it also follows the arpeggiator's octave jumps.",
      "Gate mode only: sets the polarity and level of every other chord voice. The default -1 inverts them, +1 gives a fuller sum, and values near 0 fade them out to thin the chord."
    ]
  },
  "8": {
    "algorithm": "Two analog-style oscillator setups side by side. OUT mixes a pulse at the played pitch, which can be hard-synced, with a shape-changing saw that can be detuned. AUX subtracts one of two detuned, individually hard-synced oscillators from the other for a \"monster sync\" sound.",
    "harmonics": "Detunes the second oscillator, with unison at the center. Turning away glides through and settles on a fifth, octave, octave plus fifth and two octaves, upward to the right and downward to the left.",
    "timbre": "On OUT it fades in the pulse and widens it to a square, then past the middle sweeps hard sync up for a tearing sound. On AUX it sets hard sync on both oscillators, growing from none at zero.",
    "morph": "On OUT it shapes the saw from soft triangle to bright saw, cuts in a growing notch above the middle, and fades the saw near the top. On AUX it goes triangle, saw, square, then thin pulse.",
    "outAux": "OUT is the pulse plus the detunable shaped saw, a classic two-oscillator mix. AUX is the pair of hard-synced oscillators with one subtracted from the other, which gives a harsher, more metallic \"monster sync\" timbre.",
    "accent": "This engine ignores Accent. Velocity reaches it only through the overall level and low-pass gate after the engine.",
    "internals": [
      "How far (in semitones) the hard-synced oscillators sweep when Timbre is fully up, on both the OUT pulse and the AUX pair. Lower values give a gentler, narrower sync sweep, and higher values give a wilder, more screaming one.",
      "Adds a small detune at the Harmonics intervals so the oscillators beat slowly there, leaving exact unison untouched. Zero locks the intervals, positive pulls them sharp and negative flat.",
      "Sets the height of the notch cut into the OUT saw once Morph passes the middle. Zero keeps it level with the saw's peak, and higher values make a deeper, hollower step.",
      "The volume of the pulse/square oscillator in the OUT mix. Turn it up to bring the pulse forward and down to leave mostly the saw.",
      "The volume of the shaped saw oscillator in the OUT mix. Turn it up to bring the saw forward and down to leave mostly the pulse.",
      "The narrowest pulse width the OUT pulse reaches at low Timbre settings. Raising it makes the bottom of the Timbre range less thin and nasal, and at the maximum the pulse stays a plain square with no width change.",
      "Scales how Morph sets the saw's slope point on OUT. Higher values reach a pure sawtooth sooner and push the notch later, while values below 1 never quite reach a full saw (it stays a lopsided triangle) and the notch starts earlier.",
      "The Timbre position where hard sync starts on the OUT pulse, the middle by default. Lower values start sync earlier with less pulse-width range, and higher values push it to the end of the knob.",
      "How fast the OUT pulse fades in as Timbre rises from zero. At the default it reaches full volume by about one-eighth of the knob, higher values bring it in almost at once, and 1 spreads the fade across the whole Timbre range.",
      "The Morph position where the AUX oscillators start narrowing from square to thin pulse, about two-thirds by default. Lower values start earlier and go further, and higher values leave little change.",
      "How the two synced oscillators are combined on AUX. At +1 the second is subtracted from the first for a hollow, phasey difference tone, at 0 you hear only the detuned oscillator, and at -1 they are added together for a fuller sum."
    ]
  },
  "9": {
    "algorithm": "One oscillator makes a slope wave, from triangle to near-sawtooth. It passes through a waveshaper that bends its curve, then a wavefolder that folds the peaks back for bright, metallic overtones. Shaping and folding are reduced on high notes to avoid aliasing.",
    "harmonics": "Picks the waveshaping curve, unshaped at the centre. Turning down rounds the wave toward a sine and then a flat-topped shape, and turning up adds extra bumps per cycle for a hollower tone.",
    "timbre": "Sets how hard the wave drives the wavefolder, from near the plain shaped wave at the bottom to many folds and bright, buzzy overtones at the top. AUX's analog-style folder also fades in as it rises.",
    "morph": "Sets the symmetry of the source oscillator. At the bottom it is a symmetric triangle, and turning it up skews it toward a ramp or sawtooth, which adds even harmonics and changes how the folds fall across each cycle.",
    "outAux": "OUT is the main wave after the waveshaper and wavefolder. AUX starts as a near-sine and, as Timbre rises, fades into a rougher, grittier analog-modelled folder.",
    "accent": "This engine doesn't use Accent (velocity) for its tone. Velocity only sets loudness and brightness through the level and low-pass gate.",
    "internals": [
      "Sets how much extra folding Timbre adds across its travel. Lower values make the Timbre sweep gentler and less bright at the top, and higher values let full Timbre reach deeper, more metallic folding.",
      "Offsets the signal into the folders, with the 0.5 default folding symmetrically. Moving it either way folds one half more, adding even harmonics and a lopsided, reedier tone.",
      "Sets how far Morph skews the oscillator from a triangle, by default up to near-sawtooth. Smaller values narrow the range, zero turns Morph off, and negative values give a reversed ramp.",
      "Sets how far Timbre fades AUX from its clean sine into the analog-style folder. At 0, AUX stays a smooth sine whatever Timbre does, and at the default of 1, full Timbre gives the fully folded sound.",
      "Sets the minimum folding at Timbre zero. Raising it makes the sound already folded and brighter with Timbre all the way down, and lowering it to 0 gives the cleanest, least-folded tone there.",
      "Sets the symmetry of the oscillator behind AUX's clean sine, which is pure at 0.5 and lopsided either way. You hear it mainly when Timbre or Aux Fold is low."
    ]
  },
  "10": {
    "algorithm": "Two sine operators: a modulator wobbles the phase of a carrier, adding sidebands that turn a plain sine into bell, metallic, reedy or clangy tones. A filtered copy of the output feeds back into the modulator for grit or chaos. A sub sine one or more octaves below is also phase-modulated by the carrier.",
    "harmonics": "Sets the modulator-to-carrier frequency ratio, stepping from 0.5 to 8 through harmonic and inharmonic ratios. Integer ratios sound tonal, while in-between ratios sound bell-like and metallic.",
    "timbre": "Sets the modulation index, how hard the modulator drives the carrier. Fully down gives a pure sine, and turning it up adds more and brighter sidebands.",
    "morph": "Bipolar feedback, clean at center. Right feeds the output into the modulator's phase for a rougher, noisier tone, and left bends the modulator's frequency for unstable, chaotic sounds.",
    "outAux": "OUT is the FM carrier, the main FM tone. AUX is a sine pitched one or more octaves below it (set by Sub Octave) that is phase-modulated by the carrier, which gives a thick sub-bass version of the same timbre.",
    "accent": "This engine ignores Accent, so velocity only affects level, through the low-pass gate or VCA.",
    "internals": [
      "Sets the modulation depth you get with Timbre fully up (default 2). Lower values keep the whole Timbre range mellow, and higher values, up to 8, push the top of the knob into very bright, harsh and noisy spectra.",
      "Sets how much phase feedback is applied when Morph is turned right of center. Zero turns the right half of Morph off, and higher values make it get gritty and noisy much faster.",
      "Shifts the modulator's pitch by up to 12 semitones either way on top of the Harmonics ratio. Small amounts give beating or shimmer, and larger amounts move ratios to often inharmonic intervals.",
      "Sets how many octaves below the carrier the AUX sub sine sits, in 4 steps from 0 to 3 (default 1). At 0 the sub plays at the same pitch as the carrier, and higher settings drop it further for deeper bass.",
      "Sets how strongly the modulator's frequency is bent when Morph is turned left of center. Zero turns the left half of Morph off, and higher values, up to 0.9, push it sooner into unstable, chaotic and pitch-smeared tones.",
      "Sets the brightness of the filtered output that drives Morph's feedback. Lower values give smoother feedback, and higher values give buzzier, more aggressive feedback and chaos.",
      "Sets how much the carrier phase-modulates the AUX sub sine, also following Timbre. At zero the sub is a pure sine, and turning it up adds the FM tone's brightness and growl.",
      "Shapes how Timbre ramps up the modulation index, from linear to cubic. Lower values bring brightness in early, and higher values keep most of the range subtle with the harsh part at the top."
    ]
  },
  "11": {
    "algorithm": "OUT is a formant oscillator: at the played pitch it fires a short grain each cycle, with a sine inside at a separate formant frequency, giving a vocal resonance that stays put as the note changes. Two of these at different formants are mixed. AUX is a CZ-style resonant waveform that sounds like a swept resonant filter without using one.",
    "harmonics": "On OUT, the middle puts both formants together, and moving away pushes the second formant above or below the first. On AUX, it changes the Z waveform's character in three zones.",
    "timbre": "Sweeps the resonance frequency. On OUT the formant moves from low to high independent of the note, like a vowel, while on AUX the resonance follows the note up to eight octaves above it.",
    "morph": "On OUT, shapes the grain window from a thin pulse to a smooth bump, then to a sharp attack, then to a shortening falling window. On AUX, it changes the Z waveform's contour, altering its brightness and hollowness.",
    "outAux": "OUT is the dual-formant grain sound, and AUX is a separate resonant-sync voice from the Z oscillator that follows the note. Both share the same knobs, and AUX is a little quieter.",
    "accent": "This engine ignores Accent; velocity still sets loudness through the level and LPG.",
    "internals": [
      "How far Timbre sweeps the OUT formant above Formant Base, in semitones. Lower values narrow the sweep so Timbre gives finer, vowel-like moves, and higher values reach brighter, more whistling formants at the top.",
      "The largest interval Harmonics can put between the two OUT formants, above or below the middle setting. At 0 the two formants stay together whatever Harmonics does, and higher values let Harmonics push them up to four octaves apart.",
      "How far Timbre sweeps the AUX resonance above the played note, in semitones. Lower values keep the AUX tone darker and closer to the fundamental, and higher values let Timbre reach a sharper, more piercing resonance.",
      "Only matters in the first third of Morph, setting how short the grain gets with Morph fully down. Higher values give a thinner, more nasal pulse, and lower values keep it wider and rounder.",
      "Only matters in the last third of Morph, setting how quickly the falling grain dies away near the top. Higher values give a shorter, clickier grain, and lower values keep a long, smooth fall.",
      "How much of the bare grain pulse leaks in under the OUT formants when Harmonics is below the middle. At 0 there is no leak and you hear only the formants, and higher values add a stronger, fuller body at the fundamental.",
      "The OUT formant frequency with Timbre fully down, as a fixed pitch that does not follow the note (24 is about 33 Hz). Raising it moves the whole Timbre sweep up, so the low end of the knob is less muddy but the darkest vowels are lost.",
      "Level of the second formant, the one Harmonics detunes, in the OUT mix. At 0 OUT has a single formant and Harmonics only changes the bleed, and turning it up past 1 makes the second formant louder than the first.",
      "How strongly Morph's effect on the OUT window is pulled back toward a smooth window on higher notes, to avoid harshness. At 0 Morph works fully at every pitch, and higher values start taming at lower notes.",
      "Cutoff of the high-pass filter on both OUT and AUX, as a fraction of the note frequency, so it follows the note. Low values keep the full bottom end, and higher values thin the sound until, at 1, the filter sits on the fundamental itself."
    ]
  },
  "12": {
    "algorithm": "Additive synthesis: the sound is built by mixing up to 24 pure sine-wave harmonics of the played note, and the knobs sculpt a loudness curve across them. That curve is a peak, centred on a chosen harmonic and as wide or narrow as you set, with an optional ripple of extra peaks and notches laid over it. The overall level stays constant, and spectral changes glide smoothly instead of clicking.",
    "harmonics": "Adds a ripple across the spectrum. At zero you get one smooth peak, and turning it up splits it into more peaks and notches for vocal or comb-like tones.",
    "timbre": "Moves the spectral peak along the harmonic series. Low values put the energy on the fundamental and lowest harmonics for a dark, round tone, and turning it up moves the energy to higher harmonics for a brighter, thinner, whistling tone.",
    "morph": "Sets the spectral peak's width. Low values spread energy over many harmonics for a buzzy, saw-like tone, and turning it up narrows it to one or two harmonics for a sine-like tone.",
    "outAux": "OUT is the full set of 24 consecutive harmonics. AUX uses the same spectral shape on a sparser, organ-drawbar-like set of only 8 harmonics (1, 2, 3, 4, 6, 8, 10 and 12), so it sounds hollower and more like a pipe or tonewheel organ.",
    "accent": "The engine ignores Accent itself. Velocity only affects the sound through the shared low-pass gate envelope that follows the engine.",
    "internals": [
      "Sets how many peaks and notches the Harmonics ripple can reach at full Harmonics. Raising it packs more, closer-spaced bumps into the spectrum for a busier, more comb-filtered tone; at 0 the Harmonics knob only widens the main peak.",
      "Sets how narrow the spectral peak gets with Morph turned fully up. Higher values let the top of Morph isolate a single harmonic as an almost pure sine; lower values keep a few neighbouring harmonics even at full Morph.",
      "Shifts where the Harmonics ripple places its peaks and notches relative to the main peak. Changing it decides whether the centre harmonic sits on a peak or in a notch, so it only matters when Harmonics is above zero.",
      "Sets how many harmonics (4 to 24, in whole steps) the OUT signal uses. Fewer partials give a darker, simpler tone and squeeze the Timbre sweep into a smaller range of harmonics; it does not change AUX.",
      "Sets how wide the spectral peak is with Morph at zero. Lower values give an even, flat, buzzy spectrum at the bottom of Morph; higher values keep a noticeable peak around the Timbre position even there.",
      "Sets how much turning up Harmonics also widens the main peak by cancelling out part of Morph. At 0 the two knobs work independently; higher values make high Harmonics settings spread the energy over more harmonics.",
      "Sets how sharp the spectral peaks are, in steps from 0 to 4. Higher steps make the loudest harmonics dominate even more, which gives starker, more resonant and whistly peaks; lower steps give a gentler, smoother spectrum.",
      "Sets how fast the harmonic levels follow knob changes. Low values (the default is low) make spectral changes glide smoothly over a short time; raising it makes them faster and more immediate, but they can sound steppy or zippery."
    ]
  },
  "13": {
    "algorithm": "One oscillator reads single-cycle waves from four banks of 8x8 grids, blending smoothly between neighbouring waves and banks. Timbre and Morph pick a grid position, and Harmonics picks the bank. Past the middle of Harmonics, the banks repeat in reverse with stepped wave switching for a more digital, glitchy character.",
    "harmonics": "Selects the wave bank. The first half sweeps smoothly through four banks, and the second half goes back through them with waves snapping in steps instead of crossfading.",
    "timbre": "Moves through the 8 waves along one axis of the current bank's 8×8 grid, crossfading smoothly between neighbours (or jumping in steps in the stepped zone of Harmonics).",
    "morph": "Moves through the 8 waves along the other axis of the 8×8 grid, so Timbre and Morph together act like an X/Y pad over 64 waveforms; it crossfades or steps just like Timbre.",
    "outAux": "OUT is the clean wavetable oscillator. AUX is the same signal reduced to a low bit depth (5 bits by default, set by Aux Bits), giving a gritty lo-fi version of the same wave.",
    "accent": "This engine ignores Accent in its sound; velocity only affects the level through the low-pass gate/envelope stage, not the waveform.",
    "internals": [
      "Sets where along Harmonics the stepped wave switching fades in, past the middle by default. Lower values bring it in earlier, and the maximum disables it entirely.",
      "In the stepped zone, sets how abruptly the oscillator jumps between waves. The minimum gives smooth crossfades, and turning it up makes hard, instant switches.",
      "Sets the cutoff of the filter that reconstructs the waveform from its stored form, tracking the played pitch. Lowering it darkens and softens the sound, raising it lets more upper harmonics through for a brighter, harsher tone.",
      "Bit depth of the AUX output, from 1 to 10 bits in whole steps (default 5). Fewer bits give a crunchier, noisier, more distorted lo-fi wave; more bits bring AUX closer to the clean OUT signal.",
      "How quickly the oscillator glides to a new grid position. Lower values smear changes into slow sweeps, and higher values make moves snap, mostly noticeable on low and middle notes.",
      "Smoothing on the Timbre, Morph and Harmonics controls. Turning it down makes knob moves and modulation slow, sweeping glides, and turning it up makes them react almost instantly."
    ]
  },
  "14": {
    "algorithm": "Plays a four-note chord on five voices, the extra one smoothing voicing changes. Each voice has an organ/string-machine layer mixing saw and square waves at several octaves, and a 15-wave wavetable layer. As Morph rises, each voice crossfades from organ to wavetable, one slightly after another.",
    "harmonics": "Chooses the chord in 11 steps: octave, fifth, sus4, minor, minor 7, minor 9, minor 11, 6/9, major 9, major 7, major. The steps have a little hysteresis, so the chord does not flicker when the knob sits near a boundary.",
    "timbre": "Sets inversion and voicing by moving chord notes up an octave one at a time, with smooth crossfades. Low values give a dark, close voicing and high values a bright, spread one.",
    "morph": "The first half sweeps the organ layer from a bright saw-and-square mix down to a plain square. Around the middle voices crossfade to the wavetable layer, and the second half scans its 15 waves.",
    "outAux": "OUT is the full chord. AUX is only the chord's root note (whichever voice holds the lowest chord tone in the current inversion), boosted so it can work as a separate bass line.",
    "accent": "This engine ignores Accent. Velocity reaches the sound only through the voice's level/LPG.",
    "internals": [
      "Moves the Morph point where voices change from organ to wavetable. Positive values move it higher so the organ lasts longer, and negative values bring the wavetable in sooner.",
      "Sets how quickly each voice crossfades from organ to wavetable as Morph passes the crossover. Low values give a long, gradual blend, and high values a near-instant switch.",
      "Sets how quickly the first part of Morph moves through the 8 organ registrations. Higher values reach the plain square sooner, and lower values cover fewer registrations before the wavetable takes over.",
      "Sets the Morph position where the wavetable scan leaves its first wave. Raising it delays the scan, and lowering it starts the scan earlier.",
      "Sets how quickly Morph moves through the 15 wavetable waves once the scan starts. Higher values reach the last wave before the knob is fully up, and lower values leave the last waves out of reach.",
      "Tunes the wavetable layer against the organ layer. The slightly sharp default makes them chorus during the crossfade, exactly 1 removes the beating, and values further from 1 detune audibly.",
      "Spreads the five voices' organ-to-wavetable switch points across Morph. At 0 all voices switch together, and higher values make the chord change one voice at a time.",
      "Sets the level of the root note sent to AUX. At 0 AUX is silent, higher values make the bass louder, and OUT is not affected.",
      "Sets the smoothing on Timbre and Morph. Low values make changes glide slowly, and high values follow the knobs almost instantly."
    ]
  },
  "15": {
    "algorithm": "Three generations of speech synthesis lie along Harmonics. First, a simple formant synth filters a buzzy pulse through vowel-tuned resonances, then a SAM-style synth (after the Commodore 64 program) sums three sine formants. Last, a Speak & Spell-style LPC synth filters a pulse-and-noise source and can glide between vowels or speak words from five banks.",
    "harmonics": "Picks the synth, then the vocabulary. The first third crossfades from the formant synth to SAM to LPC vowels, and the upper two-thirds step through LPC vowels, consonants and five word banks.",
    "timbre": "Shifts the formants, changing the apparent speaker size without changing pitch. In the word banks its low end also slows words down and its high end speeds them up.",
    "morph": "Chooses the sound being spoken: it glides through vowels in the vowel zones and picks the word a new note speaks in the word banks. When notes are not struck, it scrubs continuously through the bank's speech frames.",
    "outAux": "OUT is the finished voice after the formant or LPC filtering. AUX is the raw excitation before any vowel shaping, a vocal-flavoured buzz for further processing.",
    "accent": "Accent (velocity by default) only matters in the LPC word-bank zones when notes are struck: it sets how loud each spoken word is. Everywhere else this engine ignores it.",
    "internals": [
      "How many LPC speech frames play per second when words or consonants are spoken. Higher values make speech faster and more clipped, and lower values slow and smear it.",
      "How hard the pulse-and-noise source drives the LPC vocal-tract filter. Turning it up makes the LPC voice louder and pushes it into the clipper for a grittier sound, while turning it down gives a quieter, cleaner voice (LPC zones only).",
      "How far Timbre can shift the formants in the LPC zones, in total semitones spread evenly around Timbre's centre (default 36, so about plus or minus 18). At 0 Timbre no longer changes the size of the LPC voice.",
      "Resonance of the five vowel filters in the simple formant synth (the lowest part of Harmonics). Higher values give narrow, ringing, whistly vowels, and lower values give broader, buzzier, less distinct vowels.",
      "How far Timbre can raise the SAM formants. At 0 Timbre does nothing in the SAM zone, and higher values reach squeakier, chipmunk-like voices.",
      "Ceiling of the hard clipper inside the LPC filter. Lower values clip earlier for a harsher, more distorted, lo-fi voice, and higher values let peaks through cleanly (LPC zones only).",
      "How strongly the outer ends of Timbre change the speed of spoken LPC words, with low Timbre slowing them and high Timbre speeding them up. At 0 the effect is off.",
      "Tone of the buzzy pulse feeding the simple formant synth, from darker and muffled (lower) to brighter and buzzier (higher). It only matters in the lowest part of Harmonics, where it also shapes AUX.",
      "Cutoff, relative to pitch, of the filter thinning SAM's sawtooth buzz, where raising it gives a thinner, edgier buzz. It only changes AUX in the SAM zone, not OUT."
    ]
  },
  "16": {
    "algorithm": "Eight oscillators play the note, each jumping to new random pitch offsets around it like a swarm of grains. Low Morph gives short grains at fixed pitches, and high Morph merges them into continuous tones sliding between random pitches. Struck notes fire a burst that starts fast and slows down, while otherwise grains run freely at a steady rate.",
    "harmonics": "How far the eight voices spread from the note. At zero they play in unison, and turning it up widens the random pitch scatter and the detune, with the low end staying close to unison.",
    "timbre": "Grain density, meaning how often each voice picks a new random pitch. Low settings change pitch rarely, high settings make a buzzing cloud, and in strike mode it sets how fast each burst runs.",
    "morph": "Grain length, from short, clicky grains at low values to longer, smoother ones as you turn it up. Near the top they become continuous tones gliding between random pitches.",
    "outAux": "OUT is the swarm played as eight band-limited sawtooth waves, which sounds bright and buzzy. AUX is the same swarm, with the same pitches and grains, played as pure sine waves, which sounds softer and glassier.",
    "accent": "This engine ignores Accent. Velocity reaches it only through the output level and the low-pass gate, not through the swarm itself.",
    "internals": [
      "The widest random pitch offset a voice can reach with Harmonics fully up. Lower values keep the swarm in a narrow cluster around the note, and higher values throw grains much further apart.",
      "A fixed detune between the eight voices that is added on top of the random pitch scatter and grows with Harmonics. At zero the voices only differ by their random offsets; turning it up adds a thick chorus-like beating that stays put.",
      "Scales grain length across Morph. Raising it gives shorter, choppier grains and starts gliding higher up Morph, while lowering it gives longer grains and starts gliding sooner.",
      "Multiplies the grain density set by Timbre, from a tenth to ten times the normal rate. Lower values make the pitch changes slow and sparse, and higher values make them frantic.",
      "In strike note mode only: how fast the grains fire right at the start of each note. Higher values give a faster, more explosive scatter at the attack, and lower values start the burst gently.",
      "In strike mode only, how much each burst slows from grain to grain. Low values settle quickly onto frozen pitches, and higher values keep it busy longer or even make it speed up.",
      "Makes each voice's grains a bit longer than the last. At 1 all voices match, and lower values spread their lengths so some glide while others still play short grains.",
      "Only when not in strike note mode: how much each grain's length is randomised in the free-running cloud. At zero the grains tick at a steady, regular rate, and turning it up makes their timing irregular (and somewhat faster on average).",
      "The response curve of the Harmonics knob, from 1 (linear) to 4. Lower values spread the voices apart early in the knob's travel, and higher values keep the low end close to unison so that subtle detune is easier to dial in."
    ]
  },
  "17": {
    "algorithm": "Two sample-and-hold noise sources run at a clock rate you set, from a slow, steppy random stream up to smooth white noise. One goes through a note-tuned resonant filter that fades from low-pass to band-pass to high-pass, and both feed two band-pass filters, one at the note and one shifted by Harmonics. Triggered notes restart the noise clocks.",
    "harmonics": "On OUT, it fades the filter from low-pass (left) through band-pass (centre) to high-pass (right). On AUX, it moves the second peak from below the note to above it, meeting the first at the centre.",
    "timbre": "Sets how fast the noise is resampled. Low values give slow, steppy random noise that sounds grainy or bitcrushed, and turning it up smooths it into full-band white noise near the top.",
    "morph": "Sets the filter resonance for all the filters. Low values give broad, breathy noise, and turning it up narrows the filters until they ring and whistle at the pitch, almost like a sine tone at the top.",
    "outAux": "OUT is the clocked noise through the filter that Harmonics sweeps. AUX sums two band-pass filters, one at the note and one offset by Harmonics, for a two-peak, vowel-like noise.",
    "accent": "This engine ignores Accent, so velocity only changes loudness through the level/LPG stage, not the timbre.",
    "internals": [
      "Sets the slowest clock rate, reached with Timbre fully left. Lowering it allows slower, more stepped noise, and raising it keeps the noise smooth across the whole knob.",
      "How far Harmonics moves the second band-pass peak on AUX away from the note, in either direction. At 0 both peaks stay on the same pitch, and larger values push them further apart.",
      "Sets how much resonance Morph adds on top of the Q Floor. Lowering it caps the resonance so the filters never fully whistle, and raising it lets Morph push them further into ringing.",
      "Offsets the low-pass/band-pass/high-pass fade that Harmonics controls on OUT. Negative values push toward low-pass and positive toward high-pass, with no effect on AUX.",
      "Sets the mix of the two band-pass peaks on AUX. Negative values fade out the second, offset peak and positive values fade out the first peak at the note, with both at full level at 0.",
      "Sets the fastest clock rate, which is what Timbre gives fully right. Lowering it keeps some grit and steppiness at the top of the knob, and raising it makes the top of the knob pure white noise sooner.",
      "Sets the resonance with Morph fully left, and it scales the whole Morph range. Lower values make the low end broader and softer, and higher values make all of the filters sharper and more ringing.",
      "How far the second noise clock on AUX follows the second band-pass pitch. At 1 it moves with that pitch, and toward 0 it stays at the main clock rate."
    ]
  },
  "18": {
    "algorithm": "Random clicks excite resonant band-pass filters tuned near the note, each with a random pitch offset. Several particle voices are summed, low-pass filtered and can be sent through a diffuse reverb. Results range from crackle and rain to pitched droplets and chime-like clouds, and a trigger makes every particle fire at once.",
    "harmonics": "How far each ping's pitch is randomly scattered around the note. At zero every ping rings at the note pitch, and turning it up spreads them wider, up to the Pitch Spread limit.",
    "timbre": "How many impulses fire, from sparse, separate ticks at the bottom to a dense, noisy crackle at the top. The rate rises slowly at first and quickly toward the top of the knob.",
    "morph": "Split in two halves around the center, which gives dry, softly filtered clicks. Turning it left adds more and longer reverb, while turning it right makes the filters more resonant, so each impulse rings as a clearer pitched ping.",
    "outAux": "OUT is the resonant pings through the low-pass filter and reverb, softly limited. AUX is the raw impulse stream with no resonance or reverb, useful as crackly noise or a trigger source.",
    "accent": "This engine does not use Accent (velocity) to change its timbre. Velocity only changes loudness, through the level and low-pass gate.",
    "internals": [
      "The largest random pitch offset Harmonics can reach, in semitones either side of the note (default 4 octaves). Lower values keep pings near the note, and higher values let them land far above and below.",
      "How quickly resonance builds as Morph moves right of center. Higher values make the pings ring sharper and longer, and it has no effect at or left of center.",
      "How much Timbre can raise the impulse rate above the Density Base. Lower values keep the full Timbre range sparse, and higher values let the top of Timbre reach a much denser, noise-like crackle.",
      "The largest wet share of the reverb, reached when Morph is fully left. Lower values keep the left half drier, 1 makes it fully wet at full left, and it has no effect when Morph is at or right of center.",
      "How many particle voices run at once (the hardware uses 6). The total rate stays about the same, but more particles give a richer cloud of pitches and fewer a sparser texture.",
      "The impulse rate with Timbre at zero, which also raises or lowers the whole Timbre range. Lower values give fewer, sparser ticks and higher values make even the bottom of Timbre busy.",
      "The cutoff of the low-pass filter on OUT, as a multiple of the played note's frequency (default 1x, the note pitch). Lower values make OUT darker and duller, and higher values let the brighter, higher pings and click edges through.",
      "Resonance of the low-pass filter on OUT. The default 0.5 is smooth and flat, and raising it adds a resonant peak at the cutoff that emphasizes the played pitch.",
      "The highest frequency any randomly pitched ping is allowed to reach. Lowering it keeps the scattered pitches out of the treble so the cloud sounds darker, especially with high notes or wide Harmonics.",
      "How long the reverb tail rings as Morph moves left of center. Higher values give longer, washier tails and lower values a short room.",
      "How strongly the reverb smears each impulse. Lower values leave discrete echoes and a grainier tail, and higher values blur clicks into a smooth wash.",
      "How much treble survives in the reverb tail. Lower values sound dark and muffled, and higher values bright and sparkly."
    ]
  },
  "19": {
    "algorithm": "A plucked string model: a short noise burst, or in sustained mode a stream of bow-like impulses, excites a tuned delay loop with a damping filter. Three strings take turns, so each new note rings on its own string while earlier ones decay. Extra loop processing adds either sitar-like bridge buzz or stiffness that makes bell- or piano-like inharmonic partials.",
    "harmonics": "Below about 24% it adds sitar-like buzz, and around 25% the string is clean and harmonic. Higher up, stiffness stretches the partials into bell- or piano-like tones, with rattly pitch jitter near the top.",
    "timbre": "Brightness, with most change in the upper half. Turning it up gives a brighter, more metallic pluck, and in sustained mode it makes the bow impulses denser.",
    "morph": "Decay: low values damp the string quickly for short, dull plucks, and turning it up lets it ring longer and brighter. Above 95% it crossfades into near-infinite sustain.",
    "outAux": "OUT is the three ringing strings. AUX is just the filtered excitation (noise burst or bow impulses) before it enters the strings, giving a dry click or noise layer.",
    "accent": "Accent (velocity by default) pushes brightness and decay up by an amount set by Accent Tone, so harder notes ring brighter and longer. In sustained mode it also scales the bow loudness.",
    "internals": [
      "How far Morph raises the string's damping cutoff over its range. Larger values make the top of Morph ring much longer and brighter than the bottom.",
      "How much Timbre also brightens the damping filter inside the string, not just the excitation. At 0 Timbre only changes the attack, and higher values make it brighten the whole ringing tone and lengthen the high partials.",
      "Strength and direction of the stiffness that bends partials away from harmonic, when Harmonics is above center. Near zero sounds like a plain string, and flipping the sign bends partials the other way.",
      "How long the noise burst that plucks the string lasts, measured in cycles of the note. Short values give a crisp click-like pluck, and longer values give a noisier, scraped or strummed attack (strike mode only).",
      "Center frequency of the pluck's noise filter, as a multiple of the note's pitch. Higher values make the attack brighter and more percussive, and lower values make it softer and more thumb-like.",
      "How wide (in semitones) Timbre sweeps the pluck's noise filter around that center. Larger values give a bigger contrast between dark and bright plucks, and smaller values keep the attack similar across the knob.",
      "Lowest cutoff of the string's damping filter, in semitones above the note, reached when Timbre and Morph are at minimum. Lower values make low settings duller and shorter, and higher values keep some brightness and ring even at the bottom.",
      "How much of the string loop the stiffness stage takes in the upper half of Harmonics. Higher values give a more inharmonic, bell-like tone and lower values a milder one.",
      "Amount of random pitch wobble added in the top zone of Harmonics (above roughly 82%). Higher values make the string more unstable, noisy and rattly, and 0 removes the jitter.",
      "How strongly the curved bridge shortens the string when it swings hard, in the lower zone of Harmonics (below about 24%). Higher values give a stronger sitar-like buzz and twang, and 0 removes it.",
      "How much Accent (velocity) pushes brightness and decay toward their maximum. At 0 velocity doesn't change the tone at all, and higher values make hard notes much brighter and longer-ringing than soft ones.",
      "Loudness of the random impulses that drive the string in sustained mode, mostly heard at low Timbre. Higher values bow harder and louder, and it does nothing in strike mode."
    ]
  },
  "20": {
    "algorithm": "A bank of up to 24 tuned resonant filters models a struck or bowed object such as a string, bar, plate or bell. In strike mode each note sends a short mallet click into them. In drone mode they are fed continuously with random grains, so the object keeps ringing as if bowed or rubbed.",
    "harmonics": "Sets the material by spacing the partials. The low end squeezes them, about a quarter up they are harmonic like a string, and higher stretches them through wood and metal bars into bells and plates.",
    "timbre": "Low values give a soft felt mallet with quickly fading highs, and high values a hard, clicky strike with ringing highs. In drone mode it sets noise density, from sparse crackles to dense bowed hiss.",
    "morph": "Decay: low values give a short, damped thunk, and turning it up makes the object ring for many seconds. Higher settings also soften the strike a little.",
    "outAux": "OUT is the resonating object, the sum of all the modes. AUX is the raw exciter before the resonator: the filtered mallet click in strike mode, or the stream of noise grains in drone mode.",
    "accent": "Higher accent (velocity by default) hits harder and louder, and pushes both brightness and decay up by as much as a quarter of their remaining range. In drone mode it scales the level of the continuous excitation.",
    "internals": [
      "Where the object is struck, which sets how loud each partial is. The default, near the edge, keeps all partials evenly present; moving toward 0.5 (the centre) mutes alternating partials for a hollower, more comb-filtered tone.",
      "The overall resonance and ring time that the Decay (Morph) control scales from. Lower values make every setting shorter and duller, and higher values make everything ring longer and sharper.",
      "How quickly the stretching eases off higher up the series, once Material is past the harmonic zone. Lower values keep high partials closer to harmonic, and 1.0 gives a wilder, more metallic spread.",
      "A minimum ring time for the upper partials. Raising it keeps them ringing even at low Brightness for a glassy tail, and lowering it makes the tail pure and dark.",
      "How far, in semitones, the mallet's brightness sweeps across the Timbre knob in strike mode. Larger values give a wider jump from muffled to clicky hits, and smaller values make Timbre's effect on the strike subtler.",
      "The resonance of the mallet's filter in strike mode. Low values give a plain, soft thump, and higher values add a pitched 'tok' to the hit.",
      "The base strength of each mallet hit in strike mode, before accent is added. Raising it makes notes louder and more forceful, and lowering it gives gentler taps that leave more room for accent to shape dynamics.",
      "Which partial (1 to 8) stays locked to the played pitch when Material stretches them. 1 keeps the fundamental in tune, and higher numbers tune a higher partial so the low end drifts.",
      "How many resonant partials are used, from 4 to 24. Fewer modes give a simpler, darker, more hollow tone, and the full 24 give the richest sound.",
      "In drone mode only, how much the sparse noise grains are boosted at low Timbre settings (at full Timbre the boost fades away). Raising it makes the crackly, low-density bowing louder and more present.",
      "How wide a range of decay times the Decay (Morph) knob covers. Larger values make the top of the knob ring much longer than the bottom, and smaller values squeeze the knob into a narrower band of decays.",
      "How fast the sound follows changes to Material (Harmonics). Low values make the partials glide slowly into place, and turning it up toward 1 makes changes immediate."
    ]
  },
  "21": {
    "algorithm": "Two kicks play at once. OUT is an 808-style circuit: a click strikes a resonant filter ringing at the note's pitch, then overdrive. AUX is a 909-style kick, a sine-like oscillator sweeping down in pitch with a click-plus-noise transient, and in held note mode both become steady tones.",
    "harmonics": "On OUT it adds an attack pitch blip, then a falling pitch tail, then harder overdrive across its range. On AUX the lower half deepens the pitch sweep and the upper half lengthens it.",
    "timbre": "Sets the brightness of both drums by opening a low-pass filter from close to the fundamental up to fully open. Higher values also let more raw click into OUT and turn up the click-and-noise transient on AUX.",
    "morph": "Sets the decay, from a short, tight thump to a long, booming tail on both outputs. On AUX, higher values also make the tone cleaner and less gritty.",
    "outAux": "OUT is the analog 808-style resonator kick after overdrive, and AUX is the synthetic 909-style kick with a pitch sweep and click transient. Both run at the same level, so you can blend the two characters.",
    "accent": "Accent makes each hit harder: it raises the click that excites the OUT resonator (louder and more saturated) and the starting level of the AUX body and transient. In drone mode it sets the overall level of both tones.",
    "internals": [
      "How long the trigger pulse that strikes the OUT resonator lasts. Shorter gives a tight, snappy hit, and longer pushes in more low-end energy for a fatter, rounder thump.",
      "Base strength of the OUT trigger pulse; Accent adds to it. Raising it makes OUT hit louder and drive the overdrive harder, and lowering it gives a softer, cleaner hit.",
      "How long the OUT trigger pulse takes to fade after its main burst. Longer tails keep feeding the resonator for a softer, boomier onset, and shorter ones keep the strike crisp.",
      "How much of the raw click bleeds straight into OUT, skipping the resonator; Timbre scales it further. Zero gives a pure tonal thump, and higher values add an audible beater click at the front.",
      "Length of the pitch-up blip at the start of each OUT hit, heard only when Harmonics is above zero. Longer times make an audible chirp, and shorter ones give a quick punch.",
      "How far OUT's pitch jumps during the attack blip, scaled by the first quarter of Harmonics. Higher values give a sharper, more 'tok'-like punch, and zero removes the blip.",
      "How much OUT's own loudness raises its pitch once Harmonics passes a quarter, so the drum starts sharp and drops. Higher values give a deeper falling 'boing', and zero keeps the pitch steady.",
      "A second push into the OUT resonator when the attack blip ends, in strike mode only. Higher values add a low thump that thickens the body, and zero removes it.",
      "Base ringing strength of the OUT resonator, which Morph multiplies. Higher values ring longer and more tonal, and lower values give a shorter, duller thud (no effect in drone mode).",
      "The minimum overdrive on OUT, which the top half of Harmonics raises toward full drive. At zero OUT stays clean until Harmonics passes halfway, and higher values keep it saturated throughout.",
      "How high the AUX pitch starts before sweeping down, scaled by the lower half of Harmonics. Higher values give a bigger attack zap, and zero gives a flat sine thump (strike mode only).",
      "Decay time of AUX's click-and-noise attack, whose loudness follows Timbre. Short values give a tight tick, and longer ones a noisier, smeared attack (strike mode only)."
    ]
  },
  "22": {
    "algorithm": "Two snare drums play at once from the same trigger. OUT models the 808 snare: a click rings a bank of tuned shell resonators, mixed with band-passed noise for the wires. AUX models the 909 snare: two waveshaped oscillators with a quick downward pitch sweep for the body, plus filtered noise with a short hold for the wires.",
    "harmonics": "Balances shell tone (low) against wire noise (high). On AUX, higher settings also make the noise ring longer and more resonant while the body dies away faster.",
    "timbre": "On OUT, it moves the shell from a deep fundamental toward a brighter mode, then adds higher overtones for a more metallic sound. On AUX, it sets how far the body's pitch drops after the hit, from none to a strong \"pew\".",
    "morph": "Decay length for both drums, letting the shell ring longer and stretching the noise tail. On AUX it also lengthens the body and the noise hold time.",
    "outAux": "OUT is the analog 808-style snare (resonant shell plus band-passed noise). AUX is the synthetic 909-style snare (pitch-swept oscillators plus held noise), and blending layers the two.",
    "accent": "Higher velocity makes the OUT click pulse stronger, so the shell is hit harder and sounds brighter, and it raises the starting level of the AUX body and noise.",
    "internals": [
      "Spreads or squeezes the spacing of the OUT shell's overtones above the fundamental. Below 1 the overtones bunch up toward the root for a rounder, tom-like ring, and above 1 they spread wider and sound more clangy.",
      "Sets the center pitch of the OUT noise band as a multiple of the note frequency. Lower values give a darker, papery hiss, and higher values a brighter, sizzling wire sound.",
      "Sets how far Morph can stretch the OUT noise tail. Raising it makes the wires ring much longer at high Morph settings, and lowering it keeps the noise short across the whole Morph range.",
      "Pitch ratio of the second body oscillator on AUX relative to the first. Near 1 the two blend into one thick tone, and higher values put the second partial further up for a more hollow or bell-like body.",
      "Base resonance of the OUT shell resonators, which Morph raises further. Lower values give a dull, short thud, and higher values ring longer and more pitched.",
      "Resonance of the OUT shell's upper modes relative to the fundamental. Low values make overtones die almost at once, and values toward 1 let them ring as long as the fundamental.",
      "Length of the trigger pulse that strikes the OUT shell. Short pulses give a sharp, bright attack, and longer pulses give a softer, thumpier hit with less high-end excitation.",
      "Base strength of the click that strikes the OUT shell, before velocity adds to it. Raising it makes the shell louder and more overdriven, and lowering it gives a gentler hit.",
      "Gain into the soft saturation on the OUT shell. Below 1 the shell is quieter and clean, and above 1 it is louder, squashed and more distorted.",
      "Maximum size of the AUX body's pitch drop, which Timbre scales. At 0 there is no sweep, and higher values start the body far above the note for a pronounced zap.",
      "How quickly the AUX pitch sweep settles back to the note; the same envelope also adds a short burst of noise at the attack. Short times give a tight click, and longer times give a slow, laser-like drop and a longer noise burst.",
      "How long the AUX noise stays at full level before it starts to decay; Morph adds up to 30 ms more. At 0 the wires fade at once for a tight snap, and longer holds give a bigger, gated-sounding noise burst."
    ]
  },
  "23": {
    "algorithm": "An 808-style hi-hat built from metallic noise. OUT sums six detuned square oscillators into a clangy cluster, through a resonant band-pass, a slightly distorting VCA and a high-pass. AUX uses ring-modulated square and saw pairs through a plain band-pass, with a decay that rings then gets choked, and random noise can be blended in.",
    "harmonics": "Blends from pure metallic oscillator noise (low) toward grainy random noise (high). Turning it up also makes the noise coarser and more lo-fi as it takes over.",
    "timbre": "Sweeps the band-pass filter that colours the noise from a low bottom up to bright, sizzling highs, with the high-pass following. On OUT the filter also gets more resonant as you turn it up.",
    "morph": "Sets the decay, from a short closed-hat tick at the bottom to a long open-hat wash at the top. Low settings also make the hit slightly louder at the start.",
    "outAux": "OUT is the classic 808-style hat of square oscillators through a resonant band-pass. AUX is a brighter, more metallic ring-modulated version with a choked decay, and mixing gives layered hats.",
    "accent": "Velocity sets how loud the hit starts: soft notes begin at about 30% level and the hardest notes at full level. On OUT, louder hits also push the VCA into more saturation.",
    "internals": [
      "Multiplies the played pitch to set how high the metallic oscillator cluster sits. Raising it gives a higher, thinner, more sizzling ring, and lowering it gives a darker, clangier, more bell-like tone.",
      "Sets how much Morph lengthens the main decay, so it sets the longest possible open-hat tail. Raising it makes high Morph settings ring much longer, and lowering it keeps even the top of Morph fairly short.",
      "The filter frequency when Timbre is fully down, which is the bottom of the Timbre sweep. Raising it makes the whole Timbre range brighter, and lowering it lets low Timbre settings get duller and more thuddy.",
      "Base resonance of the band-pass filter on OUT only; Timbre adds more on top of it. Higher values give a narrower, more whistling, pitched hat, and lower values give a broader, noisier sound.",
      "Scales how far apart OUT's six square oscillators are tuned, with 1 giving the original 808 ratios. Lower values give a more pitched, chorused tone, and higher values a wider, more dissonant clang.",
      "How far the Timbre knob sweeps the filter above Tone Base, in semitones. Larger values give Timbre a wider bright-to-dark range, and smaller values confine it to a narrower band.",
      "Places the final high-pass filter relative to the band-pass filter's frequency. Raising it cuts more low end for a thinner, tighter hat, and lowering it keeps more body.",
      "How fast the random noise blended in by Harmonics is clocked, relative to the played pitch. Higher values give smooth hiss, and lower values give coarse, bit-crushed grit.",
      "AUX only: the level where the decay switches from a ringing tail to a fast cut-off. Raising it chokes the hat sooner, and 0 lets the full tail ring out.",
      "AUX only: how much Morph slows down the fast cut-off stage after the choke point. Higher values let high Morph settings soften the choke into a longer fade, and 0 keeps the cut-off equally abrupt at every Morph setting.",
      "AUX only: scales the three high oscillators in the ring-modulated pairs (originally about 7.5 to 10.5 kHz). Raising it gives brighter, more glassy sidebands, and lowering it gives darker, more gong-like metal.",
      "AUX only: how strongly the played pitch drags the ring-mod frequencies down. Small values keep the metal nearly fixed in pitch, and larger values track the note so low notes sound darker."
    ]
  }
}
