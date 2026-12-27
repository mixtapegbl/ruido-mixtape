// joga horas ao acaso para achar travamento: node testa.mjs
import { Mundo, cartao, mod } from './no.mjs';
for (let s = 1; s <= 4; s++) {
  const m = await Mundo.abre(mod('amp.wasm'), mod('pedal.wasm'), cartao(), { fio() {}, bip() {} }, s);
  m.liga(); m.pedal.x.sim_volt(7, 2); m.pedal.x.sim_volt(3, 2); let r = s * 7919; const R = n => (r = (r * 1103515245 + 12345) & 0x7fffffff) % n;
  const vi = new Set(), t0 = performance.now(); let mortes = 0, antes = 0, g = null;
  for (let i = 0; i < 24000; i++) {
    const k = R(20);
    if (k < 9) { const p = [5, 5, 5, 2, 4, 5, 6, 1, 5][k]; m.pino(p, 0); m.pino(p, 1, 60 + R(60)); } else if (k < 17) m.gira(R(2) ? 1 : -1);
    else if (k === 17) m.pedal.x.sim_dht(10 + R(30), 20 + R(70)); else if (k === 18) m.pedal.x.sim_volt(7, R(2) ? 2 : .2); else m.pedal.x.sim_volt(3, R(2) ? 2 : .1);
    if (i % 900 === 0) m.amp.x.sim_treino(R(20));
    m.ate(m.agora() + 40 + R(260)); const e = m.estado(); vi.add(e.inimigo); if (e.fim && !antes) mortes++; antes = e.fim;
    if (i === 9000) g = m.guarda(); if (i === 9001) { m.devolve(g); }
    if (!(e.vida >= 0 && e.vida <= e.vidaMax)) throw new Error('vida estranha ' + JSON.stringify(e));
  }
  console.log('semente', s, (m.agora() / 60000).toFixed(0), 'min de jogo em', ((performance.now() - t0) / 1000).toFixed(0), 's · monstros', vi.size, '· mortes', mortes, m.estado().area, m.amp.x.memory.buffer.byteLength / 65536);
}
