<script setup lang="ts">
import { inject } from 'vue'
import { editorKey } from '../store'

defineProps<{ id: number; label: string; disabled?: boolean }>()
const store = inject(editorKey)!
</script>

<template>
  <div class="field">
    <span class="lbl">{{ label }}</span>
    <span class="stepper">
      <button :disabled="disabled" :aria-label="`Decrease ${label}`" @click="store.set(id, store.values[id] - 1)">−</button>
      <span>{{ disabled ? 1 : store.values[id] }}</span>
      <button :disabled="disabled" :aria-label="`Increase ${label}`" @click="store.set(id, store.values[id] + 1)">+</button>
    </span>
  </div>
</template>
