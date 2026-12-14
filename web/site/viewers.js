// The model viewer and the sequence player, laid out like GodModeWii's: a
// title bar, the file's facts, the view, and a line of keys at the bottom.
// three.js and spessasynth (bundled into vendor-3d.js / vendor-audio.js at
// build time) load only when one is opened.

const panel = document.getElementById("viewer");
let closeCurrent = null, generation = 0;

function frame(kind, name, hints) {
  closeCurrent?.();
  closeCurrent = null;
  const gen = ++generation;
  panel.hidden = false;
  panel.innerHTML = `<div class="gm-title"><span>${kind}</span><span class="gm-name"></span><button class="gm-close" title="Close (Esc)" aria-label="Close">✕</button></div>`
    + `<div class="gm-rule"></div><div class="gm-fields"></div><div class="gm-body"></div><div class="gm-keys"></div>`;
  panel.querySelector(".gm-name").textContent = name;
  panel.querySelector(".gm-keys").textContent = hints;
  panel.querySelector(".gm-close").onclick = () => close();
  confirmClose = null;
  panel.scrollIntoView({ block: "nearest" });
  return { fields: panel.querySelector(".gm-fields"), body: panel.querySelector(".gm-body"), keys: panel.querySelector(".gm-keys"), stale: () => gen !== generation };
}

function close() {
  if (confirmClose && !confirmClose()) return;
  confirmClose = null;
  generation++;
  closeCurrent?.();
  closeCurrent = null;
  panel.hidden = true;
  panel.textContent = "";
}

function setFields(el, rows) {
  el.textContent = "";
  for (const [k, v] of rows) {
    const d = document.createElement("div");
    d.textContent = `${(k ? k + ":" : "").padEnd(11)}${v}`;
    el.append(d);
  }
}

let confirmClose = null; // set by the editor while it has unsaved changes
addEventListener("keydown", (e) => {
  if (e.key !== "Escape" || panel.hidden) return;
  if (e.target.closest?.(".gm textarea, .gm input")) { e.target.blur(); return; }
  close();
});

