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
// Internals of engine 0. See plaits/dsp/engine/internals.h.

#ifndef PLAITS_DSP_ENGINE_INTERNALS_VIRTUAL_ANALOG_VCF_H_
#define PLAITS_DSP_ENGINE_INTERNALS_VIRTUAL_ANALOG_VCF_H_

#include "plaits/dsp/engine/internals.h"

namespace plaits {

// OUT: 4-pole/2-pole lowpass, AUX: 2-pole highpass, both in
// engine2/virtual_analog_vcf_engine.cc.
#define PLAITS_VIRTUAL_ANALOG_VCF_INTERNALS(X) \
  X(VCF_CUTOFF_SPAN, "Cutoff Span", "st", 24.0f, 150.0f, 120.0f, INTERNAL_LINEAR) \
  X(VCF_MAX_Q, "Max Resonance", "", 4.0f, 200.0f, 48.0f, INTERNAL_LOG) \
  X(VCF_DRIVE, "Drive", "x", 0.25f, 4.0f, 1.0f, INTERNAL_LOG) \
  X(VCF_SUB_RATIO, "Sub Ratio", "x", 0.25f, 1.0f, 0.501f, INTERNAL_LOG) \
  X(VCF_MAX_CUTOFF, "Max Cutoff", "Hz", 1000.0f, 18000.0f, 12000.0f, INTERNAL_LOG) \
  X(VCF_DEAD_ZONE, "Res Dead Zone", "", 0.0f, 0.3f, 0.125f, INTERNAL_LINEAR) \
  X(VCF_STAGE2_Q, "Stage 2 Q", "", 0.0f, 0.2f, 0.025f, INTERNAL_LINEAR) \
  X(VCF_SUB_ONSET, "Sub Onset", "", 0.0f, 0.45f, 0.3f, INTERNAL_LINEAR) \
  X(VCF_MAX_PW, "Max Pulse Width", "", 0.5f, 0.995f, 0.98f, INTERNAL_LINEAR) \
  X(VCF_FOUR_POLE, "4-Pole Range", "", 0.0f, 1.0f, 0.4f, INTERNAL_LINEAR)

PLAITS_DECLARE_INTERNALS(VirtualAnalogVcf, PLAITS_VIRTUAL_ANALOG_VCF_INTERNALS)

}  // namespace plaits

#endif  // PLAITS_DSP_ENGINE_INTERNALS_VIRTUAL_ANALOG_VCF_H_
