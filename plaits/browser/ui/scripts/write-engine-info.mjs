// Writes src/data/engineInfo.ts (hover help per engine) from scripts/engine-info.json
// (edit that, then rerun this). The JSON is a list of
// per-implementation descriptions:
//   [{ slots: [engine, ...], algorithm, harmonics, timbre, morph, outAux,
//      accent, internals: [{ k, name, description }], perEngine?: [{ engine, note }] }]
// Checks every engine 0..23 is covered and that each internal's index and
// name match the parameter schema (src/data/plaits-params.json).
//
//   node scripts/write-engine-info.mjs [scripts/engine-info.json]
import { readFileSync, writeFileSync } from 'node:fs'
import { dirname, resolve } from 'node:path'
import { fileURLToPath } from 'node:url'

const here = dirname(fileURLToPath(import.meta.url))
const input = JSON.parse(readFileSync(process.argv[2] ?? resolve(here, "engine-info.json"), "utf8"))
const schema = JSON.parse(readFileSync(resolve(here, '../src/data/plaits-params.json'), 'utf8'))
const params = new Map((schema.parameters ?? schema).map((p) => [p.id, p]))
const internalName = (engine, k) => params.get(2000 + 16 * engine + k)?.name.replace(/ \(.+\)$/, '')

const problems = []
const out = {}
for (const entry of input) {
  for (const engine of entry.slots) {
    const internals = []
    for (let k = 0; k < 12; k++) {
      const name = internalName(engine, k)
      if (!name) continue
      const found = entry.internals.find((i) => i.k === k)
      if (!found) problems.push(`engine ${engine}: no description for internal ${k} "${name}"`)
      else if (found.name.replace(/ \(.+\)$/, '') !== name) problems.push(`engine ${engine}: internal ${k} is "${name}", description says "${found.name}"`)
      internals[k] = found?.description ?? ''
    }
    const extra = entry.internals.filter((i) => !internalName(engine, i.k))
    for (const i of extra) problems.push(`engine ${engine}: described internal ${i.k} "${i.name}" does not exist`)
    const note = entry.perEngine?.find((p) => p.engine === engine)?.note
    out[engine] = {
      algorithm: entry.algorithm,
      harmonics: entry.harmonics,
      timbre: entry.timbre,
      morph: entry.morph,
      outAux: entry.outAux,
      accent: entry.accent,
      internals,
      ...(note ? { perEngine: { [engine]: note } } : {}),
    }
  }
}
for (let engine = 0; engine < 24; engine++) if (!out[engine]) problems.push(`engine ${engine}: not described`)
if (problems.length) {
  console.error(problems.join('\n'))
  process.exit(1)
}

const body = `// Hover help per engine, written from each engine's DSP source
// (scripts/write-engine-info.mjs). Indexed by engine; internals by k.
export interface EngineInfo {
  algorithm: string
  harmonics: string
  timbre: string
  morph: string
  outAux: string
  accent: string
  /** By internal index k. */
  internals: string[]
  /** Extra sentence for engine slots sharing this implementation. */
  perEngine?: Record<number, string>
}

export const ENGINE_INFO: Record<number, EngineInfo> = ${JSON.stringify(out, null, 2)}
`
writeFileSync(resolve(here, '../src/data/engineInfo.ts'), body)
console.log(`wrote engine info for ${Object.keys(out).length} engines`)
