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
// Engine internals: constants of the firmware that the browser port exposes
// as per-voice parameters.
//
// Each engine lists its internals once, as an X-macro, in
// plaits/dsp/engine/internals/<engine>.h:
//
//   #define PLAITS_BASS_DRUM_INTERNALS(X) \
//     X(BD_PULSE_WIDTH, "Pulse Width", "ms", 0.2f, 5.0f, 1.0f, INTERNAL_LOG) \
//     ...
//   PLAITS_DECLARE_INTERNALS(BassDrum, PLAITS_BASS_DRUM_INTERNALS)
//
// which declares the enum BD_PULSE_WIDTH..., a constant BD_PULSE_WIDTH_DEFAULT
// per entry, and the table kBassDrumInternals[] (kBassDrumNumInternals long).
// The default must be the firmware's value, in the given unit.
//
// Code reads an internal with PLAITS_INTERNAL(pointer, BD_PULSE_WIDTH), where
// pointer is the engine's EngineParameters::internal (or a copy handed to a
// helper class). Without PLAITS_PORTABLE that expands to the default, so the
// firmware build compiles exactly the original constants; with it, it reads
// the per-voice value, falling back to the default when pointer is null.

#ifndef PLAITS_DSP_ENGINE_INTERNALS_H_
#define PLAITS_DSP_ENGINE_INTERNALS_H_

namespace plaits {

const int kMaxInternals = 12;

enum InternalFlags {
  INTERNAL_LINEAR = 0,
  INTERNAL_STEPPED = 1,  // integer values
  INTERNAL_LOG = 4,      // exponential knob and modulation scale (min > 0)
};

struct InternalInfo {
  const char* name;
  const char* unit;
  float min_value;
  float max_value;
  float default_value;
  int flags;
};

#define PLAITS_INTERNAL_X_ENUM(id, name, unit, min, max, def, flags) id,
#define PLAITS_INTERNAL_X_DEFAULT(id, name, unit, min, max, def, flags) \
  const float id##_DEFAULT = def;
#define PLAITS_INTERNAL_X_INFO(id, name, unit, min, max, def, flags) \
  { name, unit, min, max, def, flags },

#define PLAITS_DECLARE_INTERNALS(Engine, LIST) \
  enum Engine##Internal { LIST(PLAITS_INTERNAL_X_ENUM) Engine##_NUM_INTERNALS }; \
  LIST(PLAITS_INTERNAL_X_DEFAULT) \
  const InternalInfo k##Engine##Internals[] = { \
    LIST(PLAITS_INTERNAL_X_INFO) { 0, 0, 0.0f, 0.0f, 0.0f, 0 } }; \
  const int k##Engine##NumInternals = Engine##_NUM_INTERNALS; \
  static_assert(Engine##_NUM_INTERNALS <= kMaxInternals, \
                #Engine " exposes too many internals");

#ifdef PLAITS_PORTABLE

#define PLAITS_INTERNAL(pointer, id) ((pointer) ? (pointer)[id] : id##_DEFAULT)

// For helper classes owned by one engine: a pointer member plus setter, and
// the call the engine makes before rendering with them.
#define PLAITS_INTERNAL_MEMBER \
 public: \
  void set_internal(const float* internal) { internal_ = internal; } \
 private: \
  const float* internal_ = 0;
#define PLAITS_SET_INTERNAL(object, internal) (object).set_internal(internal)

#else

#define PLAITS_INTERNAL(pointer, id) (id##_DEFAULT)
#define PLAITS_INTERNAL_MEMBER
#define PLAITS_SET_INTERNAL(object, internal) ((void)0)

#endif  // PLAITS_PORTABLE

}  // namespace plaits

#endif  // PLAITS_DSP_ENGINE_INTERNALS_H_