// ── 3D models (GLB): meshes, skeletons, textures and animation clips ──────────
export async function openModel(name, data, mtl) {
  const obj = /\.obj$/i.test(name);
  const FORMAT = obj ? (startsWith(data, "#KCL") ? "KCL collision as Wavefront OBJ" : "Wavefront OBJ") : "glTF binary (GLB)";
  const { fields, body, stale } = frame("MODEL", name, "Drag Rotate  Right-drag Pan  Wheel Zoom  Space Play/Pause  ←/→ Animation  W Wireframe  Esc Close");
  setFields(fields, [["Format", FORMAT], ["Status", "loading the viewer…"]]);
  const { THREE, GLTFLoader, OrbitControls, OBJLoader, MTLLoader } = await import("./vendor-3d.js?v=dev");
  if (stale()) return;

  const canvas = document.createElement("canvas");
  body.append(canvas);
  const renderer = new THREE.WebGLRenderer({ canvas, antialias: true });
  renderer.setPixelRatio(devicePixelRatio);
  const scene = new THREE.Scene();
  scene.background = new THREE.Color(0x10141c);
  scene.add(new THREE.HemisphereLight(0xffffff, 0x404050, 2.2));
  const sun = new THREE.DirectionalLight(0xffffff, 2);
  sun.position.set(3, 5, 4);
  scene.add(sun);
  const camera = new THREE.PerspectiveCamera(45, 1, 0.01, 1e6);
  const controls = new OrbitControls(camera, canvas);

  let gltf;
  try {
    if (obj) {
      const loader = new OBJLoader();
      if (mtl) {
        const mats = new MTLLoader().parse(new TextDecoder().decode(mtl), "");
        mats.preload();
        loader.setMaterials(mats);
      }
      const group = loader.parse(new TextDecoder().decode(data));
      group.traverse((o) => { if (o.isMesh) for (const m of [].concat(o.material)) m.side = THREE.DoubleSide; });
      gltf = { scene: group, animations: [] };
    } else {
      gltf = await new GLTFLoader().parseAsync(data.buffer.slice(data.byteOffset, data.byteOffset + data.byteLength), "");
    }
  } catch (e) {
    setFields(fields, [["Format", FORMAT], ["Error", String(e.message || e)]]);
    renderer.dispose();
    return;
  }
  if (stale()) { renderer.dispose(); return; }
  const root = gltf.scene;
  scene.add(root);

  // frame the model
  const box = new THREE.Box3().setFromObject(root);
  const size = box.getSize(new THREE.Vector3()).length() || 1, mid = box.getCenter(new THREE.Vector3());
  controls.target.copy(mid);
  camera.position.copy(mid).add(new THREE.Vector3(0.5, 0.35, 1).normalize().multiplyScalar(size * 1.1));
  camera.near = size / 1000;
  camera.far = size * 100;
  camera.updateProjectionMatrix();
  const grid = new THREE.GridHelper(size * 1.5, 20, 0x335577, 0x223344);
  grid.position.y = box.min.y;
  scene.add(grid);

  let meshes = 0, verts = 0, tris = 0, bones = 0;
  const mats = new Set();
  root.traverse((o) => {
    if (o.isMesh) {
      meshes++;
      verts += o.geometry.attributes.position?.count || 0;
      tris += Math.floor((o.geometry.index?.count ?? o.geometry.attributes.position?.count ?? 0) / 3);
      for (const m of [].concat(o.material)) mats.add(m);
    }
    if (o.isBone) bones++;
  });

  const clips = gltf.animations;
  const mixer = new THREE.AnimationMixer(root);
  let clipIndex = 0, action = null, playing = true;
  const pick = (i) => {
    if (!clips.length) return;
    clipIndex = (i + clips.length) % clips.length;
    action?.stop();
    action = mixer.clipAction(clips[clipIndex]);
    action.play();
    action.paused = !playing;
    list.querySelectorAll("li").forEach((li, n) => li.classList.toggle("sel", n === clipIndex));
  };
  const info = () => setFields(fields, [
    ["Format", FORMAT],
    ["Meshes", `${meshes}   Vertices: ${verts.toLocaleString()}   Triangles: ${tris.toLocaleString()}   Materials: ${mats.size}   Bones: ${bones}`],
    ["Animation", clips.length ? `${clipIndex + 1} of ${clips.length}: ${clips[clipIndex].name || "(unnamed)"}   ${clips[clipIndex].duration.toFixed(2)} s   ${playing ? "PLAYING" : "PAUSED"}` : "none"],
  ]);

  const list = document.createElement("ul");
  list.className = "gm-list";
  clips.forEach((c, i) => {
    const li = document.createElement("li");
    li.textContent = `${String(i).padStart(3)}  ${c.name || "(unnamed)"}  ${c.duration.toFixed(2)} s`;
    li.onclick = () => { pick(i); info(); };
    list.append(li);
  });
  if (clips.length) body.append(list);
  pick(0);
  info();

  let wire = false;
  const onKey = (e) => {
    if (e.target.closest?.("input, select, textarea")) return;
    if (e.key === " " && clips.length) { playing = !playing; if (action) action.paused = !playing; info(); }
    else if (e.key === "ArrowRight" || e.key === "ArrowDown") { pick(clipIndex + 1); info(); }
    else if (e.key === "ArrowLeft" || e.key === "ArrowUp") { pick(clipIndex - 1); info(); }
    else if (e.key === "w" || e.key === "W") { wire = !wire; mats.forEach((m) => { m.wireframe = wire; }); }
    else return;
    e.preventDefault();
  };
  addEventListener("keydown", onKey);

  const timer = new THREE.Timer();
  let raf = 0;
  const resize = () => {
    const w = canvas.clientWidth, h = canvas.clientHeight;
    if (!w || !h) return;
    if (canvas.width !== Math.round(w * devicePixelRatio) || canvas.height !== Math.round(h * devicePixelRatio)) {
      renderer.setSize(w, h, false);
      camera.aspect = w / h;
      camera.updateProjectionMatrix();
    }
  };
  const tick = () => {
    resize();
    timer.update();
    mixer.update(timer.getDelta());
    controls.update();
    renderer.render(scene, camera);
    raf = requestAnimationFrame(tick);
  };
  tick();
  closeCurrent = () => {
    cancelAnimationFrame(raf);
    removeEventListener("keydown", onKey);
    controls.dispose();
    renderer.dispose();
  };
}

