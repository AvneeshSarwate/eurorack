<script setup lang="ts">
import { computed, inject } from 'vue'
import { bip, pct } from '../format'
import { P, SOURCES, TARGETS, engineInternals, matrixParam, slotParam } from '../model'
import { editorKey } from '../store'
import Knob from './Knob.vue'

const store = inject(editorKey)!
const groups = computed(() => {
  const out: { name: string; span: number }[] = []
  for (const s of SOURCES) {
    const last = out[out.length - 1]
    if (last && last.name === s.group) last.span++
    else out.push({ name: s.group, span: 1 })
  }
  return out
})

// Internal A..D rows show what their slot drives on the current engine.
const slotLabels = computed(() => {
  const engine = store.values[P.engine]
  const internals = engineInternals(engine)
  return [0, 1, 2, 3].map((s) => internals.find((i) => i.k === store.values[slotParam(engine, s)])?.name ?? '—')
})

const amount = (t: number, s: number) => Math.round(store.values[matrixParam(t, s)] * 100)
const set = (t: number, s: number, v: number) =>
  store.set(matrixParam(t, s), Math.round(Math.max(-1, Math.min(1, v)) * 100) / 100)

let drag: { t: number; s: number; y: number } | null = null
function down(e: PointerEvent, t: number, s: number) {
  if (e.button !== 0) return
  drag = { t, s, y: e.clientY }
  ;(e.currentTarget as HTMLElement).setPointerCapture(e.pointerId)
  e.preventDefault()
}
function move(e: PointerEvent) {
  if (!drag) return
  const dy = drag.y - e.clientY
  drag.y = e.clientY
  set(drag.t, drag.s, store.values[matrixParam(drag.t, drag.s)] + dy * (e.shiftKey ? 0.001 : 0.008))
}
function up() {
  drag = null
}
</script>

<template>
  <div class="mxwrap">
    <table class="mx">
      <thead>
        <tr>
          <th></th>
          <th v-for="g in groups" :key="g.name" class="grp" :colspan="g.span">{{ g.name }}</th>
        </tr>
        <tr>
          <th></th>
          <th v-for="s in SOURCES" :key="s.name">{{ s.name }}</th>
        </tr>
      </thead>
      <tbody>
        <tr v-for="(target, t) in TARGETS" :key="target.name">
          <th>{{ target.name }}<span v-if="'unit' in target" class="sub">{{ target.unit }}</span><span v-else-if="'slot' in target" class="sub">{{ slotLabels[target.slot] }}</span></th>
          <td v-for="(source, s) in SOURCES" :key="source.name">
            <div
              class="cell"
              :class="amount(t, s) === 0 ? 'zero' : 'on'"
              :title="`${source.name} → ${target.name}`"
              @pointerdown="down($event, t, s)"
              @pointermove="move"
              @pointerup="up"
              @pointercancel="up"
              @dblclick="set(t, s, 0)"
            >
              <span class="f" :class="amount(t, s) >= 0 ? 'p' : 'n'" :style="{ width: `${Math.abs(amount(t, s)) / 2}%` }"></span>
              <span class="t">{{ amount(t, s) > 0 ? '+' : '' }}{{ amount(t, s) }}</span>
            </div>
          </td>
        </tr>
      </tbody>
    </table>
  </div>
  <div class="mxfoot">
    <Knob :id="P.modTime" name="Time" :format="bip" />
    <Knob :id="P.modAmount" name="Amount" :format="pct" />
  </div>
</template>
