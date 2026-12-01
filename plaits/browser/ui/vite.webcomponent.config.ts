import vue from '@vitejs/plugin-vue'
import { cpSync, mkdirSync } from 'node:fs'
import { resolve } from 'node:path'
import { defineConfig } from 'vite'

export default defineConfig({
  plugins: [
    vue(),
    {
      name: 'plaits-editor-distribution',
      closeBundle() {
        const out = resolve('dist-webcomponent')
        mkdirSync(out, { recursive: true })
        cpSync('types/plaits-editor.d.ts', resolve(out, 'plaits-editor.d.ts'))
        cpSync('src/data/plaits-params.json', resolve(out, 'plaits-params.json'))
      },
    },
  ],
  publicDir: false,
  define: { 'process.env.NODE_ENV': JSON.stringify('production') },
  build: {
    outDir: 'dist-webcomponent',
    lib: {
      entry: resolve('src/webcomponent.ts'),
      formats: ['es'],
      fileName: () => 'plaits-editor.js',
    },
  },
})
