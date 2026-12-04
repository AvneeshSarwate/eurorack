<script setup lang="ts">
import { computed, inject } from 'vue'
import EnvCard from './components/EnvCard.vue'
import InfoBox from './components/InfoBox.vue'
import InternalsTab from './components/InternalsTab.vue'
import Knob from './components/Knob.vue'
import LfoCard from './components/LfoCard.vue'
import MatrixTab from './components/MatrixTab.vue'
import Seg from './components/Seg.vue'
import Stepper from './components/Stepper.vue'
import { BANKS, ENGINES } from './engines'
import { cents, decibels, ms, outAux, pct, semis } from './format'
import { P } from './model'
import { FACTORY_PRESETS } from './presets'
import { editorKey } from './store'
import { unusedControls } from './usage'

const store = inject(editorKey)!
const engine = computed(() => store.values[P.engine])
const meta = computed(() => ENGINES[engine.value])
const poly = computed(() => store.values[P.voiceMode] === 0)
const voiceCount = computed(() => (poly.value ? store.values[P.voices] : 1))
const subtitle = computed(() => {
  const mode = poly.value ? `${store.values[P.voices]}-voice poly` : store.values[P.voiceMode] === 1 ? 'Mono' : 'Legato'
  return `${mode} · ${meta.value.short}`
})
const unused = computed(() => unusedControls(store.values))
const off = (id: number) => unused.value.params.has(id)
const why = (id: number) => unused.value.params.get(id)
const knownPreset = computed(() => FACTORY_PRESETS.some((p) => p.name === store.presetName.value))
const tabs = [['matrix', 'Matrix'], ['mod', 'Mod Sources'], ['int', 'Internals']] as const

// Undo/redo keys go to the host's history (the element owns none). Text
// fields keep their own text undo.
function historyKey(event: KeyboardEvent) {
  if (!(event.metaKey || event.ctrlKey) || event.altKey) return
  const key = event.key.toLowerCase()
  const action = key === 'z' ? (event.shiftKey ? 'redo' : 'undo') : key === 'y' && event.ctrlKey && !event.metaKey ? 'redo' : null
  if (!action) return
  const el = event.target as HTMLElement | null
  if (el && (el.tagName === 'INPUT' || el.tagName === 'TEXTAREA' || el.isContentEditable)) return
  event.preventDefault()
  store.requestHistory(action)
}

function choosePreset(event: Event) {
  const chosen = FACTORY_PRESETS[Number((event.target as HTMLSelectElement).value)]
  if (chosen) store.applyPreset(chosen)
}
</script>

