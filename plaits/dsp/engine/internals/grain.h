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
// Internals of engine 11. See plaits/dsp/engine/internals.h.

#ifndef PLAITS_DSP_ENGINE_INTERNALS_GRAIN_H_
#define PLAITS_DSP_ENGINE_INTERNALS_GRAIN_H_

#include "plaits/dsp/engine/internals.h"

namespace plaits {

// OUT: grainlets (oscillator/grainlet_oscillator.h), AUX: Z oscillator;
// mapping in engine/grain_engine.cc.
#define PLAITS_GRAIN_INTERNALS(X) \
  X(GR_FORMANT_SPAN, "Formant Span", "st", 24.0f, 96.0f, 84.0f, INTERNAL_LINEAR) \
  X(GR_FORMANT_SPREAD, "Formant Spread", "st", 0.0f, 48.0f, 24.0f, INTERNAL_LINEAR) \
  X(GR_Z_SPAN, "Z Span", "st", 24.0f, 120.0f, 96.0f, INTERNAL_LINEAR) \
  X(GR_WINDOW_SQUEEZE, "Window Squeeze", "x", 2.0f, 60.0f, 15.0f, INTERNAL_LOG) \
  X(GR_WINDOW_STRETCH, "Window Stretch", "x", 2.0f, 60.0f, 14.5f, INTERNAL_LOG) \
  X(GR_BLEED, "Carrier Bleed", "x", 0.0f, 4.0f, 1.0f, INTERNAL_LINEAR) \
  X(GR_FORMANT_BASE, "Formant Base", "st", 0.0f, 60.0f, 24.0f, INTERNAL_LINEAR) \
  X(GR_FORMANT2_LEVEL, "Formant 2 Level", "x", 0.0f, 2.0f, 1.0f, INTERNAL_LINEAR) \
  X(GR_SHAPE_TAMING, "Shape Taming", "x", 0.0f, 96.0f, 24.0f, INTERNAL_LINEAR) \
  X(GR_LOW_CUT, "Low Cut", "x", 0.05f, 1.0f, 0.3f, INTERNAL_LOG)

PLAITS_DECLARE_INTERNALS(Grain, PLAITS_GRAIN_INTERNALS)

}  // namespace plaits

#endif  // PLAITS_DSP_ENGINE_INTERNALS_GRAIN_H_
