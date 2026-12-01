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
// Internals of engine 16. See plaits/dsp/engine/internals.h.

#ifndef PLAITS_DSP_ENGINE_INTERNALS_SWARM_H_
#define PLAITS_DSP_ENGINE_INTERNALS_SWARM_H_

#include "plaits/dsp/engine/internals.h"

namespace plaits {

// Rate, size and spread curve in engine/swarm_engine.cc; pitch cloud and
// grain timing in engine/swarm_engine.h (SwarmVoice, GrainEnvelope).
#define PLAITS_SWARM_INTERNALS(X) \
  X(SW_PITCH_SPREAD, "Pitch Spread", "st", 0.0f, 90.0f, 48.0f, INTERNAL_LINEAR) \
  X(SW_DETUNE, "Detune", "", 0.0f, 1.0f, 0.25f, INTERNAL_LINEAR) \
  X(SW_GRAIN_SIZE, "Grain Size", "", 0.05f, 2.0f, 0.25f, INTERNAL_LOG) \
  X(SW_GRAIN_RATE, "Grain Rate", "x", 0.1f, 10.0f, 1.0f, INTERNAL_LOG) \
  X(SW_BURST_SPEED, "Burst Speed", "", 1.0f, 64.0f, 16.0f, INTERNAL_LOG) \
  X(SW_BURST_DECAY, "Burst Decay", "", 0.4f, 1.0f, 0.8f, INTERNAL_LINEAR) \
  X(SW_SIZE_STAGGER, "Size Stagger", "", 0.8f, 1.0f, 0.97f, INTERNAL_LINEAR) \
  X(SW_GRAIN_JITTER, "Grain Jitter", "", 0.0f, 4.0f, 1.5f, INTERNAL_LINEAR) \
  X(SW_SPREAD_CURVE, "Spread Curve", "", 1.0f, 4.0f, 3.0f, INTERNAL_LINEAR)

PLAITS_DECLARE_INTERNALS(Swarm, PLAITS_SWARM_INTERNALS)

}  // namespace plaits

#endif  // PLAITS_DSP_ENGINE_INTERNALS_SWARM_H_
