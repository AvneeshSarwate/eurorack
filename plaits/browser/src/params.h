// Browser port of Plaits: parameter table.
//
// Every piece of synth state the host can set is a numbered parameter with a
// plain (unnormalized) value, CLAP style. A patch is just a map of id -> value,
// so the engine needs no preset parser and the UI can read the same table
// through pl_get_param_info().

#ifndef PLAITS_BROWSER_PARAMS_H_
#define PLAITS_BROWSER_PARAMS_H_

#include <stdint.h>

namespace plaits_browser {

enum ParamFlags : uint32_t {
  PARAM_STEPPED = 1u << 0,
  // Per-note offsets (paramMod events) are accepted for this parameter.
  PARAM_PER_NOTE = 1u << 1,
  // Exponential scale: knobs and matrix modulation move in log space.
  PARAM_LOG = 1u << 2,
};

enum GlobalParam : uint32_t {
  P_ENGINE = 0,
  P_HARMONICS = 1,
  P_TIMBRE = 2,
  P_MORPH = 3,
  P_COARSE = 4,
  P_FINE = 5,
  P_OUT_AUX = 6,
  P_LEVEL = 7,
  P_NOTE_MODE = 8,     // 0 strike, 1 drone
  P_LPG_MODE = 9,      // 0 vactrol, 1 clean VCA, 2 off (engine envelope)
  P_LPG_COLOUR = 10,
  P_LPG_DECAY = 11,
  P_ACCENT = 12,
  P_VOICE_MODE = 13,   // 0 poly, 1 mono, 2 legato
  P_VOICES = 14,
  P_GLIDE = 15,        // ms
  P_MOD_TIME = 16,     // -1..1, scales envelope and LFO times by 8^-x .. 8^x
  P_MOD_AMOUNT = 17,   // global matrix depth
  P_BEND_RANGE = 18,   // semitones
  P_TEMPO = 19,        // bpm, for synced LFOs
  P_MIDI_MODE = 20,    // 0 MPE, 1 standard
  NUM_GLOBAL_PARAMS = 21,
};

// Envelopes: 100 + 16 * index + field. Index 0 is Amp.
enum EnvField : uint32_t {
  ENV_ATTACK = 0,      // ms
  ENV_DECAY = 1,       // ms
  ENV_SUSTAIN = 2,
  ENV_RELEASE = 3,     // ms
  ENV_ATTACK_SLOPE = 4,
  ENV_DECAY_SLOPE = 5,
  ENV_RELEASE_SLOPE = 6,
  ENV_LOOP = 7,        // 0 hold sustain, 1 trigger (one shot), 2 loop
  NUM_ENV_FIELDS = 8,
};
const uint32_t kEnvBase = 100;
const uint32_t kEnvStride = 16;
const int kNumEnvelopes = 3;

// LFOs: 200 + 16 * index + field.
enum LfoField : uint32_t {
  LFO_SHAPE = 0,       // 0 sine, 1 triangle, 2 saw, 3 square, 4 random
  LFO_RATE = 1,        // Hz
  LFO_SYNC = 2,
  LFO_AMOUNT = 3,
  LFO_SKEW = 4,
  LFO_PHASE = 5,
  LFO_FADE_IN = 6,     // ms
  LFO_RETRIGGER = 7,
  LFO_DIVISION = 8,    // index into kLfoDivisions, used when synced
  NUM_LFO_FIELDS = 9,
};
const uint32_t kLfoBase = 200;
const uint32_t kLfoStride = 16;
const int kNumLfos = 2;
const int kNumLfoDivisions = 11;

// Mod matrix: 1000 + 16 * target + source, amount in -1..1.
enum ModSource : uint32_t {
  SRC_AMP = 0,
  SRC_ENV2 = 1,
  SRC_ENV3 = 2,
  SRC_LFO1 = 3,
  SRC_LFO2 = 4,
  SRC_VELOCITY = 5,
  SRC_KEY = 6,
  SRC_RANDOM = 7,
  SRC_BEND = 8,
  SRC_PRESSURE = 9,
  SRC_SLIDE = 10,
  SRC_MOD_WHEEL = 11,
  NUM_SOURCES = 12,
};
enum ModTarget : uint32_t {
  TGT_PITCH = 0,       // +-48 semitones at full amount
  TGT_HARMONICS = 1,
  TGT_TIMBRE = 2,
  TGT_MORPH = 3,
  TGT_LEVEL = 4,       // multiplicative
  TGT_OUT_AUX = 5,
  TGT_ACCENT = 6,
  TGT_LPG_COLOUR = 7,
  TGT_LPG_DECAY = 8,
  // Engine internals, through the four per-engine slots (see below).
  TGT_INTERNAL_A = 9,
  TGT_INTERNAL_B = 10,
  TGT_INTERNAL_C = 11,
  TGT_INTERNAL_D = 12,
  NUM_TARGETS = 13,
};
const int kNumInternalSlots = 4;
const uint32_t kMatrixBase = 1000;
const uint32_t kMatrixStride = 16;

// Engine internals: 2000 + 16 * engine + k. k < 12 is internal k of that
// engine (plaits/dsp/engine/internals/), in its own unit, defaulting to the
// firmware constant. k = 12..15 picks which internal the matrix targets
// Internal A..D move while that engine is selected (-1: none). Full matrix
// amount sweeps the internal's whole range.
const uint32_t kInternalBase = 2000;
const uint32_t kInternalStride = 16;
const uint32_t kInternalSlotField = 12;
const int kNumEngines = 24;

inline uint32_t InternalParam(int engine, int k) {
  return kInternalBase + kInternalStride * engine + k;
}
inline uint32_t InternalSlotParam(int engine, int slot) {
  return InternalParam(engine, kInternalSlotField + slot);
}

inline uint32_t EnvParam(int env, uint32_t field) {
  return kEnvBase + kEnvStride * env + field;
}
inline uint32_t LfoParam(int lfo, uint32_t field) {
  return kLfoBase + kLfoStride * lfo + field;
}
inline uint32_t MatrixParam(uint32_t target, uint32_t source) {
  return kMatrixBase + kMatrixStride * target + source;
}

struct ParamInfo {
  uint32_t id;
  uint32_t flags;
  double min_value;
  double max_value;
  double default_value;
  const char* name;
};

// All parameters, ordered for display.
uint32_t NumParams();
const ParamInfo& ParamAt(uint32_t index);

// Dense storage index for a parameter id, or -1.
int ParamIndex(uint32_t id);

}  // namespace plaits_browser

#endif  // PLAITS_BROWSER_PARAMS_H_
