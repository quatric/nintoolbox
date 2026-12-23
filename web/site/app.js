// nintoolbox web UI: builds the same command lines as the desktop GUI and runs
// them with runner.js (one worker per run; passthroughs nest inside it).
"use strict";
const $ = (s) => document.querySelector(s);
const $$ = (s) => [...document.querySelectorAll(s)];
const OUT = "/work/out";
let tools = {}; // tool name -> file stem (tools.json)
let worker = null;
let lastOutputs = [];

// ── theme, tabs, drop zones ─────────────────────────────────────────────────
const THEMES = ["auto", "light", "dark"];
function setTheme(t) {
  document.documentElement.dataset.theme = t;
  localStorage.setItem("theme", t);
  $("#theme").title = `Theme: ${t}`;
  $("#theme").textContent = { auto: "◐", light: "☀", dark: "☾" }[t];
}
$("#theme").onclick = () => setTheme(THEMES[(THEMES.indexOf(document.documentElement.dataset.theme) + 1) % 3]);
setTheme(document.documentElement.dataset.theme);

function showTab(name) {
  for (const b of $$(".tabs button")) b.setAttribute("aria-selected", String(b.dataset.tab === name));
  for (const p of $$(".panel")) p.hidden = p.dataset.panel !== name;
  history.replaceState(null, "", `#${name}`);
}
for (const b of $$(".tabs button")) b.onclick = () => showTab(b.dataset.tab);
if (location.hash && $(`.tabs [data-tab="${location.hash.slice(1)}"]`)) showTab(location.hash.slice(1));

for (const zone of $$(".drop")) {
  const input = zone.querySelector("input"), label = zone.querySelector("span"), hint = label.textContent;
  const show = () => {
    const n = input.files.length;
    zone.classList.toggle("has", n > 0);
    label.textContent = !n ? hint
      : input.webkitdirectory ? `${input.files[0].webkitRelativePath.split("/")[0]}/ (${n} files)`
      : n === 1 ? `${input.files[0].name} (${fmtSize(input.files[0].size)})` : `${n} files`;
    input.dispatchEvent(new Event("picked"));
  };
  input.addEventListener("change", show);
  zone.addEventListener("dragover", (e) => { e.preventDefault(); zone.classList.add("over"); });
  zone.addEventListener("dragleave", () => zone.classList.remove("over"));
  zone.addEventListener("drop", (e) => {
    e.preventDefault();
    zone.classList.remove("over");
    if (input.webkitdirectory) return; // folders: use the picker, which keeps the paths
    input.files = e.dataTransfer.files;
    show();
  });
}

// ── console ──────────────────────────────────────────────────────────────────
const con = $("#console");
function print(text, cls) {
  const span = document.createElement("span");
  if (cls) span.className = cls;
  span.textContent = text.endsWith("\n") ? text : text + "\n";
  con.append(span);
  while (con.childNodes.length > 4000) con.firstChild.remove();
  con.scrollTop = con.scrollHeight;
}
$("#clear").onclick = () => { con.textContent = ""; };
function status(text, state = "") {
  $("#status").textContent = text;
  $(".status").className = `status ${state}`;
  $("#busy").hidden = state !== "busy";
  titleStatus(text, state);
}

