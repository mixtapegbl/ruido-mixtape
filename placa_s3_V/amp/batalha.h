// ============================================================================
// RUÍDO · AMP — a luta (design.md, seções 5, 6 e 7)
//
// Como uma rodada funciona:
//   1. Aparece o que o inimigo VAI fazer.
//   2. Você escolhe: Atacar, Habilidade, Item ou Fugir.
//   3. No ataque, a barra corre: OK no laranja = crítico.
//   4. Na vez dele, as barras fecham: OK na hora certa = quase não dói.
//
// Todo golpe acerta. Errar a defesa dói inteiro e sobe a Corrupção.
// Os números do jogo ficam nas tabelas do começo deste arquivo.
// ============================================================================
#pragma once

// --- o que está no amp.ino e a luta usa ----------------------------------------
enum FimDaLuta : uint8_t { LUTA_VENCEU, LUTA_FUGIU, LUTA_MORREU };
void sairDaLuta(uint8_t fim);          // recebe um FimDaLuta
void enviarLcd();
void animarLcd(uint8_t qual, int valor);
void desenharStatus();

// ------------------------------------------------------------------ TABELAS
enum Corpo : uint8_t { MAQUINA, CARNE, ESPECTRO };
enum Truque : uint8_t {
  ROUBA,      // leva um item (ou Sucata)
  ESMAGA,     // bate 1,5 vez mais forte
  QUEIMA,     // dano por 2 turnos
  SUGA,       // cura o que tirou de você
  PRENDE,     // você perde a próxima vez
  ECO,        // devolve o dano do seu último golpe
  ACELERA,    // a barra corre mais rápido até o fim da luta
  ENGOLE,     // some com um item; se você vencer, volta em dobro
  CORROMPE,   // sobe a sua Corrupção
  REBOBINA,   // desfaz o dano do seu último golpe
  BLINDA,     // fica mais duro até o fim da luta
  REGE        // o Maestro: sorteia um dos outros
};

struct BaseDaArea { float vida, ataque, defesa; int sucata, xp; };
const BaseDaArea BASES[] = {
  { 22,  6,  3,   5,  10 },     // 1 Fábrica
  { 48, 11,  6,  15,  30 },     // 2 Esgoto
  { 85, 18, 10,  35,  70 },     // 3 Rádio Abandonada
  { 135, 26, 15, 65, 130 },     // 4 Catedral do Ruído
  { 200, 35, 21, 110, 220 }     // 5 Núcleo
};
#define QTD_AREAS 5

struct Inimigo {
  const char* chave;         // nome do arquivo em /sprites e no mapa
  const char* nome;          // até 16 letras
  Corpo corpo;
  Truque truque;
  float vida, ataque, defesa;   // multiplicam a base da área
  uint8_t velocidade;
  const char* golpe;
  const char* especial;
};
// quatro por área, nesta ordem: três comuns e o chefe
const Inimigo INIMIGOS[] = {
  { "rato_fio",           "RATO-FIO",         CARNE,    ROUBA,    0.80f, 0.90f, 0.8f, 6,  "morde voce",         "mete a mao na bolsa" },
  { "operario_oco",       "OPERARIO OCO",     CARNE,    ESMAGA,   1.20f, 1.10f, 1.0f, 1,  "bate com a chave",   "esmaga com tudo" },
  { "drone_solda",        "DRONE DE SOLDA",   MAQUINA,  QUEIMA,   1.00f, 1.00f, 1.2f, 4,  "solta faisca",       "queima voce" },
  { "esteira_mae",        "ESTEIRA-MAE",      MAQUINA,  ACELERA,  3.40f, 1.85f, 1.0f, 3,  "puxa a esteira",     "liga no maximo" },

  { "sanguessuga_cobre",  "SANGUESSUGA",      CARNE,    SUGA,     1.00f, 0.95f, 0.8f, 5,  "gruda em voce",      "suga sua vida" },
  { "crocodilo_lata",     "CROCODILO",        MAQUINA,  PRENDE,   1.15f, 1.10f, 1.3f, 6,  "fecha a boca",       "morde e nao solta" },
  { "fungo_eco",          "FUNGO-ECO",        ESPECTRO, ECO,      0.90f, 1.00f, 0.8f, 8,  "grita esporos",      "repete seu golpe" },
  { "boca_bueiro",        "BOCA DO BUEIRO",   CARNE,    ENGOLE,   3.50f, 1.75f, 1.0f, 6,  "da uma lambida",     "engole um item" },

  { "locutor_fantasma",   "LOCUTOR",          ESPECTRO, ECO,      0.95f, 1.00f, 0.8f, 9,  "grita no microfone", "narra seu golpe" },
  { "fita_rebobinada",    "FITA REBOBINADA",  MAQUINA,  REBOBINA, 1.05f, 1.00f, 1.2f, 7,  "chicoteia a fita",   "rebobina a ferida" },
  { "ouvinte_sem_rosto",  "OUVINTE",          ESPECTRO, CORROMPE, 1.10f, 0.95f, 0.8f, 11, "arranha voce",       "ouve sua cabeca" },
  { "ultima_transmissao", "TRANSMISSAO",      ESPECTRO, CORROMPE, 2.90f, 1.50f, 1.0f, 9,  "estica os bracos",   "puxa voce p/ TV" },

  { "freira_metronomo",   "FREIRA METRONOMO", CARNE,    ACELERA,  0.95f, 1.00f, 0.9f, 12, "bate no tempo",      "acelera o compasso" },
  { "orgao_ossos",        "ORGAO DE OSSOS",   ESPECTRO, ESMAGA,   1.20f, 1.00f, 1.3f, 8,  "toca um acorde",     "desaba o teclado" },
  { "sino_rachado",       "SINO RACHADO",     MAQUINA,  PRENDE,   1.05f, 1.05f, 1.2f, 9,  "bate o badalo",      "atordoa voce" },
  { "soprano_cega",       "SOPRANO CEGA",     ESPECTRO, SUGA,     2.50f, 1.12f, 1.0f, 12, "solta um agudo",     "canta sua vida" },

  { "cabo_serpente",      "CABO-SERPENTE",    MAQUINA,  PRENDE,   0.95f, 1.05f, 0.9f, 16, "da o bote",          "enrola em voce" },
  { "guardiao_subwoofer", "SUBWOOFER",        MAQUINA,  BLINDA,   1.20f, 1.00f, 1.3f, 8,  "solta um grave",     "fecha o escudo" },
  { "mixer_carniceiro",   "MIXER CARNICEIRO", CARNE,    QUEIMA,   1.10f, 1.10f, 1.0f, 11, "desce o cutelo",     "mistura fogo e dor" },
  { "maestro",            "O MAESTRO",        ESPECTRO, REGE,     2.50f, 1.10f, 1.0f, 14, "rege o Ruido",       "muda a partitura" }
};
#define CHEFE_DA_AREA(a) (((a) - 1) * 4 + 3)
#define COMUM_DA_AREA(a, n) (((a) - 1) * 4 + (n) % 3)

