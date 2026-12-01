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
// Internals of engine 2, 3, 4. See plaits/dsp/engine/internals.h.

#ifndef PLAITS_DSP_ENGINE_INTERNALS_SIX_OP_H_
#define PLAITS_DSP_ENGINE_INTERNALS_SIX_OP_H_

#include "plaits/dsp/engine/internals.h"

namespace plaits {

// fm/voice.h, fm/dx_units.h; drive in engine2/six_op_engine.cc.
#define PLAITS_SIX_OP_INTERNALS(X) \
  X(SO_ENV_SPEED, "Envelope Speed", "x", 0.25f, 4.0f, 1.0f, INTERNAL_LOG) \
  X(SO_RATIO_STRETCH, "Ratio Stretch", "x", 0.8f, 1.2f, 1.0f, \
    INTERNAL_LINEAR) \
  X(SO_FEEDBACK, "Feedback Offset", "", -7.0f, 2.0f, 0.0f, INTERNAL_LINEAR) \
  X(SO_BRIGHTNESS_DEPTH, "Brightness Depth", "", 0.0f, 96.0f, 32.0f, \
    INTERNAL_LINEAR) \
  X(SO_DETUNE, "Detune Spread", "st", 0.0f, 0.15f, 0.015f, INTERNAL_LINEAR) \
  X(SO_DRIVE, "Drive", "x", 0.1f, 1.0f, 0.25f, INTERNAL_LOG) \
  X(SO_SCRUB_SPAN, "Scrub Span", "s", 0.25f, 8.0f, 1.5f, INTERNAL_LOG) \
  X(SO_VELOCITY_DEPTH, "Velocity Depth", "", 0.0f, 48.0f, 16.0f, \
    INTERNAL_LINEAR) \
  X(SO_ENV_RANGE, "Env Time Range", "oct", 0.0f, 12.0f, 8.0f, INTERNAL_LINEAR)

PLAITS_DECLARE_INTERNALS(SixOp, PLAITS_SIX_OP_INTERNALS)

}  // namespace plaits

#endif  // PLAITS_DSP_ENGINE_INTERNALS_SIX_OP_H_