// ── page title: shows a run's progress, so it can be followed from another tab ──
const title = { base: document.title, app: "nintoolbox", state: "", text: "", pct: null, dur: 0, t0: 0, timer: 0, done: false };
function showTitle() {
  const t = title;
  if (t.state === "busy") {
    const s = Math.floor((performance.now() - t.t0) / 1000);
    const lead = t.pct != null ? `${t.pct}%` : `⏳ ${Math.floor(s / 60)}:${String(s % 60).padStart(2, "0")}`;
    document.title = `${lead} ${t.text} | ${t.app}`;
  } else if (t.done && document.hidden) document.title = `${t.state === "ok" ? "✓" : "✗"} ${t.text} | ${t.app}`;
  else document.title = t.base;
}
function titleStatus(text, state) {
  const t = title;
  if (state === "busy" && t.state !== "busy") { t.t0 = performance.now(); clearInterval(t.timer); t.timer = setInterval(showTitle, 1000); }
  if (state === "busy" && text !== t.text) { t.pct = null; t.dur = 0; }
  if (state !== "busy") { clearInterval(t.timer); t.done = t.state === "busy"; }
  t.state = state;
  t.text = text;
  showTitle();
}
// ffmpeg's "Duration:" then "time=" lines, or a line starting with a percentage (wit).
function titleLog(line) {
  const t = title;
  if (t.state !== "busy") return;
  const hms = (m) => +m[1] * 3600 + +m[2] * 60 + +m[3];
  let m = line.match(/Duration: (\d+):(\d\d):(\d\d(?:\.\d+)?)/);
  if (m) t.dur = hms(m);
  else if ((m = line.match(/time=(\d+):(\d\d):(\d\d(?:\.\d+)?)/)) && t.dur) t.pct = Math.min(99, Math.floor((hms(m) / t.dur) * 100));
  else if ((m = line.match(/^\s*(\d{1,3})(?:\.\d+)?%/))) t.pct = Math.min(99, +m[1]);
  else return;
  showTitle();
}
document.addEventListener("visibilitychange", () => { if (!document.hidden) { title.done = false; showTitle(); } });
const fmtSize = (n) => n < 1024 ? `${n} B` : n < 1 << 20 ? `${(n / 1024).toFixed(1)} KB` : n < 1 << 30 ? `${(n / 1048576).toFixed(1)} MB` : `${(n / 1073741824).toFixed(2)} GB`;

// ── command lines (kept in step with nintoolbox.py) ─────────────────────────
const stem = (name) => name.replace(/\.[^./]+$/, "");
const inPath = (f) => `/work/in/${f.name}`;
const radio = (name) => $(`input[name="${name}"]:checked`).value;
function split(s) { // shell-like word splitting with quotes
  const out = [];
  s.replace(/"([^"]*)"|'([^']*)'|(\S+)/g, (_, a, b, c) => out.push(a ?? b ?? c));
  return out;
}
const files = (id) => [...$(id).files];
const KEY_PLACES = { "prod.keys": ".switch", "title.keys": ".switch", "seeddb.bin": ".3ds", "keys.txt": ".wiiu" };