struct Habilidade {
  const char* nome;
  int mana;
  float poder;
  const char* ajuda;
};
enum : uint8_t { MARTELADA, MURALHA, FORNALHA, FURIA, TERREMOTO, GRITO };
const Habilidade HABILIDADES[] = {
  { "Martelada", 4,  1.4f, "fogo: otimo em carne, ruim em metal" },
  { "Muralha",   6,  0,    "a proxima defesa sai perfeita" },
  { "Fornalha",  8,  1.2f, "fogo que queima por 2 turnos" },
  { "Furia",     5,  0,    "+40% de ataque por 2 golpes" },
  { "Terremoto", 14, 2.2f, "fogo forte, mas a barra voa" },
  { "Grito",     8,  1.8f, "ruido: atordoa, +5 de Corrupcao" }
};
#define QTD_HABILIDADES 6

const char* NOME_ITEM[] = { "Oleo", "Bateria", "Antiestatica" };
const char* AJUDA_ITEM[] = { "cura 30% da vida", "recupera 30% da mana", "tira queima e prisao" };

// ------------------------------------------------------------------ JOGADOR
// Britador: valores do nível 1 e quanto ganha por nível (o ponto livre vai no ataque)
uint32_t xpTotal = 0;
int nivel = 1, ataque = 8, defesa = 6, velocidade = 3;
int itens[3] = { 2, 1, 0 };          // óleo, bateria, antiestática
bool chefeVencido[QTD_AREAS + 1] = { false };

// para passar do nível N precisa de 5 x N x N
int nivelDoXp(uint32_t xp, int* sobra = nullptr) {
  int n = 1;
  while (n < 20 && xp >= (uint32_t)(5 * n * n)) {
    xp -= 5 * n * n;
    n++;
  }
  if (sobra) *sobra = xp;
  return n;
}

void calcularAtributos() {
  nivel = nivelDoXp(xpTotal);
  vidaMax = 40 + 8 * (nivel - 1);
  manaMax = 10 + 2 * (nivel - 1);
  ataque = 8 + 3 * (nivel - 1);
  defesa = 6 + 2 * (nivel - 1);
  velocidade = 3 + (nivel - 1);
  if (vida > vidaMax) vida = vidaMax;
  if (mana > manaMax) mana = manaMax;
}

// ------------------------------------------------------------------ ESTADO
enum Fase : uint8_t {
  FASE_NENHUMA, FASE_ENTRADA, FASE_MENU, FASE_HABILIDADE, FASE_ITEM, FASE_BARRA, FASE_GOLPE,
  FASE_TEXTO, FASE_DEFESA, FASE_APANHA, FASE_VITORIA, FASE_DERROTA
};
enum Depois : uint8_t { D_MENU, D_INIMIGO, D_DEFESA, D_RODADA, D_FUGIR, D_DERROTA };

struct Luta {
  Fase fase = FASE_NENHUMA;
  uint32_t inicio = 0;            // quando a fase começou
  const Inimigo* i = nullptr;
  bool chefe = false;
  int vida = 0, vidaMax = 0, ataque = 0;
  float defesa = 0;
  uint16_t turno = 0;
  Intencao intencao = VAI_ATACAR;
  uint8_t opcao = 0;
  int8_t habilidade = -1;         // -1 = ataque comum
  bool respondeu = false;         // já apertou OK nesta barra ou defesa
  float cursor = 0;               // onde a barra parou
  uint16_t ida = 900;             // ms para a barra atravessar uma vez
  uint16_t alvo = 1200;           // ms até o golpe dele chegar
  uint8_t acertoDefesa = 0;       // 0 errou, 1 boa, 2 perfeita
  bool escondeu = false;          // tampou o LDR da mão no golpe forte
  bool noEscuro = false;          // a luta começou com o quarto escuro
  int numero = 0;                 // dano que aparece voando
  bool critico = false;
  int ultimoDano = 0;             // o Fungo-Eco repete
  uint8_t queima = 0, engolidos = 0, aceleracao = 0;
  bool preso = false, tonto = false, muralha = false;
  uint8_t furia = 0, queimaDele = 0, danoDaQueima = 0;
  Depois depois = D_MENU;
  uint16_t duracao = 0;
  char texto[40] = "", lcd[17] = "";
  int ganhouXp = 0, ganhouSucata = 0, nivelAntes = 1;
  uint32_t ruidoAte = 0;
  uint8_t ruidoForca = 0;
  bool painelMudou = true, statusMudou = true;
  bool semImagem = false;
};
Luta luta;
uint32_t numeroDaCena = 0;        // sobe a cada fase e nunca volta: o PEDAL usa para não confundir

bool lutando() { return luta.fase != FASE_NENHUMA; }

// na barra e na defesa cada milissegundo conta: nada de tarefa demorada aqui
bool momentoPreciso() { return luta.fase == FASE_BARRA || luta.fase == FASE_DEFESA; }

int areaDaLuta = 1;

// ------------------------------------------------------------------ A LUZ DO QUARTO (LDR do PEDAL)
// Sem os LDR ensinados tudo aqui fica desligado e o jogo é o mesmo.
uint8_t marcasLuz = 0;                 // MarcaLuz, no mensagem.h
uint32_t luzQuando = 0;
bool temLuz(uint8_t marca) { return luzQuando && millis() - luzQuando < 5000 && (marcasLuz & marca); }

#define XP_NO_ESCURO 1.25f             // jogar no escuro: +25% de XP...
#define CORRUPCAO_SALA_ESCURA 2        // ...e o Ruído entra mais fácil
#define CORTE_ESCONDIDO 0.35f          // tampou o sensor no golpe forte: leva só 35%
#define CORRUPCAO_ESCONDIDO 2          // mas no escuro alguém te achou

// Cada vez que você morre para um chefe, a fita gasta e ele volta mais fraco.
// Assim ninguém fica preso para sempre no mesmo lugar.
uint8_t desgaste = 0;
#define DESGASTE_MAXIMO 6

// ------------------------------------------------------------------ PEDAL (OLED)
void enviarOled() {
  Mensagem m = {};
  m.tipo = MSG_BATALHA;
  m.contador = numeroDaCena;
  m.umidade = millis() - luta.inicio;
  m.acao = luta.intencao;
  if (luta.i) strlcpy(m.linha1, luta.i->nome, sizeof(m.linha1));
  strlcpy(m.linha2, luta.lcd, sizeof(m.linha2));
  switch (luta.fase) {
    case FASE_NENHUMA: m.botao = OLED_NORMAL; break;
    case FASE_MENU:
    case FASE_HABILIDADE:
    case FASE_ITEM: m.botao = OLED_INTENCAO; break;
    case FASE_BARRA:
      m.botao = OLED_BARRA;
      m.temperatura = luta.ida;
      m.giro = 14;
      break;
    case FASE_DEFESA:
      m.botao = OLED_DEFESA;
      m.temperatura = luta.alvo;
      break;
    default: m.botao = OLED_TEXTO; break;
  }
  esp_now_send(macPlacaE, (uint8_t*)&m, sizeof(Mensagem));
}

// ------------------------------------------------------------------ AJUDANTES
void irPara(Fase f) {
  luta.fase = f;
  luta.inicio = millis();
  numeroDaCena++;
  luta.respondeu = false;
  luta.painelMudou = true;
  luta.statusMudou = true;
  enviarOled();
  enviarLcd();
}

