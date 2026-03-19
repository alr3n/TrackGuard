#pragma once

static const char index_html[] = R"rawhtml(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0, user-scalable=no">
<title>TRACKGUARD</title>
<link href="https://fonts.googleapis.com/css2?family=Rajdhani:wght@400;600;700&family=Share+Tech+Mono&display=swap" rel="stylesheet">
<style>
  :root {
    --bg:      #0a0e1a;
    --surface: #0d1428;
    --panel:   #111c35;
    --card:    #152040;
    --border:  #1e3060;
    --gold:    #f0b429;
    --gold2:   #ffd166;
    --blue:    #2a6bcc;
    --blue2:   #4a8fe8;
    --text:    #dce8ff;
    --dim:     #3a5080;
    --danger:  #e84040;
    --glow-g:  0 0 14px rgba(240,180,41,0.4);
    --glow-b:  0 0 14px rgba(74,143,232,0.4);
  }
  *,*::before,*::after{box-sizing:border-box;margin:0;padding:0}
  body{background:var(--bg);color:var(--text);font-family:'Rajdhani',sans-serif;min-height:100vh;overflow-x:hidden;padding-bottom:28px}

  /* subtle grid bg */
  body::after{content:'';position:fixed;inset:0;background-image:linear-gradient(rgba(42,107,204,0.04) 1px,transparent 1px),linear-gradient(90deg,rgba(42,107,204,0.04) 1px,transparent 1px);background-size:32px 32px;pointer-events:none;z-index:0}

  /* scanlines */
  body::before{content:'';position:fixed;inset:0;background:repeating-linear-gradient(0deg,transparent,transparent 3px,rgba(0,0,0,0.06) 3px,rgba(0,0,0,0.06) 4px);pointer-events:none;z-index:999}

  /* everything above grid */
  header,main,footer{position:relative;z-index:1}

  header{display:flex;align-items:center;justify-content:space-between;padding:12px 16px;border-bottom:1px solid var(--border);background:var(--surface)}

  .logo{font-family:'Rajdhani',sans-serif;font-weight:700;font-size:1.25rem;letter-spacing:4px;color:var(--gold);text-shadow:var(--glow-g)}
  .logo span{color:var(--blue2)}

  .status-row{display:flex;align-items:center;gap:8px;font-family:'Share Tech Mono',monospace;font-size:0.62rem;color:var(--dim)}
  .dot{width:8px;height:8px;border-radius:50%;background:var(--dim);flex-shrink:0}
  .dot.live{background:var(--gold);box-shadow:0 0 6px var(--gold);animation:blink 1.4s infinite}
  @keyframes blink{0%,100%{opacity:1}50%{opacity:0.3}}

  /* feed */
  .feed-wrap{position:relative;margin:12px;border:1px solid var(--border);border-radius:6px;overflow:hidden;background:#000;aspect-ratio:4/3}
  .feed-label{position:absolute;top:8px;left:10px;font-family:'Share Tech Mono',monospace;font-size:0.58rem;color:var(--gold);letter-spacing:2px;z-index:2}
  .corner{position:absolute;width:14px;height:14px;z-index:4}
  .tl{top:4px;left:4px;border-top:2px solid var(--gold);border-left:2px solid var(--gold)}
  .tr{top:4px;right:4px;border-top:2px solid var(--gold);border-right:2px solid var(--gold)}
  .bl{bottom:4px;left:4px;border-bottom:2px solid var(--gold);border-left:2px solid var(--gold)}
  .br{bottom:4px;right:4px;border-bottom:2px solid var(--gold);border-right:2px solid var(--gold)}
  #stream-img{width:100%;height:100%;object-fit:cover;display:none}
  .placeholder{position:absolute;inset:0;display:flex;flex-direction:column;align-items:center;justify-content:center;gap:8px;color:var(--dim);font-size:0.7rem;letter-spacing:1px}
  #feed-status{position:absolute;bottom:8px;right:10px;font-family:'Share Tech Mono',monospace;font-size:0.58rem;color:var(--dim);z-index:2;letter-spacing:1px}

  /* divider label */
  .slabel{font-family:'Share Tech Mono',monospace;font-size:0.58rem;letter-spacing:3px;color:var(--dim);padding:10px 16px 4px;text-transform:uppercase;display:flex;align-items:center;gap:8px}
  .slabel::after{content:'';flex:1;height:1px;background:var(--border)}

  /* stream btn */
  .stream-btn{display:block;width:calc(100% - 24px);margin:4px 12px;background:transparent;border:1px solid var(--gold);border-radius:6px;color:var(--gold);font-family:'Rajdhani',sans-serif;font-size:0.9rem;font-weight:700;letter-spacing:3px;padding:10px;cursor:pointer;text-transform:uppercase;transition:all .15s;-webkit-tap-highlight-color:transparent}
  .stream-btn.on{background:rgba(240,180,41,0.12);box-shadow:var(--glow-g)}

  /* quality */
  .qual-row{display:flex;align-items:center;gap:10px;padding:4px 16px 8px;font-family:'Share Tech Mono',monospace;font-size:0.62rem;color:var(--dim)}
  .qual-row input[type=range]{flex:1;accent-color:var(--gold)}
  #qv{color:var(--gold);min-width:30px;text-align:right}

  /* dpad */
  .dpad{display:grid;grid-template-columns:repeat(3,70px);grid-template-rows:repeat(3,70px);gap:5px;justify-content:center;margin:8px auto}
  .db{background:var(--card);border:1px solid var(--border);border-radius:6px;color:var(--gold);font-size:1.4rem;cursor:pointer;display:flex;align-items:center;justify-content:center;transition:all .1s;-webkit-tap-highlight-color:transparent;user-select:none}
  .db:active{background:rgba(240,180,41,0.15);box-shadow:var(--glow-g);transform:scale(0.93)}
  .dc{background:var(--card);border:1px solid var(--danger);border-radius:50%;color:var(--danger);font-family:'Rajdhani',sans-serif;font-size:0.6rem;font-weight:700;letter-spacing:1px;cursor:pointer;display:flex;align-items:center;justify-content:center;transition:all .1s;-webkit-tap-highlight-color:transparent;user-select:none}
  .dc:active{background:rgba(232,64,64,0.15);box-shadow:0 0 12px rgba(232,64,64,0.4);transform:scale(0.93)}
  .de{pointer-events:none}

  /* icon buttons */
  .btn-row{display:flex;gap:8px;padding:4px 12px}
  .ib{flex:1;background:var(--card);border:1px solid var(--border);border-radius:6px;color:var(--text);font-family:'Rajdhani',sans-serif;font-weight:600;font-size:0.7rem;letter-spacing:1px;padding:10px 4px;cursor:pointer;display:flex;flex-direction:column;align-items:center;gap:5px;transition:all .15s;-webkit-tap-highlight-color:transparent;user-select:none}
  .ib .ic{font-size:1.2rem}
  .ib:active{background:rgba(74,143,232,0.15);border-color:var(--blue2);color:var(--blue2);box-shadow:var(--glow-b)}
  .ib.led-on{background:rgba(240,180,41,0.15);border-color:var(--gold);color:var(--gold);box-shadow:var(--glow-g)}

  /* mode buttons */
  .mb{flex:1;background:var(--card);border:1px solid var(--border);border-radius:6px;color:var(--dim);font-family:'Rajdhani',sans-serif;font-weight:600;font-size:0.7rem;letter-spacing:1px;padding:10px 4px;cursor:pointer;display:flex;flex-direction:column;align-items:center;gap:5px;transition:all .15s;-webkit-tap-highlight-color:transparent;user-select:none}
  .mb .ic{font-size:1.1rem}
  .mb.active{background:rgba(240,180,41,0.1);border-color:var(--gold);color:var(--gold);box-shadow:var(--glow-g)}

  footer{text-align:center;font-family:'Share Tech Mono',monospace;font-size:0.52rem;color:var(--dim);letter-spacing:2px;padding:14px;border-top:1px solid var(--border);margin-top:14px}
  footer span{color:var(--gold)}
</style>
</head>
<body>

<header>
  <div class="logo">TRACK<span>GUARD</span></div>
  <div class="status-row">
    <div class="dot" id="dot"></div>
    <span id="stxt">OFFLINE</span>
  </div>
</header>

<main>
  <!-- Camera Feed -->
  <div class="feed-wrap">
    <div class="feed-label">LIVE FEED</div>
    <div class="corner tl"></div><div class="corner tr"></div>
    <div class="corner bl"></div><div class="corner br"></div>
    <div class="placeholder" id="ph">
      <svg width="40" height="40" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1" opacity=".25">
        <path d="M23 7l-7 5 7 5V7z"/><rect x="1" y="5" width="15" height="14" rx="2"/>
      </svg>
      TAP START STREAM
    </div>
    <img id="stream-img" alt="feed"/>
    <div id="feed-status">NO SIGNAL</div>
  </div>

  <button class="stream-btn" id="sbtn" onclick="toggleStream()">&#9654; START STREAM</button>

  <!-- Quality -->
  <div class="slabel">IMAGE QUALITY</div>
  <div class="qual-row">
    <span>LOW</span>
    <input type="range" id="qs" min="1" max="4" step="1" value="2" oninput="setQ(this.value)">
    <span>HIGH</span>
    <span id="qv">MED</span>
  </div>

  <!-- D-Pad -->
  <div class="slabel">MOVEMENT</div>
  <div class="dpad">
    <div class="de"></div>
    <button class="db" ontouchstart="hold('F')" ontouchend="rel()" onmousedown="hold('F')" onmouseup="rel()">&#9650;</button>
    <div class="de"></div>

    <button class="db" ontouchstart="hold('L')" ontouchend="rel()" onmousedown="hold('L')" onmouseup="rel()">&#9664;</button>
    <button class="dc" onmousedown="cmd('S')" ontouchstart="cmd('S')">STOP</button>
    <button class="db" ontouchstart="hold('R')" ontouchend="rel()" onmousedown="hold('R')" onmouseup="rel()">&#9654;</button>

    <div class="de"></div>
    <button class="db" ontouchstart="hold('B')" ontouchend="rel()" onmousedown="hold('B')" onmouseup="rel()">&#9660;</button>
    <div class="de"></div>
  </div>

  <!-- Camera / LED -->
  <div class="slabel">CAMERA / LED</div>
  <div class="btn-row">
    <button class="ib" ontouchstart="hold('H')" ontouchend="rel()" onmousedown="hold('H')" onmouseup="rel()">
      <span class="ic">&#128316;</span>RAISE
    </button>
    <button class="ib" ontouchstart="hold('G')" ontouchend="rel()" onmousedown="hold('G')" onmouseup="rel()">
      <span class="ic">&#128317;</span>DROP
    </button>
    <button class="ib" id="ledbtn" onclick="toggleLed()">
      <span class="ic">&#128161;</span><span id="ledlbl">LED OFF</span>
    </button>
    <button class="ib" onclick="capture()">
      <span class="ic">&#128247;</span>CAPTURE
    </button>
  </div>

  <!-- Auto Modes -->
  <div class="slabel">AUTO MODES</div>
  <div class="btn-row">
    <button class="mb" id="mA" onclick="toggleMode('A','mA')"><span class="ic">&#128737;</span>AVOID</button>
    <button class="mb" id="mZ" onclick="toggleMode('Z','mZ')"><span class="ic">&#127919;</span>FOLLOW</button>
    <button class="mb" id="mT" onclick="toggleMode('T','mT')"><span class="ic">&#12316;</span>TRACE</button>
    <button class="mb" id="mX" onclick="toggleMode('X','mX')"><span class="ic">&#9995;</span>HAND</button>
  </div>

  <!-- Hand Follow Status -->
  <div id="hand-status" style="display:none;margin:4px 12px 0;padding:8px 12px;border:1px solid var(--border);border-radius:6px;background:var(--card);font-family:'Share Tech Mono',monospace;font-size:0.6rem;color:var(--dim);letter-spacing:1px">
    <span style="color:var(--gold)">SMART FOLLOW</span> &nbsp;&#183;&nbsp;
    MOTION: <span id="hs-skin">--</span> &nbsp;&#183;&nbsp;
    POS: <span id="hs-pos">--</span> &nbsp;&#183;&nbsp;
    CMD: <span id="hs-cmd" style="color:var(--gold2)">--</span>
  </div>
</main>

<footer>ESP32-CAM &middot; OV3660 &middot; <span>192.168.4.1</span> &middot; TRACKGUARD</footer>

<script>
var H = window.location.hostname || '192.168.4.1';
var streaming = false, ledOn = false, activeMode = null;
var qMap = {1:'LOW',2:'MED',3:'HIGH',4:'MAX'};
var qVal = {1:63,2:18,3:15,4:10};

// ── Hand follow — motion-based tracking ─────────────────────────────────────
var handInterval  = null;
var handCanvas    = document.createElement('canvas');
var handCtx       = handCanvas.getContext('2d', {willReadFrequently: true});
var prevGray      = null;   // previous frame as grayscale array
var lastHandCmd   = '';
var W = 80, H2 = 60;        // small canvas — fast pixel scan
handCanvas.width  = W;
handCanvas.height = H2;

// Convert RGBA pixel array → grayscale Float32Array
function toGray(px) {
  var g = new Float32Array(W * H2);
  for (var i = 0; i < px.length; i += 4)
    g[i >> 2] = 0.299 * px[i] + 0.587 * px[i+1] + 0.114 * px[i+2];
  return g;
}

// Fetch a frame as a grayscale array via /capture
function fetchGray() {
  return new Promise(function(resolve) {
    fetch('http://' + H + ':80/capture', {signal: AbortSignal.timeout(2500)})
      .then(function(r) { return r.blob(); })
      .then(function(blob) {
        var url = URL.createObjectURL(blob);
        var img = new Image();
        img.onload = function() {
          handCtx.drawImage(img, 0, 0, W, H2);
          URL.revokeObjectURL(url);
          var px = handCtx.getImageData(0, 0, W, H2).data;
          resolve(toGray(px));
        };
        img.onerror = function() { URL.revokeObjectURL(url); resolve(null); };
        img.src = url;
      })
      .catch(function() { resolve(null); });
  });
}

async function processHandFrame() {
  if (activeMode !== 'mX') return;

  var gray = await fetchGray();
  if (!gray) return;

  // First frame — just store, nothing to compare yet
  if (!prevGray) { prevGray = gray; return; }

  // Diff: find pixels that changed significantly (threshold = 25/255)
  var THRESH = 25;
  var sumX = 0, sumY = 0, cnt = 0, totalDiff = 0;
  for (var i = 0; i < gray.length; i++) {
    var d = Math.abs(gray[i] - prevGray[i]);
    totalDiff += d;
    if (d > THRESH) {
      sumX += i % W;
      sumY += Math.floor(i / W);
      cnt++;
    }
  }
  prevGray = gray;  // update for next frame

  var motionRatio = cnt / (W * H2);
  var pct         = (motionRatio * 100).toFixed(1);
  var newCmd      = 'S';
  var posLabel    = 'NONE';

  if (motionRatio < 0.02) {
    // Not enough motion — robot stays put
    newCmd = 'S'; posLabel = 'STILL';
  } else {
    var cx    = sumX / cnt;
    var deadL = W * 0.33;
    var deadR = W * 0.67;
    posLabel  = cx < deadL ? 'LEFT' : cx > deadR ? 'RIGHT' : 'CENTER';

    // Motion area tells us distance:
    // large area  = hand very close  → back off
    // small area  = hand far         → move forward
    // medium area = good range       → just steer
    if (motionRatio > 0.40) {
      newCmd = 'B'; posLabel = 'TOO CLOSE';
    } else if (motionRatio < 0.05) {
      newCmd = 'F'; posLabel = 'TOO FAR';
    } else if (posLabel === 'LEFT') {
      newCmd = 'L';
    } else if (posLabel === 'RIGHT') {
      newCmd = 'R';
    } else {
      newCmd = 'F';   // centered + good distance → keep following forward
    }
  }

  document.getElementById('hs-skin').textContent = pct + '%';
  document.getElementById('hs-pos').textContent  = posLabel;
  document.getElementById('hs-cmd').textContent  = newCmd;

  // Always resend — Arduino stops after each timed move
  if (newCmd !== 'S' || lastHandCmd !== 'S') {
    cmd(newCmd);
  }
  lastHandCmd = newCmd;
}

function startHandFollow() {
  prevGray    = null;
  lastHandCmd = '';
  document.getElementById('hand-status').style.display = 'block';
  document.getElementById('hs-skin').textContent = '--';
  document.getElementById('hs-pos').textContent  = 'CALIBRATING...';
  document.getElementById('hs-cmd').textContent  = '--';
  cmd('M');  // put Arduino into smart obstacle-aware follow mode
  // Warm up: grab first reference frame, then start tracking
  fetchGray().then(function(g) {
    prevGray = g;
    handInterval = setInterval(processHandFrame, 400);
  });
}

function stopHandFollow() {
  if (handInterval) { clearInterval(handInterval); handInterval = null; }
  prevGray    = null;
  lastHandCmd = '';
  document.getElementById('hand-status').style.display = 'none';
  cmd('S');
}
// ────────────────────────────────────────────────────────────────────────────

function setStatus(t, live) {
  document.getElementById('stxt').textContent = t;
  document.getElementById('dot').className = 'dot' + (live ? ' live' : '');
}

function cmd(c) {
  fetch('http://'+H+':80/state?cmd='+c, {signal:AbortSignal.timeout(2000)})
    .then(function(r){ if(r.ok) setStatus('CMD: '+c, streaming); })
    .catch(function(){ setStatus('NO RESPONSE', false); });
}

function hold(c) { cmd(c); }
function rel()   { cmd('S'); }

function toggleStream() {
  var img = document.getElementById('stream-img');
  var ph  = document.getElementById('ph');
  var btn = document.getElementById('sbtn');
  var fs  = document.getElementById('feed-status');
  if (!streaming) {
    streaming = true;
    img.src = 'http://'+H+':81/stream';
    img.style.display = 'block';
    ph.style.display = 'none';
    btn.textContent = '\u25A0 STOP STREAM';
    btn.classList.add('on');
    fs.textContent = 'CONNECTING...';
    setStatus('STREAMING', true);
    img.onload  = function(){ fs.textContent='LIVE \u00B7 OV3660'; setStatus('LIVE',true); };
    img.onerror = function(){ fs.textContent='CAMERA OFFLINE'; setStatus('CAM ERROR',false); };
  } else {
    streaming = false;
    img.src = ''; img.style.display = 'none';
    ph.style.display = 'flex';
    btn.textContent = '\u25B6 START STREAM';
    btn.classList.remove('on');
    fs.textContent = 'NO SIGNAL';
    setStatus('CONNECTED', false);
  }
}

function setQ(v) {
  document.getElementById('qv').textContent = qMap[v]||'MED';
  fetch('http://'+H+':80/control?var=quality&val='+(qVal[v]||18),{signal:AbortSignal.timeout(2000)}).catch(function(){});
}

function toggleLed() {
  ledOn = !ledOn;
  cmd(ledOn ? 'W' : 'w');
  document.getElementById('ledlbl').textContent = ledOn ? 'LED ON' : 'LED OFF';
  document.getElementById('ledbtn').className = 'ib' + (ledOn ? ' led-on' : '');
}

function capture() { window.open('http://'+H+':80/capture','_blank'); }

function toggleMode(c, id) {
  // Deactivate previous mode
  if (activeMode && activeMode !== id) {
    document.getElementById(activeMode).classList.remove('active');
    if (activeMode === 'mX') stopHandFollow();
  }
  var b = document.getElementById(id);
  if (activeMode === id) {
    // Turning off
    b.classList.remove('active');
    if (id === 'mX') stopHandFollow(); else cmd('S');
    activeMode = null;
  } else {
    // Turning on
    b.classList.add('active');
    activeMode = id;
    if (id === 'mX') startHandFollow(); else cmd(c);
  }
}

document.addEventListener('contextmenu', function(e){ e.preventDefault(); });

fetch('http://'+H+':80/',{signal:AbortSignal.timeout(2000)})
  .then(function(){ setStatus('CONNECTED',false); })
  .catch(function(){ setStatus('OFFLINE',false); });
</script>
</body>
</html>
)rawhtml";

static const size_t index_html_len = sizeof(index_html) - 1;