// Each builder returns the jobs to run: { argv, inputs, copy }.
const builders = {
  unpack() {
    const keys = files("#un-keys").map((f) => ({ path: `/work/${KEY_PLACES[f.name] || ".switch"}/${f.name}`, file: f }));
    return files("#un-in").map((f) => ({
      argv: ["wszst", "XX", "-o", ...($("#un-auto").checked ? ["-a"] : []), "-d", `${OUT}/${stem(f.name)}.d`,
        ...split($("#un-extra").value), "--", inPath(f)],
      inputs: [f], copy: keys,
    }));
  },
  pack() {
    const list = files("#pk-in");
    if (!list.length) return [];
    const top = list[0].webkitRelativePath.split("/")[0];
    const name = $("#pk-name").value.trim() || top.replace(/\.d$/, "") || "packed";
    return [{
      argv: ["wszst", "CREATE", "-o", "-d", `${OUT}/${name}`, ...split($("#pk-extra").value), "--", `/work/pack/${top}`],
      inputs: [], copy: list.map((f) => ({ path: `/work/pack/${f.webkitRelativePath}`, file: f })),
    }];
  },
  textures() {
    const enc = radio("tx-mode") === "encode", fmt = $("#tx-fmt").value;
    return files("#tx-in").map((f) => ({
      argv: ["wimgt", enc ? "ENCODE" : "DECODE", "-o", ...split($("#tx-extra").value), inPath(f),
        "--dest", `${OUT}/${stem(f.name)}.${enc ? fmt : "png"}`],
      inputs: [f],
    }));
  },
  models() {
    const enc = radio("md-mode") === "encode", fmt = $("#md-fmt").value;
    return files("#md-in").map((f) => ({
      argv: ["wmdlt", enc ? "ENCODE" : "DECODE", "-o", ...split($("#md-extra").value), inPath(f),
        "--dest", `${OUT}/${stem(f.name)}.${enc ? fmt : "glb"}`],
      inputs: [f],
    }));
  },
  audio() {
    const op = $("#au-op").value, fmt = $("#au-fmt").value, extra = split($("#au-extra").value);
    return files("#au-in").map((f) => {
      const s = `${OUT}/${stem(f.name)}`;
      const argv = {
        to_wav: ["wbrstm", "to_wav", inPath(f), `${s}.wav`, ...extra],
        from_wav: ["wbrstm", "from_wav", inPath(f), `${s}.${fmt}`, ...(fmt === "brstm" ? [] : [`--${fmt}`]), ...extra],
        to_midi: ["wseqt", "to_midi", inPath(f), `${s}.mid`, ...extra],
        from_midi: ["wseqt", "from_midi", inPath(f), `${s}.${fmt.toLowerCase().replace("_le", "")}`, "--format", fmt, ...extra],
        sar: ["wbrsar", ...extra, inPath(f), `${s}.d`],
      }[op];
      return { argv, inputs: [f] };
    });
  },
  text() {
    const op = $("#tl-op").value, extra = split($("#tl-extra").value);
    return files("#tl-in").map((f) => {
      const s = `${OUT}/${stem(f.name)}`;
      const lytOut = /\.xml$/i.test(f.name) ? s : `${OUT}/${f.name}.xml`; // Foo.bflyt.xml -> Foo.bflyt
      const argv = {
        "bmg-decode": ["wbmgt", "DECODE", "-o", ...extra, inPath(f), "--dest", `${s}.txt`],
        "bmg-encode": ["wbmgt", "ENCODE", "-o", ...extra, inPath(f), "--dest", `${s}.bmg`],
        "lyt-decode": ["wlayt", "decode", inPath(f), lytOut, ...extra],
        "lyt-encode": ["wlayt", "encode", inPath(f), lytOut, ...extra],
      }[op];
      return { argv, inputs: [f] };
    });
  },
  disc() {
    const op = $("#dc-op").value, extra = split($("#dc-extra").value);
    return files("#dc-in").map((f) => {
      const argv = {
        extract: ["wit", "EXTRACT", "-o", ...extra, inPath(f), `${OUT}/${stem(f.name)}.d`],
        copy: ["wit", "COPY", "-o", ...extra, inPath(f), `${OUT}/${stem(f.name)}.${$("#dc-fmt").value}`],
        dump: ["wit", "DUMP", ...extra, inPath(f)],
      }[op];
      return { argv, inputs: [f] };
    });
  },
  view() {
    const f = files("#vw-in")[0];
    if (!f) return [];
    const ext = f.name.split(".").pop().toLowerCase(), s = stem(f.name);
    for (const [re, argv, out] of VIEW_DECODE) {
      if (re.test(ext)) {
        const name = out(f.name, s);
        return [{ argv: argv(inPath(f), `${OUT}/${name}`, s), inputs: [f], open: name.endsWith("/") ? null : name }];
      }
    }
    return [];
  },
  courses() {
    const op = $("#cr-op").value, extra = split($("#cr-extra").value);
    return files("#cr-in").map((f) => {
      const s = `${OUT}/${stem(f.name)}`, i = inPath(f);
      const argv = {
        "kcl-decode": ["wkclt", "DECODE", "-o", ...extra, i, "--dest", `${s}.obj`],
        "kcl-encode": ["wkclt", "ENCODE", "-o", ...extra, i, "--dest", `${s}.kcl`],
        "kmp-decode": ["wkmpt", "DECODE", "-o", ...extra, i, "--dest", `${s}.txt`],
        "kmp-encode": ["wkmpt", "ENCODE", "-o", ...extra, i, "--dest", `${s}.kmp`],
        "pat-decode": ["wpatt", "DECODE", "-o", ...extra, i, "--dest", `${s}.txt`],
        "pat-encode": ["wpatt", "ENCODE", "-o", ...extra, i, "--dest", `${s}.pat`],
        "rbnk-dump": ["wrbnk", "dump", i, `${s}.xml`, ...extra],
        "rbnk-compile": ["wrbnk", "compile", i, `${s}.rbnk`, ...extra],
        "sar-dump": ["wbfsar", "dump", i, `${s}.xml`, ...extra],
        "sar-extract": ["wbfsar", "extract", i, `${s}.d`, ...extra],
      }[op];
      return { argv, inputs: [f] };
    });
  },
  command() {
    const list = files("#cl-in");
    return [{ argv: [$("#cl-tool").value, ...split($("#cl-args").value)], inputs: list }];
  },
};