void falar(const char* texto, const char* lcd, Depois depois, uint16_t duracao) {
  strlcpy(luta.texto, texto, sizeof(luta.texto));
  strlcpy(luta.lcd, lcd, sizeof(luta.lcd));
  luta.depois = depois;
  luta.duracao = duracao;
  irPara(FASE_TEXTO);
}

void chiar(uint8_t forca, uint16_t ms) {
  luta.ruidoForca = forca;
  luta.ruidoAte = millis() + ms;
}

void mudarCorrupcao(int quanto) {
  corrupcao = constrain(corrupcao + quanto, 0, 100);
}

int calcularDano(float atk, float poder, float def, float elemento, float precisao) {
  float variacao = 0.9f + random(0, 201) / 1000.0f;
  int d = lroundf(atk * poder * (20.0f / (20.0f + def)) * elemento * precisao * variacao);
  return d < 1 ? 1 : d;
}

float contraFogo(Corpo c) { return c == CARNE ? 1.5f : c == MAQUINA ? 0.5f : 1.0f; }

void sortearIntencao() {
  int s = random(0, 100);
  if (luta.chefe && luta.turno % 4 == 3)      luta.intencao = VAI_FORTE;
  else if (luta.chefe && luta.turno % 4 == 1) luta.intencao = VAI_TRUQUE;
  else if (s < 52) luta.intencao = VAI_ATACAR;
  else if (s < 74) luta.intencao = VAI_TRUQUE;
  else if (s < 88) luta.intencao = VAI_FORTE;
  else             luta.intencao = VAI_GUARDAR;
}

const char* textoIntencao() {
  switch (luta.intencao) {
    case VAI_ATACAR:  return "Vai atacar";
    case VAI_FORTE:   return "Vem com tudo!";
    case VAI_GUARDAR: return "Se protege";
    default:          return "Prepara truque";
  }
}

// cada chefe vencido ensina uma; a Corrupção ensina o Grito
uint8_t listarHabilidades(uint8_t* lista) {
  uint8_t n = 0;
  lista[n++] = MARTELADA;
  for (uint8_t a = 1; a <= 4; a++) if (chefeVencido[a]) lista[n++] = a;
  if (corrupcao >= 34) lista[n++] = GRITO;
  return n;
}

void carregarImagensDaLuta() {
  char caminho[48];
  snprintf(caminho, sizeof(caminho), "/sprites/fundo%d.spr", areaDaLuta);
  bool a = lerImagem(caminho, fundo);
  if (fundo.pixels && (fundo.w != CENA_L || fundo.h != CENA_A)) {   // tem que ser do tamanho exato da cena
    soltarImagem(fundo);
    a = false;
  }
  snprintf(caminho, sizeof(caminho), "/sprites/%s.spr", luta.fase == FASE_DERROTA ? "britador" : luta.i->chave);
  bool b = lerImagem(caminho, monstro);
  luta.semImagem = !a || !b;
  if (!luta.semImagem) return;
  if (!sdOk || !SD.exists("/sprites")) {          // o cartão não responde: tenta religar
    cartaoCaiu = true;
    strlcpy(motivoDaImagem, "encaixe o cartao SD", sizeof(motivoDaImagem));
  }
  Serial.printf("[LUTA] Sem imagem: %s\n", motivoDaImagem);
}

// ------------------------------------------------------------------ COMEÇO
void comecarLuta(uint8_t qual, int area) {
  luta = Luta();
  areaDaLuta = area;
  luta.i = &INIMIGOS[qual];
  luta.chefe = qual % 4 == 3;
  luta.noEscuro = temLuz(LUZ_ESCURO);
  const BaseDaArea& b = BASES[area - 1];
  float forca = luta.chefe ? 1.0f - 0.07f * desgaste : 1.0f;
  luta.vidaMax = lroundf(b.vida * luta.i->vida * forca);
  luta.vida = luta.vidaMax;
  luta.ataque = lroundf(b.ataque * luta.i->ataque * forca);
  luta.defesa = b.defesa * luta.i->defesa;
  soltarImagem(monstro);
  carregarImagensDaLuta();
  snprintf(luta.texto, sizeof(luta.texto), "%s!", luta.i->nome);
  strlcpy(luta.lcd, luta.chefe ? "CHEFE DA AREA!" : "Apareceu!", sizeof(luta.lcd));
  animarLcd(luta.chefe ? LCD_CHEFE : LCD_GARRA, 0);
  tocarEfeito(FX_CRITICO);
  chiar(200, 420);
  irPara(FASE_ENTRADA);
  Serial.printf("[LUTA] %s · vida %d · ataque %d · defesa %.1f | voce: nivel %d, vida %d/%d\n",
                luta.i->nome, luta.vida, luta.ataque, luta.defesa, nivel, vida, vidaMax);
}

// ------------------------------------------------------------------ VEZ DO INIMIGO
void vezDoInimigo() {
  char t[40];
  if (luta.tonto) {
    luta.tonto = false;
    falar("Ele esta tonto!", "Ele esta tonto!", D_RODADA, 1000);
    return;
  }
  if (luta.intencao == VAI_GUARDAR) {
    falar("Ele so se protegeu", "Ele se protegeu", D_RODADA, 900);
    return;
  }
  if (luta.intencao == VAI_TRUQUE)     strlcpy(t, luta.i->especial, sizeof(t));
  else if (luta.intencao == VAI_FORTE) strlcpy(t, "vem com TUDO!", sizeof(t));
  else                                 strlcpy(t, luta.i->golpe, sizeof(t));
  t[0] = toupper(t[0]);
  falar(t, "Prepare o OK...", D_DEFESA, 1000);
}

void comecarDefesa() {
  luta.alvo = random(1000, 1650);
  if (luta.chefe) luta.alvo = luta.alvo * 85 / 100;
  bool podeEsconder = luta.intencao == VAI_FORTE && !luta.muralha && temLuz(LUZ_TEM_MAO);
  strlcpy(luta.texto, luta.muralha ? "A muralha segura!" : podeEsconder ? "Tampe o sensor!" : "OK quando fechar!", sizeof(luta.texto));
  strlcpy(luta.lcd, podeEsconder ? "Se esconda!" : "OK na hora certa", sizeof(luta.lcd));
  irPara(FASE_DEFESA);
}

