// Copyright 2016 Emilie Gillet.
//
// Author: Emilie Gillet (emilie.o.gillet@gmail.com)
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
// Resonator, taken from Rings' code but with fixed position.

#include "plaits/dsp/physical_modelling/resonator.h"

#include <algorithm>

#include "stmlib/dsp/cosine_oscillator.h"
#include "stmlib/dsp/dsp.h"
#include "stmlib/dsp/units.h"

#include "plaits/resources.h"

namespace plaits {

using namespace std;
using namespace stmlib;

void Resonator::ComputeModeAmplitudes(float position) {
  position_ = position;
  
  CosineOscillator amplitudes;
  amplitudes.Init<COSINE_OSCILLATOR_APPROXIMATE>(position);
  
  for (int i = 0; i < kMaxNumModes; ++i) {
    mode_amplitude_[i] = amplitudes.Next() * 0.25f;
  }
}

void Resonator::Init(float position, int resolution) {
  resolution_ = min(resolution, kMaxNumModes);
  
  ComputeModeAmplitudes(position);
  
  for (int i = 0; i < kMaxNumModes / kModeBatchSize; ++i) {
    mode_filters_[i].Init();
  }
}

inline float NthHarmonicCompensation(
    int n, float stiffness, float stiffness_decay) {
  float stretch_factor = 1.0f;
  for (int i = 0; i < n - 1; ++i) {
    stretch_factor += stiffness;
    if (stiffness < 0.0f) {
      stiffness *= 0.93f;
    } else {
      stiffness *= stiffness_decay;
    }
  }
  return 1.0f / stretch_factor;
}

void Resonator::Process(
    float f0,
    float structure,
    float brightness,
    float damping,
    const float* in,
    float* out,
    size_t size) {
  const float position = PLAITS_INTERNAL(internal_, MD_POSITION);
  if (position != position_) {
    ComputeModeAmplitudes(position);
  }
  int num_modes = static_cast<int>(PLAITS_INTERNAL(internal_, MD_MODES));
  CONSTRAIN(num_modes, 1, resolution_);
  int anchor = static_cast<int>(PLAITS_INTERNAL(internal_, MD_ANCHOR_PARTIAL));
  CONSTRAIN(anchor, 1, kMaxNumModes);
  const float stiffness_decay = PLAITS_INTERNAL(internal_, MD_STIFFNESS_DECAY);
  
  float stiffness = Interpolate(lut_stiffness, structure, 64.0f);
  f0 *= NthHarmonicCompensation(anchor, stiffness, stiffness_decay);
  
  float harmonic = f0;
  float stretch_factor = 1.0f;
  float q_sqrt = SemitonesToRatio(
      damping * PLAITS_INTERNAL(internal_, MD_DECAY_SPAN));
  float q = PLAITS_INTERNAL(internal_, MD_Q_BASE) * q_sqrt * q_sqrt;
  brightness *= 1.0f - structure * 0.3f;
  brightness *= 1.0f - damping * 0.3f;
  float q_loss = min(
      brightness * (2.0f - brightness) * 0.85f + \
          PLAITS_INTERNAL(internal_, MD_HIGH_MODE_SUSTAIN),
      1.0f);
  
  float mode_q[kModeBatchSize];
  float mode_f[kModeBatchSize];
  float mode_a[kModeBatchSize];
  int batch_counter = 0;
  
  ResonatorSvf<kModeBatchSize>* batch_processor = &mode_filters_[0];
  
  
  for (int i = 0; i < num_modes; ++i) {
    float mode_frequency = harmonic * stretch_factor;
    if (mode_frequency >= 0.499f) {
      mode_frequency = 0.499f;
    }
    const float mode_attenuation = 1.0f - mode_frequency * 2.0f;
    
    mode_f[batch_counter] = mode_frequency;
    mode_q[batch_counter] = 1.0f + mode_frequency * q;
    mode_a[batch_counter] = mode_amplitude_[i] * mode_attenuation;
    ++batch_counter;
    
    if (batch_counter == kModeBatchSize) {
      batch_counter = 0;
      batch_processor->Process<FILTER_MODE_BAND_PASS, true>(
          mode_f,
          mode_q,
          mode_a,
          in,
          out,
          size);
      ++batch_processor;
    }
    
    stretch_factor += stiffness;
    if (stiffness < 0.0f) {
      // Make sure that the partials do not fold back into negative frequencies.
      stiffness *= 0.93f;
    } else {
      // This helps adding a few extra partials in the highest frequencies.
      stiffness *= stiffness_decay;
    }
    harmonic += f0;
    q *= q_loss;
  }
  
  // A partial batch (fewer modes than the firmware's 24) is rendered with
  // its unused filters silenced.
  if (batch_counter) {
    while (batch_counter < kModeBatchSize) {
      mode_f[batch_counter] = 0.25f;
      mode_q[batch_counter] = 1.0f;
      mode_a[batch_counter] = 0.0f;
      ++batch_counter;
    }
    batch_processor->Process<FILTER_MODE_BAND_PASS, true>(
        mode_f,
        mode_q,
        mode_a,
        in,
        out,
        size);
  }
}

}  // namespace plaits
