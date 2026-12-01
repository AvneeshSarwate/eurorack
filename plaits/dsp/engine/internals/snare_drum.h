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
// Internals of engine 22. See plaits/dsp/engine/internals.h.

#ifndef PLAITS_DSP_ENGINE_INTERNALS_SNARE_DRUM_H_
#define PLAITS_DSP_ENGINE_INTERNALS_SNARE_DRUM_H_

#include "plaits/dsp/engine/internals.h"

namespace plaits {

// OUT: analog snare drum (drums/analog_snare_drum.h); AUX: synthetic snare
// drum (drums/synthetic_snare_drum.h).
#define PLAITS_SNARE_DRUM_INTERNALS(X) \
  X(SD_SHELL_STRETCH, "Shell Stretch", "x", 0.25f, 2.0f, 1.0f, INTERNAL_LOG) \
  X(SD_WIRE_TONE, "Wire Tone", "x", 4.0f, 40.0f, 16.0f, INTERNAL_LOG) \
  X(SD_WIRE_DECAY_SPAN, "Wire Decay Span", "st", 24.0f, 72.0f, 50.0f, INTERNAL_LINEAR) \
  X(SD_AUX_BODY_RATIO, "Aux Body Ratio", "x", 1.0f, 3.0f, 1.47f, INTERNAL_LOG) \
  X(SD_SHELL_Q, "Shell Q", "", 500.0f, 8000.0f, 2000.0f, INTERNAL_LOG) \
  X(SD_OVERTONE_DECAY, "Overtone Decay", "", 0.05f, 1.0f, 0.25f, INTERNAL_LOG) \
  X(SD_CLICK_WIDTH, "Click Width", "ms", 0.2f, 5.0f, 1.0f, INTERNAL_LOG) \
  X(SD_CLICK_LEVEL, "Click Level", "", 0.5f, 10.0f, 3.0f, INTERNAL_LINEAR) \
  X(SD_SHELL_DRIVE, "Shell Drive", "x", 0.25f, 4.0f, 1.0f, INTERNAL_LOG) \
  X(SD_AUX_FM_DEPTH, "Aux FM Depth", "", 0.0f, 8.0f, 4.0f, INTERNAL_LINEAR) \
  X(SD_AUX_FM_TIME, "Aux FM Time", "ms", 1.0f, 40.0f, 7.0f, INTERNAL_LOG) \
  X(SD_AUX_HOLD, "Aux Hold", "ms", 0.0f, 150.0f, 40.0f, INTERNAL_LINEAR)

PLAITS_DECLARE_INTERNALS(SnareDrum, PLAITS_SNARE_DRUM_INTERNALS)

}  // namespace plaits

#endif  // PLAITS_DSP_ENGINE_INTERNALS_SNARE_DRUM_H_