void efeitoDoTruque(Truque truque, int dano) {
  switch (truque) {
    case ROUBA:
    case ENGOLE: {
      int qual = itens[0] ? 0 : itens[1] ? 1 : itens[2] ? 2 : -1;
      if (qual >= 0) {
        itens[qual]--;
        if (truque == ENGOLE) luta.engolidos++;
        snprintf(luta.texto, sizeof(luta.texto), "%s 1 %s!", truque == ENGOLE ? "Engoliu" : "Roubou", NOME_ITEM[qual]);
      } else if (sucata > 0) {
        int leva = min(sucata, 3 * areaDaLuta);
        sucata -= leva;
        snprintf(luta.texto, sizeof(luta.texto), "Levou %d de Sucata!", leva);
      }
      break;
    }
    case QUEIMA: luta.queima = 2; strlcpy(luta.texto, "Voce esta queimando!", sizeof(luta.texto)); break;
    case SUGA:   luta.vida = min(luta.vidaMax, luta.vida + dano); snprintf(luta.texto, sizeof(luta.texto), "Ele sugou %d de vida!", dano); break;
    case PRENDE: luta.preso = true; strlcpy(luta.texto, "Ele nao solta voce!", sizeof(luta.texto)); break;
    case ACELERA:
      if (luta.aceleracao < 4) luta.aceleracao++;
      strlcpy(luta.texto, "A sua barra acelerou!", sizeof(luta.texto));
      break;
    case CORROMPE:
      mudarCorrupcao(8);
      chiar(200, 420);
      strlcpy(luta.texto, "O Ruido entrou em voce!", sizeof(luta.texto));
      break;
    case REBOBINA:
      luta.vida = min(luta.vidaMax, luta.vida + luta.ultimoDano);
      snprintf(luta.texto, sizeof(luta.texto), "Desfez seu golpe: +%d", luta.ultimoDano);
      luta.ultimoDano = 0;
      break;
    case BLINDA:
      luta.defesa *= 1.25f;
      strlcpy(luta.texto, "Ele ficou mais duro!", sizeof(luta.texto));
      break;
    default: break;
  }
}

// ms = quando você apertou, contado do começo da defesa; negativo = não apertou
void resolverDefesa(float ms) {
  if (luta.respondeu) return;
  luta.respondeu = true;
  float erro = ms < 0 ? 9999 : fabsf(ms - luta.alvo);
  luta.acertoDefesa = luta.muralha || erro <= 90 ? 2 : erro <= 220 ? 1 : 0;
  luta.muralha = false;

  float poder = luta.intencao == VAI_FORTE ? 1.7f : 1.0f;
  float atk = luta.ataque;
  Truque truque = luta.i->truque;
  if (truque == REGE) {
    const Truque REPERTORIO[] = { SUGA, CORROMPE, ACELERA, PRENDE, QUEIMA };
    truque = REPERTORIO[random(0, 5)];
  }
  if (luta.intencao == VAI_TRUQUE) {
    poder = truque == ESMAGA ? 1.5f : 0.8f;
    if (truque == ECO && luta.ultimoDano > 0) {
      atk = luta.ultimoDano * 0.9f;
      poder = 1.0f;
    }
  }
  // Britador: defesa perfeita corta 70%
  float corte = luta.acertoDefesa == 2 ? 0.30f : luta.acertoDefesa == 1 ? 0.75f : 1.0f;
  luta.escondeu = luta.intencao == VAI_FORTE && luta.acertoDefesa < 2 && temLuz(LUZ_TAMPADO);
  if (luta.escondeu) {
    corte = CORTE_ESCONDIDO;
    luta.acertoDefesa = 1;
  }
  int dano = calcularDano(atk, poder, defesa, 1.0f, corte);
  vida = max(0, vida - dano);
  luta.numero = dano;
  luta.critico = luta.acertoDefesa == 0;

  const char* COMO[] = { "ERROU a defesa", "Boa defesa!", "DEFESA PERFEITA!" };
  strlcpy(luta.texto, luta.escondeu ? "Voce se escondeu" : COMO[luta.acertoDefesa], sizeof(luta.texto));
  if (luta.escondeu) mudarCorrupcao(CORRUPCAO_ESCONDIDO);
  if (luta.acertoDefesa == 0) {
    mudarCorrupcao(temLuz(LUZ_ESCURO) ? 5 : 3);
    chiar(min(255, 120 + dano * 6), 320);
    tocarEfeito(FX_DANO);
  } else {
    tocarEfeito(luta.acertoDefesa == 2 ? FX_MOEDA : FX_GOLPE);
  }
  // defesa perfeita também evita o truque
  if (luta.intencao == VAI_TRUQUE && luta.acertoDefesa < 2) efeitoDoTruque(truque, dano);
  snprintf(luta.lcd, sizeof(luta.lcd), "-%d  vida %d", dano, vida);
  animarLcd(LCD_APANHA, luta.escondeu ? 3 : luta.acertoDefesa);
  irPara(FASE_APANHA);
}

// ------------------------------------------------------------------ SUA VEZ
void vencer();

void segundaParteDaRodada() {
  sortearIntencao();
  if (luta.preso) {
    luta.preso = false;
    falar("Preso! Perdeu a vez", "Preso! Sem agir", D_INIMIGO, 1100);
    return;
  }
  luta.opcao = 0;
  irPara(FASE_MENU);
}

void novaRodada() {
  luta.turno++;
  if (luta.queimaDele) {
    luta.queimaDele--;
    luta.vida = max(0, luta.vida - luta.danoDaQueima);
    if (luta.vida == 0) {
      vencer();
      return;
    }
  }
  if (luta.queima) {
    luta.queima--;
    int dano = 1 + 2 * areaDaLuta;
    vida = max(0, vida - dano);
    luta.numero = dano;
    char t[40], l[17];
    snprintf(t, sizeof(t), "A queimadura arde: -%d", dano);
    snprintf(l, sizeof(l), "Queima: -%d", dano);
    tocarEfeito(FX_DANO);
    falar(t, l, vida > 0 ? D_MENU : D_DERROTA, 1000);
    return;
  }
  segundaParteDaRodada();
}

void comecarBarra(int8_t habilidade) {
  luta.habilidade = habilidade;
  luta.ida = 1000 - 50 * areaDaLuta;                 // cada área um pouco mais rápida
  luta.ida = luta.ida * 100 / (100 + 22 * luta.aceleracao);
  if (habilidade == TERREMOTO) luta.ida = luta.ida * 6 / 10;
  strlcpy(luta.texto, "OK no laranja!", sizeof(luta.texto));
  strlcpy(luta.lcd, "OK no centro!", sizeof(luta.lcd));
  irPara(FASE_BARRA);
}

// ms = quando você apertou, contado do começo da barra; negativo = deixou passar
void resolverBarra(float ms) {
  if (luta.respondeu) return;
  luta.respondeu = true;
  luta.cursor = ms < 0 ? 1.0f : posicaoBarra(ms, luta.ida);
  luta.critico = ms >= 0 && fabsf(luta.cursor) <= 0.14f;
  float precisao = luta.critico ? 1.5f : ms < 0 ? 0.6f : 1.0f;

  float poder = 1.0f, elemento = 1.0f;
  if (luta.habilidade >= 0) {
    poder = HABILIDADES[luta.habilidade].poder;
    if (luta.habilidade != GRITO) elemento = contraFogo(luta.i->corpo);
    if (luta.habilidade == GRITO) {
      elemento = 1.25f;
      luta.tonto = true;
      mudarCorrupcao(5);
      chiar(230, 420);
    }
  }
  float def = luta.defesa * (luta.intencao == VAI_GUARDAR ? 3.0f : 1.0f);
  float forca = ataque;
  if (luta.furia) {
    luta.furia--;
    forca *= 1.4f;
  }
  int dano = calcularDano(forca, poder, def, elemento, precisao);
  luta.vida = max(0, luta.vida - dano);
  if (luta.habilidade == FORNALHA) {
    luta.queimaDele = 2;
    luta.danoDaQueima = max(1, dano / 3);
  }
  luta.numero = dano;
  luta.ultimoDano = dano;
  if (luta.critico)      strlcpy(luta.texto, "CRITICO!", sizeof(luta.texto));
  else if (ms < 0)       strlcpy(luta.texto, "Demorou! Golpe fraco", sizeof(luta.texto));
  else                   strlcpy(luta.texto, "Acertou", sizeof(luta.texto));
  if (elemento > 1.3f)      strlcat(luta.texto, " Fogo na carne!", sizeof(luta.texto));
  else if (elemento < 0.9f) strlcat(luta.texto, " Metal aguenta fogo", sizeof(luta.texto));
  snprintf(luta.lcd, sizeof(luta.lcd), "%s -%d", luta.critico ? "CRITICO!" : "Acertou", dano);
  animarLcd(luta.critico ? LCD_CRITICO : LCD_GOLPE, 0);
  tocarEfeito(luta.critico ? FX_CRITICO : FX_GOLPE);
  irPara(FASE_GOLPE);
}

