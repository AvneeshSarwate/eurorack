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
// Internals of engine 1. See plaits/dsp/engine/internals.h.

#ifndef PLAITS_DSP_ENGINE_INTERNALS_PHASE_DISTORTION_H_
#define PLAITS_DSP_ENGINE_INTERNALS_PHASE_DISTORTION_H_

#include "plaits/dsp/engine/internals.h"

namespace plaits {

// engine2/phase_distortion_engine.cc.
#define PLAITS_PHASE_DISTORTION_INTERNALS(X) \
  X(PD_MAX_INDEX, "Max Index", "", 1.0f, 24.0f, 8.0f, INTERNAL_LOG) \
  X(PD_MOD_SHAPE, "Mod Shape", "", 0.0f, 1.0f, 0.0f, INTERNAL_LINEAR) \
  X(PD_SKEW_RANGE, "Skew Range", "", -0.49f, 0.49f, 0.49f, INTERNAL_LINEAR) \
  X(PD_MOD_DETUNE, "Mod Detune", "st", -12.0f, 12.0f, 0.0f, INTERNAL_LINEAR) \
  X(PD_INDEX_CURVE, "Index Curve", "", 1.0f, 3.0f, 2.0f, INTERNAL_LINEAR) \
  X(PD_HF_TAMING, "HF Taming", "", 0.0f, 4.0f, 3.8f, INTERNAL_LINEAR)

PLAITS_DECLARE_INTERNALS(PhaseDistortion, PLAITS_PHASE_DISTORTION_INTERNALS)

}  // namespace plaits

#endif  // PLAITS_DSP_ENGINE_INTERNALS_PHASE_DISTORTION_H_
