// ---------------------------------------------------------------- a pagina
const $ = id => document.getElementById(id);
const VERSAO = '%%VERSAO%%';
const avisa = (t, ms = 2600) => { $('aviso').textContent = t; clearTimeout(avisa.t); if (ms) avisa.t = setTimeout(() => { $('aviso').textContent = ''; }, ms); };

function bytes(id) {
  const t = atob($(id).textContent.trim()), b = new Uint8Array(t.length);
  for (let i = 0; i < t.length; i++) b[i] = t.charCodeAt(i);
  return b;
}
const abreGz = async id => new Uint8Array(await new Response(new Blob([bytes(id)]).stream().pipeThrough(new DecompressionStream('gzip'))).arrayBuffer());

// ---- a CAIXA: musica em volta e efeitos 8 bits, com a mesma conta da placa de som
const TAXA = 22050;
const RUIDO = 9, TRI = 8;
const EFEITOS = [
  [[50, 2, RUIDO, 15], [40, 4, RUIDO, 10]],
  [[84, 2, .125, 15], [91, 2, .125, 15], [96, 3, .125, 15], [60, 6, RUIDO, 14]],
  [[55, 3, .5, 15], [49, 3, .5, 12], [43, 6, .5, 9]],
  [[83, 3, .25, 12], [88, 8, .25, 12]],
  [[72, 6, TRI, 15], [76, 6, TRI, 15], [79, 6, TRI, 15], [84, 14, TRI, 15]],
];
const caixa = {
  ctx: null, musicas: {}, tocando: null, qual: '', nota: 0,
  liga() {
    if (this.ctx) { if (this.ctx.state !== 'running') this.ctx.resume().catch(() => {}); return; }
    const C = window.AudioContext || window.webkitAudioContext;
    if (!C) return;
    const c = this.ctx = new C();
    this.medidor = c.createAnalyser(); this.medidor.fftSize = 512; this.medidor.connect(c.destination);
    this.vm = c.createGain(); this.ve = c.createGain(); this.vm.connect(this.medidor); this.ve.connect(this.medidor);
    this.volumes();
    this.fx = EFEITOS.map(e => this.monta(e));
    for (const [nome, id, dura] of [['/som/fabrica.wav', 'd-fabrica', 45.714286], ['/som/chefe.wav', 'd-chefe', 29.09093]])
      c.decodeAudioData(bytes(id).buffer, b => { b.volta = dura; this.musicas[nome] = b; if (this.qual === nome) this.toca(nome); }, () => {});
    const dica = () => { $('dicaSom').style.display = c.state === 'running' ? 'none' : ''; };
    c.onstatechange = dica; dica();
    if (c.state !== 'running') c.resume().catch(() => {});
    this.toca(this.qual);
  },
  volumes() { if (!this.ctx) return; this.vm.gain.value = $('musica').value / 10; this.ve.gain.value = $('efeitos').value / 10; },
  monta(passos) {
    const n = passos.reduce((s, p) => s + p[1], 0) * Math.floor(TAXA / 60), b = this.ctx.createBuffer(1, n, TAXA), d = b.getChannelData(0);
    let i = 0, fase = 0, lfsr = 0x7fff, degrau = 0;
    for (const [nota, quadros, onda, vol] of passos) {
      const passo = 440 * 2 ** ((nota - 69) / 12) / TAXA;
      for (let k = quadros * Math.floor(TAXA / 60); k--;) {
        fase = (fase + passo) % 1;
        let s;
        if (onda === RUIDO) { const g = Math.floor(fase * 16); if (g !== degrau) { degrau = g; lfsr = lfsr >> 1 | ((lfsr ^ lfsr >> 1) & 1) << 14; } s = lfsr & 1 ? 1 : -1; }
        else if (onda === TRI) s = fase < .5 ? fase * 4 - 1 : 3 - fase * 4;
        else s = fase < onda ? 1 : -1;
        d[i++] = s * vol / 15 * .62;
      }
    }
    return b;
  },
  toca(nome) {
    this.qual = nome;
    if (this.tocando) { this.tocando.stop(); this.tocando = null; }
    const b = this.musicas[nome];
    if (!this.ctx || !b) return;
    const s = this.ctx.createBufferSource(), sobra = b.duration - b.volta;
    s.buffer = b; s.loop = true;
    s.loopStart = sobra > .02 ? .05 : 0; s.loopEnd = s.loopStart + b.volta;   // o mp3 pode vir com uma folga no comeco
    s.connect(this.vm); s.start(0, s.loopStart); this.tocando = s;
  },
  efeito(n) { if (!this.ctx || !this.fx[n]) return; const s = this.ctx.createBufferSource(); s.buffer = this.fx[n]; s.connect(this.ve); s.start(); },
  // chegou pelo fio do AMP
  fio(tipo, a) { if (tipo === 0x10) this.efeito(a); },
  bip(f, ms) {
    if (!this.ctx) return;
    const o = this.ctx.createOscillator(), g = this.ctx.createGain(), t = this.ctx.currentTime;
    o.type = 'square'; o.frequency.value = f; g.gain.value = .07; o.connect(g); g.connect(this.ve); o.start(t); o.stop(t + ms / 1000);
  },
  forca() {
    if (!this.ctx) return 0;
    const v = this.onda ||= new Uint8Array(512); this.medidor.getByteTimeDomainData(v);
    let m = 0; for (const x of v) m = Math.max(m, Math.abs(x - 128)); return m / 128;
  },
};

