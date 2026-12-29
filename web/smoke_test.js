// Node smoke test for the memory-only WebAssembly module. It checks the
// exported C ABI without requiring copyrighted wavetable ROM files.
const fs = require('fs');
const path = require('path');

const modulePath = path.resolve(process.argv[2] || 'build-emscripten/native/sxg_native_wasm.js');
if (!fs.existsSync(modulePath)) {
  console.error('missing wasm module:', modulePath);
  process.exit(1);
}
const factory = require(modulePath);
factory().then((Module) => {
  const required = [
    '_sxg_wasm_create', '_sxg_wasm_create_with_options',
    '_sxg_wasm_create_with_config', '_sxg_wasm_create_adopt_with_config',
    '_sxg_wasm_dispose',
    '_sxg_wasm_render', '_sxg_wasm_midi_duration', '_sxg_wasm_last_error',
    '_sxg_wasm_is_sgp2', '_sxg_wasm_plugin_status',
    '_sxg_wasm_live_start', '_sxg_wasm_live_midi', '_sxg_wasm_live_render',
    '_sxg_wasm_live_stop'
  ];
  for (const name of required) {
    if (typeof Module[name] !== 'function') {
      throw new Error('missing export ' + name);
    }
  }
  const bad = Module._sxg_wasm_create(0, 0, 0, 0, 44100, 128);
  if (bad !== 0) throw new Error('invalid create unexpectedly succeeded');
  const badOptions = Module._sxg_wasm_create_with_options(0, 0, 0, 0, 44100, 128, 1, 1);
  if (badOptions !== 0) throw new Error('invalid options create unexpectedly succeeded');
  const badConfig = Module._sxg_wasm_create_with_config(0, 0, 0, 0, 44100, 128, 31);
  if (badConfig !== 0) throw new Error('invalid config create unexpectedly succeeded');
  const msg = Module.ccall('sxg_wasm_last_error', 'string', []);
  if (!msg) throw new Error('last error was not populated');
  if (Module._sxg_wasm_midi_duration(0, 0) >= 0) {
    throw new Error('invalid MIDI duration unexpectedly succeeded');
  }
  if (Module._sxg_wasm_plugin_status(0) !== 0) {
    throw new Error('null handle plugin status was non-zero');
  }
  if (Module._sxg_wasm_live_start(0) >= 0) {
    throw new Error('null handle live start unexpectedly succeeded');
  }
  if (Module._sxg_wasm_live_midi(0, 0, 0) >= 0) {
    throw new Error('null handle live MIDI unexpectedly succeeded');
  }
  if (Module._sxg_wasm_live_render(0, 64, 0) >= 0) {
    throw new Error('null handle live render unexpectedly succeeded');
  }
  console.log('wasm smoke OK:', path.basename(modulePath), 'exports=' + required.length);
}).catch((err) => {
  console.error(err && err.stack ? err.stack : String(err));
  process.exit(1);
});
