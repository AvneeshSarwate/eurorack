<script setup lang="ts">
// A text area under a knob group that explains whichever control is hovered
// (info.ts). `scope` picks the controls it answers for: the engine and voice
// knobs ('main') or the engine internals ('internals').
import { computed, inject } from 'vue'
import { infoFor } from '../info'
import { INTERNAL_PARAM_BASE } from '../model'
import { editorKey } from '../store'

const props = defineProps<{ scope: 'main' | 'internals'; placeholder: string }>()
const store = inject(editorKey)!

const shown = computed(() => {
  const target = store.hover.value
  if (!target) return null
  const internal = target.kind === 'param' && target.id >= INTERNAL_PARAM_BASE
  if ((props.scope === 'internals') !== internal) return null
  return infoFor(target, store.values)
})
</script>

<template>
  <div class="info" aria-live="polite">
    <template v-if="shown">
      <b>{{ shown.title }}</b> {{ shown.text }}
      <span v-if="shown.inactive" class="inactive">Inactive here: {{ shown.inactive }}</span>
    </template>
    <span v-else class="hint">{{ placeholder }}</span>
  </div>
</template>
