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
// Internals of engine 9. See plaits/dsp/engine/internals.h.

#ifndef PLAITS_DSP_ENGINE_INTERNALS_WAVESHAPING_H_
#define PLAITS_DSP_ENGINE_INTERNALS_WAVESHAPING_H_

#include "plaits/dsp/engine/internals.h"

namespace plaits {

// engine/waveshaping_engine.cc.
#define PLAITS_WAVESHAPING_INTERNALS(X) \
  X(WS_FOLD_RANGE, "Fold Range", "", 0.05f, 0.6f, 0.46f, INTERNAL_LINEAR) \
  X(WS_FOLD_BIAS, "Fold Bias", "", 0.3f, 0.7f, 0.5f, INTERNAL_LINEAR) \
  X(WS_SKEW_RANGE, "Skew Range", "", -0.45f, 0.45f, 0.45f, INTERNAL_LINEAR) \
  X(WS_AUX_FOLD, "Aux Fold", "", 0.0f, 1.0f, 1.0f, INTERNAL_LINEAR) \
  X(WS_FOLD_FLOOR, "Fold Floor", "", 0.0f, 0.2f, 0.03f, INTERNAL_LINEAR) \
  X(WS_AUX_SKEW, "Aux Skew", "", 0.05f, 0.95f, 0.5f, INTERNAL_LINEAR)

PLAITS_DECLARE_INTERNALS(Waveshaping, PLAITS_WAVESHAPING_INTERNALS)

}  // namespace plaits

#endif  // PLAITS_DSP_ENGINE_INTERNALS_WAVESHAPING_H_
