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
// Internals of engine 5. See plaits/dsp/engine/internals.h.

#ifndef PLAITS_DSP_ENGINE_INTERNALS_WAVE_TERRAIN_H_
#define PLAITS_DSP_ENGINE_INTERNALS_WAVE_TERRAIN_H_

#include "plaits/dsp/engine/internals.h"

namespace plaits {

// All in engine2/wave_terrain_engine.cc. Warp and softness reshape the five
// analytic terrains (the wavetable terrains are left alone).
#define PLAITS_WAVE_TERRAIN_INTERNALS(X) \
  X(WT_WARP, "Terrain Warp", "x", 0.25f, 4.0f, 1.0f, INTERNAL_LOG) \
  X(WT_SOFTNESS, "Terrain Softness", "x", 0.25f, 4.0f, 1.0f, INTERNAL_LOG) \
  X(WT_OFFSET_SPAN, "Offset Span", "", 0.0f, 2.0f, 1.9f, INTERNAL_LINEAR) \
  X(WT_AUX_PM_DEPTH, "Aux PM Depth", "", 0.0f, 1.5f, 0.5f, INTERNAL_LINEAR) \
  X(WT_RADIUS_MIN, "Min Radius", "", 0.0f, 0.5f, 0.1f, INTERNAL_LINEAR) \
  X(WT_RADIUS_SPAN, "Radius Span", "", 0.0f, 1.5f, 0.9f, INTERNAL_LINEAR) \
  X(WT_HF_DAMPING, "HF Damping", "", 0.0f, 32.0f, 8.0f, INTERNAL_LINEAR)

PLAITS_DECLARE_INTERNALS(WaveTerrain, PLAITS_WAVE_TERRAIN_INTERNALS)

}  // namespace plaits

#endif  // PLAITS_DSP_ENGINE_INTERNALS_WAVE_TERRAIN_H_