<template>
  <div class="scroller" @keydown="historyKey">
    <div class="device">
      <div class="titlebar">
        <span class="onoff" aria-hidden="true"></span>
        <h1>Plaits</h1>
        <span class="lbl">{{ subtitle }}</span>
        <span class="sp"></span>
        <select aria-label="Patch" @change="choosePreset">
          <option v-if="!knownPreset" selected>{{ store.presetName.value }}</option>
          <option
            v-for="(preset, i) in FACTORY_PRESETS"
            :key="preset.name"
            :value="i"
            :selected="preset.name === store.presetName.value"
          >{{ preset.name }}</option>
        </select>
        <span class="voicedots" aria-hidden="true">
          <i v-for="n in voiceCount" :key="n" :class="{ on: n <= store.activity.value }"></i>
        </span>
        <span class="lbl">MIDI</span>
        <Seg :id="P.midiMode" :options="[[0, 'MPE'], [1, 'Standard']]" />
        <template v-if="store.history.value">
          <button class="pill" :disabled="!store.history.value.canUndo" aria-label="Undo"
            :title="store.history.value.undoLabel ? `Undo ${store.history.value.undoLabel}` : 'Undo'"
            @click="store.requestHistory('undo')">↶</button>
          <button class="pill" :disabled="!store.history.value.canRedo" aria-label="Redo"
            :title="store.history.value.redoLabel ? `Redo ${store.history.value.redoLabel}` : 'Redo'"
            @click="store.requestHistory('redo')">↷</button>
        </template>
        <button class="pill" @click="store.applyPreset(FACTORY_PRESETS[0])">Init</button>
      </div>

      <div class="editor">
        <section class="sec">
          <h2><span>Engine</span><span>{{ engine }} / 23</span></h2>
          <div class="banks">
            <div v-for="bank in BANKS" :key="bank.label" class="bank">
              <span class="bl">{{ bank.label }}</span>
              <button
                v-for="i in bank.engines"
                :key="i"
                class="eb"
                :aria-pressed="i === engine"
                :title="`${i} · ${ENGINES[i].short}`"
                @pointerenter="store.setHover({ kind: 'algorithm', engine: i })"
                @pointerleave="store.setHover({ kind: 'algorithm', engine: i }, true)"
                @click="store.set(P.engine, i)"
              >{{ i }}</button>
            </div>
          </div>
          <div class="engname">
            <b>{{ meta.short }}</b>
            <span
              class="infoicon"
              tabindex="0"
              role="img"
              :aria-label="`How ${meta.short} works`"
              @pointerenter="store.setHover({ kind: 'algorithm', engine })"
              @pointerleave="store.setHover({ kind: 'algorithm', engine }, true)"
              @focus="store.setHover({ kind: 'algorithm', engine })"
              @blur="store.setHover({ kind: 'algorithm', engine }, true)"
            >i</span>
          </div>
          <div class="row spread">
            <Knob :id="P.harmonics" name="Harmonics" :sub="meta.harmonics" size="big" :display="pct" :target="1" />
            <Knob :id="P.timbre" name="Timbre" :sub="meta.timbre" size="big" :display="pct" :target="2" />
            <Knob :id="P.morph" name="Morph" :sub="meta.morph" size="big" :display="pct" :target="3" />
          </div>
          <div class="row spread">
            <Knob :id="P.coarse" name="Coarse" :display="semis" :target="0" :ring-scale="0.5" />
            <Knob :id="P.fine" name="Fine" :display="cents" />
            <Knob :id="P.outAux" name="Out ⇄ Aux" :display="outAux" :target="5" :ring-scale="0.5" />
            <Knob :id="P.level" name="Level" :display="decibels" :target="4" />
          </div>
          <InfoBox scope="main" :placeholder="`Hover a knob for what it does on ${meta.short}, or the i for how the engine works.`" />
        </section>

        <section class="sec">
          <h2>Voice</h2>
          <div class="field"><span class="lbl">Note behaviour</span><Seg :id="P.noteMode" :options="[[0, 'Strike'], [1, 'Drone']]" /></div>
          <div class="field"><span class="lbl">Low-pass gate</span><Seg :id="P.lpgMode" :options="[[0, 'Vactrol'], [1, 'Clean VCA'], [2, 'Off']]" /></div>
          <div class="row">
            <Knob :id="P.lpgColour" name="Colour" sub="VCF → VCA" :display="pct" :target="7"
              :disabled="off(P.lpgColour)" :disabled-title="why(P.lpgColour)" />
            <Knob :id="P.lpgDecay" name="Decay" sub="LPG tail" :display="pct" :target="8"
              :disabled="off(P.lpgDecay)" :disabled-title="why(P.lpgDecay)" />
            <Knob :id="P.accent" name="Accent" sub="base" :display="pct" :target="6"
              :disabled="off(P.accent)" :disabled-title="why(P.accent)" />
          </div>
          <div class="field"><span class="lbl">Voicing</span><Seg :id="P.voiceMode" :options="[[0, 'Poly'], [1, 'Mono'], [2, 'Legato']]" /></div>
          <div class="row">
            <Stepper :id="P.voices" label="Voices" :disabled="!poly" />
            <Knob :id="P.glide" name="Glide" curve="pow" :display="ms"
              :disabled="off(P.glide)" :disabled-title="why(P.glide)" />
          </div>
          <div class="row">
            <Stepper :id="P.bendRange" label="Bend range" />
            <div class="field">
              <span class="lbl">Tempo</span>
              <input
                class="num"
                type="number"
                min="20"
                max="300"
                step="1"
                :value="store.values[P.tempo]"
                aria-label="Tempo"
                @change="store.set(P.tempo, Number(($event.target as HTMLInputElement).value))"
              />
            </div>
          </div>
        </section>

        <section class="sec">
          <div class="tabs" role="tablist">
            <button
              v-for="[key, label] in tabs"
              :key="key"
              role="tab"
              :aria-selected="store.tab.value === key"
              @click="store.tab.value = key"
            >{{ label }}</button>
          </div>
          <div class="tabbody">
            <MatrixTab v-if="store.tab.value === 'matrix'" />
            <div v-else-if="store.tab.value === 'mod'" class="modgrid">
              <EnvCard v-for="(name, e) in ['Amp', 'Env 2', 'Env 3']" :key="name" :index="e" :name="name" />
              <LfoCard v-for="l in [0, 1]" :key="l" :index="l" />
            </div>
            <InternalsTab v-else />
          </div>
        </section>
      </div>
    </div>
  </div>
</template>
