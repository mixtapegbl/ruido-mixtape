// ---------------------------------------------------------------- as duas placas
// AMP e PEDAL sao o codigo de verdade, cada um com a sua memoria e o seu relogio.
class Placa {
  static async abre(nome, modulo, js) {
    const p = new Placa(), wasi = {};
    for (const i of WebAssembly.Module.imports(modulo))
      if (i.module !== 'js') wasi[i.name] = i.name === 'proc_exit' ? () => { throw new Error(nome + ' parou'); } : () => 0;
    p.x = (await WebAssembly.instantiate(modulo, { js, wasi_snapshot_preview1: wasi })).exports;
    p.x._initialize();
    return p;
  }
  u8(p, n) { return new Uint8Array(this.x.memory.buffer, p, n); }
  texto(p) { const m = new Uint8Array(this.x.memory.buffer); let f = p; while (m[f]) f++; return new TextDecoder().decode(m.subarray(p, f)); }
  caixinha(n) { return this.u8(this.x.sim_caixinha(), n); }
}

class Mundo {
  // cartao: Map de caminho para Uint8Array. som: { fio(tipo, a, b), bip(freq, ms) }
  static async abre(moduloAmp, moduloPedal, cartao, som, semente) {
    const m = new Mundo(), nomes = [...cartao.keys()], arquivos = [...cartao.values()];
    const leva = (de, para) => (t, p, n) => { m[para].caixinha(n).set(m[de].u8(p, n)); m[para].x.sim_radio(t, n); };
    m.amp = await Placa.abre('AMP', moduloAmp, {
      radio: leva('amp', 'pedal'),
      fio: (tipo, a, b) => som.fio(tipo, a, b),
      sd_abre: (p, n) => nomes.indexOf(new TextDecoder().decode(m.amp.u8(p, n))),
      sd_tam: id => arquivos[id].length,
      sd_le: (id, pos, p, n) => { m.amp.u8(p, n).set(arquivos[id].subarray(pos, pos + n)); },
    });
    m.pedal = await Placa.abre('PEDAL', moduloPedal, {
      radio: leva('pedal', 'amp'),
      bip: (f, ms) => som.bip(f, ms),
    });
    m.semente = semente; m.credito = 0;
    return m;
  }
  liga() {
    this.amp.x.sim_inicio(3210, this.semente * 31 + 3);
    this.pedal.x.sim_inicio(912345, this.semente * 77 + 5);
  }
  agora() { return Math.min(this.amp.x.sim_agora(), this.pedal.x.sim_agora()); }
  // anda as duas ate a hora t (em ms), sempre a que esta atrasada primeiro
  ate(t) {
    const a = this.amp.x, p = this.pedal.x;
    for (;;) {
      const ta = a.sim_agora(), tp = p.sim_agora();
      if (Math.min(ta, tp) >= t) return;
      if (tp <= ta) p.sim_loop();
      else { while (ta - this.credito >= 46.44) { this.credito += 46.44; a.sim_credito(4); } a.sim_loop(); }
    }
  }
  pino(p, nivel, depois = 0) { this.pedal.x.sim_pino(this.pedal.x.sim_agora() + 0.01 + depois, p, nivel); }
  // um clique do encoder: os dois contatos na ordem de verdade
  gira(d) {
    const q = d > 0 ? [[0, 1], [0, 0], [1, 0], [1, 1]] : [[1, 0], [0, 0], [0, 1], [1, 1]];
    const x = this.pedal.x, t = Math.max(x.sim_agora() + 1, this.proximoGiro || 0);
    q.forEach(([a, b], i) => { x.sim_pino(t + 3 * i, 10, a); x.sim_pino(t + 3 * i + 0.1, 11, b); });
    this.proximoGiro = t + 14;
  }
  estado() {
    this.amp.x.sim_estado(0);
    const v = new Float64Array(this.amp.x.memory.buffer.slice(this.amp.x.sim_caixinha(), this.amp.x.sim_caixinha() + 112));
    const [luta, vida, vidaMax, corrupcao, area, fim, menu, inimigo, treino, nivel, sala, fase, troca, vidaDele] = v;
    return { luta, vida, vidaMax, corrupcao, area, fim, menu, inimigo, treino, nivel, sala, fase, troca, vidaDele };
  }
  // a partida inteira e a memoria das duas placas
  guarda() { return { amp: this.amp.x.memory.buffer.slice(0), pedal: this.pedal.x.memory.buffer.slice(0), credito: this.credito }; }
  devolve(g) {
    for (const n of ['amp', 'pedal']) {
      const mem = this[n].x.memory, falta = g[n].byteLength - mem.buffer.byteLength;
      if (falta > 0) mem.grow(falta / 65536);
      new Uint8Array(mem.buffer).set(new Uint8Array(g[n]));
    }
    this.credito = g.credito;
  }
}
