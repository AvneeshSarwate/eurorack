<script setup lang="ts">
import { computed, inject } from 'vue'
import { A0, A1, arc, polar } from '../format'
import { FLAG_LOG, FLAG_STEPPED, parameterById } from '../model'
import { editorKey } from '../store'

const props = defineProps<{
  id: number
  name: string
  sub?: string
  size?: 'big' | 'small'
  curve?: 'pow' | 'log'
  format: (value: number) => string
  /** Matrix target row whose total depth is drawn as a ring. */
  target?: number
  /** Fraction of the knob's travel that one full matrix amount covers. */
  ringScale?: number
}>()
const store = inject(editorKey)!
const p = computed(() => parameterById.get(props.id)!)
const value = computed(() => store.values[props.id])
const curve = computed(() => props.curve ?? (p.value.flags & FLAG_LOG ? 'log' : undefined))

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
const angle = computed(() => A0 + toU(value.value) * (A1 - A0))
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

let startY: number | null = null
function nudge(du: number) {
  let next = fromU(toU(value.value) + du)
  if (p.value.flags & FLAG_STEPPED) {
    // Stepped knobs move at least one step per gesture tick.
    const dir = Math.sign(du)
    if (dir && Math.round(next) === value.value && Math.abs(du) > 0.004) next = value.value + dir
  }
  store.set(props.id, next)
}
function down(e: PointerEvent) {
  if (e.button !== 0) return
  startY = e.clientY
  ;(e.currentTarget as HTMLElement).setPointerCapture(e.pointerId)
  e.preventDefault()
}
function move(e: PointerEvent) {
  if (startY === null) return
  const dy = startY - e.clientY
  startY = e.clientY
  nudge((dy * (e.shiftKey ? 0.1 : 1)) / 160)
}
function up() {
  startY = null
}
function key(e: KeyboardEvent) {
  const step = e.shiftKey ? 0.005 : 0.02
  if (e.key === 'ArrowUp' || e.key === 'ArrowRight') { nudge(step); e.preventDefault() }
  if (e.key === 'ArrowDown' || e.key === 'ArrowLeft') { nudge(-step); e.preventDefault() }
}
</script>

<template>
  <div
    class="knob"
    :class="{ big: size === 'big' }"
    tabindex="0"
    role="slider"
    :aria-label="name"
    :aria-valuenow="value"
    @pointerdown="down"
    @pointermove="move"
    @pointerup="up"
    @pointercancel="up"
    @dblclick="store.set(id, p.defaultValue)"
    @keydown="key"
  >
    <svg :width="box" :height="box" :viewBox="`0 0 ${box} ${box}`">
      <path class="trk" :stroke-width="paths.w" :d="paths.track" />
      <path class="val" :stroke-width="paths.w" :d="paths.value" />
      <path v-if="paths.mod" class="modarc" :stroke-width="paths.w - 1" :d="paths.mod" />
      <circle class="cap" :cx="paths.c" :cy="paths.c" :r="paths.r - paths.w - 2" />
      <line class="ptr" :x1="paths.ptr.x1" :y1="paths.ptr.y1" :x2="paths.ptr.x2" :y2="paths.ptr.y2" />
    </svg>
    <div class="kname">{{ name }}</div>
    <div v-if="sub !== undefined" class="ksub">{{ sub }}</div>
    <div class="kval">{{ format(value) }}</div>
  </div>
</template>
