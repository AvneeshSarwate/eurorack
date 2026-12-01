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
// Internals of engine 12. See plaits/dsp/engine/internals.h.

#ifndef PLAITS_DSP_ENGINE_INTERNALS_ADDITIVE_H_
#define PLAITS_DSP_ENGINE_INTERNALS_ADDITIVE_H_

#include "plaits/dsp/engine/internals.h"

namespace plaits {

// All in engine/additive_engine.cc.
#define PLAITS_ADDITIVE_INTERNALS(X) \
  X(AD_BUMP_DENSITY, "Bump Density", "", 0.0f, 48.0f, 16.0f, INTERNAL_LINEAR) \
  X(AD_MAX_SLOPE, "Max Slope", "", 0.25f, 8.0f, 2.0f, INTERNAL_LOG) \
  X(AD_BUMP_PHASE, "Bump Phase", "", 0.0f, 1.0f, 0.25f, INTERNAL_LINEAR) \
  X(AD_PARTIALS, "Partials", "", 4.0f, 24.0f, 24.0f, INTERNAL_STEPPED) \
  X(AD_MIN_SLOPE, "Min Slope", "", 0.001f, 0.1f, 0.01f, INTERNAL_LOG) \
  X(AD_BUMP_NARROWING, "Bump Narrowing", "", 0.0f, 1.0f, 0.6f, \
    INTERNAL_LINEAR) \
  X(AD_CONTRAST, "Peak Contrast", "", 0.0f, 4.0f, 2.0f, INTERNAL_STEPPED) \
  X(AD_SMOOTHING, "Spectral Rate", "", 0.0002f, 1.0f, 0.001f, INTERNAL_LOG)

PLAITS_DECLARE_INTERNALS(Additive, PLAITS_ADDITIVE_INTERNALS)

}  // namespace plaits

#endif  // PLAITS_DSP_ENGINE_INTERNALS_ADDITIVE_H_
