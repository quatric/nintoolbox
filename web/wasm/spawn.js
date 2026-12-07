// Emscripten JS library for project/src/wasm-spawn.h: runs on the main
// runtime thread (the runner worker) while the calling pthread waits, asks
// Module.ntSpawn (web/site/runner.js) to run the tool, copies its output into
// the request and lets the pthread go on.
addToLibrary({
  wasm_spawn_js__deps: ["malloc", "emscripten_proxy_finish"],
  wasm_spawn_js: (ctx, req) => {
    // struct wasm_spawn_req { char **argv; char *cwd; int code; u8 *out; int out_len; u8 *err; int err_len; }
    const u32 = (off) => HEAPU32[(req + off) >> 2];
    const argv = [];
    for (let p = u32(0); HEAPU32[p >> 2]; p += 4) argv.push(UTF8ToString(HEAPU32[p >> 2]));
    const cwd = UTF8ToString(u32(4));
    const put = (bytes, off) => {
      const p = _malloc(bytes.length || 1);
      HEAPU8.set(bytes, p);
      HEAPU32[(req + off) >> 2] = p;
      HEAP32[(req + off + 4) >> 2] = bytes.length;
    };
    Promise.resolve()
      .then(() => Module.ntSpawn(argv, cwd))
      .then(
        (r) => {
          HEAP32[(req + 8) >> 2] = r.code;
          put(r.out, 12);
          put(r.err, 20);
        },
        (e) => {
          HEAP32[(req + 8) >> 2] = 127;
          put(new Uint8Array(0), 12);
          put(new TextEncoder().encode(`${argv[0]}: ${e}\n`), 20);
        }
      )
      .then(() => _emscripten_proxy_finish(ctx));
  },
});
