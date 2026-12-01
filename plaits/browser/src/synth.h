// Browser port of Plaits: polyphonic synth around plaits::Voice.
//
// Each voice is a full Plaits voice (all 24 engines) driven at the module's
// native 48 kHz / 12-sample block rate. Around it sit the parts the hardware
// left to the patch: three envelopes, two LFOs, a mod matrix, MIDI/MPE
// expression and voice allocation. Output is resampled to the host rate.

#ifndef PLAITS_BROWSER_SYNTH_H_
#define PLAITS_BROWSER_SYNTH_H_

#include <stdint.h>

#include <memory>
#include <vector>

#include "plaits/browser/src/params.h"
#include "plaits/browser/src/plaits_api.h"
#include "plaits/browser/src/resampler.h"
#include "plaits/dsp/voice.h"

namespace plaits_browser {

const int kMaxVoices = 16;
const int kNumMidiChannels = 16;
const float kInternalSampleRate = 48000.0f;
const size_t kBlock = plaits::kBlockSize;
const float kBlockMs = 1000.0f * kBlock / kInternalSampleRate;

class Envelope {
 public:
  enum Stage { IDLE, ATTACK, DECAY, SUSTAIN, RELEASE };

  void Reset() { stage_ = IDLE; value_ = 0.0f; }
  void Trigger();
  void Release();
  // times in ms, already scaled by the global Mod Time.
  void Process(float attack, float decay, float sustain, float release,
               float attack_slope, float decay_slope, float release_slope,
               int loop);
  float value() const { return value_; }
  bool idle() const { return stage_ == IDLE; }

 private:
  void Enter(Stage stage);
  Stage stage_ = IDLE;
  float value_ = 0.0f;
  float start_ = 0.0f;
  float elapsed_ = 0.0f;
  bool gate_ = false;
};

struct LfoState {
  float phase = 0.0f;
  float held = 0.0f;
  float previous_held = 0.0f;
  float age_ms = 0.0f;  // time since note start, for fade-in
};

struct SynthVoice {
  plaits::Voice plaits;
  char buffer[16384];

  bool active = false;
  bool gate = false;
  int32_t note_id = -1;
  int16_t port = 0;
  int16_t channel = 0;
  int16_t key = 60;
  float velocity = 1.0f;
  uint64_t start_order = 0;

  float note = 60.0f;         // smoothed (glide)
  float target_note = 60.0f;
  float bend = 0.0f;          // semitones, own (MPE member channel / CLAP tuning)
  float pressure = 0.0f;
  float slide = 0.0f;
  float random = 0.0f;
  float offsets[NUM_GLOBAL_PARAMS] = {};

  Envelope env[kNumEnvelopes];
  LfoState lfo[kNumLfos];

  int retrigger_blocks = 0;   // hold Plaits' trigger low to re-strike
  float gain = 0.0f;          // last applied output gain, for ramping
  float follower = 0.0f;
  int quiet_blocks = 0;
  uint32_t released_blocks = 0;
};

class Synth {
 public:
  explicit Synth(double host_sample_rate);

  void SetParam(uint32_t id, double value);
  double GetParam(uint32_t id) const;
  void ResetParams();

  void Process(uint32_t frames, float* left, float* right,
               const pl_event* events, uint32_t event_count);
  uint32_t active_voice_count() const;

 private:
  float P(uint32_t id) const { return static_cast<float>(values_[ParamIndex(id)]); }

  void HandleEvent(const pl_event& e);
  void HandleMidi1(uint32_t packed, int16_t port);
  void NoteOn(int32_t note_id, int16_t port, int16_t channel, int16_t key,
              float velocity);
  void NoteOff(int32_t note_id, int16_t port, int16_t channel, int16_t key);
  void AllNotesOff();
  void StartVoice(SynthVoice& v, int32_t note_id, int16_t port,
                  int16_t channel, int16_t key, float velocity, bool retrigger);
  bool Matches(const SynthVoice& v, int32_t note_id, int16_t port,
               int16_t channel, int16_t key) const;
  void ChannelBend(int channel, float semitones);
  void ChannelPressure(int channel, int key, float value);
  void ChannelSlide(int channel, float value);

  void RenderBlock(float* out);
  void RenderVoice(SynthVoice& v, float* out);
  float LfoValue(int index, LfoState& state, bool advance);
  float LfoFrequency(int index) const;
  float Random();

  std::vector<double> values_;
  std::vector<std::unique_ptr<SynthVoice>> voices_;
  uint64_t start_counter_ = 0;
  uint32_t rng_ = 0x12345678u;

  // Mono / legato note stack: (key, channel, note_id, velocity).
  struct HeldNote { int16_t key, channel, port; int32_t note_id; float velocity; };
  std::vector<HeldNote> held_;

  float master_bend_ = 0.0f;
  float master_pressure_ = 0.0f;
  float master_slide_ = 0.0f;
  float mod_wheel_ = 0.0f;
  float channel_bend_[kNumMidiChannels] = {};
  float channel_pressure_[kNumMidiChannels] = {};
  float channel_slide_[kNumMidiChannels] = {};

  LfoState global_lfo_[kNumLfos];

  Resampler resampler_;
  float block_[kBlock];
};

}  // namespace plaits_browser

#endif  // PLAITS_BROWSER_SYNTH_H_
