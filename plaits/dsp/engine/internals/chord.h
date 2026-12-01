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
// Internals of engine 14. See plaits/dsp/engine/internals.h.

#ifndef PLAITS_DSP_ENGINE_INTERNALS_CHORD_H_
#define PLAITS_DSP_ENGINE_INTERNALS_CHORD_H_

#include "plaits/dsp/engine/internals.h"

namespace plaits {

// All in engine/chord_engine.cc. The fade internals place the per-voice
// crossover from the divide-down organ to the wavetable layer.
#define PLAITS_CHORD_INTERNALS(X) \
  X(CH_FADE_SHIFT, "Crossover Shift", "", -0.3f, 0.3f, 0.0f, INTERNAL_LINEAR) \
  X(CH_FADE_SLOPE, "Crossfade Slope", "", 5.0f, 200.0f, 50.0f, INTERNAL_LOG) \
  X(CH_ORGAN_SWEEP, "Organ Sweep", "", 1.0f, 5.0f, 2.15f, INTERNAL_LOG) \
  X(CH_WT_SCAN_START, "WT Scan Start", "", 0.2f, 0.8f, 0.535f, INTERNAL_LINEAR) \
  X(CH_WT_SCAN_SPAN, "WT Scan Span", "", 1.0f, 6.0f, 2.15f, INTERNAL_LOG) \
  X(CH_LAYER_DETUNE, "Layer Detune", "x", 0.97f, 1.03f, 1.004f, INTERNAL_LINEAR) \
  X(CH_FADE_STAGGER, "Fade Stagger", "x", 0.0f, 4.0f, 1.0f, INTERNAL_LINEAR) \
  X(CH_ROOT_AUX_GAIN, "Root Aux Gain", "", 0.0f, 6.0f, 3.0f, INTERNAL_LINEAR) \
  X(CH_KNOB_RESPONSE, "Knob Response", "", 0.01f, 1.0f, 0.1f, INTERNAL_LOG)

PLAITS_DECLARE_INTERNALS(Chord, PLAITS_CHORD_INTERNALS)

}  // namespace plaits

#endif  // PLAITS_DSP_ENGINE_INTERNALS_CHORD_H_
