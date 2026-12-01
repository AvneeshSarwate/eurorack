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
// Internals of engine 18. See plaits/dsp/engine/internals.h.

#ifndef PLAITS_DSP_ENGINE_INTERNALS_PARTICLE_H_
#define PLAITS_DSP_ENGINE_INTERNALS_PARTICLE_H_

#include "plaits/dsp/engine/internals.h"

namespace plaits {

// engine/particle_engine.cc, noise/particle.h (Pitch Ceiling) and
// fx/diffuser.h (Reverb Diffusion, Reverb Brightness).
#define PLAITS_PARTICLE_INTERNALS(X) \
  X(PT_PITCH_SPREAD, "Pitch Spread", "st", 0.0f, 96.0f, 48.0f, INTERNAL_LINEAR) \
  X(PT_Q_SPAN, "Resonance Span", "st", 60.0f, 132.0f, 120.0f, INTERNAL_LINEAR) \
  X(PT_DENSITY_SPAN, "Density Span", "st", 24.0f, 96.0f, 72.0f, INTERNAL_LINEAR) \
  X(PT_REVERB_MIX, "Reverb Mix", "", 0.0f, 1.0f, 0.8f, INTERNAL_LINEAR) \
  X(PT_COUNT, "Particles", "", 1.0f, 16.0f, 6.0f, INTERNAL_STEPPED) \
  X(PT_DENSITY_BASE, "Density Base", "st", 36.0f, 84.0f, 60.0f, INTERNAL_LINEAR) \
  X(PT_POST_LP_RATIO, "Post LP Ratio", "x", 0.25f, 16.0f, 1.0f, INTERNAL_LOG) \
  X(PT_POST_LP_Q, "Post LP Q", "", 0.5f, 4.0f, 0.5f, INTERNAL_LOG) \
  X(PT_PITCH_CEILING, "Pitch Ceiling", "Hz", 200.0f, 16000.0f, 12000.0f, INTERNAL_LOG) \
  X(PT_REVERB_DECAY, "Reverb Decay", "", 0.0f, 0.7f, 0.5f, INTERNAL_LINEAR) \
  X(PT_REVERB_DIFFUSION, "Reverb Diffusion", "", 0.3f, 0.8f, 0.625f, INTERNAL_LINEAR) \
  X(PT_REVERB_BRIGHTNESS, "Reverb Brightness", "", 0.1f, 1.0f, 0.75f, INTERNAL_LINEAR)

PLAITS_DECLARE_INTERNALS(Particle, PLAITS_PARTICLE_INTERNALS)

}  // namespace plaits

#endif  // PLAITS_DSP_ENGINE_INTERNALS_PARTICLE_H_