// ---- as quatro telas
const COR = new Uint32Array(65536);
for (let i = 0; i < 65536; i++) { const v = (i & 255) << 8 | i >> 8; COR[i] = 0xff000000 | ((v & 31) * 255 / 31 | 0) << 16 | ((v >> 5 & 63) * 255 / 63 | 0) << 8 | ((v >> 11) * 255 / 31 | 0); }
// cada tela e pintada do tamanho real e depois aumentada, para o ponto ficar nitido em qualquer tamanho
function tela(id, w, h) {
  const m = document.createElement('canvas'); m.width = w; m.height = h;
  const c = $(id), y = c.getContext('2d'), x = m.getContext('2d'), im = x.createImageData(w, h);
  y.imageSmoothingEnabled = false;
  return { p: new Uint32Array(im.data.buffer), mostra() { x.putImageData(im, 0, 0); y.drawImage(m, 0, 0, c.width, c.height); } };
}
const T = { grande: tela('grande', 240, 320), pequena: tela('pequena', 160, 80), oled: tela('oled', 128, 64) };
const lcd = $('lcd').getContext('2d'); let lcdAntes = '';
function pinta565(t, placa, p) {
  const v = new Uint16Array(placa.x.memory.buffer, p, t.p.length);
  for (let i = 0; i < v.length; i++) t.p[i] = COR[v[i]];
  t.mostra();
}
function pintaLcd() {
  mundo.pedal.x.sim_lcd();
  const v = mundo.pedal.caixinha(256), agora = v.join();
  if (agora === lcdAntes) return;
  lcdAntes = agora;
  lcd.fillStyle = '#2438d6'; lcd.fillRect(0, 0, 388, 82);
  for (let l = 0; l < 2; l++) for (let c = 0; c < 16; c++) for (let y = 0; y < 8; y++) for (let b = 0; b < 5; b++) {
    lcd.fillStyle = v[(l * 16 + c) * 8 + y] >> 4 - b & 1 ? '#f4f7ff' : '#2f45e2';
    lcd.fillRect(4 + c * 24 + b * 4, 7 + l * 36 + y * 4, 3.4, 3.4);
  }
}
let enviosAntes = -1, quadrosAntes = -1, girado = 0;
function pinta() {
  const a = mundo.amp.x, p = mundo.pedal.x;
  if (a.sim_envios() !== enviosAntes) { enviosAntes = a.sim_envios(); pinta565(T.grande, mundo.amp, a.sim_tela(0)); }
  pinta565(T.pequena, mundo.amp, a.sim_tela(1));
  if (p.sim_quadros() !== quadrosAntes) {
    quadrosAntes = p.sim_quadros();
    const v = mundo.pedal.u8(p.sim_tela(0), 8192), t = T.oled;
    for (let i = 0; i < 8192; i++) t.p[i] = v[i] ? 0xffffecd2 : 0xff0a0604;
    t.mostra();
  }
  pintaLcd();
  const l = p.sim_led();
  $('led').style.background = l ? `rgb(${l & 1 ? 255 : 30},${l & 2 ? 230 : 30},${l & 4 ? 255 : 30})` : '#333';
  if (!parado.matches) $('cone').style.scale = 1 + caixa.forca() * .09;
}
const parado = matchMedia('(prefers-reduced-motion:reduce)');

