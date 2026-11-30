// RUÍDO · Central — tudo sobre o MAPA: tipos, regras (iguais às do amp.ino),
// gerador aleatório e desenho da grade 5x5. Não fala com o Supabase.

const TIPOS = {
  inicio:  { rotulo: "Início",  cor: "#3f7a4a", sigla: "IN" },
  vazio:   { rotulo: "Vazio",   cor: "#3b3532", sigla: "··" },
  inimigo: { rotulo: "Inimigo", cor: "#8a0d0d", sigla: "IM" },
  bau:     { rotulo: "Baú",     cor: "#8a6a2a", sigla: "BA" },
  altar:   { rotulo: "Altar",   cor: "#5b3a7a", sigla: "AL" },
  porta:   { rotulo: "Porta",   cor: "#b4501e", sigla: "PO" },
  chave:   { rotulo: "Chave",   cor: "#c9b13a", sigla: "CH" },
  chefe:   { rotulo: "Chefe",   cor: "#e01b1b", sigla: "XX" },
};

const LADO = 5;                                   // grade 5x5 (x e y de 0 a 4)
const DIRECOES = { n: [0, -1], s: [0, 1], l: [1, 0], o: [-1, 0] };
const OPOSTA = { n: "s", s: "n", l: "o", o: "l" };
const MAX_NOME = 23, MAX_TEXTO = 16, MAX_ID = 31;

