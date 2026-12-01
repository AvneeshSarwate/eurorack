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
// Internals of engine 7. See plaits/dsp/engine/internals.h.

#ifndef PLAITS_DSP_ENGINE_INTERNALS_CHIPTUNE_H_
#define PLAITS_DSP_ENGINE_INTERNALS_CHIPTUNE_H_

#include "plaits/dsp/engine/internals.h"

namespace plaits {

// Square voices in oscillator/super_square_oscillator.h; bass and voice
// polarity in engine2/chiptune_engine.cc (bass resolution passed on to
// oscillator/nes_triangle_oscillator.h).
#define PLAITS_CHIPTUNE_INTERNALS(X) \
  X(CT_PULSE_WIDTH, "Pulse Width", "", 0.1f, 0.9f, 0.5f, INTERNAL_LINEAR) \
  X(CT_SYNC_SWEEP, "Sync Sweep", "", 2.0f, 64.0f, 16.0f, INTERNAL_LOG) \
  X(CT_PWM_LOW, "PWM Low Ratio", "x", 0.1f, 0.9f, 0.51f, INTERNAL_LINEAR) \
  X(CT_BASS_BITS, "Bass Bits", "", 2.0f, 8.0f, 5.0f, INTERNAL_STEPPED) \
  X(CT_BASS_OCTAVE, "Bass Octave", "oct", -3.0f, 1.0f, -1.0f, INTERNAL_STEPPED) \
  X(CT_ODD_SIGN, "Odd Voice Sign", "", -1.0f, 1.0f, -1.0f, INTERNAL_LINEAR)

PLAITS_DECLARE_INTERNALS(Chiptune, PLAITS_CHIPTUNE_INTERNALS)

}  // namespace plaits

#endif  // PLAITS_DSP_ENGINE_INTERNALS_CHIPTUNE_H_
