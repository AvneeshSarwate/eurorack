// Checks that exposing engine internals did not change the sound.
//
//   internals_golden write <file>              render every engine, save
//   internals_golden check <file> [engine...]  render again and compare
//
// "write" is run on a build of the unmodified engines, "check" on the
// current one. check renders each engine twice: with no internals (the
// PLAITS_INTERNAL fallback) and with the parameter table's defaults (the
// path the synth takes), and both must match the saved render.

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <new>
#include <vector>

#include "plaits/dsp/voice.h"
#include "stmlib/utils/buffer_allocator.h"
#include "stmlib/utils/random.h"

#if __has_include("plaits/dsp/engine/internals/all.h")
#include "plaits/dsp/engine/internals/all.h"
#define HAS_INTERNALS 1
#else
#define HAS_INTERNALS 0
#endif

namespace {

const int kEngines = 24;
const float kRate = 48000.0f;
const size_t kBlock = plaits::kBlockSize;

// Every render gets a zeroed Voice and buffer: some engines read state that
// Voice::Init leaves alone, which would otherwise leak between renders.
alignas(16) char voice_memory[sizeof(plaits::Voice)];
char buffer[16384];

struct Macro { float h, t, m; };
const Macro kMacros[] = {
  {0.5f, 0.5f, 0.5f}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f},
  {0.2f, 0.8f, 0.4f}, {0.85f, 0.3f, 0.7f},
};
const float kNotes[] = {40.0f, 64.0f};

// Renders every scenario of one engine, appending interleaved out/aux.
void RenderEngine(int engine, const float* internal, std::vector<float>* out) {
  memset(voice_memory, 0, sizeof(voice_memory));
  memset(buffer, 0, sizeof(buffer));
  plaits::Voice& voice = *new (voice_memory) plaits::Voice();
  stmlib::BufferAllocator allocator(buffer, sizeof(buffer));
  voice.Init(&allocator);
  auto run = [&](bool strike, float note, float seconds, bool sweep, Macro macro) {
    stmlib::Random::Seed(0x1234567u);
    const int blocks = static_cast<int>(seconds * kRate / kBlock);
    for (int b = 0; b < blocks; ++b) {
      const float x = static_cast<float>(b) / blocks;
      plaits::Patch patch = {};
      patch.note = note;
      patch.harmonics = sweep ? x : macro.h;
      patch.timbre = sweep ? 1.0f - x : macro.t;
      patch.morph = sweep ? fmodf(3.0f * x, 1.0f) : macro.m;
      patch.engine = engine;
      patch.decay = 0.5f;
      patch.lpg_colour = 0.5f;
      plaits::Modulations m = {};
      m.frequency_patched = m.timbre_patched = m.morph_patched = true;
      m.trigger_patched = strike;
      // A trigger every 0.2 s, held for 20 ms.
      const int phase = b % static_cast<int>(0.2f * kRate / kBlock);
      m.trigger = strike && phase < static_cast<int>(0.02f * kRate / kBlock) ? 1.0f : 0.0f;
#ifdef PLAITS_PORTABLE
      m.accent_override = (b / static_cast<int>(0.2f * kRate / kBlock)) % 2 ? 0.9f : 0.3f;
      m.lpg_bypass_override = true;
#if HAS_INTERNALS
      m.internal = internal;
#endif
#endif
      plaits::Voice::Frame frames[kBlock];
      voice.Render(patch, m, frames, kBlock);
      for (size_t i = 0; i < kBlock; ++i) {
        out->push_back(frames[i].out);
        out->push_back(frames[i].aux);
      }
    }
  };
  for (int strike = 1; strike >= 0; --strike) {
    for (float note : kNotes) {
      for (const Macro& macro : kMacros) run(strike, note, 0.3f, false, macro);
    }
    run(strike, 52.0f, 1.0f, true, kMacros[0]);
  }
}

}  // namespace

int main(int argc, char** argv) {
  if (argc < 3) {
    fprintf(stderr, "usage: %s write|check <file> [engine...]\n", argv[0]);
    return 2;
  }
  const bool write = !strcmp(argv[1], "write");
  std::vector<std::vector<float>> renders(kEngines);

  if (write) {
    FILE* f = fopen(argv[2], "wb");
    for (int e = 0; e < kEngines; ++e) {
      RenderEngine(e, nullptr, &renders[e]);
      const uint64_t n = renders[e].size();
      fwrite(&n, sizeof(n), 1, f);
      fwrite(renders[e].data(), sizeof(float), n, f);
    }
    fclose(f);
    printf("wrote %d engines to %s\n", kEngines, argv[2]);
    return 0;
  }

#if !HAS_INTERNALS
  fprintf(stderr, "check needs a build with engine internals\n");
  return 2;
#else
  bool only[kEngines] = {};
  bool any_only = false;
  for (int i = 3; i < argc; ++i) { only[atoi(argv[i])] = true; any_only = true; }

  FILE* f = fopen(argv[2], "rb");
  if (!f) { perror(argv[2]); return 2; }
  int failures = 0;
  for (int e = 0; e < kEngines; ++e) {
    uint64_t n = 0;
    if (fread(&n, sizeof(n), 1, f) != 1) { fprintf(stderr, "short file\n"); return 2; }
    std::vector<float> reference(n);
    if (fread(reference.data(), sizeof(float), n, f) != n) { fprintf(stderr, "short file\n"); return 2; }
    if (any_only && !only[e]) continue;

    int count = 0;
    const plaits::InternalInfo* info = plaits::EngineInternals(e, &count);
    float defaults[plaits::kMaxInternals];
    for (int k = 0; k < count; ++k) defaults[k] = info[k].default_value;

    for (int pass = 0; pass < 2; ++pass) {
      std::vector<float> render;
      RenderEngine(e, pass ? defaults : nullptr, &render);
      double max_diff = 0.0, peak = 0.0;
      size_t first = n;
      for (size_t i = 0; i < n && i < render.size(); ++i) {
        const double d = fabs(static_cast<double>(render[i]) - reference[i]);
        if (d > 1e-4 && first == n) first = i;
        max_diff = fmax(max_diff, d);
        peak = fmax(peak, fabs(reference[i]));
      }
      const bool ok = render.size() == n && max_diff <= 1e-4;
      if (!ok) ++failures;
      printf("engine %2d %-8s %d internals  max diff %.3g (peak %.3g)%s",
             e, pass ? "table" : "fallback", count, max_diff, peak, ok ? "" : "  FAIL");
      if (!ok && first < n) {
        printf(" first at %.3f s (%s)", (first / 2) / kRate, first % 2 ? "aux" : "out");
      }
      printf("\n");
    }
  }
  fclose(f);
  return failures ? 1 : 0;
#endif
}