// ── sequences (MIDI + SoundFont from a sound archive): one row per channel ─────
export async function openSequence(name, mid, sf2, bankName) {
  const { fields, body, stale } = frame("AUDIO", name, "↑/↓ Channel  Enter On/Off  S Solo  A All on  Space Pause  L Loop  Esc Close");
  const say = (status) => setFields(fields, [["Format", "MIDI sequence + SoundFont"], ["Bank", bankName], ["Status", status]]);
  say("loading the synthesizer…");
  const ctx = new AudioContext();
  let synth, seq;
  try {
    const { WorkletSynthesizer, Sequencer } = await import("./vendor-audio.js?v=dev");
    await ctx.audioWorklet.addModule(new URL("spessasynth_processor.min.js?v=dev", location.href));
    synth = new WorkletSynthesizer(ctx);
    synth.connect(ctx.destination);
    say("loading the SoundFont…");
    await synth.soundBankManager.addSoundBank(sf2.buffer.slice(sf2.byteOffset, sf2.byteOffset + sf2.byteLength), "main");
    await synth.isReady;
    seq = new Sequencer(synth);
    seq.loadNewSongList([{ binary: mid.buffer.slice(mid.byteOffset, mid.byteOffset + mid.byteLength), fileName: name }]);
    seq.loopCount = Infinity;
  } catch (e) {
    ctx.close();
    if (!stale()) say(`error: ${e.message || e}`);
    return;
  }
  if (stale()) { ctx.close(); return; }
  ctx.resume();
  seq.play();

  // which channels the song uses, and a peak per channel for the meters
  const used = new Set(), notes = new Array(16).fill(0), peak = new Array(16).fill(0);
  synth.eventHandler.addEvent("noteOn", "nt-viewer", (e) => {
    if (e.channel >= 16) return;
    used.add(e.channel);
    notes[e.channel]++;
    peak[e.channel] = Math.max(peak[e.channel], e.velocity / 127);
  });

  const muted = new Array(16).fill(false);
  const apply = () => muted.forEach((m, i) => synth.midiChannels[i]?.setSystemParameter("isMuted", m));
  let sel = 0, loop = true;

  const rows = document.createElement("ul");
  rows.className = "gm-list gm-tracks";
  body.append(rows);
  const lis = [];
  for (let i = 0; i < 16; i++) {
    const li = document.createElement("li");
    li.onclick = () => { sel = i; muted[i] = !muted[i]; apply(); };
    rows.append(li);
    lis.push(li);
  }
  const fmt = (t) => `${Math.floor(t / 60)}:${String(Math.floor(t % 60)).padStart(2, "0")}`;

  let raf = 0;
  const draw = () => {
    setFields(fields, [
      ["Format", "MIDI sequence + SoundFont (synthesized in the browser)"],
      ["Bank", bankName],
      ["Channels", `${used.size} in use   Voices: ${synth.midiChannels.reduce((n, c) => n + (c.voiceCount || 0), 0)}`],
      ["", `${seq.paused ? "PAUSED " : "PLAYING"}  ${fmt(seq.currentTime)} / ${fmt(seq.duration)}   ${loop ? "(loop)" : "(once)"}`],
    ]);
    for (let i = 0; i < 16; i++) {
      const ch = synth.midiChannels[i], on = used.has(i), off = muted[i];
      const level = off ? 0 : Math.min(1, (ch?.voiceCount || 0) / 6 + peak[i] * 0.4);
      peak[i] *= 0.85;
      const m = Math.round(Math.sqrt(level) * 16);
      const meter = "#".repeat(m) + ".".repeat(16 - m);
      lis[i].className = `${i === sel ? "sel " : ""}${off ? "off " : ""}${on ? "" : "idle"}`;
      lis[i].textContent = on
        ? `${i === sel ? ">" : " "} Channel ${String(i + 1).padStart(2)}  [${off ? "off" : " on"}]  program ${String(ch?.patch?.program ?? 0).padStart(3)}  ${String(notes[i]).padStart(4)} notes  ${meter}`
        : `${i === sel ? ">" : " "} Channel ${String(i + 1).padStart(2)}  [${off ? "off" : " on"}]  silent so far`;
    }
    raf = requestAnimationFrame(draw);
  };
  draw();

  const onKey = (e) => {
    if (e.target.closest?.("input, select, textarea")) return;
    const k = e.key.toLowerCase();
    if (k === "arrowdown") sel = (sel + 1) % 16;
    else if (k === "arrowup") sel = (sel + 15) % 16;
    else if (k === "enter") { muted[sel] = !muted[sel]; apply(); }
    else if (k === "s") { muted.fill(true); muted[sel] = false; apply(); }
    else if (k === "a") { muted.fill(false); apply(); }
    else if (k === " ") { if (seq.paused) seq.play(); else seq.pause(); }
    else if (k === "l") { loop = !loop; seq.loopCount = loop ? Infinity : 0; }
    else return;
    e.preventDefault();
  };
  addEventListener("keydown", onKey);
  closeCurrent = () => {
    cancelAnimationFrame(raf);
    removeEventListener("keydown", onKey);
    seq.pause();
    ctx.close();
  };
}

