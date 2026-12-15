// Runs one nintoolbox command line in a fresh WebAssembly instance.
//
// The page starts one runner for the command the user asked for.  When that
// tool passes work through to another one (wszst -> wit, ndstool, ctrtool,
// mobipeg, ...; see project/src/wasm-spawn.h), the instance's pthread blocks
// and Module.ntSpawn below runs the other tool in a child runner, syncing the
// files under /work and /tmp both ways.  Children start their own children,
// so passthroughs nest like they do natively.  The files the user dropped are
// mounted read-only (WORKERFS) at /work/in in every instance, never copied.
"use strict";

const SHARED_DIRS = ["/work", "/tmp"];
const INPUT_DIR = "/work/in";
let tools = {}; // tool name -> file stem in the site (tools.json): <stem>.js + <stem>.wasm
let base = ""; // the site's URL
let modules = {}; // file stem -> WebAssembly.Module, compiled on first use and handed to children
let isTop = false;
const factories = {};
const store = new Map(); // path -> Uint8Array: what the parent last sent (children only)
let child = null;

const enc = (s) => new TextEncoder().encode(s);
const post = (msg, transfer = []) => self.postMessage(msg, transfer);
const parentDir = (p) => p.slice(0, p.lastIndexOf("/")) || "/";
const mtime = (node) => +(node.mtime ?? node.timestamp ?? 0);

function walk(FS, dir, files = [], dirs = null) {
  let names;
  try { names = FS.readdir(dir); } catch { return files; }
  for (const n of names) {
    if (n === "." || n === "..") continue;
    const p = `${dir}/${n}`;
    if (p === INPUT_DIR) continue;
    const st = FS.lstat(p);
    if (FS.isDir(st.mode)) { dirs?.push(p); walk(FS, p, files, dirs); } else if (FS.isFile(st.mode)) files.push(p);
  }
  return files;
}

const glueURL = (stem) => new URL(`${stem}.js?v=dev`, base).href;

async function load(name) {
  const stem = tools[name];
  if (!stem) return null;
  if (stem.startsWith("py:")) return { stem, py: stem.slice(3) };
  if (!factories[stem]) {
    self.createNintoolbox = self.createMobipeg = undefined;
    importScripts(glueURL(stem));
    factories[stem] = self.createNintoolbox || self.createMobipeg; // mobipeg's ffmpeg keeps its own name
  }
  modules[stem] ||= await WebAssembly.compileStreaming(fetch(new URL(`${stem}.wasm?v=dev`, base)));
  return { stem, make: factories[stem] };
}

// A child runner, reused for every passthrough of this runner's instance.
function childRunner() {
  if (child) return child;
  const w = new Worker(self.location.href);
  const waiting = [];
  w.onmessage = ({ data }) => waiting.shift()?.(data);
  w.onerror = (e) => waiting.shift()?.({ code: 127, out: new Uint8Array(0), err: enc(`runner: ${e.message}\n`), files: [], removed: [] });
  w.postMessage({ type: "init", tools, base, modules, top: false });
  child = {
    call: (req, transfer) => new Promise((resolve) => { waiting.push(resolve); w.postMessage({ type: "run", ...req }, transfer); }),
  };
  return child;
}

// Module.ntSpawn: run ARGV in a child runner with this instance's files.
function hashBytes(buf, len) {
  let h1 = 0x811c9dc5, h2 = 0x9e3779b9;
  if (!buf) return "0:0";
  for (let i = 0; i < len; i++) {
    const b = buf[i];
    h1 = Math.imul(h1 ^ b, 0x01000193) >>> 0;
    h2 = Math.imul(h2 + b + (i & 255), 0x85ebca6b) >>> 0;
  }
  return `${h1}:${h2}`;
}

function spawner(getFS, inputs) {
  const sent = new Map(); // path -> { size, hash } as the child has it
  let reset = true;
  return async (argv, cwd) => {
    const FS = getFS();
    const files = [], transfer = [], present = new Set(), dirs = [];
    for (const d of SHARED_DIRS) {
      for (const p of walk(FS, d, [], dirs)) {
        present.add(p);
        const node = FS.lookupPath(p).node;
        const s = sent.get(p);
        const hash = hashBytes(node.contents, node.usedBytes);
        if (s && s.size === node.usedBytes && s.hash === hash) continue;
        const data = node.contents ? node.contents.slice(0, node.usedBytes) : new Uint8Array(0);
        files.push({ path: p, data });
        transfer.push(data.buffer);
        sent.set(p, { size: node.usedBytes, hash });
      }
    }
    const removed = [...sent.keys()].filter((p) => !present.has(p));
    for (const p of removed) sent.delete(p);
    const res = await childRunner().call({ argv, cwd, files, removed, dirs, inputs, reset }, transfer);
    reset = false;
    for (const f of res.files) {
      try { FS.mkdirTree(parentDir(f.path)); } catch {}
      FS.writeFile(f.path, f.data);
      const node = FS.lookupPath(f.path).node;
      sent.set(f.path, { size: node.usedBytes, hash: hashBytes(node.contents, node.usedBytes) });
    }
    for (const p of res.removed) {
      try { FS.unlink(p); } catch {}
      sent.delete(p);
    }
    return res;
  };
}

