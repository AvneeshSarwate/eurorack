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
// Internals of engine 15. See plaits/dsp/engine/internals.h.

#ifndef PLAITS_DSP_ENGINE_INTERNALS_SPEECH_H_
#define PLAITS_DSP_ENGINE_INTERNALS_SPEECH_H_

#include "plaits/dsp/engine/internals.h"

namespace plaits {

// LPC: speech/lpc_speech_synth_controller.cc, speech/lpc_speech_synth.cc;
// naive: speech/naive_speech_synth.cc; SAM: speech/sam_speech_synth.cc.
#define PLAITS_SPEECH_INTERNALS(X) \
  X(SP_FRAME_RATE, "Frame Rate", "fps", 10.0f, 160.0f, 40.0f, INTERNAL_LOG) \
  X(SP_LPC_DRIVE, "LPC Drive", "x", 0.5f, 6.0f, 1.5f, INTERNAL_LOG) \
  X(SP_FORMANT_RANGE, "Formant Range", "st", 0.0f, 48.0f, 36.0f, \
    INTERNAL_LINEAR) \
  X(SP_FORMANT_Q, "Formant Q", "", 5.0f, 50.0f, 20.0f, INTERNAL_LOG) \
  X(SP_SAM_SHIFT_RANGE, "SAM Shift Range", "x", 0.0f, 6.0f, 2.5f, \
    INTERNAL_LINEAR) \
  X(SP_LPC_CLIP, "LPC Clip", "", 0.25f, 4.0f, 2.0f, INTERNAL_LOG) \
  X(SP_STRETCH_SLOPE, "Stretch Slope", "st", 0.0f, 90.0f, 45.0f, \
    INTERNAL_LINEAR) \
  X(SP_GLOTTAL_TONE, "Glottal Tone", "Hz", 200.0f, 3000.0f, 800.0f, \
    INTERNAL_LOG) \
  X(SP_SAM_BUZZ, "SAM Buzz Cutoff", "x", 2.0f, 64.0f, 16.0f, INTERNAL_LOG)

PLAITS_DECLARE_INTERNALS(Speech, PLAITS_SPEECH_INTERNALS)

}  // namespace plaits

#endif  // PLAITS_DSP_ENGINE_INTERNALS_SPEECH_H_
