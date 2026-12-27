// roda as duas placas sem navegador, para testar. Usado pelo testa.mjs
import fs from 'fs'; import path from 'path';
const src = fs.readFileSync(new URL('mundo.js', import.meta.url), 'utf8'); export const { Mundo } = new Function(src + ';return {Mundo}')();
export function cartao() { const m = new Map(); const R = new URL('../cartao_sd', import.meta.url).pathname;
  for (const d of ['mapas', 'sprites']) for (const f of fs.readdirSync(R + '/' + d)) if (!f.endsWith('.md')) m.set('/' + d + '/' + f, new Uint8Array(fs.readFileSync(R + '/' + d + '/' + f)));
  for (const f of ['fabrica', 'chefe']) { const n = 22050, b = new Uint8Array(44 + n * 2), v = new DataView(b.buffer); const w = (p, t) => [...t].forEach((c, i) => b[p + i] = c.charCodeAt(0));
    w(0, 'RIFF'); v.setUint32(4, 36 + n * 2, true); w(8, 'WAVEfmt '); v.setUint32(16, 16, true); v.setUint16(20, 1, true); v.setUint16(22, 1, true); v.setUint32(24, 22050, true); v.setUint32(28, 44100, true); v.setUint16(32, 2, true); v.setUint16(34, 16, true); w(36, 'data'); v.setUint32(40, n * 2, true); m.set('/som/' + f + '.wav', b); }
  return m; }
export const mod = f => new WebAssembly.Module(fs.readFileSync(new URL('obra/' + f, import.meta.url)));
export function foto(m, nome) { const g = m.amp.u8(m.amp.x.sim_tela(0), 153600), p = m.amp.u8(m.amp.x.sim_tela(1), 25600), o = m.pedal.u8(m.pedal.x.sim_tela(0), 8192); m.pedal.x.sim_lcd(); const l = m.pedal.caixinha(256); fs.writeFileSync(nome, Buffer.concat([g, p, o, l].map(x => Buffer.from(x)))); }
