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
:root{color-scheme:dark;--bg:#101419;--panel:#191f26;--line:#323b46;--text:#eef3f6;--muted:#aab9c6;--mint:#72e5bb;--amber:#ffca81;--blue:#8dbdff}
*{box-sizing:border-box}
body{margin:0;background:radial-gradient(ellipse at top,#203039 0,transparent 42rem),var(--bg);color:var(--text);font:1rem/1.5 system-ui,sans-serif}
main{max-width:1100px;margin:auto;padding:clamp(1rem,4vw,3.5rem)}
header,.row,.controls{display:flex;align-items:center;justify-content:space-between;gap:1rem;flex-wrap:wrap}
header{margin-bottom:1.5rem}h1,h2,p,figure{margin:0}h1{font-size:clamp(1.8rem,4vw,3rem);letter-spacing:-.045em}h2{font-size:1.08rem}
.sub,.label,small,legend,.meta{color:var(--muted)}
.connection-dot{display:inline-block;width:.55rem;height:.55rem;margin-right:.4rem;border-radius:50%;background:var(--amber)}
.connection-dot[data-online="true"]{background:var(--mint)}
.badge{border:1px solid #716044;color:var(--amber);border-radius:2rem;padding:.3rem .75rem;font-size:.85rem;font-weight:650}
.grid{display:grid;grid-template-columns:minmax(0,1.25fr) minmax(0,1fr);gap:1rem;margin-bottom:1rem}
.card{border:1px solid var(--line);background:var(--panel);border-radius:1rem;padding:1.25rem;min-width:0}
.gauge{--fill:0deg;--tone:var(--mint);width:172px;aspect-ratio:1;margin:1rem auto;position:relative;display:grid;place-items:center;border-radius:50%;background:conic-gradient(var(--tone) var(--fill),var(--line) 0)}
.gauge::before{content:"";position:absolute;inset:10px;background:var(--panel);border-radius:50%}
.gauge div{position:relative;text-align:center}.reading{display:block;font-size:2rem;font-weight:650;font-variant-numeric:tabular-nums}
.metrics{display:grid;grid-template-columns:repeat(auto-fit,minmax(88px,1fr));gap:.5rem}
.metric{border-top:1px solid var(--line);padding-top:.65rem}
.controls{margin:1rem 0;justify-content:flex-start}.controls label{cursor:pointer}
select{padding:.4rem .6rem;border:1px solid var(--line);border-radius:.4rem;background:var(--bg)}
input{accent-color:var(--mint)}input[type=range]{width:100%;margin:.75rem 0}
:focus-visible{outline:2px solid var(--blue);outline-offset:3px}
.fan-stats{margin-top:1rem}.fan-stats>div{flex:1}
.chart{width:100%;height:170px;display:block;margin-top:.5rem}
.legend{display:flex;gap:.8rem;flex-wrap:wrap;font-size:.8rem}
.key::before{content:"";display:inline-block;width:.55rem;height:.55rem;margin-right:.35rem;border-radius:50%;background:var(--key)}
.meta{margin-top:.75rem;font-size:.85rem}.error{color:var(--amber);min-height:1.5em}
@media(max-width:690px){.grid{grid-template-columns:1fr}.card{padding:1rem}}
</style>
</head>
<body>
<main>
<header>
  <div><h1>Smart Air Purifier</h1><p class="sub"><span class="connection-dot" id="connectionDot" aria-hidden="true"></span><span id="connection" role="status">Checking purifier Wi-Fi…</span></p></div>
  <span class="badge">Simulation mode</span>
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
      <div class="metric"><small>Simulated RPM</small><span class="reading" id="rpm">—</span></div>
    </div>
    <p class="meta error" id="controlError" role="status"></p>
  </section>
</div>
<div class="grid">
  <figure class="card">
    <h2>Particulate history</h2>
    <canvas class="chart" id="particles" role="img" aria-label="History of simulated PM1.0, PM2.5 and PM10 in micrograms per cubic meter"></canvas>
    <figcaption class="legend"><span class="key" style="--key:#8dbdff">PM1.0</span><span class="key" style="--key:#72e5bb">PM2.5</span><span class="key" style="--key:#ffca81">PM10</span></figcaption>
  </figure>
  <figure class="card">
    <h2>Temperature &amp; humidity history</h2>
    <canvas class="chart" id="climate" role="img" aria-label="History of simulated temperature and humidity"></canvas>
    <figcaption class="legend"><span class="key" style="--key:#ffca81">Temperature · left axis</span><span class="key" style="--key:#8dbdff">Humidity · right axis</span></figcaption>
  </figure>
</div>
<p class="meta" id="historyInfo">History grows to 5 minutes. The gauge uses demo PM2.5 bands.</p>
</main>
<script>
'use strict';
const el = id => document.getElementById(id);
const power = el('power'), mode = el('mode'), speed = el('speed');
let controlRevision = 0;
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
  power.disabled = mode.disabled = !online || saving;
  if (!saving) {
    power.checked = fan.power;
    mode.value = fan.mode;
    if (!editingSpeed) speed.value = fan.manualPercent;
  }
  speed.disabled = !online || saving || !power.checked || mode.value !== 'manual';
  el('speedValue').value = speed.value + '%';
  el('fanHint').textContent = !power.checked ? 'Fan is switched off.' :
    mode.value === 'auto' ? 'Automatic speed follows simulated PM2.5.' : 'Adjust the simulated fan duty cycle.';
}

function showConnection(message, connected) {
  const status = el('connection');
  if (status.textContent !== message) status.textContent = message;
  el('connectionDot').dataset.online = connected;
}

function render(state) {
  latestState = state;
  const {sample, fan} = state;
  for (const key of ['pm1','pm25','pm10']) el(key).textContent = sample[key].toFixed(1);
  el('temperature').textContent = sample.temperature.toFixed(1) + '°C';
  el('humidity').textContent = sample.humidity.toFixed(1) + '%';
  const value = sample.pm25;
  el('quality').textContent = value < 12 ? 'Low' : value < 25 ? 'Moderate' : value < 40 ? 'Elevated' : 'High';
  el('gauge').style.setProperty('--fill', Math.min(value / 60, 1) * 360 + 'deg');
  el('gauge').style.setProperty('--tone', value < 25 ? 'var(--mint)' : 'var(--amber)');
  el('duty').textContent = fan.duty + '%';
  el('rpm').textContent = fan.rpm.toLocaleString();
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
  ctx.fillStyle = '#aab9c6';
  for (let i = 0; i <= 4; i++) {
    const y = bottom - (bottom - top) * i / 4;
    ctx.strokeStyle = '#323b46';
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
  drawChart('particles', [['pm1','#8dbdff',80],['pm25','#72e5bb',80],['pm10','#ffca81',80]], 80, '');
  drawChart('climate', [['temperature','#ffca81',40],['humidity','#8dbdff',100]], 40, '°', '%');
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
    const last = history.at(-1)?.tick, tick = state.sample.tick;
    if (last === undefined || tick < last || tick > last + 1) {
      try {
        const data = await api('/api/history');
        history = data.samples;
      } catch {
        // Keep the last chart and retry history on the next poll.
      }
    } else if (tick !== last) {
      history.push(state.sample);
      history = history.filter(sample => tick - sample.tick < 150).slice(-150);
    }
    drawHistory();
  } catch {
    online = false;
    editingSpeed = false;
    showConnection('Purifier unreachable · retrying', false);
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
