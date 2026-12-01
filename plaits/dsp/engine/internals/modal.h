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
// Internals of engine 20. See plaits/dsp/engine/internals.h.

#ifndef PLAITS_DSP_ENGINE_INTERNALS_MODAL_H_
#define PLAITS_DSP_ENGINE_INTERNALS_MODAL_H_

#include "plaits/dsp/engine/internals.h"

namespace plaits {

// physical_modelling/modal_voice.cc (exciter), physical_modelling/resonator.cc
// (modes) and engine/modal_engine.cc (Structure Slew).
#define PLAITS_MODAL_INTERNALS(X) \
  X(MD_POSITION, "Strike Position", "", 0.0f, 0.5f, 0.015f, INTERNAL_LINEAR) \
  X(MD_Q_BASE, "Decay Base", "", 50.0f, 5000.0f, 500.0f, INTERNAL_LOG) \
  X(MD_STIFFNESS_DECAY, "Stiffness Decay", "", 0.85f, 1.0f, 0.98f, INTERNAL_LINEAR) \
  X(MD_HIGH_MODE_SUSTAIN, "High Mode Sustain", "", 0.01f, 1.0f, 0.15f, INTERNAL_LOG) \
  X(MD_MALLET_RANGE, "Mallet Range", "st", 24.0f, 96.0f, 60.0f, INTERNAL_LINEAR) \
  X(MD_MALLET_Q, "Mallet Q", "", 0.5f, 4.0f, 1.5f, INTERNAL_LOG) \
  X(MD_STRIKE_LEVEL, "Strike Level", "", 0.03f, 0.5f, 0.12f, INTERNAL_LOG) \
  X(MD_ANCHOR_PARTIAL, "Anchor Partial", "", 1.0f, 8.0f, 3.0f, INTERNAL_STEPPED) \
  X(MD_MODES, "Modes", "", 4.0f, 24.0f, 24.0f, INTERNAL_STEPPED) \
  X(MD_BOW_LEVEL, "Bow Level", "", 1.0f, 16.0f, 4.0f, INTERNAL_LOG) \
  X(MD_DECAY_SPAN, "Decay Span", "", 40.0f, 100.0f, 79.7f, INTERNAL_LINEAR) \
  X(MD_STRUCTURE_SLEW, "Structure Slew", "", 0.001f, 1.0f, 0.01f, INTERNAL_LOG)

PLAITS_DECLARE_INTERNALS(Modal, PLAITS_MODAL_INTERNALS)

}  // namespace plaits

#endif  // PLAITS_DSP_ENGINE_INTERNALS_MODAL_H_