// ---- botoes do PEDAL
const apertado = new Set();
function desce(p) { if (!mundo || apertado.has(p)) return; apertado.add(p); mundo.pino(p, 0); desce[p] = performance.now(); treme(); pe(p)?.classList.add('f'); }
function sobe(p) { if (!apertado.delete(p)) return; mundo.pino(p, 1, Math.max(0, 60 - (performance.now() - desce[p]))); pe(p)?.classList.remove('f'); }
const treme = () => { try { navigator.vibrate?.(9); } catch {} };
const pe = p => document.querySelector(`[data-p="${p}"]`);
function gira(d) { if (!mundo) return; mundo.gira(d); girado += d * 18; $('knob').style.setProperty('--g', girado + 'deg'); }
const segurando = { d: 0, prox: 0 };
function comecaGiro(d) { segurando.d = d; gira(d); segurando.prox = performance.now() + 190; }

function segura(el, liga, solta) {
  el.addEventListener('pointerdown', e => { if (e.button) return; e.preventDefault(); el.focus({ preventScroll: true, focusVisible: false }); try { el.setPointerCapture(e.pointerId); } catch {} liga(); });
  for (const ev of ['pointerup', 'pointercancel', 'lostpointercapture']) el.addEventListener(ev, solta);
  el.addEventListener('contextmenu', e => e.preventDefault());
}
document.querySelectorAll('[data-p]').forEach(b => segura(b, () => desce(+b.dataset.p), () => sobe(+b.dataset.p)));
segura($('esq'), () => comecaGiro(-1), () => { segurando.d = 0; });
segura($('dir'), () => comecaGiro(1), () => { segurando.d = 0; });
segura($('mao'), () => poeMao(true), () => poeMao(false));

// arrastar o botao de girar: 18 graus = um clique, como o de verdade
{ const k = $('knob'); let ang = null, resto = 0;
  const onde = e => { const r = k.getBoundingClientRect(); return Math.atan2(e.clientY - r.top - r.height / 2, e.clientX - r.left - r.width / 2) * 180 / Math.PI; };
  segura(k, () => {}, () => { ang = null; });
  k.addEventListener('pointerdown', e => { ang = onde(e); resto = 0; });
  k.addEventListener('pointermove', e => { if (ang === null) return; const a = onde(e); resto += ((a - ang + 540) % 360) - 180; ang = a; while (Math.abs(resto) >= 18) { const d = Math.sign(resto); gira(d); resto -= d * 18; } });
}
let rolou = 0;
addEventListener('wheel', e => {
  const alvo = e.target.closest?.('#knob') || (mundo && noJogo.luta && e.target.closest?.('.jogo'));
  if (!alvo) return;
  e.preventDefault(); rolou += e.deltaMode ? e.deltaY * 30 : e.deltaY;
  while (Math.abs(rolou) >= 40) { gira(Math.sign(rolou)); rolou -= Math.sign(rolou) * 40; }
}, { passive: false });