void usarHabilidade(uint8_t h) {
  if (mana < HABILIDADES[h].mana) {
    tocarEfeito(FX_DANO);
    falar("Falta mana", "Falta mana", D_MENU, 800);
    return;
  }
  mana -= HABILIDADES[h].mana;
  if (h == MURALHA) {
    luta.muralha = true;
    tocarEfeito(FX_ALTAR);
    falar("Muralha de pe!", "Muralha de pe!", D_INIMIGO, 1000);
    return;
  }
  if (h == FURIA) {
    luta.furia = 2;
    tocarEfeito(FX_ALTAR);
    falar("FURIA! Ataque +40%", "Furia! +40%", D_INIMIGO, 1000);
    return;
  }
  comecarBarra(h);
}

// devolve false se não adiantava usar (não gasta o item)
bool usarItem(uint8_t n, char* texto, size_t tam) {
  if (itens[n] <= 0) {
    snprintf(texto, tam, "Sem %s", NOME_ITEM[n]);
    return false;
  }
  if (n == 0) {
    if (vida >= vidaMax) { snprintf(texto, tam, "Vida cheia"); return false; }
    int cura = max(1, vidaMax * 30 / 100);
    vida = min(vidaMax, vida + cura);
    snprintf(texto, tam, "+%d de vida", cura);
  } else if (n == 1) {
    if (mana >= manaMax) { snprintf(texto, tam, "Mana cheia"); return false; }
    int cura = max(1, manaMax * 30 / 100);
    mana = min(manaMax, mana + cura);
    snprintf(texto, tam, "+%d de mana", cura);
  } else {
    if (!lutando()) { snprintf(texto, tam, "So na luta"); return false; }
    luta.queima = 0;
    luta.preso = false;
    snprintf(texto, tam, "Corpo limpo!");
  }
  itens[n]--;
  tocarEfeito(FX_ALTAR);
  return true;
}

// ------------------------------------------------------------------ FIM
void vencer() {
  const BaseDaArea& b = BASES[areaDaLuta - 1];
  luta.ganhouXp = b.xp * (luta.chefe ? 10 : 1);
  if (luta.noEscuro && temLuz(LUZ_ESCURO)) luta.ganhouXp *= XP_NO_ESCURO;    // tem que ficar escuro do começo ao fim
  luta.ganhouSucata = b.sucata * (luta.chefe ? 10 : 1);
  luta.nivelAntes = nivel;
  xpTotal += luta.ganhouXp;
  sucata += luta.ganhouSucata;
  calcularAtributos();
  if (nivel > luta.nivelAntes) {
    vida = vidaMax;
    mana = manaMax;
  }
  if (luta.engolidos) itens[0] = min(9, itens[0] + luta.engolidos * 2);   // devolve em dobro
  if (luta.chefe) {
    chefeVencido[areaDaLuta] = true;
    vida = vidaMax;
    mana = manaMax;
  }
  snprintf(luta.texto, sizeof(luta.texto), "%s caiu!", luta.i->nome);
  snprintf(luta.lcd, sizeof(luta.lcd), "+%dXP +%dS$ OK>", luta.ganhouXp, luta.ganhouSucata);
  animarLcd(nivel > luta.nivelAntes ? LCD_NIVEL : LCD_VITORIA, 0);
  tocarEfeito(FX_ALTAR);
  irPara(FASE_VITORIA);
  Serial.printf("[LUTA] Venceu em %d turnos. Nivel %d, vida %d/%d\n", luta.turno + 1, nivel, vida, vidaMax);
}

void perder() {
  strlcpy(luta.texto, "FIM DA FITA", sizeof(luta.texto));
  strlcpy(luta.lcd, "OK rebobina", sizeof(luta.lcd));
  animarLcd(LCD_MORTE, 0);
  if (luta.chefe && desgaste < DESGASTE_MAXIMO) desgaste++;
  irPara(FASE_DERROTA);
  carregarImagensDaLuta();              // troca o monstro pelo herói
  luta.inicio = millis();
  tocarEfeito(FX_DANO);
  Serial.printf("[LUTA] Morreu no turno %d para %s (%d de vida)\n", luta.turno + 1, luta.i->nome, luta.vida);
}

// ------------------------------------------------------------------ BOTÕES
// O PEDAL mede o tempo do aperto nele mesmo: o atraso do rádio não atrapalha a mira.
void golpeDoPedal(uint32_t cena, float ms) {
  if (cena != numeroDaCena || ms < 0) return;           // chegou tarde: já é outra cena
  if (luta.fase == FASE_BARRA) resolverBarra(ms);
  else if (luta.fase == FASE_DEFESA) resolverDefesa(ms);
}

void botaoDaLuta(uint8_t botao, uint8_t acao, int8_t giro) {
  int mover = botao == B_CIMA ? -1 : botao == B_BAIXO ? 1 : botao == B_ENC_GIRO ? (giro > 0 ? 1 : -1) : 0;
  bool ok = botao == B_OK || botao == B_ENC_SW;
  bool voltar = botao == B_VOLTAR || botao == B_MENU;
  uint32_t passou = millis() - luta.inicio;

  switch (luta.fase) {
    case FASE_MENU:
      if (mover) luta.opcao = (luta.opcao + 4 + mover) % 4;
      if (ok) {
        uint8_t o = luta.opcao;
        luta.opcao = 0;
        if (o == 0) comecarBarra(-1);
        else if (o == 1) irPara(FASE_HABILIDADE);
        else if (o == 2) irPara(FASE_ITEM);
        else if (luta.chefe) falar("De chefe nao se foge!", "Nao da p/ fugir", D_MENU, 900);
        else {
          int perde = sucata / 10;
          sucata -= perde;
          char t[40];
          snprintf(t, sizeof(t), "Fugiu! -%d de Sucata", perde);
          falar(t, "Voce fugiu", D_FUGIR, 1100);
        }
        return;
      }
      break;
    case FASE_HABILIDADE: {
      uint8_t lista[QTD_HABILIDADES];
      uint8_t n = listarHabilidades(lista);
      if (mover) luta.opcao = (luta.opcao + n + mover) % n;
      if (voltar) { luta.opcao = 1; irPara(FASE_MENU); return; }
      if (ok) { usarHabilidade(lista[luta.opcao % n]); return; }
      break;
    }
    case FASE_ITEM:
      if (mover) luta.opcao = (luta.opcao + 3 + mover) % 3;
      if (voltar) { luta.opcao = 2; irPara(FASE_MENU); return; }
      if (ok) {
        char t[24];
        bool usou = usarItem(luta.opcao, t, sizeof(t));
        falar(t, t, usou ? D_INIMIGO : D_MENU, 900);
        return;
      }
      break;
    case FASE_BARRA:                                 // sem o tempo do PEDAL: vale o relógio do AMP
      if (ok && passou > 120) resolverBarra(passou);
      return;
    case FASE_DEFESA:
      if (ok && passou > 120) resolverDefesa(passou);
      return;
    case FASE_VITORIA:
      if (ok && passou > 1700) sairDaLuta(LUTA_VENCEU);
      return;
    case FASE_DERROTA:
      if (ok && passou > 2400) sairDaLuta(LUTA_MORREU);
      return;
    default:
      return;
  }
  luta.painelMudou = true;
  if (mover) enviarLcd();
}