// ── helpers ──────────────────────────────────────────────────────────────────
function startsWith(data, text) {
  for (let i = 0; i < text.length; i++) if (data[i] !== text.charCodeAt(i)) return false;
  return true;
}
const fmtSize = (n) => n < 1024 ? `${n} B` : n < 1 << 20 ? `${(n / 1024).toFixed(1)} KB` : `${(n / 1048576).toFixed(1)} MB`;
function button(label, onclick, primary) {
  const b = document.createElement("button");
  b.type = "button";
  b.className = `gm-btn${primary ? " primary" : ""}`;
  b.textContent = label;
  b.onclick = onclick;
  return b;
}
function download(name, data) {
  const a = document.createElement("a");
  a.href = URL.createObjectURL(new Blob([data]));
  a.download = name;
  a.click();
  setTimeout(() => URL.revokeObjectURL(a.href), 60000);
}

// Text the tools can turn back into a game file: which tool, and the name
// the rebuilt file gets.
const LAYOUT_EXT = { RLYT: "brlyt", RLAN: "brlan", FLYT: "bflyt", FLAN: "bflan", CLYT: "bclyt", CLAN: "bclan" };
export function encoderFor(name, text) {
  const base = name.split("/").pop();
  const bare = base.replace(/\.(txt|xml|obj)$/i, "");
  const stem = bare.replace(/\.[^.]+$/, "") || bare;
  const head = text.slice(0, 600);
  if (head.startsWith("#BMG")) return { label: "BMG", tool: "wbmgt", out: `${stem}.bmg`, argv: (i, o) => ["wbmgt", "ENCODE", "-o", i, "--dest", o] };
  if (head.startsWith("#KMP")) return { label: "KMP", tool: "wkmpt", out: `${stem}.kmp`, argv: (i, o) => ["wkmpt", "ENCODE", "-o", i, "--dest", o] };
  if (head.startsWith("#PAT")) return { label: "PAT", tool: "wpatt", out: `${stem}.pat`, argv: (i, o) => ["wpatt", "ENCODE", "-o", i, "--dest", o] };
  if (/\.obj$/i.test(base)) return { label: "KCL", tool: "wkclt", out: `${stem}.kcl`, argv: (i, o) => ["wkclt", "ENCODE", "-o", i, "--dest", o] };
  if (/<rbnk[\s>]/.test(head)) return { label: "RBNK", tool: "wrbnk", out: `${stem}.rbnk`, argv: (i, o) => ["wrbnk", "compile", i, o] };
  const lyt = /<layout\b[^>]*\bmagic="(\w{4})"/.exec(head);
  if (lyt || /\.b[rfc]l(yt|an)\.xml$/i.test(base)) {
    const ext = (lyt && LAYOUT_EXT[lyt[1]]) || /\.(b[rfc]l(?:yt|an))\.xml$/i.exec(base)?.[1] || "bflyt";
    const out = /\.b[rfc]l(yt|an)$/i.test(bare) ? bare.replace(/\.[^.]+$/, `.${ext}`) : `${bare}.${ext}`;
    return { label: ext.toUpperCase(), tool: "wlayt", out, argv: (i, o) => ["wlayt", "encode", i, o] };
  }
  return null;
}

