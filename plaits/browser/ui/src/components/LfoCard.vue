<script setup lang="ts">
import { computed, inject } from 'vue'
import { degrees, hz, ms, pct } from '../format'
import { LFO, LFO_DIVISIONS, LFO_SHAPES, lfoParam } from '../model'
import { editorKey } from '../store'
import Knob from './Knob.vue'

const props = defineProps<{ index: number }>()
const store = inject(editorKey)!
const id = (field: number) => lfoParam(props.index, field)
const synced = computed(() => store.values[id(LFO.sync)] > 0.5)
const toggle = (field: number) => store.set(id(field), store.values[id(field)] > 0.5 ? 0 : 1)
const division = (v: number) => LFO_DIVISIONS[v] ?? ''
const W = 340
const H = 64

const plot = computed(() => {
  const g = (f: number) => store.values[id(f)]
  const shape = g(LFO.shape), offset = g(LFO.phase), amount = g(LFO.amount)
  const skew = Math.min(0.98, Math.max(0.02, g(LFO.skew)))
  const steps = [0.6, -0.4, 0.9, -0.8, 0.1, 0.5, -0.2, -0.7, 0.3]
  const pts: string[] = []
  for (let i = 0; i <= 200; i++) {
    const x = i / 200
    const ph = (x * 2 + offset) % 1
    const warped = ph < skew ? (0.5 * ph) / skew : 0.5 + (0.5 * (ph - skew)) / (1 - skew)
    let y: number
    if (shape === 0) y = Math.sin(2 * Math.PI * warped)
    else if (shape === 1) y = warped < 0.5 ? 4 * warped - 1 : 3 - 4 * warped
    else if (shape === 2) y = 1 - 2 * warped
    else if (shape === 3) y = ph < skew ? 1 : -1
    else y = steps[Math.floor((x * 2 + offset) * 4) % steps.length]
    pts.push(`${i ? 'L' : 'M'}${(x * W).toFixed(1)} ${(H / 2 - y * amount * (H / 2 - 5)).toFixed(1)}`)
  }
  return pts.join('')
})
</script>

<template>
  <div class="mcard">
    <header>
      <span>LFO {{ index + 1 }}</span>
      <span class="row">
        <select
          :value="store.values[id(LFO.shape)]"
          :aria-label="`LFO ${index + 1} shape`"
          @change="store.set(id(LFO.shape), Number(($event.target as HTMLSelectElement).value))"
        >
          <option v-for="(name, v) in LFO_SHAPES" :key="v" :value="v">{{ name }}</option>
        </select>
        <button class="pill" :aria-pressed="synced" @click="toggle(LFO.sync)">Sync</button>
        <button class="pill" :aria-pressed="store.values[id(LFO.retrigger)] > 0.5" @click="toggle(LFO.retrigger)">Retrig</button>
      </span>
    </header>
    <svg class="plot" :viewBox="`0 0 ${W} ${H}`" preserveAspectRatio="none">
      <line class="mid" x1="0" :x2="W" :y1="H / 2" :y2="H / 2" />
      <path class="curve" :d="plot" />
    </svg>
    <div class="row">
      <Knob v-if="synced" :id="id(LFO.division)" name="Rate" :format="division" />
      <Knob v-else :id="id(LFO.rate)" name="Rate" curve="log" :format="hz" />
      <Knob :id="id(LFO.amount)" name="Amount" :format="pct" />
      <Knob :id="id(LFO.skew)" name="Shape" :format="pct" />
      <Knob :id="id(LFO.phase)" name="Phase" :format="degrees" />
      <Knob :id="id(LFO.fadeIn)" name="Fade in" curve="pow" :format="ms" />
    </div>
  </div>
</template>
