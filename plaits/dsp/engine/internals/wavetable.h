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
// Internals of engine 13. See plaits/dsp/engine/internals.h.

#ifndef PLAITS_DSP_ENGINE_INTERNALS_WAVETABLE_H_
#define PLAITS_DSP_ENGINE_INTERNALS_WAVETABLE_H_

#include "plaits/dsp/engine/internals.h"

namespace plaits {

// All in engine/wavetable_engine.cc.
#define PLAITS_WAVETABLE_INTERNALS(X) \
  X(WTB_STEP_ZONE, "Step Zone", "", 0.0f, 7.0f, 3.0f, INTERNAL_LINEAR) \
  X(WTB_STEP_SHARPNESS, "Step Sharpness", "x", 1.0f, 64.0f, 16.0f, INTERNAL_LOG) \
  X(WTB_TONE, "Tone", "x", 0.05f, 8.0f, 1.0f, INTERNAL_LOG) \
  X(WTB_AUX_BITS, "Aux Bits", "", 1.0f, 10.0f, 5.0f, INTERNAL_STEPPED) \
  X(WTB_SCAN_SPEED, "Scan Speed", "x", 0.1f, 10.0f, 1.0f, INTERNAL_LOG) \
  X(WTB_KNOB_RESPONSE, "Knob Response", "x", 0.05f, 5.0f, 1.0f, INTERNAL_LOG)

PLAITS_DECLARE_INTERNALS(Wavetable, PLAITS_WAVETABLE_INTERNALS)

}  // namespace plaits

#endif  // PLAITS_DSP_ENGINE_INTERNALS_WAVETABLE_H_
