/*
 * Browser port of Plaits: headless C ABI.
 *
 * Keep this header C-compatible. It is the boundary shared by the native
 * tests, Emscripten, and the AudioWorklet wrapper. The event layout matches
 * the Six Sines port (sx_event) so hosts can drive both the same way.
 */

#ifndef PLAITS_BROWSER_API_H_
#define PLAITS_BROWSER_API_H_

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef void *pl_handle;

typedef enum pl_event_type {
  PL_EVENT_NOTE_ON = 1,         /* value = velocity 0..1 */
  PL_EVENT_NOTE_OFF = 2,
  PL_EVENT_NOTE_EXPRESSION = 3, /* CLAP ids: 2 tuning (st), 5 brightness, 6 pressure */
  PL_EVENT_PARAM_VALUE = 4,     /* param_id, plain value */
  PL_EVENT_PARAM_MOD = 5,       /* per-note offset in plain units, by note identity */
  PL_EVENT_ALL_NOTES_OFF = 6,
  /* MIDI 1 channel message: param_id packs status | data1 << 8 | data2 << 16. */
  PL_EVENT_MIDI1 = 7,
  PL_EVENT_RESET_PARAMS = 8,    /* every parameter back to its default */
} pl_event_type;

/* `frame` is relative to the start of the current pl_process() call. Events
 * must be sorted by frame and satisfy `frame < frames`. */
typedef struct pl_event {
  uint32_t frame;
  uint32_t type;
  int32_t note_id;
  int16_t port;
  int16_t channel;
  int16_t key;
  int16_t reserved;
  uint32_t param_id;
  int32_t expression_id;
  double value;
} pl_event;

typedef struct pl_param_info {
  uint32_t id;
  uint32_t flags; /* 1 stepped, 2 accepts per-note offsets */
  double min_value;
  double max_value;
  double default_value;
  char name[64];
} pl_param_info;

uint32_t pl_event_sizeof(void);
uint32_t pl_param_info_sizeof(void);
const char *pl_get_build_id(void);

pl_handle pl_create(double sample_rate);
void pl_destroy(pl_handle handle);

uint32_t pl_get_param_count(pl_handle handle);
int32_t pl_get_param_info(pl_handle handle, uint32_t index, pl_param_info *out);
double pl_get_param_value(pl_handle handle, uint32_t id);
uint32_t pl_get_active_voice_count(pl_handle handle);

/* Mono-compatible stereo output; any frame count. */
int32_t pl_process(pl_handle handle, uint32_t frames, float *output_left,
                   float *output_right, const pl_event *events,
                   uint32_t event_count);

#ifdef __cplusplus
}
#endif

#endif