// ------------------------------------------------------------------ RELÓGIO DA LUTA
void andarLuta() {
  uint32_t passou = millis() - luta.inicio;
  switch (luta.fase) {
    case FASE_ENTRADA:
      if (passou < 1700) break;
      sortearIntencao();
      if (luta.i->velocidade > velocidade) {
        if (luta.intencao == VAI_GUARDAR) luta.intencao = VAI_ATACAR;
        falar("Ele e mais rapido!", "Ele foi primeiro", D_INIMIGO, 1000);
      } else {
        irPara(FASE_MENU);
      }
      break;
    case FASE_TEXTO:
      if (passou < luta.duracao) break;
      switch (luta.depois) {
        case D_MENU:    if (luta.queima || luta.numero) luta.numero = 0;
                        if (luta.preso) segundaParteDaRodada();
                        else irPara(FASE_MENU);
                        break;
        case D_INIMIGO: vezDoInimigo(); break;
        case D_DEFESA:  comecarDefesa(); break;
        case D_RODADA:  novaRodada(); break;
        case D_FUGIR:   sairDaLuta(LUTA_FUGIU); break;
        case D_DERROTA: perder(); break;
      }
      break;
    case FASE_BARRA:
      if (passou > (uint32_t)luta.ida * BARRA_PASSADAS + 60) resolverBarra(-1);
      break;
    case FASE_GOLPE:
      if (passou < 1000) break;
      if (luta.vida <= 0) vencer();
      else vezDoInimigo();
      break;
    case FASE_DEFESA:
      if (luta.muralha && passou >= luta.alvo) resolverDefesa(luta.alvo);
      else if (passou > (uint32_t)luta.alvo + 320) resolverDefesa(-1);
      break;
    case FASE_APANHA:
      if (passou < 1200) break;
      if (vida <= 0) perder();
      else novaRodada();
      break;
    default:
      break;
  }
}

// ------------------------------------------------------------------ TEXTO DO LCD
void lcdDaLuta(char* l1, char* l2) {
  const char* OPCOES[] = { "Atacar", "Habilidade", "Item", "Fugir" };
  const char ICONE_INTENCAO[] = { 5, 6, 7, 8 };      // na ordem de Intencao
  uint8_t lista[QTD_HABILIDADES];
  switch (luta.fase) {
    case FASE_MENU:
      // códigos 1 a 8: ícones do lcd.h (espada, fogo, frasco, porta · golpe, caveira, escudo, raio)
      snprintf(l1, 17, "%c %-10s %d/4", luta.opcao % 4 + 1, OPCOES[luta.opcao % 4], luta.opcao % 4 + 1);
      snprintf(l2, 17, "%c %s", ICONE_INTENCAO[luta.intencao & 3], textoIntencao());
      break;
    case FASE_HABILIDADE: {
      uint8_t n = listarHabilidades(lista);
      const Habilidade& h = HABILIDADES[lista[luta.opcao % n]];
      snprintf(l1, 17, "\2 %-9s M%d", h.nome, h.mana);
      snprintf(l2, 17, "Mana %d/%d", mana, manaMax);
      break;
    }
    case FASE_ITEM:
      snprintf(l1, 17, "\3%-12s x%d", NOME_ITEM[luta.opcao % 3], itens[luta.opcao % 3]);
      snprintf(l2, 17, "VOLTAR sai");
      break;
    case FASE_VITORIA:
      if (nivel > luta.nivelAntes) snprintf(l1, 17, "NIVEL %d!", nivel);
      else strcpy(l1, luta.chefe ? "CHEFE VENCIDO!" : "VITORIA!");
      snprintf(l2, 17, "%s", luta.lcd);
      break;
    case FASE_DERROTA:
      strcpy(l1, "FIM DA FITA");
      snprintf(l2, 17, "%s", luta.lcd);
      break;
    default:
      snprintf(l1, 17, "%s", luta.i ? luta.i->nome : "");
      snprintf(l2, 17, "%s", luta.lcd);
  }
}

// ------------------------------------------------------------------ DESENHO
#define PAINEL_Y 200
#define FAIXA_Y 232          // onde ficam a barra e o anel
#define FAIXA_A 56
#define COR_PAINEL 0x0841
#define COR_BRASA 0x9A00

// manda para a tela só um pedaço do quadro: quanto menor, mais rápido
void enviarPedacoDaTela(int y, int altura) {
  grande.setClipRect(0, y, 240, altura);
  quadro.pushSprite(0, 0);
  grande.clearClipRect();
}

void iconeIntencao(int x, int y) {
  switch (luta.intencao) {
    case VAI_ATACAR:                                       // lâmina
      quadro.fillTriangle(x + 2, y + 13, x + 12, y, x + 15, y + 3, 0xC618);
      quadro.fillRect(x, y + 11, 6, 3, COR_LARANJA);
      break;
    case VAI_FORTE:                                        // caveira
      quadro.fillCircle(x + 7, y + 6, 6, TFT_RED);
      quadro.fillRect(x + 4, y + 11, 7, 4, TFT_RED);
      quadro.fillRect(x + 4, y + 5, 3, 3, TFT_BLACK);
      quadro.fillRect(x + 8, y + 5, 3, 3, TFT_BLACK);
      break;
    case VAI_GUARDAR:                                      // escudo
      quadro.fillRect(x + 1, y, 13, 8, 0x4C9F);
      quadro.fillTriangle(x + 1, y + 8, x + 13, y + 8, x + 7, y + 15, 0x4C9F);
      break;
    case VAI_TRUQUE:                                       // raio
      quadro.fillTriangle(x + 9, y, x + 2, y + 9, x + 8, y + 8, TFT_YELLOW);
      quadro.fillTriangle(x + 6, y + 7, x + 13, y + 6, x + 5, y + 15, TFT_YELLOW);
      break;
  }
}

void desenharTopo() {
  quadro.fillRect(0, 0, 240, CENA_Y, TFT_BLACK);
  quadro.setFont(&fonts::Font2);
  quadro.setTextDatum(top_left);
  quadro.setTextColor(luta.chefe ? TFT_RED : COR_LARANJA);
  quadro.drawString(luta.i->nome, 4, 0);
  char t[16];
  snprintf(t, sizeof(t), "%d/%d", luta.vida, luta.vidaMax);
  quadro.setTextDatum(top_right);
  quadro.setTextColor(TFT_LIGHTGREY);
  quadro.drawString(t, 236, 0);
  quadro.drawRect(3, 16, 234, 7, 0x6B4D);
  int cheio = luta.vidaMax ? 232 * luta.vida / luta.vidaMax : 0;
  quadro.fillRect(4, 17, cheio, 5, TFT_RED);
}

