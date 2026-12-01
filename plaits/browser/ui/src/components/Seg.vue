<script setup lang="ts">
import { inject } from 'vue'
import { editorKey } from '../store'

defineProps<{ id: number; options: [number, string][] }>()
const store = inject(editorKey)!
</script>

<template>
  <span class="seg">
    <button
      v-for="[v, label] in options"
      :key="v"
      :aria-pressed="store.values[id] === v"
      @click="store.set(id, v)"
    >{{ label }}</button>
  </span>
</template>