async function run(req) {
  if (req.reset) store.clear();
  for (const p of req.removed || []) store.delete(p);
  for (const f of req.files || []) store.set(f.path, f.data);
  const name = String(req.argv[0]).split("/").pop().replace(/\.exe$/i, "");
  const tool = await load(name);
  if (!tool) {
    const err = enc(`${name}: not available in the web version\n`);
    if (isTop) post({ type: "log", text: String.fromCharCode(...err), stream: "err" });
    return { code: 127, out: new Uint8Array(0), err, files: [], removed: [] };
  }

  // The top-level run streams its output to the page; a passthrough hands its
  // raw bytes back to the tool that ran it, which prints or parses them.
  const out = [], err = [], line = { out: [], err: [] };
  const flush = (k) => {
    if (!line[k].length) return;
    post({ type: "log", text: new TextDecoder().decode(new Uint8Array(line[k])), stream: k });
    line[k] = [];
  };
  const sink = (k, arr) => (c) => {
    if (c === null) return;
    c &= 255;
    if (!isTop) arr.push(c);
    else if (c === 10 || c === 13) flush(k);
    else line[k].push(c);
  };

  let M;
  const code = tool.py ? await runPython(tool.py, req, sink("out", out), sink("err", err), (fs) => { M = { FS: fs }; })
    : await new Promise((resolve) => {
    const Module = {
      arguments: req.argv.slice(1).map(String),
      thisProgram: `/nt/bin/${name}`,
      mainScriptUrlOrBlob: glueURL(tool.stem), // for its pthread workers
      stdin: () => null,
      stdout: sink("out", out),
      stderr: sink("err", err),
      preRun: [(m) => {
        const mod = m || Module;
        if (mod.ENV) Object.assign(mod.ENV, { PATH: "/nt/bin", HOME: "/work", TMPDIR: "/tmp", TERM: "dumb" });
        setupFiles(mod.FS, mod.WORKERFS, req);
      }],
      ntSpawn: null,
      onExit: (c) => resolve(c),
      onAbort: (what) => { err.push(...enc(`${name} aborted: ${what}\n`)); resolve(134); },
      instantiateWasm(imports, done) {
        const mod = modules[tool.stem];
        WebAssembly.instantiate(mod, imports).then((inst) => done(inst, mod));
        return {};
      },
    };
    Module.ntSpawn = spawner(() => M.FS, req.inputs || []);
    M = Module;
    Promise.resolve(tool.make(Module)).then((inst) => { M = inst || Module; }, (e) => {
      err.push(...enc(`${name}: ${e}\n`));
      resolve(1);
    });
  });
  flush("out");
  flush("err");
  if (isTop && err.length) post({ type: "log", text: new TextDecoder().decode(new Uint8Array(err)), stream: "err" });

  // What the run created, changed or deleted (relative to what it was given).
  const FS = M.FS, files = [], transfer = [], seen = new Set();
  for (const d of SHARED_DIRS) {
    for (const p of walk(FS, d)) {
      seen.add(p);
      const node = FS.lookupPath(p).node;
      const old = store.get(p);
      if (old && node.usedBytes === old.length && node.contents && sameBytes(node.contents, old, node.usedBytes)) continue;
      const data = node.contents ? node.contents.slice(0, node.usedBytes) : new Uint8Array(0);
      files.push({ path: p, data });
      if (isTop) transfer.push(data.buffer);
      else store.set(p, data); // the parent gets a copy; the next run only sends what changed
    }
  }
  const removed = [...store.keys()].filter((p) => !seen.has(p));
  for (const p of removed) store.delete(p);
  return { code, out: new Uint8Array(out), err: new Uint8Array(err), files, removed, transfer };
}

// The files a run sees: the shared dirs as the parent last sent them, the
// user's inputs (read-only, not copied) and the files it may change.
function setupFiles(FS, WORKERFS, req) {
  FS.mkdirTree("/nt/bin");
  for (const t of Object.keys(tools)) FS.writeFile(`/nt/bin/${t}`, "", { mode: 0o755 });
  for (const d of [...SHARED_DIRS, ...(req.dirs || [])]) FS.mkdirTree(d);
  if (req.inputs?.length) {
    FS.mkdirTree(INPUT_DIR);
    if (WORKERFS) FS.mount(WORKERFS, { files: req.inputs }, INPUT_DIR);
    else for (const f of req.inputs) FS.writeFile(`${INPUT_DIR}/${f.name}`, new Uint8Array(new FileReaderSync().readAsArrayBuffer(f)));
  }
  for (const c of req.copy || []) { // files the tool may change (Pack's folder): real copies
    FS.mkdirTree(parentDir(c.path));
    FS.writeFile(c.path, new Uint8Array(new FileReaderSync().readAsArrayBuffer(c.file)));
  }
  for (const [p, data] of store) {
    FS.mkdirTree(parentDir(p));
    FS.writeFile(p, data);
  }
  FS.mkdirTree(req.cwd);
  FS.chdir(req.cwd);
}

