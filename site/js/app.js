// RUÍDO · Central — telas, login e Supabase (tabela "mapas").
{
  const sb = supabase.createClient(SUPABASE_URL, SUPABASE_CHAVE);
  const $ = (id) => document.getElementById(id);

  let usuario = null;          // quem está logado
  let mapa = novoMapa();       // mapa aberto no editor
  let idSalvo = null;          // id do mapa no Supabase (null = ainda não salvo)
  let selecionada = null;      // célula escolhida no editor ("x,y")

  // ------------------------------------------------------------ mensagens
  function aviso(el, texto, tipo = "") {
    el.textContent = texto;
    el.className = "msg" + (tipo ? " " + tipo : "");
  }

  // ------------------------------------------------------------ telas (#inicio, #editor...)
  function mostrar() {
    const hash = location.hash.slice(1) || "inicio";
    const tela = hash.startsWith("mapa-") ? "mapa" : hash;
    for (const t of ["inicio", "login", "editor", "mapa", "console"]) $("tela-" + t).hidden = t !== tela;
    for (const a of document.querySelectorAll(".topo nav a")) a.classList.toggle("ativo", a.getAttribute("href") === "#" + tela);
    if (tela === "inicio") carregarPublicados();
    if (tela === "editor") abrirEditor();
    if (tela === "mapa") verMapa(hash.slice(5));
    if (tela === "console") $("url-console").textContent = `${SUPABASE_URL}/rest/v1/mapas?publicado=eq.true&select=id,area,nome,json`;
  }
  window.addEventListener("hashchange", mostrar);

  // ------------------------------------------------------------ login
  $("form-login").addEventListener("submit", async (e) => {
    e.preventDefault();
    aviso($("msg-login"), "Entrando...");
    const { error } = await sb.auth.signInWithPassword({ email: $("email").value, password: $("senha").value });
    if (error) return aviso($("msg-login"), "Não deu: " + error.message, "erro");
    aviso($("msg-login"), "");
    location.hash = "editor";
  });
  $("botao-sair").addEventListener("click", () => sb.auth.signOut());

  sb.auth.onAuthStateChange((_evento, sessao) => {
    usuario = sessao?.user ?? null;
    $("link-login").hidden = !!usuario;
    $("botao-sair").hidden = !usuario;
    if (!$("tela-editor").hidden) abrirEditor();
  });

  // ------------------------------------------------------------ lista pública
  function itemDeLista(m, acoes = []) {
    const li = document.createElement("li");
    const a = document.createElement("a");
    a.href = "#mapa-" + m.id;
    a.textContent = `Área ${m.area} · ${m.nome}`;
    const info = document.createElement("small");
    info.textContent = m.publicado === false ? "rascunho" : "publicado";
    const caixa = document.createElement("span");
    caixa.className = "acoes";
    for (const [rotulo, fn, classe] of acoes) {
      const b = document.createElement("button");
      b.textContent = rotulo;
      b.className = classe ?? "secundario";
      b.addEventListener("click", () => fn(b));
      caixa.appendChild(b);
    }
    li.append(a, info, caixa);
    return li;
  }

  async function carregarPublicados() {
    const ul = $("lista-publicados");
    ul.innerHTML = "<li>Carregando...</li>";
    const { data, error } = await sb.from("mapas").select("id,area,nome,publicado").eq("publicado", true).order("criado_em", { ascending: false });
    ul.innerHTML = "";
    if (error) { ul.innerHTML = "<li>Não consegui carregar os mapas.</li>"; return; }
    if (!data.length) { ul.innerHTML = "<li>Nenhum mapa publicado ainda.</li>"; return; }
    data.forEach((m) => ul.appendChild(itemDeLista(m)));
  }

  // ------------------------------------------------------------ editor
  function abrirEditor() {
    $("aviso-login").hidden = !!usuario;
    for (const id of ["botao-salvar", "botao-publicar"]) $(id).disabled = !usuario;
    redesenhar();
    carregarMeus();
  }

  function redesenhar(atualizarPainel = true) {
    mapa.nome = $("nome-mapa").value;
    mapa.area = Number($("area-mapa").value) || 1;
    desenharGrade($("grade"), mapa, {
      selecionada,
      aoClicarCelula: (x, y) => {
        const k = `${x},${y}`;
        if (!mapa.salas[k] && !criarSala(mapa, x, y)) return aviso($("msg-editor"), "Limite de 32 salas.", "erro");
        selecionada = k;
        redesenhar();
      },
      aoClicarPassagem: (x, y, d) => { alternarPassagem(mapa, x, y, d); redesenhar(); },
    });
    if (atualizarPainel) mostrarSala();
    const erros = validar(paraJSON(mapa));
    const ul = $("lista-erros");
    ul.innerHTML = "";
    if (!erros.length) { const li = document.createElement("li"); li.className = "ok"; li.textContent = "Mapa válido: o console aceita."; ul.appendChild(li); }
    for (const e of erros) { const li = document.createElement("li"); li.textContent = e; ul.appendChild(li); }
  }

  function mostrarSala() {
    const s = selecionada && mapa.salas[selecionada];
    $("painel-sala").hidden = !s;
    if (!s) return;
    $("sala-id").textContent = s.id;
    $("sala-tipo").value = s.tipo;
    $("sala-nome").value = s.nome;
    $("sala-texto").value = s.texto;
    $("sala-tranca").checked = s.tranca;
    $("linha-tranca").hidden = s.tipo !== "porta";
  }

  // campos da sala escolhida
  $("sala-tipo").innerHTML = Object.entries(TIPOS).map(([k, t]) => `<option value="${k}">${t.rotulo}</option>`).join("");
  const sala = () => mapa.salas[selecionada];
  $("sala-tipo").addEventListener("change", (e) => { sala().tipo = e.target.value; redesenhar(); });
  $("sala-nome").addEventListener("input", (e) => { sala().nome = e.target.value; redesenhar(false); });
  $("sala-texto").addEventListener("input", (e) => { sala().texto = e.target.value; redesenhar(false); });
  $("sala-tranca").addEventListener("change", (e) => { sala().tranca = e.target.checked; redesenhar(); });
  $("botao-apagar-sala").addEventListener("click", () => {
    const [x, y] = selecionada.split(",").map(Number);
    apagarSala(mapa, x, y); selecionada = null; redesenhar();
  });
  $("nome-mapa").addEventListener("input", redesenhar);
  $("area-mapa").addEventListener("input", redesenhar);

  $("botao-gerar").addEventListener("click", () => {
    mapa = gerarAleatorio(Number($("area-mapa").value) || 1, semAcento($("nome-mapa").value) || "Fabrica");
    idSalvo = null; selecionada = null; redesenhar();
    aviso($("msg-editor"), "Mapa aleatório gerado (ainda não salvo).");
  });
  $("botao-limpar").addEventListener("click", () => { mapa = novoMapa(); idSalvo = null; selecionada = null; $("nome-mapa").value = mapa.nome; redesenhar(); });
  $("botao-acentos").addEventListener("click", () => {
    $("nome-mapa").value = semAcento($("nome-mapa").value).slice(0, MAX_NOME);
    for (const s of Object.values(mapa.salas)) { s.nome = semAcento(s.nome).slice(0, MAX_NOME); s.texto = semAcento(s.texto).slice(0, MAX_TEXTO); }
    redesenhar(); aviso($("msg-editor"), "Acentos e ç removidos.");
  });

  // ------------------------------------------------------------ salvar / publicar
  async function salvar() {
    const json = paraJSON(mapa);
    const erros = validar(json);
    if (erros.length) { aviso($("msg-editor"), "Corrija os erros da validação antes de salvar.", "erro"); return false; }
    const linha = { area: json.area, nome: json.nome, json };
    const pedido = idSalvo ? sb.from("mapas").update(linha).eq("id", idSalvo).select("id").single()
                           : sb.from("mapas").insert(linha).select("id").single();
    const { data, error } = await pedido;
    if (error) { aviso($("msg-editor"), "Não salvou: " + error.message, "erro"); return false; }
    idSalvo = data.id;
    aviso($("msg-editor"), "Mapa salvo.", "ok");
    carregarMeus();
    return true;
  }
  $("botao-salvar").addEventListener("click", salvar);
  $("botao-publicar").addEventListener("click", async () => {
    if (!(await salvar())) return;
    const { error } = await sb.from("mapas").update({ publicado: true }).eq("id", idSalvo);
    if (error) return aviso($("msg-editor"), "Não publicou: " + error.message, "erro");
    aviso($("msg-editor"), "Mapa publicado: o console já pode baixar.", "ok");
    carregarMeus();
  });
  $("botao-copiar").addEventListener("click", async () => {
    try { await navigator.clipboard.writeText(JSON.stringify(paraJSON(mapa), null, 2)); aviso($("msg-editor"), "JSON copiado.", "ok"); }
    catch { aviso($("msg-editor"), "Não consegui copiar.", "erro"); }
  });
  $("botao-baixar").addEventListener("click", () => {
    const json = paraJSON(mapa);
    const blob = new Blob([JSON.stringify(json, null, 2)], { type: "application/json" });
    const a = document.createElement("a");
    a.href = URL.createObjectURL(blob);
    a.download = `area${json.area}.json`;           // mesmo nome que o console procura em /mapas
    a.click();
    URL.revokeObjectURL(a.href);
  });

  // ------------------------------------------------------------ meus mapas (logado)
  async function carregarMeus() {
    const ul = $("lista-meus");
    ul.innerHTML = "";
    if (!usuario) return;
    const { data, error } = await sb.from("mapas").select("id,area,nome,publicado,json").order("criado_em", { ascending: false });
    if (error) { ul.innerHTML = "<li>Não consegui carregar.</li>"; return; }
    for (const m of data) {
      ul.appendChild(itemDeLista(m, [
        ["Editar", () => { mapa = deJSON(m.json); idSalvo = m.id; selecionada = null; $("nome-mapa").value = mapa.nome; $("area-mapa").value = mapa.area; redesenhar(); aviso($("msg-editor"), "Editando mapa salvo."); }],
        [m.publicado ? "Despublicar" : "Publicar", async () => { await sb.from("mapas").update({ publicado: !m.publicado }).eq("id", m.id); carregarMeus(); }],
        ["Apagar", async (b) => {                     // pede confirmação no próprio botão
          if (b.dataset.certeza !== "1") { b.dataset.certeza = "1"; b.textContent = "Confirmar?"; return; }
          await sb.from("mapas").delete().eq("id", m.id);
          if (idSalvo === m.id) idSalvo = null;
          aviso($("msg-editor"), "Mapa apagado."); carregarMeus();
        }, "perigo"],
      ]));
    }
  }

  // ------------------------------------------------------------ ver um mapa
  async function verMapa(id) {
    $("titulo-mapa").textContent = "Carregando...";
    const { data, error } = await sb.from("mapas").select("area,nome,json").eq("id", id).maybeSingle();
    if (error || !data) { $("titulo-mapa").textContent = "Mapa não encontrado"; $("json-ver").textContent = ""; $("grade-ver").innerHTML = ""; return; }
    $("titulo-mapa").textContent = `Área ${data.area} · ${data.nome}`;
    desenharGrade($("grade-ver"), deJSON(data.json));
    $("json-ver").textContent = JSON.stringify(data.json, null, 2);
  }

  mostrar();
}