void botaoDoMenu(int x, int y, const char* nome, bool escolhido) {
  quadro.fillRoundRect(x, y, 113, 27, 5, escolhido ? COR_LARANJA : 0x2104);
  quadro.setTextDatum(middle_center);
  quadro.setTextColor(escolhido ? TFT_BLACK : TFT_LIGHTGREY);
  quadro.drawString(nome, x + 56, y + 14);
}

void linhaDaLista(int y, const char* nome, const char* direita, const char* ajuda, bool escolhido, bool apagado) {
  if (escolhido) quadro.fillRoundRect(3, y, 234, 26, 4, 0x2104);
  quadro.setTextDatum(top_left);
  quadro.setTextColor(escolhido ? COR_LARANJA : apagado ? 0x5ACB : TFT_LIGHTGREY);
  quadro.drawString(nome, 10, y);
  quadro.setTextDatum(top_right);
  quadro.drawString(direita, 230, y);
  quadro.setFont(&fonts::Font0);
  quadro.setTextDatum(top_left);
  quadro.setTextColor(0x8C71);
  quadro.drawString(ajuda, 10, y + 16);
  quadro.setFont(&fonts::Font2);
}

void desenharBarra(float ms) {
  quadro.fillRect(0, FAIXA_Y, 240, FAIXA_A, COR_PAINEL);
  int y = FAIXA_Y + 14;
  quadro.fillRect(10, y, 220, 26, 0x18C3);
  int zona = 110 * 14 / 100;
  quadro.fillRect(120 - zona * 5 / 2, y, zona * 5, 26, COR_BRASA);
  quadro.fillRect(120 - zona, y, zona * 2, 26, COR_LARANJA);
  quadro.drawRect(9, y - 1, 222, 28, 0x8410);
  float p = luta.respondeu ? luta.cursor : posicaoBarra(ms, luta.ida);
  int x = 120 + (int)(p * 109);
  quadro.fillRect(x - 2, y - 7, 5, 40, TFT_WHITE);
}

void desenharAnel(float ms) {
  quadro.fillRect(0, FAIXA_Y, 240, FAIXA_A, COR_PAINEL);
  int cy = FAIXA_Y + FAIXA_A / 2;
  float falta = 1.0f - ms / luta.alvo;            // 1 no começo, 0 na hora certa
  bool agora = fabsf(ms - luta.alvo) <= 90;
  quadro.fillCircle(120, cy, 9, agora ? TFT_GREEN : COR_BRASA);
  quadro.drawCircle(120, cy, 10, TFT_WHITE);
  // duas paredes que fecham no centro: mais fácil de ler do que um círculo na tela estreita
  int d = 12 + (int)(max(falta, -0.12f) * 100);
  uint16_t cor = agora ? TFT_GREEN : TFT_WHITE;
  quadro.fillRect(120 - d - 5, cy - 22, 5, 44, cor);
  quadro.fillRect(120 + d, cy - 22, 5, 44, cor);
  quadro.setTextColor(agora ? TFT_GREEN : 0x5ACB);
  quadro.setTextDatum(middle_center);
  quadro.setFont(&fonts::Font2);
  if (agora) {
    quadro.drawString("AGORA!", 45, cy);
    quadro.drawString("AGORA!", 195, cy);
  }
}

void desenharPainel() {
  quadro.fillRect(0, PAINEL_Y, 240, 120, COR_PAINEL);
  quadro.drawFastHLine(0, PAINEL_Y, 240, luta.chefe ? TFT_RED : COR_LARANJA);
  quadro.setFont(&fonts::Font2);
  quadro.setTextDatum(top_left);
  uint32_t passou = millis() - luta.inicio;
  char t[40];

  switch (luta.fase) {
    case FASE_MENU: {
      iconeIntencao(8, 206);
      quadro.setTextColor(luta.intencao == VAI_FORTE ? TFT_RED : TFT_WHITE);
      quadro.drawString(textoIntencao(), 30, 206);
      const char* OPCOES[] = { "ATACAR", "HABILIDADE", "ITEM", "FUGIR" };
      for (uint8_t i = 0; i < 4; i++) botaoDoMenu(4 + (i % 2) * 119, 228 + (i / 2) * 31, OPCOES[i], luta.opcao == i);
      break;
    }
    case FASE_HABILIDADE: {
      uint8_t lista[QTD_HABILIDADES];
      uint8_t n = listarHabilidades(lista);
      uint8_t escolhida = luta.opcao % n;
      uint8_t primeira = escolhida > 2 ? escolhida - 2 : 0;      // cabem 3 na tela: a lista rola
      for (uint8_t i = primeira; i < n && i < primeira + 3; i++) {
        const Habilidade& h = HABILIDADES[lista[i]];
        snprintf(t, sizeof(t), "%d mana", h.mana);
        linhaDaLista(205 + (i - primeira) * 28, h.nome, t, h.ajuda, escolhida == i, mana < h.mana);
      }
      break;
    }
    case FASE_ITEM:
      for (uint8_t i = 0; i < 3; i++) {
        snprintf(t, sizeof(t), "x%d", itens[i]);
        linhaDaLista(205 + i * 28, NOME_ITEM[i], t, AJUDA_ITEM[i], luta.opcao % 3 == i, itens[i] == 0);
      }
      break;
    case FASE_BARRA:
    case FASE_DEFESA:
      quadro.setTextDatum(top_center);
      quadro.setTextColor(TFT_WHITE);
      quadro.drawString(luta.texto, 120, 208);
      if (luta.fase == FASE_BARRA) desenharBarra(passou);
      else desenharAnel(passou);
      break;
    case FASE_VITORIA: {
      quadro.setTextDatum(top_center);
      quadro.setTextColor(COR_LARANJA);
      quadro.drawString(luta.texto, 120, 206);
      quadro.setTextColor(TFT_WHITE);
      snprintf(t, sizeof(t), "+%d XP     +%d Sucata", luta.ganhouXp, luta.ganhouSucata);
      quadro.drawString(t, 120, 226);
      if (nivel > luta.nivelAntes) {
        snprintf(t, sizeof(t), "NIVEL %d! Vida e mana cheias", nivel);
        quadro.setTextColor(TFT_GREEN);
        quadro.drawString(t, 120, 246);
      } else if (luta.chefe) {
        quadro.setTextColor(TFT_GREEN);
        quadro.drawString(areaDaLuta < QTD_AREAS ? "A passagem se abriu..." : "O Ruido parou...", 120, 246);
      }
      if (luta.chefe && areaDaLuta < QTD_AREAS) {
        quadro.setTextColor(TFT_YELLOW);
        snprintf(t, sizeof(t), "Aprendeu: %s", HABILIDADES[areaDaLuta].nome);
        quadro.drawString(t, 120, 264);
      }
      quadro.setTextColor(0x8410);
      quadro.drawString("OK continua", 120, 282);
      break;
    }
    case FASE_DERROTA:
      quadro.setTextDatum(top_center);
      quadro.setFont(&fonts::Font4);
      quadro.setTextColor(TFT_RED);
      quadro.drawString(luta.texto, 120, 216);
      quadro.setFont(&fonts::Font2);
      quadro.setTextColor(TFT_LIGHTGREY);
      quadro.drawString("OK rebobina ate o altar", 120, 254);
      if (luta.chefe) quadro.drawString("A fita gastou: ele volta mais fraco", 120, 276);
      break;
    default: {
      quadro.setTextDatum(middle_center);
      quadro.setFont(strlen(luta.texto) <= 15 ? &fonts::Font4 : &fonts::Font2);
      bool ruim = luta.fase == FASE_APANHA && luta.acertoDefesa == 0;
      bool bom = luta.critico && luta.fase == FASE_GOLPE;
      quadro.setTextColor(ruim ? TFT_RED : bom ? TFT_YELLOW : TFT_WHITE);
      quadro.drawString(luta.texto, 120, 246);
      break;
    }
  }

  // rodapé: sua situação
  if (luta.fase != FASE_DERROTA) {
    quadro.setFont(&fonts::Font2);
    quadro.setTextDatum(top_left);
    quadro.fillRect(0, 300, 240, 20, TFT_BLACK);
    quadro.setTextColor(vida * 4 <= vidaMax ? TFT_RED : TFT_GREEN);
    snprintf(t, sizeof(t), "VIDA %d/%d", vida, vidaMax);
    quadro.drawString(t, 6, 302);
    quadro.setTextColor(0x5D9F);
    snprintf(t, sizeof(t), "MANA %d/%d", mana, manaMax);
    quadro.drawString(t, 110, 302);
    quadro.setTextColor(luta.queima ? TFT_RED : 0x8410);
    snprintf(t, sizeof(t), luta.queima ? "FOGO" : "Nv %d", nivel);
    quadro.setTextDatum(top_right);
    quadro.drawString(t, 234, 302);
  }
}

