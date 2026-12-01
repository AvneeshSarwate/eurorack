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
// Internals of engine 19. See plaits/dsp/engine/internals.h.

#ifndef PLAITS_DSP_ENGINE_INTERNALS_STRING_H_
#define PLAITS_DSP_ENGINE_INTERNALS_STRING_H_

#include "plaits/dsp/engine/internals.h"

namespace plaits {

// physical_modelling/string_voice.cc (exciter) and physical_modelling/string.cc
// (damping filter, dispersion, curved bridge).
#define PLAITS_STRING_INTERNALS(X) \
  X(ST_DECAY_SPAN, "Decay Span", "st", 24.0f, 96.0f, 60.0f, INTERNAL_LINEAR) \
  X(ST_BRIGHTNESS_SPAN, "Brightness Span", "st", 0.0f, 48.0f, 24.0f, INTERNAL_LINEAR) \
  X(ST_STIFFNESS, "Stiffness", "", -0.95f, 0.95f, -0.618f, INTERNAL_LINEAR) \
  X(ST_BURST_LENGTH, "Burst Length", "cyc", 0.1f, 4.0f, 1.0f, INTERNAL_LOG) \
  X(ST_EXCITER_RATIO, "Exciter Ratio", "x", 1.0f, 16.0f, 4.0f, INTERNAL_LOG) \
  X(ST_EXCITER_RANGE, "Exciter Range", "st", 24.0f, 96.0f, 72.0f, INTERNAL_LINEAR) \
  X(ST_DAMPING_FLOOR, "Damping Floor", "st", 0.0f, 24.0f, 12.0f, INTERNAL_LINEAR) \
  X(ST_STRETCH, "Stretch", "", 0.02f, 0.25f, 0.225f, INTERNAL_LINEAR) \
  X(ST_JITTER_DEPTH, "Jitter Depth", "", 0.0f, 0.3f, 0.1f, INTERNAL_LINEAR) \
  X(ST_BUZZ_DEPTH, "Buzz Depth", "", 0.0f, 0.1f, 0.01f, INTERNAL_LINEAR) \
  X(ST_ACCENT_TONE, "Accent Tone", "", 0.0f, 1.0f, 0.25f, INTERNAL_LINEAR) \
  X(ST_BOW_LEVEL, "Bow Level", "", 1.0f, 16.0f, 8.0f, INTERNAL_LOG)

PLAITS_DECLARE_INTERNALS(String, PLAITS_STRING_INTERNALS)

}  // namespace plaits

#endif  // PLAITS_DSP_ENGINE_INTERNALS_STRING_H_