const TECLA = { ArrowUp: 2, ArrowDown: 4, w: 2, s: 4, Enter: 5, ' ': 5, m: 1, Escape: 6, Backspace: 6, v: 6 };
addEventListener('keydown', e => {
  if (e.ctrlKey || e.metaKey || e.altKey || e.target.closest('input,select')) return;
  const t = e.key.length === 1 ? e.key.toLowerCase() : e.key;
  // Enter e espaco num botao da pagina continuam sendo o clique dele
  if ((t === 'Enter' || t === ' ') && e.target.closest('.largo,#parede')) return;
  const lado = t === 'ArrowLeft' || t === 'a' ? -1 : t === 'ArrowRight' || t === 'd' ? 1 : 0;
  if (!lado && !(t in TECLA) && t !== 'h' && t !== 'l') return;
  e.preventDefault();
  if (e.repeat) return;
  if (lado) comecaGiro(lado); else if (t === 'h') poeMao(true); else if (t === 'l') $('luz').click(); else desce(TECLA[t]);
});
addEventListener('keyup', e => {
  const t = e.key.length === 1 ? e.key.toLowerCase() : e.key;
  if (t === 'ArrowLeft' || t === 'a' || t === 'ArrowRight' || t === 'd') segurando.d = 0; else if (t === 'h') poeMao(false); else if (t in TECLA) sobe(TECLA[t]);
});
addEventListener('blur', () => { segurando.d = 0; poeMao(false); [...apertado].forEach(sobe); });
// no computador o som libera ao apertar; no celular, so quando o dedo sai da tela
for (const ev of ['pointerdown', 'pointerup', 'touchend', 'click', 'keydown']) addEventListener(ev, e => { if (ev !== 'pointerdown' || e.pointerType === 'mouse') caixa.liga(); }, true);

// ---- o quarto
let mao = false, acesa = true;
function poeMao(v) { mao = v; $('mao').classList.toggle('f', v); quarto(); }
function quarto() {
  if (!mundo) return;
  const x = mundo.pedal.x;
  x.sim_volt(7, acesa ? 2 : .25);
  x.sim_volt(3, mao ? .12 : acesa ? 2 : 1.25);       // no escuro, a luz das telas ainda bate no sensor da mao
  x.sim_dht(+$('temp').value, +$('umid').value);
}
function mostraQuarto() {
  $('tempV').textContent = $('temp').value + ' °C'; $('umidV').textContent = $('umid').value + '%';
  $('musicaV').textContent = $('musica').value; $('efeitosV').textContent = $('efeitos').value;
  $('luz').setAttribute('aria-checked', acesa); document.documentElement.classList.toggle('escuro', !acesa);
}
$('parede').onclick = () => $('luz').click();
// depois do clique o teclado volta para o jogo
addEventListener('click', e => { if (e.detail) e.target.closest?.('.largo,#parede')?.blur(); });
$('luz').onclick = () => { acesa = !acesa; mostraQuarto(); quarto(); lembra(); };
for (const id of ['temp', 'umid', 'musica', 'efeitos']) $(id).oninput = () => { mostraQuarto(); quarto(); caixa.volumes(); lembra(); };
function lembra() { try { localStorage.ruido = JSON.stringify([acesa, $('temp').value, $('umid').value, $('musica').value, $('efeitos').value]); } catch {} }
try { const g = JSON.parse(localStorage.ruido); acesa = g[0] !== false; ['temp', 'umid', 'musica', 'efeitos'].forEach((id, i) => { $(id).value = g[i + 1]; }); } catch {}
mostraQuarto();

// ---- guardar a partida neste navegador
const banco = new Promise(r => { try { const q = indexedDB.open('ruido', 1); q.onupgradeneeded = () => q.result.createObjectStore('g'); q.onsuccess = () => r(q.result); q.onerror = q.onblocked = () => r(null); } catch { r(null); } });
async function gaveta(modo, f) { const b = await banco; if (!b) return null; return new Promise(r => { try { const q = f(b.transaction('g', modo).objectStore('g')); q.onsuccess = () => r(q.result ?? null); q.onerror = () => r(null); } catch { r(null); } }); }
let ultimaGuarda = 0;
function guarda() { if (!mundo) return; ultimaGuarda = performance.now(); gaveta('readwrite', g => g.put({ versao: VERSAO, ...mundo.guarda() }, 'partida')); }
document.addEventListener('visibilitychange', () => { if (document.hidden) guarda(); });
addEventListener('pagehide', guarda);

