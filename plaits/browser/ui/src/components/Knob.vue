<script setup lang="ts">
import { computed, inject, nextTick, ref } from 'vue'
import { startVerticalDrag } from '../drag'
import { A0, A1, arc, polar, type Display } from '../format'
import { FLAG_LOG, FLAG_STEPPED, parameterById } from '../model'
import { editorKey } from '../store'

const props = defineProps<{
  /** Greyed out and inert, with `disabledTitle` as its tooltip. */
  disabled?: boolean
  disabledTitle?: string
  id: number
  name: string
  sub?: string
  size?: 'big' | 'small'
  curve?: 'pow' | 'log'
  display: Display
  /** Matrix target row whose total depth is drawn as a ring. */
  target?: number
  /** Fraction of the knob's travel that one full matrix amount covers. */
  ringScale?: number
}>()
const store = inject(editorKey)!
const p = computed(() => parameterById.get(props.id)!)
const value = computed(() => store.values[props.id])
const stepped = computed(() => (p.value.flags & FLAG_STEPPED) !== 0)
const curve = computed(() => props.curve ?? (p.value.flags & FLAG_LOG ? 'log' : undefined))

// Knob position u in 0..1. Drags and keys move u, so travel per pixel is the
// same for every knob whatever its numeric range.
function toU(v: number): number {
  const { minValue: min, maxValue: max } = p.value
  if (curve.value === 'pow') return Math.cbrt(Math.max(0, (v - min) / (max - min)))
  if (curve.value === 'log') return Math.log(v / min) / Math.log(max / min)
  return (v - min) / (max - min)
}
function fromU(u: number): number {
  const { minValue: min, maxValue: max } = p.value
  u = Math.min(1, Math.max(0, u))
  if (curve.value === 'pow') return min + (max - min) * u * u * u
  if (curve.value === 'log') return min * Math.pow(max / min, u)
  return min + (max - min) * u
}

const px = computed(() => (props.size === 'big' ? 46 : props.size === 'small' ? 26 : 32))
const box = computed(() => px.value + 8)
const stroke = computed(() => (props.size === 'big' ? 4 : 3))
const angle = computed(() => A0 + Math.min(1, Math.max(0, toU(value.value))) * (A1 - A0))
const paths = computed(() => {
  const c = box.value / 2
  const r = px.value / 2
  const w = stroke.value
  const bipolar = p.value.minValue < 0 && p.value.maxValue > 0
  const from = bipolar ? A0 + toU(0) * (A1 - A0) : A0
  let mod = ''
  if (props.target !== undefined) {
    const reach = store.targetDepth(props.target) * (props.ringScale ?? 1) * (A1 - A0)
    if (reach > 0) mod = arc(c, c, r + w + 1, Math.max(A0, angle.value - reach), Math.min(A1, angle.value + reach))
  }
  const [x1, y1] = polar(c, c, r * 0.55, angle.value)
  const [x2, y2] = polar(c, c, r - w, angle.value)
  return { c, r, w, track: arc(c, c, r, A0, A1), value: arc(c, c, r, from, angle.value), mod, ptr: { x1, y1, x2, y2 } }
})

const dragging = ref(false)
function down(e: PointerEvent) {
  if (e.button !== 0 || props.disabled) return
  if (e.altKey) {
    store.set(props.id, p.value.defaultValue)
    return
  }
  const u0 = toU(value.value)
  dragging.value = true
  store.beginGesture()
  const dial = e.currentTarget as Element
  startVerticalDrag(e, (travel) => store.set(props.id, fromU(u0 + travel)), () => {
    dragging.value = false
    // Released elsewhere: the info follows the pointer from here.
    if (!dial.closest('.knob')?.matches(':hover')) {
      store.setHover({ kind: 'param', id: props.id, name: props.name }, true)
    }
    store.endGesture()
  })
}

function key(e: KeyboardEvent) {
  if (props.disabled) return
  const step = e.key === 'PageUp' || e.key === 'PageDown' ? 0.1 : e.shiftKey ? 0.001 : 0.01
  const dir = e.key === 'ArrowUp' || e.key === 'ArrowRight' || e.key === 'PageUp' ? 1
    : e.key === 'ArrowDown' || e.key === 'ArrowLeft' || e.key === 'PageDown' ? -1 : 0
  if (dir) {
    // Stepped parameters move one step per key press.
    store.set(props.id, stepped.value && step !== 0.1 ? value.value + dir : fromU(toU(value.value) + dir * step))
  } else if (e.key === 'Home') store.set(props.id, p.value.minValue)
  else if (e.key === 'End') store.set(props.id, p.value.maxValue)
  else if (e.key === 'Delete' || e.key === 'Backspace') store.set(props.id, p.value.defaultValue)
  else if (e.key === 'Enter') edit()
  else return
  e.preventDefault()
}

// Typed entry, in the knob's display units.
const editing = ref(false)
const text = ref('')
const input = ref<HTMLInputElement>()
async function edit() {
  if (props.disabled) return
  text.value = props.display.format(value.value)
  editing.value = true
  await nextTick()
  input.value?.focus()
  input.value?.select()
}
function commit() {
  if (!editing.value) return
  editing.value = false
  const v = props.display.parse(text.value)
  if (Number.isFinite(v)) store.set(props.id, v)
}
function cancel() {
  editing.value = false
}
</script>

<template>
  <div
    class="knob"
    :class="{ big: size === 'big', dragging, off: disabled }"
    :title="disabled ? disabledTitle : undefined"
    @pointerenter="store.setHover({ kind: 'param', id, name })"
    @pointerleave="!dragging && store.setHover({ kind: 'param', id, name }, true)"
    @focusin="store.setHover({ kind: 'param', id, name })"
  >
    <svg
      class="dial"
      :width="box"
      :height="box"
      :viewBox="`0 0 ${box} ${box}`"
      :tabindex="disabled ? -1 : 0"
      :aria-disabled="disabled || undefined"
      role="slider"
      :aria-label="name"
      :aria-valuemin="p.minValue"
      :aria-valuemax="p.maxValue"
      :aria-valuenow="value"
      :aria-valuetext="display.format(value)"
      @pointerdown="down"
      @dblclick="edit"
      @keydown="key"
    >
      <path class="trk" :stroke-width="paths.w" :d="paths.track" />
      <path class="val" :stroke-width="paths.w" :d="paths.value" />
      <path v-if="paths.mod" class="modarc" :stroke-width="paths.w - 1" :d="paths.mod" />
      <circle class="cap" :cx="paths.c" :cy="paths.c" :r="paths.r - paths.w - 2" />
      <line class="ptr" :x1="paths.ptr.x1" :y1="paths.ptr.y1" :x2="paths.ptr.x2" :y2="paths.ptr.y2" />
    </svg>
    <div class="kname">{{ name }}</div>
    <div v-if="sub !== undefined" class="ksub">{{ sub }}</div>
    <input
      v-if="editing"
      ref="input"
      v-model="text"
      class="kval kedit"
      :aria-label="`${name} value`"
      @keydown.enter.prevent="commit"
      @keydown.escape.prevent="cancel"
      @blur="commit"
    />
    <div v-else class="kval" @dblclick="edit">{{ display.format(value) }}</div>
  </div>
</template>
