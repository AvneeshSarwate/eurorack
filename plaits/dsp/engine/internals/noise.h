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
// Internals of engine 17. See plaits/dsp/engine/internals.h.

#ifndef PLAITS_DSP_ENGINE_INTERNALS_NOISE_H_
#define PLAITS_DSP_ENGINE_INTERNALS_NOISE_H_

#include "plaits/dsp/engine/internals.h"

namespace plaits {

// All in engine/noise_engine.cc. Clock Floor is the free-running low end of
// TIMBRE's clock range; with TRIG patched it extends 24 semitones lower.
#define PLAITS_NOISE_INTERNALS(X) \
  X(NZ_CLOCK_FLOOR, "Clock Floor", "st", -48.0f, 48.0f, 0.0f, INTERNAL_LINEAR) \
  X(NZ_BAND_SPREAD, "Band Spread", "st", 0.0f, 48.0f, 24.0f, INTERNAL_LINEAR) \
  X(NZ_Q_SPAN, "Resonance Span", "st", 60.0f, 128.0f, 120.0f, INTERNAL_LINEAR) \
  X(NZ_MODE_SHIFT, "Filter Mode Shift", "", -1.0f, 1.0f, 0.0f, INTERNAL_LINEAR) \
  X(NZ_BAND_BALANCE, "Band Balance", "", -1.0f, 1.0f, 0.0f, INTERNAL_LINEAR) \
  X(NZ_CLOCK_CEILING, "Clock Ceiling", "st", 96.0f, 136.0f, 128.0f, INTERNAL_LINEAR) \
  X(NZ_Q_FLOOR, "Q Floor", "", 0.2f, 2.0f, 0.5f, INTERNAL_LOG) \
  X(NZ_CLOCK_2_TRACK, "Clock 2 Tracking", "", 0.0f, 1.0f, 1.0f, INTERNAL_LINEAR)

PLAITS_DECLARE_INTERNALS(Noise, PLAITS_NOISE_INTERNALS)

}  // namespace plaits

#endif  // PLAITS_DSP_ENGINE_INTERNALS_NOISE_H_