// O número do dano: aparece inteiro, sobe, e depois os pontos se soltam e viram chiado
#define NUMERO_L 120
#define NUMERO_A 34
LGFX_Sprite carimbo(&grande);     // onde o número é escrito antes de ir para a cena

void desenharNumero(uint32_t passou, int x, int y, uint16_t cor) {
  if (!luta.numero || passou > 1000) return;
  if (!carimbo.getBuffer()) {
    carimbo.setColorDepth(16);
    if (!carimbo.createSprite(NUMERO_L, NUMERO_A)) return;
  }
  char t[8];
  snprintf(t, sizeof(t), "-%d", luta.numero);
  carimbo.fillScreen((uint16_t)TRANSPARENTE);
  carimbo.setFont(&fonts::Font4);
  carimbo.setTextDatum(middle_center);
  carimbo.setTextColor(TFT_BLACK);
  int cx = NUMERO_L / 2, cy = NUMERO_A / 2;
  for (int d = 0; d < 4; d++) carimbo.drawString(t, cx + (d & 1 ? 2 : -2), cy + (d & 2 ? 2 : -2));
  carimbo.setTextColor(cor);
  carimbo.drawString(t, cx, cy);

  const uint16_t* ponto = (const uint16_t*)carimbo.getBuffer();
  uint16_t* tela = (uint16_t*)quadro.getBuffer();
  float solto = passou < 460 ? 0 : (passou - 460) / 540.0f;     // 0 inteiro, 1 sumiu
  uint8_t chance = solto * 255;
  y -= passou / 22;
  for (int py = 0; py < NUMERO_A; py++) {
    for (int px = 0; px < NUMERO_L; px++, ponto++) {
      uint16_t c = __builtin_bswap16(*ponto);
      if (c == TRANSPARENTE) continue;
      int tx = x - cx + px, ty = y - cy + py;
      if (chance) {
        uint32_t s = sortear();
        if ((s & 255) < chance) continue;
        tx += (int)((int)((s >> 8) & 63) - 32) * solto * 1.3f;
        ty += (int)((int)((s >> 14) & 31) - 16) * solto;
        if (((s >> 19) & 255) < chance) c = (s >> 27) & 1 ? 0xBDF7 : 0x0000;
      }
      if (tx < 0 || tx >= CENA_L || ty < CENA_Y || ty >= CENA_Y + CENA_A) continue;
      tela[ty * CENA_L + tx] = __builtin_bswap16(c);
    }
  }
}

void desenharLuta() {
  uint32_t agora = millis();
  uint32_t passou = agora - luta.inicio;

  // barra e defesa: a cena fica parada e só a faixa do meio é enviada, bem rápido
  if (momentoPreciso() && !luta.painelMudou) {
    if (luta.fase == FASE_BARRA) desenharBarra(passou);
    else desenharAnel(passou);
    enviarPedacoDaTela(FAIXA_Y, FAIXA_A);
    return;
  }

  Pose p;
  switch (luta.fase) {
    case FASE_ENTRADA: p.luz = min((uint32_t)32, passou * 32 / 900); break;
    case FASE_GOLPE:
      if (passou < 90) p.branco = 1;
      if (passou < 380) p.tremor = luta.critico ? 9 : 4;
      break;
    case FASE_TEXTO:
      if (luta.depois == D_DEFESA) p.zoom = 1.0f + 0.10f * min((uint32_t)1000, passou) / 1000.0f;
      break;
    case FASE_DEFESA: p.zoom = 1.12f; break;
    case FASE_APANHA:
      if (passou < 260) p.zoom = 1.25f - passou * 0.25f / 260;
      if (passou < 260) p.tremor = 3;
      break;
    case FASE_VITORIA: p.sumico = passou >= 1500 ? 255 : passou * 255 / 1500; break;
    case FASE_DERROTA:
      p.sumico = passou >= 2300 ? 255 : passou < 500 ? 0 : (passou - 500) * 255 / 1800;
      p.luz = passou >= 2300 ? 10 : 32 - passou * 22 / 2300;
      break;
    default: break;
  }
  uint16_t* cena = (uint16_t*)quadro.getBuffer() + CENA_Y * CENA_L;
  desenharCena(cena, agora, p);

  // com muita Corrupção, a tela chia sozinha de vez em quando
  if (corrupcao >= 34 && luta.fase == FASE_MENU && agora > luta.ruidoAte + 5200 - corrupcao * 25) chiar(60 + corrupcao, 170);
  if (agora < luta.ruidoAte) ruidoDoFio(cena, luta.ruidoForca, agora / 170);

  if (luta.fase == FASE_GOLPE)  desenharNumero(passou, 120, 100, luta.critico ? TFT_YELLOW : TFT_WHITE);
  if (luta.fase == FASE_APANHA) desenharNumero(passou, 120, 170, TFT_RED);
  if (luta.semImagem && luta.fase != FASE_VITORIA) {
    quadro.setFont(&fonts::Font2);
    quadro.setTextDatum(middle_center);
    quadro.setTextColor(TFT_RED);
    quadro.drawString(motivoDaImagem, 120, 60);
  }

  if (luta.painelMudou) {
    luta.painelMudou = false;
    desenharTopo();
    desenharPainel();
    enviarPedacoDaTela(0, 320);
  } else {
    enviarPedacoDaTela(CENA_Y, CENA_A);
  }
}
