<script setup lang="ts">
import { computed, inject } from 'vue'
import { engineConstants } from '../engines'
import { P } from '../model'
import { editorKey } from '../store'

const store = inject(editorKey)!
const constants = computed(() => engineConstants(store.values[P.engine]))
</script>

<template>
  <div class="intlist">
    <div class="irow head"><span>Constant</span><span>Firmware value</span><span>Range</span></div>
    <div v-for="c in constants" :key="c.n" class="irow" :title="`${c.what} · ${c.loc}`">
      <div class="nm">{{ c.n }}</div>
      <div class="dv">{{ c.v }}</div>
      <div class="dv">{{ c.range }}</div>
    </div>
  </div>
</template>
