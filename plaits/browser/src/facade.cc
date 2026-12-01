// Browser port of Plaits: C ABI implementation.

#include <string.h>

#include "plaits/browser/src/plaits_api.h"
#include "plaits/browser/src/synth.h"

#ifndef PLAITS_PORT_BUILD_ID
#define PLAITS_PORT_BUILD_ID "unknown"
#endif

using plaits_browser::Synth;

extern "C" {

uint32_t pl_event_sizeof(void) { return sizeof(pl_event); }
uint32_t pl_param_info_sizeof(void) { return sizeof(pl_param_info); }
const char* pl_get_build_id(void) { return PLAITS_PORT_BUILD_ID; }

pl_handle pl_create(double sample_rate) {
  if (!(sample_rate >= 8000.0 && sample_rate <= 384000.0)) return nullptr;
  return new Synth(sample_rate);
}

void pl_destroy(pl_handle handle) {
  delete static_cast<Synth*>(handle);
}

uint32_t pl_get_param_count(pl_handle handle) {
  return handle ? plaits_browser::NumParams() : 0;
}

int32_t pl_get_param_info(pl_handle handle, uint32_t index, pl_param_info* out) {
  if (!handle || !out || index >= plaits_browser::NumParams()) return 0;
  const plaits_browser::ParamInfo& info = plaits_browser::ParamAt(index);
  out->id = info.id;
  out->flags = info.flags;
  out->min_value = info.min_value;
  out->max_value = info.max_value;
  out->default_value = info.default_value;
  strncpy(out->name, info.name, sizeof(out->name) - 1);
  out->name[sizeof(out->name) - 1] = '\0';
  return 1;
}

double pl_get_param_value(pl_handle handle, uint32_t id) {
  return handle ? static_cast<Synth*>(handle)->GetParam(id) : 0.0;
}

uint32_t pl_get_active_voice_count(pl_handle handle) {
  return handle ? static_cast<Synth*>(handle)->active_voice_count() : 0;
}

int32_t pl_process(pl_handle handle, uint32_t frames, float* output_left,
                   float* output_right, const pl_event* events,
                   uint32_t event_count) {
  if (!handle || !output_left) return 0;
  for (uint32_t i = 1; i < event_count; ++i) {
    if (events[i].frame < events[i - 1].frame) return 0;
  }
  static_cast<Synth*>(handle)->Process(frames, output_left, output_right,
                                       events, event_count);
  return 1;
}

}  // extern "C"
