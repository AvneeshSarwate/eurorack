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
// Internals of engine 23. See plaits/dsp/engine/internals.h.

#ifndef PLAITS_DSP_ENGINE_INTERNALS_HI_HAT_H_
#define PLAITS_DSP_ENGINE_INTERNALS_HI_HAT_H_

#include "plaits/dsp/engine/internals.h"

namespace plaits {

// drums/hi_hat.h. OUT: square-cluster noise, resonant band-pass, swing VCA;
// AUX: ring-mod noise, two-stage (choked) envelope.
#define PLAITS_HI_HAT_INTERNALS(X) \
  X(HH_METAL_PITCH, "Metal Pitch", "x", 0.5f, 8.0f, 2.0f, INTERNAL_LOG) \
  X(HH_DECAY_SPAN, "Decay Span", "st", 48.0f, 108.0f, 84.0f, INTERNAL_LINEAR) \
  X(HH_TONE_BASE, "Tone Base", "Hz", 50.0f, 1000.0f, 150.0f, INTERNAL_LOG) \
  X(HH_BAND_Q, "Band Q", "", 0.5f, 10.0f, 3.0f, INTERNAL_LOG) \
  X(HH_CLUSTER_SPREAD, "Cluster Spread", "x", 0.25f, 2.0f, 1.0f, INTERNAL_LOG) \
  X(HH_TONE_SPAN, "Tone Span", "st", 36.0f, 96.0f, 72.0f, INTERNAL_LINEAR) \
  X(HH_HPF_RATIO, "HPF Ratio", "x", 0.25f, 4.0f, 1.0f, INTERNAL_LOG) \
  X(HH_NOISE_CLOCK, "Noise Clock", "x", 2.0f, 64.0f, 16.0f, INTERNAL_LOG) \
  X(HH_CHOKE_LEVEL, "Choke Level", "", 0.0f, 1.5f, 0.5f, INTERNAL_LINEAR) \
  X(HH_CHOKE_SPAN, "Choke Span", "st", 0.0f, 60.0f, 36.0f, INTERNAL_LINEAR) \
  X(HH_RING_UPPER, "Ring Mod Upper", "x", 0.25f, 2.0f, 1.0f, INTERNAL_LOG) \
  X(HH_RING_KNEE, "Ring Mod Knee", "", 0.001f, 0.1f, 0.01f, INTERNAL_LOG)

PLAITS_DECLARE_INTERNALS(HiHat, PLAITS_HI_HAT_INTERNALS)

}  // namespace plaits

#endif  // PLAITS_DSP_ENGINE_INTERNALS_HI_HAT_H_
