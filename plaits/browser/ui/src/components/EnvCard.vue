<script setup lang="ts">
import { computed, inject } from 'vue'
import { bip, ms, pct, segmentCurve } from '../format'
import { ENV, envParam } from '../model'
import { editorKey } from '../store'
import Knob from './Knob.vue'

const props = defineProps<{ index: number; name: string }>()
const store = inject(editorKey)!
const id = (field: number) => envParam(props.index, field)
const loops: [number, string][] = [[0, 'Hold sustain'], [1, 'Trigger (one-shot)'], [2, 'Loop']]
const W = 340
const H = 64

const plot = computed(() => {
  const g = (f: number) => store.values[id(f)]
  const a = g(ENV.attack), d = g(ENV.decay), s = g(ENV.sustain), r = g(ENV.release)
  const hold = g(ENV.loop) === 1 ? 0 : Math.max(60, 0.25 * (a + d + r))
  const sx = W / (a + d + hold + r || 1)
  const y = (v: number) => H - 4 - v * (H - 8)
  const pts: [number, number][] = []
  const seg = (t0: number, dur: number, v0: number, v1: number, slope: number, n: number) => {
    for (let i = 0; i <= n; i++) {
      const u = i / n
      pts.push([(t0 + u * dur) * sx, y(v0 + (v1 - v0) * segmentCurve(u, slope))])
    }
  }
  seg(0, a, 0, 1, g(ENV.attackSlope), 16)
  seg(a, d, 1, s, g(ENV.decaySlope), 32)
  pts.push([(a + d + hold) * sx, y(s)])
  seg(a + d + hold, r, s, 0, g(ENV.releaseSlope), 32)
  const path = pts.map((p, i) => `${i ? 'L' : 'M'}${p[0].toFixed(1)} ${p[1].toFixed(1)}`).join('')
  return { path, area: `${path}L${W} ${H - 4}L0 ${H - 4}Z` }
})
</script>

<template>
  <div class="mcard">
    <header>
      <span>{{ name }}</span>
      <select
        :value="store.values[id(ENV.loop)]"
        :aria-label="`${name} loop mode`"
        @change="store.set(id(ENV.loop), Number(($event.target as HTMLSelectElement).value))"
      >
        <option v-for="[v, label] in loops" :key="v" :value="v">{{ label }}</option>
      </select>
    </header>
    <svg class="plot" :viewBox="`0 0 ${W} ${H}`" preserveAspectRatio="none">
      <path class="area" :d="plot.area" />
      <path class="curve" :d="plot.path" />
    </svg>
    <div class="row">
      <Knob :id="id(ENV.attack)" name="Attack" curve="pow" :display="ms" />
      <Knob :id="id(ENV.decay)" name="Decay" curve="pow" :display="ms" />
      <Knob :id="id(ENV.sustain)" name="Sustain" :display="pct" />
      <Knob :id="id(ENV.release)" name="Release" curve="pow" :display="ms" />
      <Knob :id="id(ENV.attackSlope)" name="A slope" size="small" :display="bip" />
      <Knob :id="id(ENV.decaySlope)" name="D slope" size="small" :display="bip" />
      <Knob :id="id(ENV.releaseSlope)" name="R slope" size="small" :display="bip" />
    </div>
  </div>
</template>
