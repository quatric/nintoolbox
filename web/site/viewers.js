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
  panel.scrollIntoView({ block: "nearest" });
  return { fields: panel.querySelector(".gm-fields"), body: panel.querySelector(".gm-body"), stale: () => gen !== generation };
}

function close() {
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

addEventListener("keydown", (e) => { if (e.key === "Escape" && !panel.hidden) close(); });

// ── 3D models (GLB): meshes, skeletons, textures and animation clips ──────────
export async function openModel(name, data) {
  const { fields, body, stale } = frame("MODEL", name, "Drag Rotate  Right-drag Pan  Wheel Zoom  Space Play/Pause  ←/→ Animation  W Wireframe  Esc Close");
  setFields(fields, [["Format", "glTF binary (GLB)"], ["Status", "loading the viewer…"]]);
  const { THREE, GLTFLoader, OrbitControls } = await import("./vendor-3d.js");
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
    gltf = await new GLTFLoader().parseAsync(data.buffer.slice(data.byteOffset, data.byteOffset + data.byteLength), "");
  } catch (e) {
    setFields(fields, [["Format", "glTF binary (GLB)"], ["Error", String(e.message || e)]]);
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

  let meshes = 0, verts = 0, bones = 0;
  const mats = new Set();
  root.traverse((o) => {
    if (o.isMesh) {
      meshes++;
      verts += o.geometry.attributes.position?.count || 0;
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
    ["Format", "glTF binary (GLB)"],
    ["Meshes", `${meshes}   Vertices: ${verts.toLocaleString()}   Materials: ${mats.size}   Bones: ${bones}`],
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
    const { WorkletSynthesizer, Sequencer } = await import("./vendor-audio.js");
    await ctx.audioWorklet.addModule(new URL("spessasynth_processor.min.js", location.href));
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
