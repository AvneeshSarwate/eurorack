<script setup lang="ts">
import { computed, inject } from 'vue'
import { quantity } from '../format'
import { FLAG_STEPPED, INTERNAL_TARGET_BASE, P, SLOT_NAMES, engineInternals, slotParam } from '../model'
import { editorKey } from '../store'
import InfoBox from './InfoBox.vue'
import Knob from './Knob.vue'

const store = inject(editorKey)!
const engine = computed(() => store.values[P.engine])
const internals = computed(() => engineInternals(engine.value))
// Which slot (if any) points at each internal of this engine.
const slotOf = computed(() => {
  const map = new Map<number, number>()
  SLOT_NAMES.forEach((_, s) => {
    const k = store.values[slotParam(engine.value, s)]
    if (k >= 0 && !map.has(k)) map.set(k, s)
  })
  return map
})
function assign(slot: number, event: Event) {
  store.set(slotParam(engine.value, slot), Number((event.target as HTMLSelectElement).value))
}
</script>

<template>
  <div v-if="internals.length" class="internals">
    <div class="slots">
      <label v-for="(letter, s) in SLOT_NAMES" :key="letter" class="slot">
        <span class="slotname">{{ letter }}</span>
        <select :value="store.values[slotParam(engine, s)]" :aria-label="`Internal ${letter}`" @change="assign(s, $event)">
          <option :value="-1">—</option>
          <option v-for="i in internals" :key="i.k" :value="i.k">{{ i.name }}</option>
        </select>
      </label>
    </div>
    <div class="igrid">
      <div v-for="i in internals" :key="`${engine}-${i.k}`" class="icell">
        <span v-if="slotOf.has(i.k)" class="badge">{{ SLOT_NAMES[slotOf.get(i.k)!] }}</span>
        <Knob
          :id="i.id"
          :name="i.name"
          :display="quantity(i.unit, (i.info.flags & FLAG_STEPPED) !== 0)"
          :target="slotOf.has(i.k) ? INTERNAL_TARGET_BASE + slotOf.get(i.k)! : undefined"
        />
      </div>
    </div>
    <InfoBox scope="internals" placeholder="Hover an internal for what it shapes. Internals are the engine's built-in constants; assign one to a slot A–D to modulate it from the matrix." />
  </div>
  <div v-else class="lbl">—</div>
</template>