// ── text: view and edit, then rebuild the game file ─────────────────────────
// rebuild(text, encoder) runs the tool and resolves to a message for the panel.
export function openText(name, data, rebuild) {
  const base = name.split("/").pop();
  const original = new TextDecoder().decode(data).replace(/\r\n?/g, "\n"); // a textarea keeps only \n
  const enc = encoderFor(base, original);
  const { fields, body } = frame("EDIT", name, `Ctrl+S Save${enc ? "  Ctrl+Enter Rebuild " + enc.label : ""}  Esc Leave the editor, then Esc Close`);
  const ta = document.createElement("textarea");
  ta.className = "gm-text";
  ta.spellcheck = false;
  ta.value = original;
  const bar = document.createElement("div");
  bar.className = "gm-bar";
  let note = "";
  const info = () => {
    const lines = ta.value.split("\n").length;
    setFields(fields, [
      ["Format", enc ? `${enc.label} as text (${enc.tool} rebuilds it)` : "text"],
      ["Size", `${lines.toLocaleString()} lines   ${fmtSize(new TextEncoder().encode(ta.value).length)}   ${ta.value === original ? "unchanged" : "EDITED"}`],
      ...(note ? [["", note]] : []),
    ]);
  };
  const save = () => download(base, ta.value);
  const doRebuild = async () => {
    if (!enc || !rebuild) return;
    note = `rebuilding ${enc.out} with ${enc.tool}…`;
    info();
    try { note = await rebuild(ta.value, enc); } catch (e) { note = `error: ${e.message || e}`; }
    info();
  };
  bar.append(button("Save text", save), ...(enc && rebuild ? [button(`Rebuild ${enc.out}`, doRebuild, true)] : []), button("Revert", () => { ta.value = original; info(); }));
  body.append(bar, ta);
  ta.oninput = info;
  ta.onkeydown = (e) => {
    if ((e.ctrlKey || e.metaKey) && e.key === "s") { e.preventDefault(); save(); }
    else if ((e.ctrlKey || e.metaKey) && e.key === "Enter") { e.preventDefault(); doRebuild(); }
    else if (e.key === "Tab") { e.preventDefault(); ta.setRangeText("\t", ta.selectionStart, ta.selectionEnd, "end"); info(); }
  };
  confirmClose = () => ta.value === original || confirm("Close the editor and lose your changes?");
  info();
}

// ── hex: any file, 512 bytes a page ──────────────────────────────────────────
export function openHex(name, data) {
  const { fields, body } = frame("HEX", name, "PgUp/PgDn Page  Home/End Start/End  G Go to offset  Esc Close");
  const ROWS = 32, PAGE = ROWS * 16, pages = Math.max(1, Math.ceil(data.length / PAGE));
  let page = 0;
  const pre = document.createElement("pre");
  pre.className = "gm-hex";
  const magic = [...data.subarray(0, 4)].map((b) => (b >= 32 && b < 127 ? String.fromCharCode(b) : ".")).join("");
  const draw = () => {
    setFields(fields, [["Size", `${data.length.toLocaleString()} bytes (${fmtSize(data.length)})   Magic: ${magic}`], ["Page", `${page + 1} of ${pages}   offset 0x${(page * PAGE).toString(16).toUpperCase().padStart(8, "0")}`]]);
    const rows = [];
    for (let r = 0; r < ROWS; r++) {
      const o = page * PAGE + r * 16;
      if (o >= data.length) break;
      const row = data.subarray(o, o + 16);
      const hex = [...row].map((b) => b.toString(16).toUpperCase().padStart(2, "0")).join(" ").padEnd(47);
      const asc = [...row].map((b) => (b >= 32 && b < 127 ? String.fromCharCode(b) : ".")).join("");
      rows.push(`${o.toString(16).toUpperCase().padStart(8, "0")}  ${hex.slice(0, 23)}  ${hex.slice(24)}  ${asc}`);
    }
    pre.textContent = rows.join("\n");
  };
  const go = (p) => { page = Math.min(pages - 1, Math.max(0, p)); draw(); };
  const bar = document.createElement("div");
  bar.className = "gm-bar";
  const goto = () => {
    const v = prompt("Go to offset (hex, e.g. 1F40, or decimal with a leading #):");
    if (!v) return;
    const off = v.startsWith("#") ? parseInt(v.slice(1), 10) : parseInt(v.replace(/^0x/i, ""), 16);
    if (Number.isFinite(off)) go(Math.floor(off / PAGE));
  };
  bar.append(button("◀ Page", () => go(page - 1)), button("Page ▶", () => go(page + 1)), button("Go to offset", goto), button("Save", () => download(name.split("/").pop(), data)));
  body.append(bar, pre);
  const onKey = (e) => {
    if (e.target.closest?.("input, select, textarea")) return;
    if (e.key === "PageDown") go(page + 1);
    else if (e.key === "PageUp") go(page - 1);
    else if (e.key === "Home") go(0);
    else if (e.key === "End") go(pages - 1);
    else if (e.key === "g" || e.key === "G") goto();
    else return;
    e.preventDefault();
  };
  addEventListener("keydown", onKey);
  closeCurrent = () => removeEventListener("keydown", onKey);
  draw();
}