// ---------------------------------------------------------------- textos
// O LCD e as fontes das placas não têm acento nem ç.
function semAcento(t) {
  return String(t ?? "").normalize("NFD").replace(/[̀-ͯ]/g, "")
    .replace(/ç/g, "c").replace(/Ç/g, "C").replace(/[^A-Za-z0-9 .,!?:;'"()\-]/g, "");
}
const temAcento = (t) => semAcento(t) !== String(t ?? "");

// ---------------------------------------------------------------- mapa no editor
// Dentro do editor, as salas ficam guardadas pela posição: "x,y".
const chave = (x, y) => `${x},${y}`;

function novoMapa() {
  return { area: 1, nome: "Fabrica", salas: {} };
}

function proximoId(mapa) {
  const usados = new Set(Object.values(mapa.salas).map((s) => s.id));
  for (let id = 0; id <= MAX_ID; id++) if (!usados.has(id)) return id;
  return -1;
}

function criarSala(mapa, x, y) {
  const id = proximoId(mapa);
  if (id < 0) return null;
  const temInicio = Object.values(mapa.salas).some((s) => s.tipo === "inicio");
  const sala = { id, x, y, tipo: temInicio ? "vazio" : "inicio", nome: "", texto: "", tranca: false, saidas: {} };
  mapa.salas[chave(x, y)] = sala;
  return sala;
}

function apagarSala(mapa, x, y) {
  const sala = mapa.salas[chave(x, y)];
  if (!sala) return;
  for (const d of Object.keys(sala.saidas)) {          // tira as passagens das vizinhas
    const [dx, dy] = DIRECOES[d];
    const viz = mapa.salas[chave(x + dx, y + dy)];
    if (viz) delete viz.saidas[OPOSTA[d]];
  }
  delete mapa.salas[chave(x, y)];
}

// liga ou desliga a passagem entre duas salas vizinhas (sempre nos dois sentidos)
function alternarPassagem(mapa, x, y, d) {
  const a = mapa.salas[chave(x, y)];
  const [dx, dy] = DIRECOES[d];
  const b = mapa.salas[chave(x + dx, y + dy)];
  if (!a || !b) return;
  if (a.saidas[d]) { delete a.saidas[d]; delete b.saidas[OPOSTA[d]]; }
  else { a.saidas[d] = true; b.saidas[OPOSTA[d]] = true; }
}

// ---------------------------------------------------------------- JSON do jogo
// Formato exato do cartao_sd/mapas/area1.json (o que o amp.ino lê).
function paraJSON(mapa) {
  const salas = Object.values(mapa.salas).sort((a, b) => a.id - b.id).map((s) => {
    const saidas = {};
    for (const d of ["n", "s", "l", "o"]) {
      if (!s.saidas[d]) continue;
      const [dx, dy] = DIRECOES[d];
      const viz = mapa.salas[chave(s.x + dx, s.y + dy)];
      if (viz) saidas[d] = viz.id;
    }
    const sala = { id: s.id, x: s.x, y: s.y, tipo: s.tipo, nome: s.nome, texto: s.texto, saidas };
    if (s.tipo === "porta" && s.tranca) sala.tranca = true;
    return sala;
  });
  const inicio = salas.find((s) => s.tipo === "inicio");
  return { area: Number(mapa.area) || 1, nome: mapa.nome, inicio: inicio ? inicio.id : 0, salas };
}

function deJSON(json) {
  const mapa = { area: json.area ?? 1, nome: json.nome ?? "", salas: {} };
  for (const s of json.salas ?? []) {
    mapa.salas[chave(s.x, s.y)] = {
      id: s.id, x: s.x, y: s.y, tipo: s.tipo, nome: s.nome ?? "", texto: s.texto ?? "",
      tranca: !!s.tranca, saidas: Object.fromEntries(Object.keys(s.saidas ?? {}).map((d) => [d, true])),
    };
  }
  return mapa;
}

// ---------------------------------------------------------------- REGRAS
// Recebe o JSON do jogo e devolve a lista de erros (vazia = mapa válido).
function validar(json) {
  const erros = [];
  const salas = json.salas ?? [];
  const porId = new Map(), porPos = new Map();

  if (!json.nome) erros.push("O mapa precisa de um nome.");
  if (String(json.nome).length > MAX_NOME) erros.push(`Nome do mapa com mais de ${MAX_NOME} caracteres.`);
  if (temAcento(json.nome)) erros.push("Nome do mapa tem acento, ç ou símbolo que o LCD não mostra.");
  if (salas.length === 0) return [...erros, "O mapa não tem salas."];

  for (const s of salas) {
    const n = `Sala ${s.id}`;
    if (!(s.id >= 0 && s.id <= MAX_ID)) erros.push(`${n}: id precisa ir de 0 a ${MAX_ID}.`);
    if (porId.has(s.id)) erros.push(`${n}: id repetido.`);
    porId.set(s.id, s);
    if (!(s.x >= 0 && s.x < LADO && s.y >= 0 && s.y < LADO)) erros.push(`${n}: posição fora da grade 5x5.`);
    if (porPos.has(chave(s.x, s.y))) erros.push(`${n}: já existe outra sala nessa posição.`);
    porPos.set(chave(s.x, s.y), s);
    if (!TIPOS[s.tipo]) erros.push(`${n}: tipo "${s.tipo}" não existe.`);
    if (!s.nome) erros.push(`${n}: falta o nome.`);
    if (String(s.nome).length > MAX_NOME) erros.push(`${n}: nome com mais de ${MAX_NOME} caracteres.`);
    if (String(s.texto).length > MAX_TEXTO) erros.push(`${n}: texto com mais de ${MAX_TEXTO} caracteres.`);
    if (temAcento(s.nome) || temAcento(s.texto)) erros.push(`${n}: tem acento, ç ou símbolo que o LCD não mostra.`);
  }

  for (const s of salas) {                              // passagens
    for (const [d, alvo] of Object.entries(s.saidas ?? {})) {
      const n = `Sala ${s.id}`;
      if (!DIRECOES[d]) { erros.push(`${n}: direção "${d}" não existe (use n, s, l, o).`); continue; }
      const viz = porId.get(alvo);
      if (!viz) { erros.push(`${n}: saída ${d} aponta para a sala ${alvo}, que não existe.`); continue; }
      const [dx, dy] = DIRECOES[d];
      if (viz.x !== s.x + dx || viz.y !== s.y + dy) erros.push(`${n}: saída ${d} vai para a sala ${alvo}, que não é vizinha nessa direção.`);
      if (viz.saidas?.[OPOSTA[d]] !== s.id) erros.push(`${n}: passagem ${d} para a sala ${alvo} não volta (falta ${OPOSTA[d]}).`);
    }
  }

  const inicios = salas.filter((s) => s.tipo === "inicio");
  const chefes = salas.filter((s) => s.tipo === "chefe");
  if (inicios.length !== 1) erros.push(`Precisa de exatamente 1 sala "inicio" (tem ${inicios.length}).`);
  if (chefes.length !== 1) erros.push(`Precisa de exatamente 1 sala "chefe" (tem ${chefes.length}).`);
  if (inicios.length === 1 && json.inicio !== inicios[0].id) erros.push('O campo "inicio" não aponta para a sala de início.');

  if (inicios.length === 1) {
    const alcancaveis = alcance(porId, inicios[0].id);
    for (const s of salas) if (!alcancaveis.has(s.id)) erros.push(`Sala ${s.id} ("${s.nome}") não é alcançável a partir do início.`);
    for (const p of salas.filter((s) => s.tipo === "porta" && s.tranca)) {
      const semPassar = alcance(porId, inicios[0].id, p.id);
      const temChave = salas.some((s) => s.tipo === "chave" && semPassar.has(s.id));
      if (!temChave) erros.push(`Porta ${p.id} ("${p.nome}"): nenhuma sala "chave" alcançável sem passar por ela.`);
    }
  }
  return erros;
}

// salas que dá para alcançar a partir de "de" (sem entrar em "evitar")
function alcance(porId, de, evitar = -1) {
  const vistos = new Set([de]), fila = [de];
  while (fila.length) {
    const s = porId.get(fila.shift());
    for (const alvo of Object.values(s?.saidas ?? {})) {
      if (alvo === evitar || vistos.has(alvo) || !porId.has(alvo)) continue;
      vistos.add(alvo); fila.push(alvo);
    }
  }
  return vistos;
}

// ---------------------------------------------------------------- GERADOR
const NOMES = {
  inicio:  ["Linha de montagem", "Portaria dos fundos", "Doca de entrada", "Vestiario sujo"],
  vazio:   ["Corredor de graxa", "Galpao escuro", "Sala das caldeiras", "Deposito de sucata", "Refeitorio vazio", "Escada de servico",
            "Tunel de cabos", "Esteira enferrujada", "Almoxarifado", "Banheiro quebrado", "Sala de controle", "Passarela de ferro"],
  inimigo: ["Prensa hidraulica", "Forno de fundicao", "Camara fria", "Area de solda", "Tanque de acido", "Triturador"],
  bau:     ["Armario do turno", "Caixa de ferramentas", "Cofre do gerente", "Gaveta do capataz"],
  altar:   ["Capela dos operarios", "Santuario de pecas", "Mesa de oferendas"],
  porta:   ["Portao de carga", "Porta corta-fogo", "Grade de seguranca", "Eclusa de ar"],
  chave:   ["Escritorio do vigia", "Quadro de chaves", "Guarita", "Sala do encarregado"],
  chefe:   ["Sala das maquinas", "Alto-forno", "Nucleo da fabrica", "Poco do elevador"],
};
const TEXTOS = {
  inicio:  ["Esteira parada", "Luz piscando", "Sirene distante", "Cartao de ponto"],
  vazio:   ["Cheiro de oleo", "Pingos no teto", "Eco metalico", "Vidro no chao", "Vapor quente", "Fios soltos",
            "Silencio pesado", "Ratos correndo", "Poeira no ar", "Marcas de unha"],
  inimigo: ["Algo se mexe", "Respiracao rouca", "Passos pesados", "Metal rangendo"],
  bau:     ["Cadeado velho", "Algo brilha", "Tampa amassada"],
  altar:   ["Velas acesas", "Sangue seco", "Sussurros"],
  porta:   ["Portao fechado", "Trava pesada", "Grade de ferro"],
  chave:   ["Chave no gancho", "Molho de chaves", "Chave oxidada"],
  chefe:   ["RUIDO ENSURDECE", "Ele te espera", "Motor ronca"],
};
const SORTEIO_COMUM = ["inimigo", "inimigo", "bau", "altar", "vazio", "vazio", "vazio"];

const sortear = (lista) => lista[Math.floor(Math.random() * lista.length)];
function embaralhar(lista) {
  for (let i = lista.length - 1; i > 0; i--) { const j = Math.floor(Math.random() * (i + 1)); [lista[i], lista[j]] = [lista[j], lista[i]]; }
  return lista;
}

// Gera uma árvore de salas (sem ciclos): assim a porta trancada bloqueia mesmo o caminho até o chefe.
function gerarAleatorio(area = 1, nome = "Fabrica") {
  for (let tentativa = 0; tentativa < 200; tentativa++) {
    const total = 8 + Math.floor(Math.random() * 7);            // 8 a 14 salas
    const inicio = [Math.floor(Math.random() * LADO), LADO - 1];  // começa na linha de baixo
    const pai = new Map([[chave(...inicio), null]]);
    const ordem = [chave(...inicio)];
    while (ordem.length < total) {
      const [x, y] = sortear(ordem).split(",").map(Number);
      const d = sortear(Object.keys(DIRECOES));
      const [nx, ny] = [x + DIRECOES[d][0], y + DIRECOES[d][1]];
      if (nx < 0 || ny < 0 || nx >= LADO || ny >= LADO || pai.has(chave(nx, ny))) continue;
      pai.set(chave(nx, ny), chave(x, y)); ordem.push(chave(nx, ny));
    }

    // profundidade de cada sala: o chefe fica na mais longe do início
    const prof = new Map([[ordem[0], 0]]);
    for (const k of ordem.slice(1)) prof.set(k, prof.get(pai.get(k)) + 1);
    const kChefe = ordem.reduce((a, b) => (prof.get(b) > prof.get(a) ? b : a));
    const caminho = [];
    for (let k = kChefe; k; k = pai.get(k)) caminho.unshift(k);
    if (caminho.length < 4) continue;                             // precisa de espaço para porta e chave
    const kPorta = caminho[caminho.length - 2];                   // a porta fica logo antes do chefe

    // a chave vai numa sala que não fica atrás da porta
    const atrasDaPorta = new Set([kPorta]);
    for (const k of ordem) { for (let p = k; p; p = pai.get(p)) if (p === kPorta) { atrasDaPorta.add(k); break; } }
    const opcoesChave = ordem.filter((k) => k !== ordem[0] && !atrasDaPorta.has(k));
    if (!opcoesChave.length) continue;
    const kChave = opcoesChave.reduce((a, b) => (prof.get(b) > prof.get(a) ? b : a));

    // ids na ordem de criação (o início é 0) e tipos
    const mapa = { area, nome, salas: {} };
    const usados = new Set();
    const nomeLivre = (tipo) => { const l = embaralhar([...NOMES[tipo]]).find((n) => !usados.has(n)) ?? sortear(NOMES[tipo]); usados.add(l); return l; };
    ordem.forEach((k, id) => {
      const [x, y] = k.split(",").map(Number);
      const tipo = k === ordem[0] ? "inicio" : k === kChefe ? "chefe" : k === kPorta ? "porta" : k === kChave ? "chave" : sortear(SORTEIO_COMUM);
      mapa.salas[k] = { id, x, y, tipo, nome: nomeLivre(tipo), texto: sortear(TEXTOS[tipo]), tranca: tipo === "porta", saidas: {} };
    });
    for (const [k, p] of pai) {                                   // passagens da árvore
      if (!p) continue;
      const [x, y] = p.split(",").map(Number), [nx, ny] = k.split(",").map(Number);
      const d = Object.keys(DIRECOES).find((d) => DIRECOES[d][0] === nx - x && DIRECOES[d][1] === ny - y);
      mapa.salas[p].saidas[d] = true; mapa.salas[k].saidas[OPOSTA[d]] = true;
    }
    if (validar(paraJSON(mapa)).length === 0) return mapa;
  }
  return novoMapa();
}

// ---------------------------------------------------------------- DESENHO
// A grade tem 9x9 posições: células (pares) e passagens entre elas (ímpares).
function desenharGrade(el, mapa, op = {}) {
  el.innerHTML = "";
  for (let r = 0; r < LADO * 2 - 1; r++) {
    for (let c = 0; c < LADO * 2 - 1; c++) {
      const x = Math.floor(c / 2), y = Math.floor(r / 2);
      let n;
      if (r % 2 === 0 && c % 2 === 0) {                           // célula
        const s = mapa.salas[chave(x, y)];
        n = document.createElement("button");
        n.className = "celula" + (s ? " sala" : "") + (op.selecionada === chave(x, y) ? " selecionada" : "");
        n.type = "button";
        n.setAttribute("aria-label", s ? `Sala ${s.id}, ${TIPOS[s.tipo]?.rotulo ?? s.tipo}` : `Vazio ${x},${y}`);
        if (s) {
          n.style.background = TIPOS[s.tipo]?.cor ?? "#333";
          n.textContent = TIPOS[s.tipo]?.sigla ?? "?";
          const id = document.createElement("small"); id.textContent = s.id; n.appendChild(id);
        }
        n.disabled = !op.aoClicarCelula;
        if (op.aoClicarCelula) n.addEventListener("click", () => op.aoClicarCelula(x, y));
      } else if (r % 2 === 0 || c % 2 === 0) {                    // passagem
        const d = r % 2 === 0 ? "l" : "s";
        const a = mapa.salas[chave(x, y)];
        const [dx, dy] = DIRECOES[d];
        const b = mapa.salas[chave(x + dx, y + dy)];
        n = document.createElement("button");
        n.type = "button";
        n.className = "passagem " + (d === "l" ? "h" : "v") + (a?.saidas[d] ? " ligada" : "");
        n.setAttribute("aria-label", `Passagem entre ${x},${y} e ${x + dx},${y + dy}`);
        n.disabled = !(op.aoClicarPassagem && a && b);
        if (op.aoClicarPassagem && a && b) n.addEventListener("click", () => op.aoClicarPassagem(x, y, d));
      } else {
        n = document.createElement("span");                       // canto entre 4 células
      }
      el.appendChild(n);
    }
  }
}
