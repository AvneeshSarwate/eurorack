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
// Internals of engine 8. See plaits/dsp/engine/internals.h.

#ifndef PLAITS_DSP_ENGINE_INTERNALS_VIRTUAL_ANALOG_H_
#define PLAITS_DSP_ENGINE_INTERNALS_VIRTUAL_ANALOG_H_

#include "plaits/dsp/engine/internals.h"

namespace plaits {

// engine/virtual_analog_engine.cc (VA_VARIANT 2); notch depth in
// oscillator/variable_saw_oscillator.h.
#define PLAITS_VIRTUAL_ANALOG_INTERNALS(X) \
  X(VA_SYNC_RANGE, "Sync Range", "st", 12.0f, 72.0f, 48.0f, INTERNAL_LINEAR) \
  X(VA_DETUNE_BEAT, "Detune Beat", "ct", -30.0f, 30.0f, 1.0f, INTERNAL_LINEAR) \
  X(VA_NOTCH_DEPTH, "Notch Depth", "", 0.0f, 1.0f, 0.2f, INTERNAL_LINEAR) \
  X(VA_SQUARE_LEVEL, "Square Level", "", 0.0f, 1.0f, 0.3f, INTERNAL_LINEAR) \
  X(VA_SAW_LEVEL, "Saw Level", "", 0.0f, 1.0f, 0.5f, INTERNAL_LINEAR) \
  X(VA_MIN_PW, "Min Pulse Width", "", 0.005f, 0.5f, 0.005f, INTERNAL_LOG) \
  X(VA_SAW_PW_SCALE, "Saw PW Scale", "x", 0.8f, 1.5f, 1.1f, INTERNAL_LINEAR) \
  X(VA_SYNC_ONSET, "Sync Onset", "", 0.2f, 0.95f, 0.5f, INTERNAL_LINEAR) \
  X(VA_SQUARE_FADE, "Square Fade", "x", 1.0f, 32.0f, 8.0f, INTERNAL_LOG) \
  X(VA_AUX_PW_ONSET, "Aux PW Onset", "", 0.3f, 0.95f, 0.66f, INTERNAL_LINEAR) \
  X(VA_AUX_DIFFERENCE, "Aux Difference", "", -1.0f, 1.0f, 1.0f, INTERNAL_LINEAR)

PLAITS_DECLARE_INTERNALS(VirtualAnalog, PLAITS_VIRTUAL_ANALOG_INTERNALS)

}  // namespace plaits

#endif  // PLAITS_DSP_ENGINE_INTERNALS_VIRTUAL_ANALOG_H_