// ---- ligar tudo
avisa('Ligando as placas...', 0);
let mundo = null, programas, cartao, inicio = 0, noJogo = {}, querTreino = -1;
async function novoMundo() { return Mundo.abre(...programas, cartao, caixa, Math.random() * 1e6 | 0); }
async function comeca(salvo) {
  mundo = null;
  let m = await novoMundo();
  if (salvo) try { m.devolve(salvo); for (const p of [1, 2, 4, 5, 6, 10, 11, 12]) m.pino(p, 1); } catch { salvo = null; m = await novoMundo(); }
  mundo = m; quarto();
  if (!salvo) m.liga();
  quarto(); apertado.clear(); caixa.qual = '?'; enviosAntes = quadrosAntes = -1; inicio = performance.now() - m.agora(); noJogo = m.estado();
}
function quadro(agora) {
  requestAnimationFrame(quadro);
  if (!mundo) return;
  try {
    if (segurando.d && agora >= segurando.prox) { gira(segurando.d); segurando.prox = agora + 68; }
    let ate = performance.now() - inicio;
    if (ate - mundo.agora() > 120) { inicio += ate - mundo.agora() - 60; ate = performance.now() - inicio; }   // aba parada: o jogo tambem para
    mundo.ate(ate);
    noJogo = mundo.estado();
    if (querTreino >= 0 && !noJogo.troca) { if (noJogo.luta) mundo.amp.x.sim_sai(); else { mundo.amp.x.sim_treino(querTreino); querTreino = -1; } }
    const m = mundo.amp.texto(mundo.amp.x.sim_musica());
    if (m !== caixa.qual) caixa.toca(m);
    pinta();
    if (performance.now() - ultimaGuarda > 20000) guarda();
  } catch (e) { mundo = null; console.error(e); gaveta('readwrite', g => g.delete('partida')); avisa('A placa travou. Aperte "Começar de novo".', 0); }
}
let certeza = 0;
$('novo').onclick = async () => {
  if (mundo && Date.now() - certeza > 3000) { certeza = Date.now(); $('novo').textContent = 'Apagar a partida? Aperte de novo'; setTimeout(() => { $('novo').textContent = 'Começar de novo'; }, 3000); return; }
  certeza = 0; $('novo').textContent = 'Começar de novo';
  await gaveta('readwrite', g => g.delete('partida')); await comeca(null); avisa('Jogo novo'); scrollTo({ top: 0, behavior: 'smooth' });
};
$('treino').onchange = e => {
  const q = e.target.value; e.target.value = ''; e.target.blur();
  if (q === '' || !mundo) return;
  if (noJogo.luta && !noJogo.treino) { avisa('Termine esta luta primeiro'); return; }
  querTreino = +q; scrollTo({ top: 0, behavior: 'smooth' });
};
$('cheia').onclick = () => { const d = document; (d.fullscreenElement ? d.exitFullscreen() : d.documentElement.requestFullscreen?.() ?? Promise.reject()).catch(() => avisa('Este navegador não deixou abrir em tela cheia')); };

(async () => {
  try {
    const [a, p, c] = await Promise.all(['d-amp', 'd-pedal', 'd-cartao'].map(abreGz));
    programas = await Promise.all([WebAssembly.compile(a), WebAssembly.compile(p)]);
    // o cartao: 4 bytes com o tamanho do indice, o indice e os arquivos um atras do outro
    const n = new DataView(c.buffer).getUint32(0, true); let pos = 4 + n; cartao = new Map();
    for (const [nome, tam] of JSON.parse(new TextDecoder().decode(c.subarray(4, pos)))) { cartao.set(nome, c.subarray(pos, pos + tam)); pos += tam; }
    const g = await gaveta('readonly', s => s.get('partida')), salvo = g?.versao === VERSAO ? g : null;
    await comeca(salvo);
    for (let i = 0; i < 20; i++) $('treino').add(new Option(mundo.amp.texto(mundo.amp.x.sim_nome(i)) + (i % 4 === 3 ? ' (chefe)' : ''), i));
    avisa(salvo ? 'Continuando de onde você parou' : '', salvo ? 2600 : 1);
    requestAnimationFrame(quadro);
  } catch (e) { console.error(e); avisa('Não consegui ligar o jogo neste navegador. Atualize o navegador e tente de novo.', 0); }
})();
