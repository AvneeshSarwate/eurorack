// Browser port of Plaits: polyphonic synth around plaits::Voice.

#include "plaits/browser/src/synth.h"

#include "plaits/dsp/engine/internals/all.h"

#include <math.h>

#include <algorithm>

#include "stmlib/utils/buffer_allocator.h"

namespace plaits_browser {

namespace {

// Engines with their own amplitude envelope (Plaits skips its low-pass gate
// for them): the six-op FM banks, inharmonic string, modal and the drums.
bool SelfEnveloped(int engine) {
  return (engine >= 2 && engine <= 4) || engine >= 19;
}

float Clamp(float x, float lo, float hi) {
  return x < lo ? lo : (x > hi ? hi : x);
}

// Segment shape. slope > 0 bends toward an exponential (fast start), slope < 0
// toward a slow start, 0 is linear.
float Curve(float u, float slope) {
  u = Clamp(u, 0.0f, 1.0f);
  return slope >= 0.0f ? 1.0f - powf(1.0f - u, 1.0f + 3.0f * slope)
                       : powf(u, 1.0f - 3.0f * slope);
}

// Synced LFO divisions, in beats.
const float kLfoDivisionBeats[kNumLfoDivisions] = {
    0.125f, 1.0f / 6.0f, 0.25f, 1.0f / 3.0f, 0.5f, 2.0f / 3.0f,
    1.0f, 2.0f, 4.0f, 8.0f, 16.0f};

float SoftClip(float x) {
  if (x < -3.0f) return -1.0f;
  if (x > 3.0f) return 1.0f;
  return x * (27.0f + x * x) / (27.0f + 9.0f * x * x);
}

}  // namespace

// ---------------------------------------------------------------- Envelope

void Envelope::Trigger() {
  gate_ = true;
  Enter(ATTACK);
}

void Envelope::Release() {
  gate_ = false;
}

void Envelope::Enter(Stage stage) {
  stage_ = stage;
  start_ = value_;
  elapsed_ = 0.0f;
}

void Envelope::Process(float attack, float decay, float sustain, float release,
                       float attack_slope, float decay_slope,
                       float release_slope, int loop) {
  // Hold-sustain and loop modes release on note off; trigger mode runs to the
  // end regardless of the gate.
  if (!gate_ && loop != 1 && stage_ != IDLE && stage_ != RELEASE) {
    Enter(RELEASE);
  }
  elapsed_ += kBlockMs;
  switch (stage_) {
    case IDLE:
      value_ = 0.0f;
      break;
    case ATTACK:
      value_ = start_ + (1.0f - start_) * Curve(elapsed_ / std::max(attack, 0.01f), attack_slope);
      if (elapsed_ >= attack) {
        value_ = 1.0f;
        Enter(DECAY);
      }
      break;
    case DECAY:
      value_ = start_ + (sustain - start_) * Curve(elapsed_ / std::max(decay, 0.01f), decay_slope);
      if (elapsed_ >= decay) {
        value_ = sustain;
        if (loop == 2 && gate_) {
          Enter(ATTACK);
        } else if (loop == 1) {
          Enter(RELEASE);
        } else {
          Enter(SUSTAIN);
        }
      }
      break;
    case SUSTAIN:
      value_ = sustain;
      break;
    case RELEASE:
      value_ = start_ * (1.0f - Curve(elapsed_ / std::max(release, 0.01f), release_slope));
      if (elapsed_ >= release) {
        value_ = 0.0f;
        stage_ = IDLE;
      }
      break;
  }
}

// ---------------------------------------------------------------- Synth

Synth::Synth(double host_sample_rate) {
  values_.resize(NumParams());
  ResetParams();
  for (int i = 0; i < kMaxVoices; ++i) {
    voices_.emplace_back(new SynthVoice());
    SynthVoice& v = *voices_.back();
    stmlib::BufferAllocator allocator(v.buffer, sizeof(v.buffer));
    v.plaits.Init(&allocator);
  }
  resampler_.Init(kInternalSampleRate, host_sample_rate);
}

void Synth::ResetParams() {
  for (uint32_t i = 0; i < NumParams(); ++i) {
    values_[i] = ParamAt(i).default_value;
  }
}

void Synth::SetParam(uint32_t id, double value) {
  const int index = ParamIndex(id);
  if (index < 0 || !isfinite(value)) return;
  const ParamInfo& info = ParamAt(index);
  if (info.flags & PARAM_STEPPED) value = round(value);
  value = std::min(std::max(value, info.min_value), info.max_value);
  const double previous = values_[index];
  values_[index] = value;
  if (id == P_VOICE_MODE && previous != value) AllNotesOff();
}

double Synth::GetParam(uint32_t id) const {
  const int index = ParamIndex(id);
  return index < 0 ? 0.0 : values_[index];
}

uint32_t Synth::active_voice_count() const {
  uint32_t n = 0;
  for (const auto& v : voices_) n += v->active ? 1 : 0;
  return n;
}

float Synth::Random() {
  rng_ ^= rng_ << 13;
  rng_ ^= rng_ >> 17;
  rng_ ^= rng_ << 5;
  return static_cast<float>(rng_) / 4294967296.0f;
}

// ---------------------------------------------------------------- Events

bool Synth::Matches(const SynthVoice& v, int32_t note_id, int16_t port,
                    int16_t channel, int16_t key) const {
  if (!v.active) return false;
  if (note_id >= 0) return v.note_id == note_id;
  return (key < 0 || v.key == key) && (channel < 0 || v.channel == channel) &&
         (port < 0 || v.port == port);
}

void Synth::HandleEvent(const pl_event& e) {
  switch (e.type) {
    case PL_EVENT_NOTE_ON:
      NoteOn(e.note_id, e.port, e.channel, e.key, static_cast<float>(e.value));
      break;
    case PL_EVENT_NOTE_OFF:
      NoteOff(e.note_id, e.port, e.channel, e.key);
      break;
    case PL_EVENT_NOTE_EXPRESSION:
      for (auto& v : voices_) {
        if (!Matches(*v, e.note_id, e.port, e.channel, e.key)) continue;
        if (e.expression_id == 2) v->bend = static_cast<float>(e.value);
        else if (e.expression_id == 5) v->slide = Clamp(e.value, 0, 1);
        else if (e.expression_id == 6) v->pressure = Clamp(e.value, 0, 1);
      }
      break;
    case PL_EVENT_PARAM_VALUE:
      SetParam(e.param_id, e.value);
      break;
    case PL_EVENT_PARAM_MOD: {
      const int index = ParamIndex(e.param_id);
      if (index < 0 || e.param_id >= NUM_GLOBAL_PARAMS ||
          !(ParamAt(index).flags & PARAM_PER_NOTE)) break;
      for (auto& v : voices_) {
        if (Matches(*v, e.note_id, e.port, e.channel, e.key)) {
          v->offsets[e.param_id] = static_cast<float>(e.value);
        }
      }
      break;
    }
    case PL_EVENT_ALL_NOTES_OFF:
      AllNotesOff();
      break;
    case PL_EVENT_MIDI1:
      HandleMidi1(e.param_id, e.port);
      break;
    case PL_EVENT_RESET_PARAMS:
      ResetParams();
      break;
  }
}

void Synth::HandleMidi1(uint32_t packed, int16_t port) {
  const int status = packed & 0xff;
  const int d1 = (packed >> 8) & 0x7f;
  const int d2 = (packed >> 16) & 0x7f;
  const int channel = status & 0x0f;
  switch (status & 0xf0) {
    case 0x90:
      if (d2) {
        NoteOn(-1, port, channel, d1, d2 / 127.0f);
        break;
      }
      // Fall through: note on with velocity 0 is a note off.
    case 0x80:
      NoteOff(-1, port, channel, d1);
      break;
    case 0xa0:
      ChannelPressure(channel, d1, d2 / 127.0f);
      break;
    case 0xd0:
      ChannelPressure(channel, -1, d1 / 127.0f);
      break;
    case 0xe0: {
      const float normalized = (((d2 << 7) | d1) - 8192) / 8192.0f;
      ChannelBend(channel, normalized * P(P_BEND_RANGE));
      break;
    }
    case 0xb0:
      if (d1 == 74) ChannelSlide(channel, d2 / 127.0f);
      else if (d1 == 1) mod_wheel_ = d2 / 127.0f;
      else if (d1 == 120 || d1 == 123) AllNotesOff();
      break;
  }
}

// In MPE mode channel 1 (index 0) is the zone's master channel and its
// messages reach every voice; other channels address the voices on them.
// In standard mode every channel message reaches every voice.
void Synth::ChannelBend(int channel, float semitones) {
  if (P(P_MIDI_MODE) > 0.5f || channel == 0) {
    master_bend_ = semitones;
    return;
  }
  channel_bend_[channel] = semitones;
  for (auto& v : voices_) {
    if (v->active && v->channel == channel) v->bend = semitones;
  }
}

void Synth::ChannelPressure(int channel, int key, float value) {
  if (key >= 0) {  // polyphonic aftertouch
    for (auto& v : voices_) {
      if (v->active && v->gate && v->key == key && v->channel == channel) {
        v->pressure = value;
      }
    }
    return;
  }
  if (P(P_MIDI_MODE) > 0.5f || channel == 0) {
    master_pressure_ = value;
    return;
  }
  channel_pressure_[channel] = value;
  for (auto& v : voices_) {
    if (v->active && v->channel == channel) v->pressure = value;
  }
}

void Synth::ChannelSlide(int channel, float value) {
  if (P(P_MIDI_MODE) > 0.5f || channel == 0) {
    master_slide_ = value;
    return;
  }
  channel_slide_[channel] = value;
  for (auto& v : voices_) {
    if (v->active && v->channel == channel) v->slide = value;
  }
}

void Synth::StartVoice(SynthVoice& v, int32_t note_id, int16_t port,
                       int16_t channel, int16_t key, float velocity,
                       bool retrigger) {
  const bool was_sounding = v.active;
  v.active = true;
  v.gate = true;
  v.note_id = note_id;
  v.port = port;
  v.channel = channel;
  v.key = key;
  v.velocity = Clamp(velocity, 0.0f, 1.0f);
  v.start_order = ++start_counter_;
  v.target_note = key;
  if (!was_sounding || P(P_VOICE_MODE) < 0.5f || P(P_GLIDE) <= 0.0f) {
    v.note = key;
  }
  if (retrigger) {
    const bool mpe = P(P_MIDI_MODE) < 0.5f;
    const int ch = channel & 0x0f;
    v.bend = mpe && ch ? channel_bend_[ch] : 0.0f;
    v.pressure = mpe && ch ? channel_pressure_[ch] : 0.0f;
    v.slide = mpe && ch ? channel_slide_[ch] : 0.0f;
    v.random = 2.0f * Random() - 1.0f;
    std::fill(v.offsets, v.offsets + NUM_GLOBAL_PARAMS, 0.0f);
    for (int e = 0; e < kNumEnvelopes; ++e) v.env[e].Trigger();
    for (int l = 0; l < kNumLfos; ++l) {
      LfoState& s = v.lfo[l];
      s.age_ms = 0.0f;
      if (P(LfoParam(l, LFO_RETRIGGER)) > 0.5f) {
        s.phase = 0.0f;
        s.previous_held = s.held = 2.0f * Random() - 1.0f;
      }
    }
    // Plaits strikes on a rising trigger edge; a voice that is still
    // sounding needs one block with the trigger low first.
    v.retrigger_blocks = was_sounding ? 1 : 0;
    v.quiet_blocks = 0;
    v.released_blocks = 0;
  }
}

void Synth::NoteOn(int32_t note_id, int16_t port, int16_t channel, int16_t key,
                   float velocity) {
  if (key < 0 || key > 127) return;
  const int mode = static_cast<int>(P(P_VOICE_MODE));
  if (mode != 0) {
    SynthVoice& v = *voices_[0];
    const bool legato = mode == 2 && v.active && v.gate && !held_.empty();
    held_.push_back({key, channel, port, note_id, velocity});
    StartVoice(v, note_id, port, channel, key, velocity, !legato);
    return;
  }
  const int limit = static_cast<int>(P(P_VOICES));
  SynthVoice* chosen = nullptr;
  for (int i = 0; i < limit && !chosen; ++i) {
    if (!voices_[i]->active) chosen = voices_[i].get();
  }
  if (!chosen) {
    // Steal the oldest released voice, else the oldest voice.
    for (int pass = 0; pass < 2 && !chosen; ++pass) {
      for (int i = 0; i < limit; ++i) {
        SynthVoice* v = voices_[i].get();
        if (pass == 0 && v->gate) continue;
        if (!chosen || v->start_order < chosen->start_order) chosen = v;
      }
    }
  }
  StartVoice(*chosen, note_id, port, channel, key, velocity, true);
}

void Synth::NoteOff(int32_t note_id, int16_t port, int16_t channel,
                    int16_t key) {
  const int mode = static_cast<int>(P(P_VOICE_MODE));
  if (mode != 0) {
    held_.erase(std::remove_if(held_.begin(), held_.end(),
        [&](const HeldNote& n) {
          return note_id >= 0 ? n.note_id == note_id
                              : n.key == key && n.channel == channel;
        }), held_.end());
    SynthVoice& v = *voices_[0];
    if (!held_.empty()) {
      const HeldNote& n = held_.back();
      if (v.key != n.key) {
        // Return to the previous held note without re-striking.
        v.key = n.key;
        v.note_id = n.note_id;
        v.channel = n.channel;
        v.target_note = n.key;
        if (P(P_GLIDE) <= 0.0f) v.note = n.key;
      }
      return;
    }
    if (v.active && v.gate) {
      v.gate = false;
      for (int e = 0; e < kNumEnvelopes; ++e) v.env[e].Release();
    }
    return;
  }
  for (auto& v : voices_) {
    if (v->gate && Matches(*v, note_id, port, channel, key)) {
      v->gate = false;
      for (int e = 0; e < kNumEnvelopes; ++e) v->env[e].Release();
    }
  }
}

void Synth::AllNotesOff() {
  held_.clear();
  for (auto& v : voices_) {
    if (v->gate) {
      v->gate = false;
      for (int e = 0; e < kNumEnvelopes; ++e) v->env[e].Release();
    }
  }
}

// ---------------------------------------------------------------- LFOs

float Synth::LfoFrequency(int index) const {
  const float time_scale = powf(8.0f, P(P_MOD_TIME));
  float hz;
  if (P(LfoParam(index, LFO_SYNC)) > 0.5f) {
    const int division = static_cast<int>(P(LfoParam(index, LFO_DIVISION)));
    hz = P(P_TEMPO) / 60.0f / kLfoDivisionBeats[division];
  } else {
    hz = P(LfoParam(index, LFO_RATE));
  }
  return hz / time_scale;
}

float Synth::LfoValue(int index, LfoState& s, bool advance) {
  const int shape = static_cast<int>(P(LfoParam(index, LFO_SHAPE)));
  const float skew = Clamp(P(LfoParam(index, LFO_SKEW)), 0.02f, 0.98f);
  float phase = s.phase + P(LfoParam(index, LFO_PHASE));
  phase -= floorf(phase);
  // Skew moves the waveform's midpoint (pulse width for square).
  const float warped = phase < skew ? 0.5f * phase / skew
                                    : 0.5f + 0.5f * (phase - skew) / (1.0f - skew);
  float y = 0.0f;
  switch (shape) {
    case 0: y = sinf(2.0f * static_cast<float>(M_PI) * warped); break;
    case 1: y = warped < 0.5f ? 4.0f * warped - 1.0f : 3.0f - 4.0f * warped; break;
    case 2: y = 1.0f - 2.0f * warped; break;
    case 3: y = phase < skew ? 1.0f : -1.0f; break;
    case 4: {
      // Sample and hold; Shape Amount above 0.5 glides between steps.
      const float glide = Clamp(2.0f * P(LfoParam(index, LFO_SKEW)) - 1.0f, 0.0f, 1.0f);
      const float t = glide > 0.0f ? Clamp(phase / glide, 0.0f, 1.0f) : 1.0f;
      const float smooth = 0.5f - 0.5f * cosf(static_cast<float>(M_PI) * t);
      y = s.previous_held + (s.held - s.previous_held) * smooth;
      break;
    }
  }
  if (advance) {
    s.phase += LfoFrequency(index) * kBlockMs / 1000.0f;
    if (s.phase >= 1.0f) {
      s.phase -= floorf(s.phase);
      s.previous_held = s.held;
      s.held = 2.0f * Random() - 1.0f;
    }
    s.age_ms += kBlockMs;
  }
  const float fade_ms = P(LfoParam(index, LFO_FADE_IN)) * powf(8.0f, P(P_MOD_TIME));
  const float fade = fade_ms > 0.0f ? Clamp(s.age_ms / fade_ms, 0.0f, 1.0f) : 1.0f;
  return y * P(LfoParam(index, LFO_AMOUNT)) * fade;
}

// ---------------------------------------------------------------- Render

void Synth::RenderVoice(SynthVoice& v, float* out) {
  const float time_scale = powf(8.0f, P(P_MOD_TIME));
  for (int e = 0; e < kNumEnvelopes; ++e) {
    v.env[e].Process(
        P(EnvParam(e, ENV_ATTACK)) * time_scale,
        P(EnvParam(e, ENV_DECAY)) * time_scale,
        P(EnvParam(e, ENV_SUSTAIN)),
        P(EnvParam(e, ENV_RELEASE)) * time_scale,
        P(EnvParam(e, ENV_ATTACK_SLOPE)),
        P(EnvParam(e, ENV_DECAY_SLOPE)),
        P(EnvParam(e, ENV_RELEASE_SLOPE)),
        static_cast<int>(P(EnvParam(e, ENV_LOOP))));
  }

  float src[NUM_SOURCES];
  src[SRC_AMP] = v.env[0].value();
  src[SRC_ENV2] = v.env[1].value();
  src[SRC_ENV3] = v.env[2].value();
  for (int l = 0; l < kNumLfos; ++l) {
    const bool retrigger = P(LfoParam(l, LFO_RETRIGGER)) > 0.5f;
    if (retrigger) {
      src[SRC_LFO1 + l] = LfoValue(l, v.lfo[l], true);
    } else {
      // Free-running: share the synth-wide phase, keep the per-note fade-in.
      LfoState shared = global_lfo_[l];
      shared.age_ms = v.lfo[l].age_ms;
      src[SRC_LFO1 + l] = LfoValue(l, shared, false);
      v.lfo[l].age_ms += kBlockMs;
    }
  }
  const float bend = v.bend + master_bend_;
  const float bend_range = P(P_BEND_RANGE);
  src[SRC_VELOCITY] = v.velocity;
  src[SRC_KEY] = Clamp((v.key - 60) / 48.0f, -1.0f, 1.0f);
  src[SRC_RANDOM] = v.random;
  src[SRC_BEND] = bend_range > 0.0f ? Clamp(bend / bend_range, -1.0f, 1.0f) : 0.0f;
  src[SRC_PRESSURE] = Clamp(v.pressure + master_pressure_, 0.0f, 1.0f);
  src[SRC_SLIDE] = Clamp(v.slide + master_slide_, 0.0f, 1.0f);
  src[SRC_MOD_WHEEL] = mod_wheel_;

  const float depth = P(P_MOD_AMOUNT);
  float mod[NUM_TARGETS] = {};
  float level_factor = 1.0f;
  for (uint32_t t = 0; t < NUM_TARGETS; ++t) {
    for (uint32_t s = 0; s < NUM_SOURCES; ++s) {
      const float amount = P(MatrixParam(t, s)) * depth;
      if (amount == 0.0f) continue;
      if (t == TGT_LEVEL) {
        // Multiplicative, like a VCA: full amount scales level by the source.
        const bool bipolar = s == SRC_LFO1 || s == SRC_LFO2 || s == SRC_KEY ||
                             s == SRC_RANDOM || s == SRC_BEND;
        level_factor *= bipolar ? 1.0f + amount * src[s]
                                : 1.0f + amount * (src[s] - 1.0f);
      } else {
        mod[t] += amount * src[s];
      }
    }
  }
  level_factor = Clamp(level_factor, 0.0f, 2.0f);

  const float* o = v.offsets;
  // Pitch and glide.
  if (static_cast<int>(P(P_VOICE_MODE)) != 0 && P(P_GLIDE) > 0.0f) {
    const float coefficient = 1.0f - expf(-kBlockMs / P(P_GLIDE));
    v.note += (v.target_note - v.note) * coefficient;
  } else {
    v.note = v.target_note;
  }
  const int engine = static_cast<int>(P(P_ENGINE));
  const int lpg_mode = static_cast<int>(P(P_LPG_MODE));
  const bool strike = P(P_NOTE_MODE) < 0.5f;

  plaits::Patch patch;
  patch.note = v.note + P(P_COARSE) + o[P_COARSE] + (P(P_FINE) + o[P_FINE]) / 100.0f +
               bend + 48.0f * mod[TGT_PITCH];
  patch.harmonics = Clamp(P(P_HARMONICS) + o[P_HARMONICS] + mod[TGT_HARMONICS], 0.0f, 1.0f);
  patch.timbre = Clamp(P(P_TIMBRE) + o[P_TIMBRE] + mod[TGT_TIMBRE], 0.0f, 1.0f);
  patch.morph = Clamp(P(P_MORPH) + o[P_MORPH] + mod[TGT_MORPH], 0.0f, 1.0f);
  patch.frequency_modulation_amount = 0.0f;
  patch.timbre_modulation_amount = 0.0f;
  patch.morph_modulation_amount = 0.0f;
  patch.engine = engine;
  patch.decay = Clamp(P(P_LPG_DECAY) + o[P_LPG_DECAY] + mod[TGT_LPG_DECAY], 0.0f, 1.0f);
  patch.lpg_colour = Clamp(P(P_LPG_COLOUR) + o[P_LPG_COLOUR] + mod[TGT_LPG_COLOUR], 0.0f, 1.0f);

  // Everything is computed here, so every jack counts as patched with zero
  // attenuation: Plaits' internal decay envelope then modulates nothing.
  const bool vactrol = lpg_mode == 0 && !SelfEnveloped(engine);
  plaits::Modulations m = {};
  m.trigger = strike && v.gate && v.retrigger_blocks == 0 ? 1.0f : 0.0f;
  m.level = v.env[0].value();
  m.frequency_patched = true;
  m.timbre_patched = true;
  m.morph_patched = true;
  m.trigger_patched = strike;
  m.level_patched = vactrol;
  m.accent_override = Clamp(P(P_ACCENT) + o[P_ACCENT] + mod[TGT_ACCENT], 0.0f, 1.0f);
  m.lpg_bypass_override = !vactrol;
  if (v.retrigger_blocks > 0) --v.retrigger_blocks;

  // Engine internals: the instance values, plus the matrix on whichever
  // internals this engine's slots point at, moved in normalized (or log) space.
  float internal[plaits::kMaxInternals];
  int internal_count = 0;
  const plaits::InternalInfo* info = plaits::EngineInternals(engine, &internal_count);
  for (int k = 0; k < internal_count; ++k) {
    internal[k] = P(InternalParam(engine, k));
  }
  for (int slot = 0; slot < kNumInternalSlots; ++slot) {
    const float amount = mod[TGT_INTERNAL_A + slot];
    const int k = static_cast<int>(P(InternalSlotParam(engine, slot)));
    if (amount == 0.0f || k < 0 || k >= internal_count) continue;
    const plaits::InternalInfo& i = info[k];
    if (i.flags & plaits::INTERNAL_LOG) {
      const float span = logf(i.max_value / i.min_value);
      const float u = Clamp(logf(internal[k] / i.min_value) / span + amount, 0.0f, 1.0f);
      internal[k] = i.min_value * expf(u * span);
    } else {
      const float span = i.max_value - i.min_value;
      const float u = Clamp((internal[k] - i.min_value) / span + amount, 0.0f, 1.0f);
      internal[k] = i.min_value + u * span;
    }
    if (i.flags & plaits::INTERNAL_STEPPED) internal[k] = roundf(internal[k]);
  }
  m.internal = internal;

  plaits::Voice::Frame frames[kBlock];
  v.plaits.Render(patch, m, frames, kBlock);

  // Out/Aux balance: -1 out only, 0 both equally, +1 aux only.
  const float balance = Clamp(P(P_OUT_AUX) + o[P_OUT_AUX] + mod[TGT_OUT_AUX], -1.0f, 1.0f);
  const float g_out = Clamp(1.0f - balance, 0.0f, 1.0f);
  const float g_aux = Clamp(1.0f + balance, 0.0f, 1.0f);
  const float norm = 1.0f / (g_out + g_aux);

  // Amplitude: Plaits' vactrol gate already follows the Amp envelope; "off"
  // leaves struck self-enveloped engines alone; otherwise a clean VCA.
  const bool engine_only = lpg_mode == 2 && SelfEnveloped(engine) && strike;
  const bool gate_ran = vactrol && !v.plaits.lpg_bypassed();
  const float vca = gate_ran || engine_only ? 1.0f : v.env[0].value();
  const float target_gain = 0.5f * vca * level_factor *
      Clamp(P(P_LEVEL) + o[P_LEVEL], 0.0f, 1.0f);

  float peak = 0.0f;
  const float gain_step = (target_gain - v.gain) / kBlock;
  for (size_t i = 0; i < kBlock; ++i) {
    v.gain += gain_step;
    const float s = (frames[i].out * g_out + frames[i].aux * g_aux) * norm * v.gain;
    out[i] += s;
    peak = std::max(peak, fabsf(s));
  }
  v.gain = target_gain;

  // Free the voice once released and silent.
  v.follower = std::max(peak, v.follower * 0.995f);
  if (!v.gate) {
    ++v.released_blocks;
    const bool envelope_done = !gate_ran && !engine_only && v.env[0].idle();
    v.quiet_blocks = v.follower < 1e-4f ? v.quiet_blocks + 1 : 0;
    // 100 quiet blocks = 25 ms; 240000 blocks = 60 s hard limit.
    if (envelope_done || v.quiet_blocks > 100 || v.released_blocks > 240000) {
      v.active = false;
      v.gain = 0.0f;
    }
  }
}

void Synth::RenderBlock(float* out) {
  std::fill(out, out + kBlock, 0.0f);
  for (int l = 0; l < kNumLfos; ++l) LfoValue(l, global_lfo_[l], true);
  for (auto& v : voices_) {
    if (v->active) RenderVoice(*v, out);
  }
  for (size_t i = 0; i < kBlock; ++i) out[i] = SoftClip(out[i]);
}

void Synth::Process(uint32_t frames, float* left, float* right,
                    const pl_event* events, uint32_t event_count) {
  uint32_t next_event = 0;
  for (uint32_t i = 0; i < frames; ++i) {
    while (next_event < event_count && events[next_event].frame <= i) {
      HandleEvent(events[next_event++]);
    }
    while (resampler_.NeedsInput()) {
      RenderBlock(block_);
      resampler_.Push(block_, kBlock);
    }
    const float y = resampler_.Pop();
    left[i] = y;
    if (right) right[i] = y;
  }
  while (next_event < event_count) HandleEvent(events[next_event++]);
}

}  // namespace plaits_browser