// Python tools (nsz) run in Pyodide, loaded once per runner. Its file system
// outlives a run, so each run starts from empty shared dirs, like a fresh
// WebAssembly instance does.
let pyodide = null, pyConf = null;
const PY_PRELUDE = `
import multiprocessing, queue, threading, types
class _Manager:  # nsz shares work between processes; Pyodide has just this one
    def list(self, *a): return list(*a)
    def Queue(self): return queue.Queue()
    def Value(self, t, v): return types.SimpleNamespace(value=v)
    def Lock(self): return threading.Lock()
multiprocessing.Manager = _Manager
multiprocessing.Value = lambda t, v, **k: types.SimpleNamespace(value=v)
multiprocessing.Lock = multiprocessing.RLock = threading.Lock
multiprocessing.cpu_count = lambda: 1
`;
async function runPython(name, req, out, err, setFS) {
  const pyBase = new URL("py/", base).href;
  if (!pyodide) {
    pyConf = await (await fetch(pyBase + "py.json")).json();
    importScripts(pyBase + "pyodide.js");
    pyodide = await loadPyodide({ indexURL: pyBase });
    await pyodide.loadPackage(pyConf.wheels.map((w) => pyBase + w));
    pyodide.runPython(PY_PRELUDE);
  }
  const conf = pyConf.tools[name], FS = pyodide.FS;
  const dir = `/nt/py/${name}`;
  if (!FS.analyzePath(dir).exists) {
    const zip = await (await fetch(pyBase + conf.zip)).arrayBuffer();
    pyodide.unpackArchive(zip, "zip", { extractDir: dir });
  }
  for (const d of SHARED_DIRS) rmTree(FS, d);
  setupFiles(FS, FS.filesystems.WORKERFS, req);
  setFS(FS);
  const writer = (put) => ({ write: (buf) => { for (const c of buf) put(c); return buf.length; } });
  pyodide.setStdout(writer(out));
  pyodide.setStderr(writer(err));
  pyodide.globals.set("ARGV", pyodide.toPy([`${dir}/${conf.script}`, ...req.argv.slice(1).map(String)]));
  let code;
  try {
    code = pyodide.runPython(`
import os, sys, runpy
sys.argv = list(ARGV)
os.environ.update(HOME="/work", TMPDIR="/tmp", TERM="dumb")
sys.path.insert(0, os.path.dirname(sys.argv[0]))
code = 0
try:
    runpy.run_path(sys.argv[0], run_name="__main__")
except SystemExit as e:
    code = e.code if isinstance(e.code, int) else (0 if e.code is None else 1)
finally:
    sys.path.pop(0)
    sys.stdout.flush(); sys.stderr.flush()
code`);
  } catch (e) {
    for (const c of enc(`${name}: ${e.message || e}\n`)) err(c);
    code = 1;
  }
  try { FS.unmount(INPUT_DIR); } catch {}
  FS.chdir("/");
  return code;
}

function rmTree(FS, dir) {
  if (!FS.analyzePath(dir).exists) return;
  for (const n of FS.readdir(dir)) {
    if (n === "." || n === "..") continue;
    const p = `${dir}/${n}`;
    if (p === INPUT_DIR) { try { FS.unmount(p); } catch {} }
    const st = FS.lstat(p);
    if (FS.isDir(st.mode)) { rmTree(FS, p); FS.rmdir(p); } else FS.unlink(p);
  }
}

function sameBytes(a, b, n) {
  if (a === b) return true;
  for (let i = 0; i < n; i++) if (a[i] !== b[i]) return false;
  return true;
}

self.onmessage = ({ data }) => {
  if (data.type === "init") {
    tools = data.tools;
    base = data.base;
    modules = data.modules || {};
    isTop = data.top;
  } else if (data.type === "run") {
    run(data).then(
      (r) => {
        const { transfer = [], ...res } = r; // a missing tool's result has nothing to transfer
        post({ type: isTop ? "done" : "result", ...res }, [res.out.buffer, res.err.buffer, ...transfer]);
      },
      (e) => post({ type: isTop ? "done" : "result", code: 1, out: new Uint8Array(0), err: enc(String(e?.stack || e)), files: [], removed: [] })
    );
  }
};
