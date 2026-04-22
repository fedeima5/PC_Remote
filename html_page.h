#ifndef HTML_PAGE_H
#define HTML_PAGE_H

const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="es">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>PC Remote C3</title>
<link href="https://fonts.googleapis.com/css2?family=Share+Tech+Mono&family=Rajdhani:wght@300;500;700&display=swap" rel="stylesheet">
<style>
  :root {
    --bg: #0a0a0a; --surface: #111111; --border: #1e1e1e;
    --red: #c0392b; --red-dim: #7d1f16; --green: #27ae60; --green-glow: rgba(39,174,96,0.3);
    --text: #e0e0e0; --text-dim: #444;
    --mono: 'Share Tech Mono', monospace; --display: 'Rajdhani', sans-serif;
  }
  * { margin:0; padding:0; box-sizing:border-box; }
  body {
    background: var(--bg); color: var(--text); font-family: var(--display);
    min-height: 100vh; display: flex; flex-direction: column; align-items: center; padding: 40px 20px;
    background-image: repeating-linear-gradient(0deg, transparent, transparent 40px, rgba(255,255,255,0.012) 40px, rgba(255,255,255,0.012) 41px), repeating-linear-gradient(90deg, transparent, transparent 40px, rgba(255,255,255,0.012) 40px, rgba(255,255,255,0.012) 41px);
  }
  header { width: 100%; max-width: 480px; display: flex; align-items: center; justify-content: space-between; margin-bottom: 40px; border-bottom: 1px solid var(--border); padding-bottom: 16px; }
  header h1 { font-size: 1.4rem; font-weight: 700; letter-spacing: 0.2em; text-transform: uppercase; color: var(--red); }
  header span { font-family: var(--mono); font-size: 0.7rem; color: var(--text-dim); }
  .card { background: var(--surface); border: 1px solid var(--border); padding: 28px; width: 100%; max-width: 480px; margin-bottom: 16px; }
  .card-label { font-family: var(--mono); font-size: 0.65rem; color: var(--text-dim); letter-spacing: 0.2em; text-transform: uppercase; margin-bottom: 16px; }
  .status-row { display: flex; align-items: center; gap: 14px; }
  .dot { width: 12px; height: 12px; border-radius: 50%; background: var(--text-dim); transition: 0.4s; }
  .dot.on { background: var(--green); box-shadow: 0 0 10px var(--green-glow); animation: p 2s infinite; }
  @keyframes p { 0%, 100% { opacity: 1; } 50% { opacity: 0.6; } }
  #estado-texto { font-size: 1.8rem; font-weight: 700; letter-spacing: 0.15em; }
  #uptime { font-family: var(--mono); font-size: 0.75rem; color: var(--text-dim); margin-top: 10px; }
  .btn-row { display: flex; gap: 12px; margin-bottom: 20px; }
  .btn { flex: 1; padding: 16px; border: 1px solid var(--red-dim); background: transparent; color: var(--red); font-family: var(--display); font-weight: 700; text-transform: uppercase; cursor: pointer; transition: 0.2s; }
  .btn:hover { background: var(--red); color: #fff; }
  .btn.reset { border-color: #333; color: var(--text-dim); }
  .mini-footer { display: flex; gap: 10px; border-top: 1px solid #1a1a1a; padding-top: 15px; }
  .btn-mini { flex:1; text-decoration:none; color: #333; font-family: var(--mono); font-size: 0.6rem; text-transform: uppercase; border: 1px solid #1a1a1a; padding: 6px; text-align: center; transition: 0.3s; }
  .btn-mini:hover { color: var(--text); border-color: #444; background: #151515; }
  #log-box { font-family: var(--mono); font-size: 0.7rem; color: var(--text-dim); line-height: 1.8; max-height: 120px; overflow-y: auto; white-space: pre-wrap; }
</style>
</head>
<body>
<header><h1>PC Remote</h1><span>ESP32-C3 // HYBRID</span></header>
<div class="card">
  <div class="card-label">// Estado</div>
  <div class="status-row"><div class="dot off" id="dot"></div><div id="estado-texto">APAGADA</div></div>
  <div id="uptime">uptime: ---</div>
</div>
<div class="card">
  <div class="card-label">// Control</div>
  <div class="btn-row">
    <button class="btn" onclick="accion('power')">Power</button>
    <button class="btn reset" onclick="accion('reset')">Reset 5s</button>
  </div>
  <div class="mini-footer">
    <a href="/setup" class="btn-mini">_config_wifi</a>
    <a href="/edit" class="btn-mini">_file_manager</a>
  </div>
</div>
<div class="card"><div class="card-label">// Log</div><div id="log-box">Iniciando...</div></div>
<script>
  function accion(t){ fetch('/'+t); }
  const es = new EventSource('/events');
  es.addEventListener('estado', e => {
    const d = JSON.parse(e.data);
    document.getElementById('dot').className = 'dot ' + (d.encendida?'on':'off');
    document.getElementById('estado-texto').textContent = d.encendida?'ENCENDIDA':'APAGADA';
    document.getElementById('estado-texto').style.color = d.encendida?'var(--green)':'var(--red)';
    document.getElementById('uptime').textContent = 'uptime: ' + d.uptime;
  });
  es.addEventListener('log', e => { document.getElementById('log-box').textContent = e.data; });
</script>
</body>
</html>
)rawliteral";

#endif