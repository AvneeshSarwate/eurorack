// Native checks for the browser port's C ABI. Every engine must make finite,
// audible sound for a note and free its voice after release.

#include <math.h>
#include <stdio.h>
#include <time.h>

#include <vector>

#include "plaits/browser/src/plaits_api.h"

namespace {

int failures = 0;

void Check(bool ok, const char* what, int engine) {
  if (!ok) {
    ++failures;
    printf("FAIL engine %d: %s\n", engine, what);
  }
}

pl_event Event(uint32_t type, int16_t key = -1, double value = 0.0,
               uint32_t param = 0) {
  pl_event e = {};
  e.type = type;
  e.note_id = -1;
  e.channel = 0;
  e.key = key;
  e.param_id = param;
  e.value = value;
  return e;
}

// Renders `seconds` in 128-frame quanta, returning the peak and whether
// everything was finite.
void Render(pl_handle h, double rate, double seconds, std::vector<pl_event> first,
            float* peak, bool* finite) {
  float left[128], right[128];
  const int quanta = static_cast<int>(seconds * rate / 128);
  for (int q = 0; q < quanta; ++q) {
    const pl_event* events = q == 0 && !first.empty() ? first.data() : nullptr;
    const uint32_t count = q == 0 ? static_cast<uint32_t>(first.size()) : 0;
    pl_process(h, 128, left, right, events, count);
    for (int i = 0; i < 128; ++i) {
      if (!isfinite(left[i]) || left[i] != right[i]) *finite = false;
      *peak = fmaxf(*peak, fabsf(left[i]));
    }
  }
}

void TestEngines(double rate) {
  pl_handle h = pl_create(rate);
  for (int engine = 0; engine < 24; ++engine) {
    std::vector<pl_event> on = {
        Event(PL_EVENT_RESET_PARAMS),
        Event(PL_EVENT_PARAM_VALUE, -1, engine, 0),
        Event(PL_EVENT_NOTE_ON, 48, 0.9),
    };
    float peak = 0.0f;
    bool finite = true;
    Render(h, rate, 0.6, on, &peak, &finite);
    Check(finite, "non-finite or unequal channels while held", engine);
    Check(peak > 1e-3f, "silent while held", engine);
    Check(peak <= 1.0f, "output beyond full scale", engine);
    float tail = 0.0f;
    Render(h, rate, 4.0, {Event(PL_EVENT_NOTE_OFF, 48)}, &tail, &finite);
    Check(finite, "non-finite after release", engine);
    Check(pl_get_active_voice_count(h) == 0, "voice not freed after release", engine);
    printf("rate %.0f engine %2d peak %.3f\n", rate, engine, peak);
  }
  pl_destroy(h);
}

void TestPolyphonyAndMidi() {
  pl_handle h = pl_create(48000);
  std::vector<pl_event> chord;
  for (int k = 0; k < 8; ++k) {
    // MIDI 1 note on, channel k + 2 (MPE member channels).
    pl_event e = Event(PL_EVENT_MIDI1);
    e.param_id = (0x90 | (k + 1)) | ((48 + 3 * k) << 8) | (100 << 16);
    chord.push_back(e);
  }
  float peak = 0.0f;
  bool finite = true;
  const clock_t start = clock();
  Render(h, 48000, 2.0, chord, &peak, &finite);
  const double cpu = static_cast<double>(clock() - start) / CLOCKS_PER_SEC;
  Check(finite && peak > 1e-3f, "8-voice MIDI chord", -1);
  Check(pl_get_active_voice_count(h) == 8, "8 voices active", -1);
  printf("8 voices, 2 s of audio rendered in %.3f s CPU (engine 8)\n", cpu);

  // Voice limit and stealing.
  std::vector<pl_event> more;
  for (int k = 0; k < 4; ++k) {
    pl_event e = Event(PL_EVENT_MIDI1);
    e.param_id = 0x91 | ((80 + k) << 8) | (100 << 16);
    more.push_back(e);
  }
  Render(h, 48000, 0.1, more, &peak, &finite);
  Check(pl_get_active_voice_count(h) == 8, "voice stealing keeps the limit", -1);

  std::vector<pl_event> off = {Event(PL_EVENT_ALL_NOTES_OFF)};
  Render(h, 48000, 3.0, off, &peak, &finite);
  Check(pl_get_active_voice_count(h) == 0, "all notes off frees voices", -1);
  pl_destroy(h);
}

void TestParams() {
  pl_handle h = pl_create(44100);
  pl_param_info info;
  const uint32_t count = pl_get_param_count(h);
  Check(count > 100, "parameter count", -1);
  Check(pl_get_param_info(h, 0, &info) && info.id == 0, "first parameter is Engine", -1);
  pl_event set = Event(PL_EVENT_PARAM_VALUE, -1, 99, 0);
  float left[16];
  pl_process(h, 16, left, nullptr, &set, 1);
  Check(pl_get_param_value(h, 0) == 23, "stepped parameter clamps", -1);
  printf("%u parameters\n", count);
  pl_destroy(h);
}

}  // namespace

int main() {
  printf("event %u bytes, param info %u bytes, build %s\n", pl_event_sizeof(),
         pl_param_info_sizeof(), pl_get_build_id());
  Check(pl_event_sizeof() == 40, "event ABI is 40 bytes", -1);
  TestParams();
  TestEngines(44100);
  TestEngines(48000);
  TestPolyphonyAndMidi();
  if (failures) {
    printf("%d failure(s)\n", failures);
    return 1;
  }
  printf("all checks passed\n");
  return 0;
}
