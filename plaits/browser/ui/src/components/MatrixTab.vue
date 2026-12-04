<script setup lang="ts">
import { computed, inject, nextTick, ref } from 'vue'
import { startVerticalDrag } from '../drag'
import { bip, pct } from '../format'
import { P, SOURCES, TARGETS, engineInternals, matrixParam, slotParam } from '../model'
import { editorKey } from '../store'
import { unusedControls } from '../usage'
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

// Rows whose target the current engine and LPG mode leave without effect
// are dimmed (still editable: the routing applies again on another engine).
const unusedTargets = computed(() => unusedControls(store.values).targets)

const amount = (t: number, s: number) => Math.round(store.values[matrixParam(t, s)] * 100)
const set = (t: number, s: number, v: number) =>
  store.set(matrixParam(t, s), Math.round(Math.max(-1, Math.min(1, v)) * 100) / 100)

// Cells use the same drag as the knobs: full range (-100..+100) over the same
// travel, measured from the value at the start of the drag.
const dragging = ref('')
function down(e: PointerEvent, t: number, s: number) {
  if (e.button !== 0 || editing.value) return
  if (e.altKey) {
    set(t, s, 0)
    return
  }
  const v0 = store.values[matrixParam(t, s)]
  dragging.value = `${t}:${s}`
  store.beginGesture()
  startVerticalDrag(e, (travel) => set(t, s, v0 + 2 * travel), () => {
    dragging.value = ''
    store.endGesture()
  })
}
function key(e: KeyboardEvent, t: number, s: number) {
  const v = store.values[matrixParam(t, s)]
  const step = e.shiftKey ? 0.01 : 0.05
  if (e.key === 'ArrowUp' || e.key === 'ArrowRight') set(t, s, v + step)
  else if (e.key === 'ArrowDown' || e.key === 'ArrowLeft') set(t, s, v - step)
  else if (e.key === 'Delete' || e.key === 'Backspace') set(t, s, 0)
  else if (e.key === 'Enter') edit(t, s)
  else return
  e.preventDefault()
}

// Typed entry, -100..100.
const editing = ref('')
const text = ref('')
async function edit(t: number, s: number) {
  editing.value = `${t}:${s}`
  text.value = String(amount(t, s))
  await nextTick()
  const input = root.value?.querySelector<HTMLInputElement>('input.cedit')
  input?.focus()
  input?.select()
}
function commit(t: number, s: number) {
  if (editing.value !== `${t}:${s}`) return
  editing.value = ''
  const v = Number.parseFloat(text.value.replace(',', '.'))
  if (Number.isFinite(v)) set(t, s, v / 100)
}
const root = ref<HTMLElement>()
</script>

<template>
  <div ref="root" class="mxwrap">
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
        <tr v-for="(target, t) in TARGETS" :key="target.name" :class="{ off: unusedTargets.has(t) }" :title="unusedTargets.get(t)">
          <th>{{ target.name }}<span v-if="'unit' in target" class="sub">{{ target.unit }}</span><span v-else-if="'slot' in target" class="sub">{{ slotLabels[target.slot] }}</span></th>
          <td v-for="(source, s) in SOURCES" :key="source.name">
            <div
              class="cell"
              :class="[amount(t, s) === 0 ? 'zero' : 'on', { dragging: dragging === `${t}:${s}` }]"
              :title="`${source.name} → ${target.name}`"
              tabindex="0"
              role="slider"
              :aria-label="`${source.name} to ${target.name}`"
              aria-valuemin="-100"
              aria-valuemax="100"
              :aria-valuenow="amount(t, s)"
              @pointerdown="down($event, t, s)"
              @dblclick="edit(t, s)"
              @keydown="key($event, t, s)"
            >
              <input
                v-if="editing === `${t}:${s}`"
                v-model="text"
                class="cedit"
                :aria-label="`${source.name} to ${target.name} amount`"
                @keydown.enter.prevent.stop="commit(t, s)"
                @keydown.escape.prevent.stop="editing = ''"
                @blur="commit(t, s)"
                @pointerdown.stop
              />
              <template v-else>
                <span class="f" :class="amount(t, s) >= 0 ? 'p' : 'n'" :style="{ width: `${Math.abs(amount(t, s)) / 2}%` }"></span>
                <span class="t">{{ amount(t, s) > 0 ? '+' : '' }}{{ amount(t, s) }}</span>
              </template>
            </div>
          </td>
        </tr>
      </tbody>
    </table>
  </div>
  <div class="mxfoot">
    <Knob :id="P.modTime" name="Time" :display="bip" />
    <Knob :id="P.modAmount" name="Amount" :display="pct" />
  </div>
</template>
