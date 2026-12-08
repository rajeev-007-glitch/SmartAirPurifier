#pragma once
#include <Arduino.h>

const char Dashboard[] PROGMEM = R"DASH(
<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Smart Air Purifier</title>
<style>
:root {
  color-scheme: dark;
  --bg: #090e16;
  --panel: #111b29;
  --surface: #0d1622;
  --line: #2b3a4d;
  --text: #eff5fb;
  --muted: #a6b7ca;
  --mint: #71f1c5;
  --amber: #ffd394;
  --blue: #9abcff;
}
* { box-sizing: border-box; }
body {
  margin: 0;
  min-height: 100vh;
  background:
    radial-gradient(ellipse at 12% 0, #163842 0, transparent 42rem),
    radial-gradient(ellipse at 94% 8%, #252b4d 0, transparent 42rem),
    linear-gradient(160deg, #101923 0, var(--bg) 75%);
  color: var(--text);
  font: 1rem/1.5 system-ui, sans-serif;
}
main { max-width: 1120px; margin: auto; padding: clamp(1rem, 4.5vw, 3.5rem); }
header, .row, .controls {
  display: flex;
  align-items: center;
  justify-content: space-between;
  flex-wrap: wrap;
  gap: .9rem;
}
header { margin-bottom: clamp(1.25rem, 3vw, 2rem); }
h1, h2, p, figure { margin: 0; }
h1 { font-size: clamp(1.85rem, 4.7vw, 3.4rem); letter-spacing: -.06em; line-height: 1.1; }
h2 { font-size: 1.05rem; letter-spacing: -.01em; }
.sub { margin-top: .55rem; font-size: .9rem; }
.sub, .label, small, .legend, .meta { color: var(--muted); }
.connection-dot {
  display: inline-block;
  width: .5rem;
  height: .5rem;
  margin-right: .45rem;
  border-radius: 50%;
  background: var(--amber);
}
.connection-dot[data-online="true"] {
  background: var(--mint);
  box-shadow: 0 0 12px #71f1c56b;
}
.badge {
  display: inline-flex;
  align-items: center;
  gap: .45rem;
  border: 1px solid #66533d;
  background: #3b2d1d;
  color: var(--amber);
  border-radius: 2rem;
  padding: .35rem .8rem;
  font-size: .82rem;
  font-weight: 650;
}
.badge::before { content: ""; width: .4rem; height: .4rem; border-radius: 50%; background: currentColor; }
.badge[data-live="true"] { border-color: #306659; background: #153a32; color: var(--mint); }
.grid {
  display: grid;
  grid-template-columns: minmax(0, 1.25fr) minmax(0, 1fr);
  gap: 1rem;
  margin-bottom: 1rem;
}
.card {
  min-width: 0;
  padding: clamp(1rem, 2.5vw, 1.5rem);
  border: 1px solid var(--line);
  border-radius: 1.25rem;
  background: linear-gradient(155deg, #172436, var(--panel) 70%);
  box-shadow: 0 16px 40px #05090f55, inset 0 1px 0 #ffffff0c;
}
.gauge {
  --fill: 0deg;
  --tone: var(--mint);
  width: 172px;
  aspect-ratio: 1;
  margin: 1.25rem auto;
  position: relative;
  display: grid;
  place-items: center;
  border-radius: 50%;
  background: conic-gradient(var(--tone) var(--fill), #263448 0);
  box-shadow: 0 0 36px #71f1c51a;
}
.gauge::before {
  content: "";
  position: absolute;
  inset: 9px;
  border-radius: 50%;
  border: 1px solid #ffffff0f;
  background: radial-gradient(ellipse at 50% 0, #1b303d, var(--surface) 80%);
}
.gauge div { position: relative; text-align: center; }
.reading {
  display: block;
  font-size: clamp(1.35rem, 3vw, 1.9rem);
  font-weight: 650;
  font-variant-numeric: tabular-nums;
  letter-spacing: -.045em;
}
.gauge .reading { font-size: 2.45rem; }
.metrics { display: grid; grid-template-columns: repeat(auto-fit, minmax(88px, 1fr)); gap: .55rem; }
.metric { border: 1px solid #29384b; background: var(--surface); border-radius: .8rem; padding: .55rem .65rem; }
.controls { margin: 1rem 0 1.2rem; justify-content: flex-start; }
.controls label { cursor: pointer; }
select {
  padding: .4rem .65rem;
  border: 1px solid var(--line);
  border-radius: .55rem;
  background: var(--surface);
  color: var(--text);
}
input { accent-color: var(--mint); }
input[type=range] { width: 100%; margin: .75rem 0; }
:focus-visible { outline: 2px solid var(--blue); outline-offset: 3px; }
.fan-stats { margin-top: 1rem; grid-template-columns: minmax(0, 1fr) minmax(0, 1.4fr); }
.rpm-meter[hidden] { visibility: hidden; }
.rpm-meter { width: 100%; height: .65rem; display: block; accent-color: var(--mint); }
.rpm-scale { display: flex; justify-content: space-between; gap: .5rem; font-size: .75rem; }
.rpm-status { display: block; min-height: 1.5em; }
.chart { width: 100%; height: 178px; display: block; margin: .65rem 0 .4rem; }
.legend { display: flex; gap: .8rem; flex-wrap: wrap; font-size: .8rem; }
.key::before {
  content: "";
  display: inline-block;
  width: .55rem;
  height: .55rem;
  margin-right: .35rem;
  border-radius: 50%;
  background: var(--key);
}
.meta { margin-top: .75rem; font-size: .85rem; }
.error { color: var(--amber); }
.error:empty { display: none; }
@media (max-width: 690px) {
  .grid { grid-template-columns: 1fr; }
}
</style>
</head>
<body>
<main>
<header>
  <div><h1>Smart Air Purifier</h1><p class="sub"><span class="connection-dot" id="connectionDot" aria-hidden="true"></span><span id="connection" role="status">Checking purifier Wi-Fi…</span></p></div>
  <span class="badge" id="sensorBadge" role="status">Checking sensor…</span>
</header>
<div class="grid">
  <section class="card">
    <div class="row"><h2>Air quality</h2><span id="quality" class="label">Waiting for data</span></div>
    <div class="gauge" id="gauge"><div><span class="reading" id="pm25">—</span><small>PM2.5 · µg/m³</small></div></div>
    <div class="metrics">
      <div class="metric"><small>PM1.0 · µg/m³</small><span class="reading" id="pm1">—</span></div>
      <div class="metric"><small>PM10 · µg/m³</small><span class="reading" id="pm10">—</span></div>
      <div class="metric"><small>Temperature</small><span class="reading" id="temperature">—</span></div>
      <div class="metric"><small>Humidity</small><span class="reading" id="humidity">—</span></div>
    </div>
  </section>
  <section class="card">
    <h2>Fan control</h2>
    <div class="controls">
      <label><input type="checkbox" id="power" disabled> Power</label>
      <label>Mode <select id="mode" disabled><option value="auto">Automatic</option><option value="manual">Manual</option></select></label>
    </div>
    <div class="row"><label for="speed">Manual speed</label><output id="speedValue" for="speed">—</output></div>
    <input id="speed" type="range" min="0" max="100" value="50" disabled>
    <p class="meta" id="fanHint">Loading fan settings…</p>
    <div class="metrics fan-stats">
      <div class="metric"><small>Duty cycle</small><span class="reading" id="duty">—</span></div>
      <div class="metric">
        <small id="rpmLabel">Fan RPM</small><span class="reading" id="rpm">—</span>
        <meter class="rpm-meter" id="rpmMeter" min="0" max="2500" value="0" aria-labelledby="rpmLabel" hidden></meter>
        <div class="rpm-scale label" aria-hidden="true"><span>0</span><span id="rpmMax">2,500 RPM</span></div>
        <small class="rpm-status" id="rpmStatus"></small>
      </div>
    </div>
    <p class="meta error" id="controlError" role="status"></p>
  </section>
</div>
<div class="grid">
  <figure class="card">
    <h2>Particulate history</h2>
    <canvas class="chart" id="particles" role="img" aria-label="History of PM1.0, PM2.5 and PM10 in micrograms per cubic meter"></canvas>
    <figcaption class="legend"><span class="key" style="--key:#9abcff">PM1.0</span><span class="key" style="--key:#71f1c5">PM2.5</span><span class="key" style="--key:#ffd394">PM10</span></figcaption>
  </figure>
  <figure class="card">
    <h2>Temperature &amp; humidity history</h2>
    <canvas class="chart" id="climate" role="img" aria-label="History of temperature and humidity"></canvas>
    <figcaption class="legend"><span class="key" style="--key:#ffd394">Temperature · left axis</span><span class="key" style="--key:#9abcff">Humidity · right axis</span></figcaption>
  </figure>
</div>
<p class="meta" id="historyInfo">History grows to 5 minutes. The gauge uses demo PM2.5 bands.</p>
</main>
<script>
'use strict';
const el = id => document.getElementById(id);
const power = el('power'), mode = el('mode'), speed = el('speed');
let controlRevision = 0;
let rpmScaleMax = 2500;
let history = [], latestState, polling = false, saving = false, editingSpeed = false, online = false;

async function api(path, options) {
  const response = await fetch(path, {...options, cache:'no-store', signal:AbortSignal.timeout(4000)});
  const data = await response.json();
  if (!response.ok) throw new Error(data.error || 'Request failed');
  return data;
}

function renderControls() {
  if (!latestState) return;
  const fan = latestState.fan;
  const benchMode = !latestState.simulated;
  const disabled = !online || saving || !fan.available;
  power.disabled = disabled;
  mode.disabled = disabled;
  if (!saving) {
    power.checked = fan.power;
    mode.value = fan.mode;
    if (!editingSpeed) speed.value = fan.manualPercent;
  }
  speed.disabled = disabled || !power.checked || mode.value !== 'manual';
  el('speedValue').value = speed.value + '%';
  el('fanHint').textContent = !fan.available ? 'Fan PWM unavailable.' :
    !power.checked ? (benchMode ? 'Stop requested · 12 V remains on.' : 'Fan is switched off.') :
    mode.value === 'auto' ? (latestState.sample ?
      (benchMode ? 'Automatic speed follows live PM2.5.' : 'Automatic speed follows simulated PM2.5.') :
      'Waiting for PM2.5 · automatic fan paused.') :
    benchMode ? 'Manual fan control · 25 kHz PWM' : 'Adjust the simulated fan duty cycle.';
}

function showConnection(message, connected) {
  const status = el('connection');
  if (status.textContent !== message) status.textContent = message;
  el('connectionDot').dataset.online = connected;
}

function showSensorStatus(simulated, sample, reachable = true) {
  const badge = el('sensorBadge');
  const message = simulated ? 'Simulation mode' : !reachable ? 'Sensor unavailable' :
    sample ? 'Live sensor data' : 'Waiting for sensor';
  if (badge.textContent !== message) badge.textContent = message;
  badge.dataset.live = !simulated && reachable && Boolean(sample);
}

function render(state) {
  latestState = state;
  const {sample, fan} = state;
  showSensorStatus(state.simulated, sample);
  for (const key of ['pm1','pm25','pm10','temperature','humidity']) {
    const unit = key === 'temperature' ? '°C' : key === 'humidity' ? '%' : '';
    el(key).textContent = sample ? sample[key].toFixed(1) + unit : '—';
  }
  const value = sample?.pm25;
  el('quality').textContent = !sample ? 'Waiting for PMS7003T data' :
    value < 12 ? 'Low' : value < 25 ? 'Moderate' : value < 40 ? 'Elevated' : 'High';
  el('gauge').style.setProperty('--fill', Math.min((value ?? 0) / 60, 1) * 360 + 'deg');
  el('gauge').style.setProperty('--tone', value < 25 ? 'var(--mint)' : 'var(--amber)');
  el('duty').textContent = fan.available ? fan.duty + '%' : '—';
  el('rpmLabel').textContent = state.simulated ? 'Simulated RPM' : 'Measured RPM';
  el('rpm').textContent = fan.rpm?.toLocaleString() ?? '—';
  const rpmMeter = el('rpmMeter');
  if (!state.simulated && fan.rpm > rpmScaleMax) rpmScaleMax = Math.ceil(fan.rpm / 500) * 500;
  rpmMeter.max = state.simulated ? 2650 : rpmScaleMax;
  rpmMeter.value = fan.rpm ?? 0;
  rpmMeter.hidden = fan.rpm == null;
  el('rpmMax').textContent = rpmMeter.max.toLocaleString() + ' RPM';
  el('rpmStatus').textContent = fan.rpm != null ? '' :
    fan.duty >= 5 ? 'Waiting for tach pulses' : 'Waiting for RPM sample';
  renderControls();
}

function drawChart(id, series, ceiling, leftUnit, rightUnit = '') {
  const canvas = el(id), ctx = canvas.getContext('2d'), dpr = window.devicePixelRatio || 1;
  const width = canvas.clientWidth, height = canvas.clientHeight;
  if (!width || !height) return;
  canvas.width = width * dpr;
  canvas.height = height * dpr;
  ctx.scale(dpr, dpr);
  const left = 37, right = width - (rightUnit ? 35 : 10), top = 13, bottom = height - 23;
  if (right <= left) return;
  ctx.font = '11px system-ui';
  ctx.fillStyle = '#a6b7ca';
  for (let i = 0; i <= 4; i++) {
    const y = bottom - (bottom - top) * i / 4;
    ctx.strokeStyle = '#2b3a4d';
    ctx.beginPath(); ctx.moveTo(left, y); ctx.lineTo(right, y); ctx.stroke();
    ctx.textAlign = 'right';
    ctx.fillText(Math.round(ceiling * i / 4) + leftUnit, left - 5, y + 4);
    if (rightUnit) {
      ctx.textAlign = 'left';
      ctx.fillText(25 * i + rightUnit, right + 5, y + 4);
    }
  }
  if (!history.length) return;
  const first = history[0].tick, last = history.at(-1).tick, span = Math.max(last - first, 1);
  ctx.textAlign = 'left';
  if (last > first) ctx.fillText('-' + (last - first) * 2 + ' s', left, height - 4);
  ctx.textAlign = 'right';
  ctx.fillText('Latest', right, height - 4);
  for (const [key, color, max] of series) {
    ctx.strokeStyle = ctx.fillStyle = color;
    ctx.lineWidth = 2;
    ctx.beginPath();
    history.forEach((sample, index) => {
      const x = last === first ? right : left + (right - left) * (sample.tick - first) / span;
      const y = bottom - (bottom - top) * sample[key] / max;
      if (history.length === 1) ctx.arc(x, y, 2, 0, Math.PI * 2);
      else if (index === 0 || sample.tick !== history[index - 1].tick + 1) ctx.moveTo(x, y);
      else ctx.lineTo(x, y);
    });
    if (history.length === 1) ctx.fill(); else ctx.stroke();
  }
}

function drawHistory() {
  const pmMax = Math.max(80, ...history.map(sample => Math.max(sample.pm1, sample.pm25, sample.pm10)));
  const pmCeiling = Math.ceil(pmMax / 40) * 40;
  const tempCeiling = Math.ceil(Math.max(40, ...history.map(sample => sample.temperature)) / 20) * 20;
  drawChart('particles', [['pm1','#9abcff',pmCeiling],['pm25','#71f1c5',pmCeiling],
    ['pm10','#ffd394',pmCeiling]], pmCeiling, '');
  drawChart('climate', [['temperature','#ffd394',tempCeiling],['humidity','#9abcff',100]], tempCeiling, '°', '%');
}

async function refresh() {
  if (saving || polling) return;
  polling = true;
  const revision = controlRevision;
  try {
    const state = await api('/api/state');
    if (revision !== controlRevision) return;
    online = state.wifiConnected;
    showConnection(online ? 'Purifier Wi-Fi connected · updates every 2 seconds' :
      'Purifier Wi-Fi disconnected', online);
    render(state);
    const last = history.at(-1)?.tick, tick = state.sample?.tick;
    if (last === undefined || (tick !== undefined && (tick < last || tick > last + 1))) {
      try {
        const data = await api('/api/history');
        history = data.samples;
      } catch {
        // Keep the last chart and retry history on the next poll.
      }
    } else if (tick !== undefined && tick !== last) {
      history.push(state.sample);
      history = history.filter(sample => tick - sample.tick < 150).slice(-150);
    }
    drawHistory();
  } catch {
    online = false;
    editingSpeed = false;
    showConnection('Purifier unreachable · retrying', false);
    showSensorStatus(latestState?.simulated, null, false);
    renderControls();
  } finally {
    polling = false;
  }
}

async function saveFan() {
  if (!online || saving) return;
  saving = true;
  ++controlRevision;
  editingSpeed = false;
  el('controlError').textContent = '';
  const body = new URLSearchParams({power:power.checked ? 'on' : 'off', mode:mode.value, manualPercent:speed.value});
  renderControls();
  try {
    const state = await api('/api/fan', {method:'PUT', body});
    saving = false;
    render(state);
  } catch {
    saving = false;
    el('controlError').textContent = 'Fan settings could not be confirmed.';
    renderControls();
  }
}

power.addEventListener('change', saveFan);
mode.addEventListener('change', saveFan);
speed.addEventListener('input', () => {
  editingSpeed = true;
  el('speedValue').value = speed.value + '%';
});
speed.addEventListener('change', saveFan);
speed.addEventListener('blur', () => {
  editingSpeed = false;
  renderControls();
});
window.addEventListener('resize', drawHistory);
refresh();
setInterval(refresh, 2000);
</script>
</body>
</html>
)DASH";
