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
// Internals of engine 21. See plaits/dsp/engine/internals.h.

#ifndef PLAITS_DSP_ENGINE_INTERNALS_BASS_DRUM_H_
#define PLAITS_DSP_ENGINE_INTERNALS_BASS_DRUM_H_

#include "plaits/dsp/engine/internals.h"

namespace plaits {

// OUT: analog bass drum (drums/analog_bass_drum.h); AUX: synthetic bass
// drum (drums/synthetic_bass_drum.h); drive in engine/bass_drum_engine.cc.
#define PLAITS_BASS_DRUM_INTERNALS(X) \
  X(BD_CLICK_WIDTH, "Click Width", "ms", 0.2f, 5.0f, 1.0f, INTERNAL_LOG) \
  X(BD_CLICK_LEVEL, "Click Level", "", 0.5f, 10.0f, 3.0f, INTERNAL_LINEAR) \
  X(BD_CLICK_TAIL, "Click Tail", "ms", 0.05f, 2.0f, 0.2f, INTERNAL_LOG) \
  X(BD_CLICK_LEAK, "Click Leak", "", 0.0f, 0.3f, 0.08f, INTERNAL_LINEAR) \
  X(BD_ATTACK_FM_TIME, "Attack FM Time", "ms", 1.0f, 30.0f, 6.0f, INTERNAL_LOG) \
  X(BD_ATTACK_FM_DEPTH, "Attack FM Depth", "", 0.0f, 4.0f, 1.7f, INTERNAL_LINEAR) \
  X(BD_SELF_FM_DEPTH, "Self FM Depth", "", 0.0f, 0.3f, 0.08f, INTERNAL_LINEAR) \
  X(BD_RETRIGGER_BUMP, "Retrigger Bump", "", 0.0f, 2.0f, 0.8f, INTERNAL_LINEAR) \
  X(BD_RESONANCE, "Resonance", "", 300.0f, 5000.0f, 1500.0f, INTERNAL_LOG) \
  X(BD_DRIVE_FLOOR, "Drive Floor", "", 0.0f, 1.0f, 0.5f, INTERNAL_LINEAR) \
  X(BD_AUX_FM_DEPTH, "Aux FM Depth", "", 0.0f, 8.0f, 3.5f, INTERNAL_LINEAR) \
  X(BD_AUX_TRANSIENT, "Aux Transient", "ms", 1.0f, 30.0f, 5.0f, INTERNAL_LOG)

PLAITS_DECLARE_INTERNALS(BassDrum, PLAITS_BASS_DRUM_INTERNALS)

}  // namespace plaits

#endif  // PLAITS_DSP_ENGINE_INTERNALS_BASS_DRUM_H_