// ── images: zoom with the wheel or +/-, pixels stay sharp ────────────────────
export function openImage(name, url) {
  const { fields, body } = frame("IMAGE", name, "Wheel or +/- Zoom  0 Fit  1 Actual size  Esc Close");
  const wrap = document.createElement("div");
  wrap.className = "gm-image";
  const img = new Image();
  img.src = url;
  wrap.append(img);
  body.append(wrap);
  let zoom = 1;
  const show = () => {
    img.style.width = `${img.naturalWidth * zoom}px`;
    setFields(fields, [["Size", `${img.naturalWidth} × ${img.naturalHeight} pixels`], ["Zoom", `${Math.round(zoom * 100)}%`]]);
  };
  const fit = () => { zoom = Math.min(1 << 4, Math.max(1 / 16, Math.min((wrap.clientWidth - 16) / img.naturalWidth, 480 / img.naturalHeight))); if (zoom > 1) zoom = Math.min(4, Math.floor(zoom)); show(); };
  img.onload = fit;
  const step = (up) => { zoom = up ? Math.min(32, zoom * 2) : Math.max(1 / 32, zoom / 2); show(); };
  wrap.onwheel = (e) => { e.preventDefault(); step(e.deltaY < 0); };
  const onKey = (e) => {
    if (e.target.closest?.("input, select, textarea")) return;
    if (e.key === "+" || e.key === "=") step(true);
    else if (e.key === "-") step(false);
    else if (e.key === "0") fit();
    else if (e.key === "1") { zoom = 1; show(); }
    else return;
    e.preventDefault();
  };
  addEventListener("keydown", onKey);
  closeCurrent = () => removeEventListener("keydown", onKey);
}

// ── audio and video the browser plays itself ─────────────────────────────────
export function openMedia(name, url, video) {
  const { fields, body } = frame(video ? "VIDEO" : "AUDIO", name, "Space Play/Pause  ←/→ 5 s  Esc Close");
  const el = document.createElement(video ? "video" : "audio");
  el.controls = true;
  el.src = url;
  el.className = "gm-media";
  body.append(el);
  const fmt = (t) => `${Math.floor(t / 60)}:${String(Math.floor(t % 60)).padStart(2, "0")}`;
  setFields(fields, [["Status", "loading…"]]);
  el.onloadedmetadata = () => setFields(fields, [["Length", fmt(el.duration)], ...(video ? [["Size", `${el.videoWidth} × ${el.videoHeight}`]] : [])]);
  el.onerror = () => setFields(fields, [["Error", "this browser can't play this file; save it and use a player"]]);
  el.play().catch(() => {});
  const onKey = (e) => {
    if (e.target.closest?.("input, select, textarea") || e.target === el) return;
    if (e.key === " ") { if (el.paused) el.play(); else el.pause(); }
    else if (e.key === "ArrowLeft") el.currentTime -= 5;
    else if (e.key === "ArrowRight") el.currentTime += 5;
    else return;
    e.preventDefault();
  };
  addEventListener("keydown", onKey);
  closeCurrent = () => { removeEventListener("keydown", onKey); el.pause(); };
}
