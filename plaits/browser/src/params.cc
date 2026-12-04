// Browser port of Plaits: parameter table.

#include "plaits/browser/src/params.h"

#include "plaits/dsp/engine/internals/all.h"

#include <string>
#include <vector>

namespace plaits_browser {

namespace {

struct Table {
  std::vector<ParamInfo> params;
  std::vector<std::string> names;
  std::vector<int> index_of;  // id -> dense index

  void Add(uint32_t id, const std::string& name, double min, double max,
           double def, uint32_t flags = 0) {
    names.push_back(name);
    params.push_back({id, flags, min, max, def, nullptr});
  }

  Table() {
    const uint32_t S = PARAM_STEPPED, N = PARAM_PER_NOTE;
    Add(P_ENGINE, "Engine", 0, 23, 8, S);
    Add(P_HARMONICS, "Harmonics", 0, 1, 0.5, N);
    Add(P_TIMBRE, "Timbre", 0, 1, 0.5, N);
    Add(P_MORPH, "Morph", 0, 1, 0.5, N);
    Add(P_COARSE, "Coarse", -48, 48, 0, S | N);
    Add(P_FINE, "Fine", -100, 100, 0, N);
    Add(P_OUT_AUX, "Out/Aux", -1, 1, 0, N);
    Add(P_LEVEL, "Level", 0, 1, 0.8, N);
    Add(P_NOTE_MODE, "Note Mode", 0, 1, 0, S);
    Add(P_LPG_MODE, "LPG Mode", 0, 2, 0, S);
    Add(P_LPG_COLOUR, "LPG Colour", 0, 1, 0.5, N);
    Add(P_LPG_DECAY, "LPG Decay", 0, 1, 0.5, N);
    Add(P_ACCENT, "Accent", 0, 1, 0, N);
    Add(P_VOICE_MODE, "Voice Mode", 0, 2, 0, S);
    Add(P_VOICES, "Voices", 1, 16, 8, S);
    Add(P_GLIDE, "Glide", 0, 2000, 0);
    Add(P_MOD_TIME, "Mod Time", -1, 1, 0);
    Add(P_MOD_AMOUNT, "Mod Amount", 0, 1, 1);
    Add(P_BEND_RANGE, "Bend Range", 0, 96, 48, S);
    Add(P_TEMPO, "Tempo", 20, 300, 120);
    Add(P_MIDI_MODE, "MIDI Mode", 0, 1, 0, S);

    const char* env_names[kNumEnvelopes] = {"Amp", "Env 2", "Env 3"};
    // Amp defaults to a plain organ-style gate; Env 2 to a short percussive
    // one-shot, handy for pitch and timbre sweeps.
    const double env_defaults[kNumEnvelopes][NUM_ENV_FIELDS] = {
        {2, 300, 1, 200, 0, 0.6, 0.6, 0},
        {0, 90, 0, 60, 0, 0.6, 0.6, 1},
        {5, 600, 0.3, 400, 0, 0.6, 0.6, 0},
    };
    for (int e = 0; e < kNumEnvelopes; ++e) {
      std::string n = env_names[e];
      const double* d = env_defaults[e];
      Add(EnvParam(e, ENV_ATTACK), n + " Attack", 0, 10000, d[0]);
      Add(EnvParam(e, ENV_DECAY), n + " Decay", 1, 20000, d[1]);
      Add(EnvParam(e, ENV_SUSTAIN), n + " Sustain", 0, 1, d[2]);
      Add(EnvParam(e, ENV_RELEASE), n + " Release", 1, 20000, d[3]);
      Add(EnvParam(e, ENV_ATTACK_SLOPE), n + " Attack Slope", -1, 1, d[4]);
      Add(EnvParam(e, ENV_DECAY_SLOPE), n + " Decay Slope", -1, 1, d[5]);
      Add(EnvParam(e, ENV_RELEASE_SLOPE), n + " Release Slope", -1, 1, d[6]);
      Add(EnvParam(e, ENV_LOOP), n + " Loop", 0, 2, d[7], S);
    }

    for (int l = 0; l < kNumLfos; ++l) {
      std::string n = "LFO " + std::to_string(l + 1);
      Add(LfoParam(l, LFO_SHAPE), n + " Shape", 0, 4, l == 0 ? 0 : 4, S);
      Add(LfoParam(l, LFO_RATE), n + " Rate", 0.01, 40, l == 0 ? 2.2 : 7);
      Add(LfoParam(l, LFO_SYNC), n + " Sync", 0, 1, 0, S);
      Add(LfoParam(l, LFO_AMOUNT), n + " Amount", 0, 1, 1);
      Add(LfoParam(l, LFO_SKEW), n + " Shape Amount", 0, 1, 0.5);
      Add(LfoParam(l, LFO_PHASE), n + " Phase", 0, 1, 0);
      Add(LfoParam(l, LFO_FADE_IN), n + " Fade In", 0, 5000, 0);
      Add(LfoParam(l, LFO_RETRIGGER), n + " Retrigger", 0, 1, 1, S);
      Add(LfoParam(l, LFO_DIVISION), n + " Division", 0, kNumLfoDivisions - 1,
          6, S);
    }

    const char* source_names[NUM_SOURCES] = {
        "Amp", "Env 2", "Env 3", "LFO 1", "LFO 2", "Velocity",
        "Key", "Random", "Bend", "Pressure", "Slide", "Mod Wheel"};
    const char* target_names[NUM_TARGETS] = {
        "Pitch", "Harmonics", "Timbre", "Morph", "Level",
        "Out/Aux", "Accent", "LPG Colour", "LPG Decay",
        "Internal A", "Internal B", "Internal C", "Internal D"};
    for (uint32_t t = 0; t < NUM_TARGETS; ++t) {
      for (uint32_t s = 0; s < NUM_SOURCES; ++s) {
        // Velocity drives accent and level by default, so every engine
        // responds to playing dynamics out of the box (as velocity patched
        // into the hardware's LEVEL input drives both). Level at 0.75 keeps
        // the softest notes at a quarter of full level, about -12 dB.
        double def = 0.0;
        if (s == SRC_VELOCITY && t == TGT_ACCENT) def = 1.0;
        if (s == SRC_VELOCITY && t == TGT_LEVEL) def = 0.75;
        Add(MatrixParam(t, s),
            std::string(source_names[s]) + " > " + target_names[t], -1, 1, def);
      }
    }

    // Internals are named "<name> (<unit>)"; the engine is implied by the id.
    for (int e = 0; e < kNumEngines; ++e) {
      int count = 0;
      const plaits::InternalInfo* info = plaits::EngineInternals(e, &count);
      for (int k = 0; k < count; ++k) {
        const plaits::InternalInfo& i = info[k];
        std::string name = i.name;
        if (i.unit && *i.unit) name += std::string(" (") + i.unit + ")";
        uint32_t flags = 0;
        if (i.flags & plaits::INTERNAL_STEPPED) flags |= PARAM_STEPPED;
        if (i.flags & plaits::INTERNAL_LOG) flags |= PARAM_LOG;
        Add(InternalParam(e, k), name, i.min_value, i.max_value,
            i.default_value, flags);
      }
      const char* slot_names[kNumInternalSlots] = {
          "Slot A", "Slot B", "Slot C", "Slot D"};
      for (int slot = 0; slot < kNumInternalSlots; ++slot) {
        Add(InternalSlotParam(e, slot), slot_names[slot], -1,
            plaits::kMaxInternals - 1, slot < count ? slot : -1, S);
      }
    }

    for (size_t i = 0; i < params.size(); ++i) {
      params[i].name = names[i].c_str();
      if (params[i].id >= index_of.size()) {
        index_of.resize(params[i].id + 1, -1);
      }
      index_of[params[i].id] = static_cast<int>(i);
    }
  }
};

const Table& GetTable() {
  static const Table table;
  return table;
}

}  // namespace

uint32_t NumParams() {
  return static_cast<uint32_t>(GetTable().params.size());
}

const ParamInfo& ParamAt(uint32_t index) {
  return GetTable().params[index];
}

int ParamIndex(uint32_t id) {
  const Table& t = GetTable();
  return id < t.index_of.size() ? t.index_of[id] : -1;
}

}  // namespace plaits_browser
