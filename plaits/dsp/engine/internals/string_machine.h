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
// Internals of engine 6. See plaits/dsp/engine/internals.h.

#ifndef PLAITS_DSP_ENGINE_INTERNALS_STRING_MACHINE_H_
#define PLAITS_DSP_ENGINE_INTERNALS_STRING_MACHINE_H_

#include "plaits/dsp/engine/internals.h"

namespace plaits {

// VCF, mixdown and registration in engine2/string_machine_engine.cc; chorus
// in fx/ensemble.h.
#define PLAITS_STRING_MACHINE_INTERNALS(X) \
  X(SM_CUTOFF, "Cutoff Offset", "x", 0.5f, 8.0f, 2.2f, INTERNAL_LOG) \
  X(SM_RESONANCE, "Resonance", "", 1.0f, 6.0f, 1.0f, INTERNAL_LOG) \
  X(SM_CHORUS_RATE, "Chorus Rate", "x", 0.25f, 4.0f, 1.0f, INTERNAL_LOG) \
  X(SM_CHORUS_DEPTH, "Chorus Depth", "x", 0.0f, 1.4f, 1.0f, INTERNAL_LINEAR) \
  X(SM_SAW_1, "Saw 1' Level", "", 0.0f, 1.0f, 0.0f, INTERNAL_LINEAR) \
  X(SM_STEREO_CUTOFF, "Stereo Cutoff", "x", 0.5f, 4.0f, 1.5f, INTERNAL_LOG) \
  X(SM_CROSSFEED, "Crossfeed", "", 0.0f, 0.66f, 0.33f, INTERNAL_LINEAR) \
  X(SM_CHORUS_FLOOR, "Chorus Floor", "", 0.0f, 1.0f, 0.0f, INTERNAL_LINEAR) \
  X(SM_CUTOFF_SPAN, "Cutoff Span", "st", 36.0f, 126.0f, 120.0f, INTERNAL_LINEAR) \
  X(SM_MORPH_RESPONSE, "Morph Response", "", 0.005f, 1.0f, 0.1f, INTERNAL_LOG)

PLAITS_DECLARE_INTERNALS(StringMachine, PLAITS_STRING_MACHINE_INTERNALS)

}  // namespace plaits

#endif  // PLAITS_DSP_ENGINE_INTERNALS_STRING_MACHINE_H_