// View & Edit: game formats a tool turns into something the page can show.
// [extension, argv(input, output, stem), output name(file name, stem)]
const VIEW_DECODE = [
  [/^(tpl|bti|tex0|breft|bflim|bclim|bntx|ncgr|nclr|txd|gtx)$/, (i, o) => ["wimgt", "DECODE", "-o", i, "--dest", o], (n, s) => `${s}.png`],
  [/^(mdl0|brres|bmd|bdl|bfres|bcres|bch|nsbmd|hsf)$/, (i, o) => ["wmdlt", "DECODE", "-o", i, "--dest", o], (n, s) => `${s}.glb`],
  [/^kcl$/, (i, o) => ["wkclt", "DECODE", "-o", i, "--dest", o], (n, s) => `${s}.obj`],
  [/^kmp$/, (i, o) => ["wkmpt", "DECODE", "-o", i, "--dest", o], (n, s) => `${s}.txt`],
  [/^bmg$/, (i, o) => ["wbmgt", "DECODE", "-o", i, "--dest", o], (n, s) => `${s}.txt`],
  [/^pat$/, (i, o) => ["wpatt", "DECODE", "-o", i, "--dest", o], (n, s) => `${s}.txt`],
  [/^b[rfc]l(yt|an)$/, (i, o) => ["wlayt", "decode", i, o], (n) => `${n}.xml`],
  [/^rbnk$/, (i, o) => ["wrbnk", "dump", i, o], (n, s) => `${s}.xml`],
  [/^b[fc]sar$/, (i, o) => ["wbfsar", "dump", i, o], (n, s) => `${s}.xml`],
  [/^b[rfc]stm$/, (i, o) => ["wbrstm", "to_wav", i, o], (n, s) => `${s}.wav`],
  [/^(rseq|cseq|fseq|sseq|bms)$/, (i, o) => ["wseqt", "to_midi", i, o], (n, s) => `${s}.mid`],
  [/^(brsar|sdat)$/, (i, o) => ["wbrsar", i, o.slice(0, -1)], (n, s) => `${s}.d/`],
  [/^(szs|carc|arc|u8|sarc|narc|darc|rarc|pac|pak|bea|cpk|afs|lzs|yaz0|zs|nds|cia|3ds|nsp|xci|iso|wbfs|ciso|wdf|wia|rvz|wad)$/,
    (i, o) => ["wszst", "XX", "-o", "-a", "-d", o.slice(0, -1), "--", i], (n, s) => `${s}.d/`],
];
// Files the page shows as they are: open them without running anything.
async function viewDirect() {
  const f = files("#vw-in")[0];
  if (!f) return true;
  const ext = f.name.split(".").pop().toLowerCase();
  if (VIEW_DECODE.some(([re]) => re.test(ext))) return false;
  let data;
  try {
    data = new Uint8Array(await f.arrayBuffer());
  } catch (e) {
    // Moved, changed or deleted after it was chosen.
    status("Could not read the file; choose it again.", "fail");
    print(String(e), "err");
    return true;
  }
  const o = { name: f.name, data };
  showOutputs([o]);
  status(`Opened ${f.name}`, "ok");
  openOutput(o, [o]);
  return true;
}
$("#vw-in").addEventListener("change", () => { if (files("#vw-in").length && worker?.ready && !running) run("view"); });

// Show the extra fields that belong to the chosen mode.
function syncFields() {
  for (const el of $$('[data-panel="textures"] .encode-only')) el.hidden = radio("tx-mode") !== "encode";
  for (const el of $$('[data-panel="models"] .encode-only')) el.hidden = radio("md-mode") !== "encode";
  const op = $("#au-op").value, fmt = $("#au-fmt");
  const choices = { from_wav: ["brstm", "bfstm", "bcstm"], from_midi: ["RSEQ", "CSEQ", "FSEQ", "FSEQ_LE", "SSEQ", "BMS"] }[op];
  for (const el of $$(".au-fmt")) el.hidden = !choices;
  if (choices && fmt.dataset.op !== op) {
    fmt.innerHTML = choices.map((c) => `<option>${c}</option>`).join("");
    fmt.dataset.op = op;
  }
  for (const el of $$(".dc-copy")) el.hidden = $("#dc-op").value !== "copy";
  // run buttons: enabled once the tab has its input
  const need = { unpack: "#un-in", pack: "#pk-in", view: "#vw-in", textures: "#tx-in", models: "#md-in", audio: "#au-in", text: "#tl-in", courses: "#cr-in", disc: "#dc-in" };
  for (const b of $$("[data-run]")) {
    const id = need[b.dataset.run];
    b.disabled = !worker?.ready || running || (id && !$(id).files.length);
  }
  const fromDir = files("#pk-in")[0];
  if (fromDir && !$("#pk-name").value) $("#pk-name").placeholder = fromDir.webkitRelativePath.split("/")[0].replace(/\.d$/, "");
}
document.addEventListener("change", syncFields);
document.addEventListener("picked", syncFields, true);

