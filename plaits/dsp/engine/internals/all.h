// Copyright 2026 Avneesh Sarwate.
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in
// all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
// THE SOFTWARE.
//
// See http://creativecommons.org/licenses/MIT/ for more information.
//
// -----------------------------------------------------------------------------
//
// Internals of every engine, by engine index.

#ifndef PLAITS_DSP_ENGINE_INTERNALS_ALL_H_
#define PLAITS_DSP_ENGINE_INTERNALS_ALL_H_

#include "plaits/dsp/engine/internals/virtual_analog_vcf.h"
#include "plaits/dsp/engine/internals/phase_distortion.h"
#include "plaits/dsp/engine/internals/six_op.h"
#include "plaits/dsp/engine/internals/wave_terrain.h"
#include "plaits/dsp/engine/internals/string_machine.h"
#include "plaits/dsp/engine/internals/chiptune.h"
#include "plaits/dsp/engine/internals/virtual_analog.h"
#include "plaits/dsp/engine/internals/waveshaping.h"
#include "plaits/dsp/engine/internals/fm.h"
#include "plaits/dsp/engine/internals/grain.h"
#include "plaits/dsp/engine/internals/additive.h"
#include "plaits/dsp/engine/internals/wavetable.h"
#include "plaits/dsp/engine/internals/chord.h"
#include "plaits/dsp/engine/internals/speech.h"
#include "plaits/dsp/engine/internals/swarm.h"
#include "plaits/dsp/engine/internals/noise.h"
#include "plaits/dsp/engine/internals/particle.h"
#include "plaits/dsp/engine/internals/string.h"
#include "plaits/dsp/engine/internals/modal.h"
#include "plaits/dsp/engine/internals/bass_drum.h"
#include "plaits/dsp/engine/internals/snare_drum.h"
#include "plaits/dsp/engine/internals/hi_hat.h"

namespace plaits {

inline const InternalInfo* EngineInternals(int engine, int* count) {
  switch (engine) {
    case 0:
      *count = kVirtualAnalogVcfNumInternals;
      return kVirtualAnalogVcfInternals;
    case 1:
      *count = kPhaseDistortionNumInternals;
      return kPhaseDistortionInternals;
    case 2:
    case 3:
    case 4:
      *count = kSixOpNumInternals;
      return kSixOpInternals;
    case 5:
      *count = kWaveTerrainNumInternals;
      return kWaveTerrainInternals;
    case 6:
      *count = kStringMachineNumInternals;
      return kStringMachineInternals;
    case 7:
      *count = kChiptuneNumInternals;
      return kChiptuneInternals;
    case 8:
      *count = kVirtualAnalogNumInternals;
      return kVirtualAnalogInternals;
    case 9:
      *count = kWaveshapingNumInternals;
      return kWaveshapingInternals;
    case 10:
      *count = kFmNumInternals;
      return kFmInternals;
    case 11:
      *count = kGrainNumInternals;
      return kGrainInternals;
    case 12:
      *count = kAdditiveNumInternals;
      return kAdditiveInternals;
    case 13:
      *count = kWavetableNumInternals;
      return kWavetableInternals;
    case 14:
      *count = kChordNumInternals;
      return kChordInternals;
    case 15:
      *count = kSpeechNumInternals;
      return kSpeechInternals;
    case 16:
      *count = kSwarmNumInternals;
      return kSwarmInternals;
    case 17:
      *count = kNoiseNumInternals;
      return kNoiseInternals;
    case 18:
      *count = kParticleNumInternals;
      return kParticleInternals;
    case 19:
      *count = kStringNumInternals;
      return kStringInternals;
    case 20:
      *count = kModalNumInternals;
      return kModalInternals;
    case 21:
      *count = kBassDrumNumInternals;
      return kBassDrumInternals;
    case 22:
      *count = kSnareDrumNumInternals;
      return kSnareDrumInternals;
    case 23:
      *count = kHiHatNumInternals;
      return kHiHatInternals;
    default:
      *count = 0;
      return 0;
  }
}

}  // namespace plaits

#endif  // PLAITS_DSP_ENGINE_INTERNALS_ALL_H_