const quote = (a) => /^[\w@%+=:,./-]+$/.test(a) ? a : `'${a.replace(/'/g, "'\\''")}'`;
// as it would be typed on a desktop: in/ and out/ for the browser's folders
const shown = (argv) => argv.map((a) => quote(a.replace(/^\/work\/in\//, "").replace(/^\/work\/out\//, "").replace(/^\/work\/pack\//, ""))).join(" ");
for (const b of $$("[data-copy]")) {
  b.onclick = () => {
    const jobs = builders[b.dataset.copy]();
    const text = jobs.length ? jobs.map((j) => shown(j.argv)).join("\n") : "(choose a file first)";
    navigator.clipboard?.writeText(text);
    print(text, "cmd");
  };
}

// ── running ─────────────────────────────────────────────────────────────────
let running = false;
function newWorker() {
  worker?.terminate();
  worker = new Worker("runner.js?v=dev");
  worker.ready = true;
  worker.postMessage({ type: "init", tools, base: location.href, top: true });
}

let cancelActiveJob = null;

function runJob(job) {
  return new Promise((resolve) => {
    const finish = (res) => { cancelActiveJob = null; resolve(res); };
    cancelActiveJob = () => finish({ code: 130, files: [], stopped: true });
    worker.onmessage = ({ data }) => {
      if (data.type === "log") { titleLog(data.text); print(data.text, data.stream === "err" ? "err" : ""); }
      else if (data.type === "done") finish(data);
    };
    worker.onerror = (e) => {
      try { window.Sentry?.captureMessage(`Worker failed: ${e.message ? `${e.message} (${e.filename}:${e.lineno})` : "its script did not load"}`, "error"); } catch {}
      print(`runner: ${e.message}`, "err"); finish({ code: 1, files: [] });
    };
    worker.postMessage({ type: "run", argv: job.argv, cwd: OUT, inputs: job.inputs || [], copy: job.copy || [], dirs: job.mkdir ? [job.mkdir] : [] });
  });
}

async function runJobs(jobs, append) {
  running = true;
  syncFields();
  $("#stop").hidden = false;
  const outputs = [];
  let failed = 0;
  let stopped = false;
  const t0 = performance.now();
  for (const [i, job] of jobs.entries()) {
    status(jobs.length > 1 ? `Running ${i + 1} of ${jobs.length}…` : "Running…", "busy");
    print(`$ ${shown(job.argv)}`, "cmd");
    const res = await runJob(job);
    if (res.stopped) { stopped = true; break; }
    if (res.code) { failed++; print(`exit code ${res.code}`, "err"); }
    for (const f of res.files) if (f.path.startsWith(`${OUT}/`)) outputs.push({ name: f.path.slice(OUT.length + 1), data: f.data });
  }
  if (stopped) return { outputs, failed, stopped: true };
  running = false;
  $("#stop").hidden = true;
  const secs = ((performance.now() - t0) / 1000).toFixed(1);
  status(failed ? `${failed} of ${jobs.length} failed (${secs} s)` : `Done in ${secs} s, ${outputs.length} file${outputs.length === 1 ? "" : "s"}`, failed ? "fail" : "ok");
  if (append) {
    const names = new Set(outputs.map((o) => o.name));
    showOutputs([...lastOutputs.filter((o) => !names.has(o.name)), ...outputs]);
  } else showOutputs(outputs);
  newWorker(); // a clean worker for the next run
  syncFields();
  return { outputs, failed };
}
async function run(tab) {
  if (tab === "view" && await viewDirect()) return;
  const jobs = builders[tab]();
  if (!jobs.length) return;
  const { outputs } = await runJobs(jobs);
  // View & Edit: open what the tool made
  const want = jobs[0].open;
  const o = want && outputs.find((x) => x.name === want);
  if (o) openOutput(o, outputs);
  else if (want && outputs.length) print("The decoded file wasn't where it was expected; pick it from the list below.", "err");
}
for (const b of $$("[data-run]")) b.onclick = () => run(b.dataset.run);
$("#stop").onclick = () => {
  cancelActiveJob?.();
  newWorker();
  running = false;
  $("#stop").hidden = true;
  status("Stopped", "fail");
  print("stopped", "err");
  syncFields();
};

// ── results ─────────────────────────────────────────────────────────────────
const MIME = { png: "image/png", jpg: "image/jpeg", jpeg: "image/jpeg", gif: "image/gif", webp: "image/webp", bmp: "image/bmp", wav: "audio/wav", flac: "audio/flac", ogg: "audio/ogg", opus: "audio/ogg", mp3: "audio/mpeg", m4a: "audio/mp4", mp4: "video/mp4", webm: "video/webm", mkv: "video/x-matroska", mov: "video/quicktime", mid: "audio/midi", glb: "model/gltf-binary", txt: "text/plain", xml: "text/xml", json: "application/json" };
// A sound archive's unpacked sequence: midi/sequences.tsv names the bank's
// SoundFont, which sits in ../soundfonts/. Otherwise take a lone .sf2 beside it.
function soundFontFor(name, outputs) {
  const dir = name.slice(0, name.lastIndexOf("/") + 1), base = name.slice(dir.length);
  const parent = dir.replace(/[^/]+\/$/, "");
  const tsv = outputs.find((o) => o.name === `${dir}sequences.tsv`);
  if (tsv) {
    const row = new TextDecoder().decode(tsv.data).split("\n").map((l) => l.split("\t")).find((r) => r[0] === base);
    const sf = row?.[1] && outputs.find((o) => o.name === `${parent}soundfonts/${row[1]}` || o.name === `${dir}${row[1]}`);
    if (sf) return sf;
  }
  const near = outputs.filter((o) => /\.sf2$/i.test(o.name) && (o.name.startsWith(dir) || o.name.startsWith(`${parent}soundfonts/`)));
  return near.length === 1 ? near[0] : null;
}
// What a file opens in: by extension, else text if it reads as text, else hex.
const KINDS = [
  ["image", /^(png|jpe?g|gif|webp|bmp|avif)$/],
  ["audio", /^(wav|flac|ogg|oga|opus|mp3|m4a|aac)$/],
  ["video", /^(mp4|m4v|webm|mov|mkv|ogv)$/],
  ["model", /^(glb|obj)$/],
  ["midi", /^midi?$/],
  ["text", /^(txt|xml|json|ya?ml|csv|tsv|log|ini|cfg|md|html?|lua|py|bms|mtl|srt)$/],
];
function looksText(data) {
  const head = data.subarray(0, 4096);
  if (head.includes(0)) return false;
  try { new TextDecoder("utf-8", { fatal: true }).decode(head, { stream: true }); return true; } catch { return false; }
}
function kindOf(name, data) {
  const ext = name.split(".").pop().toLowerCase();
  for (const [k, re] of KINDS) if (re.test(ext)) return k;
  return looksText(data) ? "text" : "hex";
}
const VERB = { image: "view", audio: "play", video: "play", model: "view", midi: "play", text: "edit", hex: "hex" };
async function openOutput(o, outputs) {
  const viewers = await import("./viewers.js?v=dev");
  const kind = kindOf(o.name, o.data);
  o.url ??= URL.createObjectURL(new Blob([o.data], { type: MIME[o.name.split(".").pop().toLowerCase()] || "application/octet-stream" }));
  if (kind === "image") viewers.openImage(o.name, o.url);
  else if (kind === "audio" || kind === "video") viewers.openMedia(o.name, o.url, kind === "video");
  else if (kind === "model") {
    const mtl = outputs.find((m) => m.name === o.name.replace(/\.obj$/i, ".mtl"));
    viewers.openModel(o.name, o.data, mtl?.data);
  } else if (kind === "midi") {
    const sf = soundFontFor(o.name, outputs);
    if (sf) viewers.openSequence(o.name.split("/").pop(), o.data, sf.data, sf.name.split("/").pop());
    else viewers.openHex(o.name, o.data);
  } else if (kind === "text") viewers.openText(o.name, o.data, (text, enc) => rebuildText(o.name, text, enc));
  else viewers.openHex(o.name, o.data);
}
// The editor's Rebuild: the edited text goes through its tool like any input.
async function rebuildText(name, text, enc) {
  if (running) throw new Error("another job is running; try again when it ends");
  const file = new File([text], name.split("/").pop());
  const dir = name.includes("/") ? name.slice(0, name.lastIndexOf("/") + 1) : "";
  const out = `${OUT}/${dir}${enc.out}`;
  const { outputs, failed } = await runJobs([{ argv: enc.argv(inPath(file), out), inputs: [file], mkdir: dir ? `${OUT}/${dir}` : "" }], true);
  if (failed || !outputs.length) throw new Error(`${enc.tool} couldn't rebuild it; its messages are in the console below`);
  return `rebuilt ${dir}${enc.out} (${fmtSize(outputs.find((o) => o.name === `${dir}${enc.out}`)?.data.length || 0)}): it's in the list below`;
}
function showOutputs(outputs) {
  for (const o of lastOutputs) if (o.url) { URL.revokeObjectURL(o.url); o.url = null; }
  lastOutputs = outputs;
  const list = $("#outputs");
  list.textContent = "";
  $("#results").hidden = !outputs.length;
  $("#zip").hidden = outputs.length < 2;
  const LIMIT = 300;
  for (const o of outputs.slice(0, LIMIT)) {
    const ext = o.name.split(".").pop().toLowerCase();
    o.url = URL.createObjectURL(new Blob([o.data], { type: MIME[ext] || "application/octet-stream" }));
    const li = document.createElement("li"), a = document.createElement("a");
    a.href = o.url;
    a.download = o.name.split("/").pop();
    a.textContent = o.name;
    li.append(a, ` (${fmtSize(o.data.length)})`);
    const kind = kindOf(o.name, o.data);
    if (kind !== "midi" || soundFontFor(o.name, outputs)) {
      const v = document.createElement("button");
      v.className = "link";
      v.textContent = ` ${VERB[kind]}`;
      v.onclick = () => openOutput(o, outputs);
      li.append(v);
    }
    list.append(li);
  }
  if (outputs.length > LIMIT) {
    const li = document.createElement("li");
    li.className = "more";
    li.textContent = `… and ${outputs.length - LIMIT} more in the zip`;
    list.append(li);
  }
  // one file: offer it right away
  if (outputs.length === 1) list.querySelector("a").focus();
}
$("#zip").onclick = () => {
  const a = document.createElement("a");
  a.href = URL.createObjectURL(makeZip(lastOutputs));
  const top = lastOutputs[0].name.split("/")[0];
  a.download = `${lastOutputs.every((o) => o.name.startsWith(`${top}/`)) ? top : "nintoolbox-output"}.zip`;
  a.click();
  setTimeout(() => URL.revokeObjectURL(a.href), 60000);
};

// ── start ───────────────────────────────────────────────────────────────────
async function start() {
  if (!crossOriginIsolated) {
    status("Preparing…", "busy");
    await new Promise((r) => setTimeout(r, 5000)); // coi.js reloads the page once
    status("This browser could not enable the isolation WebAssembly threads need. Try a current Chrome, Edge, Firefox or Safari.", "fail");
    return;
  }
  try {
    tools = await (await fetch("tools.json")).json();
  } catch (e) {
    status(`Could not load the tool list: ${e}`, "fail");
    return;
  }
  const ver = await fetch("version.txt").then((r) => (r.ok ? r.text() : "")).catch(() => "");
  if (ver.trim()) $("#version").textContent = `build ${ver.trim()}`;
  const names = Object.keys(tools).filter((t) => !t.endsWith("_g")).sort();
  $("#cl-tool").innerHTML = names.map((t) => `<option${t === "wszst" ? " selected" : ""}>${t}</option>`).join("");
  const companions = ["wit", "ndstool", "ctrtool", "makerom", "hactool", "hacbrewpack", "wud2app", "7zz", "gba-mus-ripper", "mobipeg", "vgmtrans", "sharpii", "nsz", "ffdec"];
  $("#tools-state").innerHTML = "Passthrough tools in this build: " + companions
    .map((t) => tools[t] ? t : `<span class="no" title="not available in the browser">${t}</span>`).join(", ");
  newWorker();
  status("Ready", "ok");
  print(`nintoolbox web: ${names.length} tools loaded on demand`, "progress");
  syncFields();
}
start();
