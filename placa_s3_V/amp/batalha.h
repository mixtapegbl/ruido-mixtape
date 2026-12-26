// ============================================================================
// RUÍDO · AMP — a luta (design.md, seções 5, 6 e 7)
//
// Como uma rodada funciona:
//   1. Aparece o que o inimigo VAI fazer.
//   2. Você escolhe: Atacar, Habilidade, Item ou Fugir.
//   3. Cada monstro tem a SUA prova de ataque e a SUA prova de defesa (comum/provas.h).
//   4. A nota da prova, de 0 a 100, decide o dano.
//
// Raiva: apanhar enche. Com raiva você bate mais forte, mas a sua prova acelera.
// Clima: umidade, calor e frio do seu quarto mudam a luta (clima.h).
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
  { 32,  7,  3,   5,  10 },     // 1 Fábrica
  { 68, 13,  6,  15,  30 },     // 2 Esgoto
  { 104, 20, 10, 35,  70 },     // 3 Rádio Abandonada
  { 145, 27, 15, 65, 130 },     // 4 Catedral do Ruído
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

// ------------------------------------------------------------------ O JEITO DE CADA UM
// tipo da prova, jeito, vezes, zona (tamanho do acerto) e ritmo em ms.
// Menos ritmo = mais rápido. Menos zona = mais difícil. Mais vezes = mais longo.
struct Modo { uint8_t tipo, jeito, vezes, zona; uint16_t ritmo; };
struct JeitoDeLutar { Modo ataque, defesa; };
const JeitoDeLutar LUTAS[] = {
  { { P_BARRA, 1, 1, 16, 950 },     { P_LADO, 0, 3, 0, 880 } },          // Rato-Fio: foge da barra e vem de um lado
  { { P_FORCA, 0, 1, 9, 1000 },     { P_FECHA, 2, 1, 0, 900 } },         // Operário Oco: finge o golpe
  { { P_MIRA, 0, 1, 9, 5200 },      { P_DESVIO, 0, 4, 15, 1050 } },      // Drone de Solda: chuva de faísca
  { { P_BARRA, 0, 2, 16, 900 },     { P_DESVIO, 1, 5, 16, 1050 } },      // Esteira-Mãe: puxa você

  { { P_MIRA, 0, 1, 9, 3900 },      { P_MANIVELA, 1, 8, 0, 3200 } },     // Sanguessuga: sacuda
  { { P_FORCA, 0, 1, 8, 1000 },     { P_MANIVELA, 0, 18, 0, 3200 } },    // Crocodilo: segure a boca aberta
  { { P_CEGO, 0, 1, 7, 1000 },      { P_SEQUENCIA, 0, 4, 0, 560 } },     // Fungo-Eco: repita
  { { P_BARRA, 1, 2, 15, 850 },     { P_DESVIO, 2, 5, 14, 1000 } },      // Boca do Bueiro: suga para o meio

  { { P_BARRA, 2, 1, 16, 900 },     { P_LADO, 1, 4, 0, 950 } },          // Locutor: faça o contrário
  { { P_BARRA, 0, 2, 13, 780 },     { P_SEQUENCIA, 1, 4, 0, 560 } },     // Fita Rebobinada: de trás para a frente
  { { P_CEGO, 0, 1, 6, 1000 },      { P_SILENCIO, 0, 3, 14, 1000 } },    // Ouvinte: não faça barulho
  { { P_SINTONIA, 0, 4, 13, 4300 }, { P_SINTONIA, 0, 5, 14, 4300 } },    // Última Transmissão: muda de canal

  { { P_RITMO, 0, 3, 0, 500 },      { P_RITMO, 1, 5, 0, 640 } },         // Freira Metrônomo: siga o tempo
  { { P_FORCA, 0, 1, 7, 1000 },     { P_RITMO, 2, 6, 0, 600 } },         // Órgão de Ossos: música quebrada
  { { P_BARRA, 1, 2, 14, 780 },     { P_DESVIO, 3, 5, 24, 950 } },       // Sino Rachado: o badalo
  { { P_SINTONIA, 0, 4, 11, 3800 }, { P_SILENCIO, 0, 4, 16, 850 } },     // Soprano Cega: ela só escuta

  { { P_MIRA, 0, 1, 8, 3100 },      { P_MANIVELA, 2, 18, 0, 3200 } },    // Cabo-Serpente: desenrole
  { { P_FORCA, 0, 1, 6, 1000 },     { P_FECHA, 1, 3, 0, 720 } },         // Subwoofer: três pancadas
  { { P_BARRA, 1, 2, 13, 720 },     { P_DESVIO, 0, 6, 13, 850 } },       // Mixer: mistura dois golpes
  { { P_RITMO, 2, 4, 0, 520 },      { P_RITMO, 1, 6, 0, 560 } }          // O Maestro: rege o jeito de todos
};
// quem tem mais de um jeito de atacar
const Modo CANAIS[] = { { P_SINTONIA, 0, 5, 14, 4300 }, { P_LADO, 1, 5, 0, 880 }, { P_DESVIO, 0, 6, 14, 900 }, { P_SEQUENCIA, 0, 5, 0, 480 } };
const Modo MISTURA = { P_LADO, 1, 5, 0, 800 };
#define DA_TRANSMISSAO 11
#define DO_SUBWOOFER   17
#define DO_MIXER       18
#define DO_MAESTRO     19

// botão geral da dificuldade: multiplica o ataque de todos os inimigos
#define PESO_DO_INIMIGO 1.7f

#define CHEFE_DA_AREA(a) (((a) - 1) * 4 + 3)
#define COMUM_DA_AREA(a, n) (((a) - 1) * 4 + (n) % 3)

struct Habilidade {
  const char* nome;
  int mana;
  float poder;
  const char* ajuda;
};
enum : uint8_t { MARTELADA, RAIO, MURALHA, FORNALHA, FURIA, TERREMOTO, GRITO };
const Habilidade HABILIDADES[] = {
  { "Martelada", 4,  1.4f, "fogo: otimo em carne, ruim em metal" },
  { "Raio",      4,  1.3f, "choque: otimo em metal e no molhado" },
  { "Muralha",   6,  0,    "a proxima defesa sai perfeita" },
  { "Fornalha",  8,  1.2f, "fogo que queima por 2 turnos" },
  { "Furia",     5,  0,    "+50 de raiva na hora" },
  { "Terremoto", 14, 2.2f, "fogo forte, mas a prova voa" },
  { "Grito",     8,  1.8f, "ruido: atordoa, +5 de Corrupcao" }
};
#define QTD_HABILIDADES 7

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
enum Depois : uint8_t { D_MENU, D_INIMIGO, D_ATAQUE, D_DEFESA, D_RODADA, D_FUGIR, D_DERROTA, D_FASE2 };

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
  bool respondeu = false;         // a prova desta cena já tem nota
  Prova prova;                    // a próxima prova, ou a que está rolando
  bool local = false;             // sem PEDAL: a prova é jogada aqui, pelo teclado do Monitor Serial
  bool aula = false;              // primeira vez nesta prova: o painel explica
  uint8_t nota = 0;
  bool fase2 = false;             // chefe abaixo da metade da vida
  uint8_t acertoDefesa = 0;       // 0 errou, 1 boa, 2 perfeita
  bool escondeu = false;          // tampou o LDR da mão no golpe forte
  bool noEscuro = false;          // a luta começou com o quarto escuro
  int numero = 0;                 // dano que aparece voando
  bool critico = false;
  int ultimoDano = 0;             // o Fungo-Eco repete
  uint8_t queima = 0, engolidos = 0, aceleracao = 0;
  bool preso = false, muralha = false, molhado = false;
  uint8_t tonto = 0;              // turnos que ele fica atordoado
  uint8_t queimaDele = 0, danoDaQueima = 0, blindado = 0;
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
Jogo jogo;                        // a prova na tela 2.0": a mesma que roda no PEDAL
uint64_t jaEnsinou = 0;           // um bit por tipo e jeito de prova
uint32_t numeroDaCena = 0;        // sobe a cada fase e nunca volta: o PEDAL usa para não confundir

bool lutando() { return luta.fase != FASE_NENHUMA; }

// na prova cada milissegundo conta: nada de tarefa demorada aqui
bool momentoPreciso() { return luta.fase == FASE_BARRA || luta.fase == FASE_DEFESA; }

int areaDaLuta = 1;
bool treino = false;              // luta chamada pelo teclado: não gasta vida nem dá XP

// ------------------------------------------------------------------ A LUZ DO QUARTO (LDR do PEDAL)
// Sem os LDR ensinados tudo aqui fica desligado e o jogo é o mesmo.
uint8_t marcasLuz = 0;                 // MarcaLuz, no mensagem.h
uint32_t luzQuando = 0;
bool temLuz(uint8_t marca) { return luzQuando && millis() - luzQuando < 5000 && (marcasLuz & marca); }

#define XP_NO_ESCURO 1.25f             // jogar no escuro: +25% de XP...
#define MEDO_POR_SALA 1                // ...e cada sala que você anda sobe o Ruído, de medo
#define CALMA_POR_SALA 1               // com a luz acesa, cada sala nova desce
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
    case FASE_DEFESA:
      m.botao = OLED_PROVA;
      memcpy(m.linha2, &jogo.p, sizeof(Prova));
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

// ------------------------------------------------------------------ RAIVA
// Enche quando você apanha. Cada ponto dá +0,4% de dano, mas acelera a sua prova.
// Cheia, o ATACAR vira ESMAGAR: gire o mais rápido que der.
int raiva = 0;
#define RAIVA_NO_ATAQUE 0.004f
#define RAIVA_NO_RITMO  0.0035f

void mudarRaiva(float quanto) {
  if (quanto > 0 && clima.calor()) quanto *= 1.5f;           // no calor a raiva sobe mais rápido
  raiva = constrain(raiva + (int)lroundf(quanto), 0, 100);
  luta.statusMudou = true;
}

int calcularDano(float atk, float poder, float def, float elemento, float precisao) {
  float variacao = 0.9f + random(0, 201) / 1000.0f;
  int d = lroundf(atk * poder * (20.0f / (20.0f + def)) * elemento * precisao * variacao);
  return d < 1 ? 1 : d;
}

float contraFogo(Corpo c) { return (c == CARNE ? 1.5f : c == MAQUINA ? 0.5f : 1.0f) * clima.fogo(); }
float contraRaio(Corpo c) { return (c == MAQUINA ? 1.5f : c == ESPECTRO ? 0.6f : 1.0f) * clima.raio(); }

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

// Martelada e Raio são suas desde o começo; cada chefe ensina uma; a Corrupção ensina o Grito
uint8_t listarHabilidades(uint8_t* lista) {
  uint8_t n = 0;
  lista[n++] = MARTELADA;
  lista[n++] = RAIO;
  for (uint8_t a = 1; a <= 4; a++) if (chefeVencido[a]) lista[n++] = a + 1;
  if (corrupcao >= 34) lista[n++] = GRITO;
  return n;
}

// ------------------------------------------------------------------ PROVAS
int numeroDoInimigo() { return luta.i - INIMIGOS; }

// quanto a prova aperta: luta longa, golpe forte e chefe ferido deixam tudo mais difícil
int apertoDaLuta(bool defesa) {
  int a = min(3, luta.turno / 3) + (luta.fase2 ? 2 : 0);
  if (defesa && luta.intencao == VAI_FORTE) a += 2;
  if (luta.chefe) a -= desgaste / 2;
  return constrain(a, 0, 7);
}

Prova montarProva(const Modo& m, int aperto) {
  Prova p;
  p.tipo = m.tipo;
  p.jeito = m.jeito;
  p.vezes = m.vezes;
  p.zona = m.zona;
  p.semente = random(1, 65000);
  bool giro = m.tipo == P_MANIVELA;
  float ritmo = m.ritmo * (100 - (giro ? 3 : 4) * aperto) / 100.0f;
  if (clima.calor()) ritmo *= 0.93f;                          // calor: tudo corre
  if (clima.frio()) {                                         // frio: mais devagar, mas escorrega
    if (!giro) ritmo *= 1.07f;
    p.efeito |= EF_GELO;
  }
  if (temLuz(LUZ_ESCURO)) p.efeito |= EF_ESCURO;
  p.ritmo = ritmo;
  if (m.tipo == P_LADO || m.tipo == P_DESVIO || m.tipo == P_RITMO || m.tipo == P_SEQUENCIA) p.vezes += aperto / 3;
  if (p.zona > 6 && m.tipo != P_SILENCIO) p.zona -= min(2, aperto / 3);
  return p;
}

Prova provaDeDefesa() {
  int q = numeroDoInimigo();
  Modo m = LUTAS[q].defesa;
  if (q == DA_TRANSMISSAO) m = CANAIS[luta.turno % 4];        // o programa muda de canal
  if (q == DO_MIXER && luta.turno % 2) m = MISTURA;
  if (q == DO_MAESTRO && luta.turno % 3) m = LUTAS[random(0, DO_MAESTRO)].defesa;     // ele rege todos os outros
  return montarProva(m, apertoDaLuta(true));
}

Prova provaDeAtaque(int8_t habilidade) {
  Modo m = LUTAS[numeroDoInimigo()].ataque;
  if (numeroDoInimigo() == DO_MAESTRO && luta.turno % 2) m = LUTAS[random(0, DO_MAESTRO)].ataque;
  int aperto = apertoDaLuta(false) + luta.aceleracao;
  Prova p = montarProva(m, min(7, aperto));
  float corre = 1 - raiva * RAIVA_NO_RITMO;                   // a raiva treme a mão
  if (habilidade == TERREMOTO) corre *= 0.72f;
  p.ritmo = max(380.0f, p.ritmo * corre);
  if (p.tipo == P_FORCA || p.tipo == P_CEGO) p.zona = max(4, p.zona - raiva / 45);
  return p;
}

// a primeira vez em cada prova tem explicação na tela
bool precisaDeAula(const Prova& p) {
  uint64_t bit = 1ULL << (p.tipo * 4 + (p.jeito & 3));
  if (jaEnsinou & bit) return false;
  jaEnsinou |= bit;
  return true;
}

void comecarProva(Fase fase) {
  TextoProva t = textoDaProva(luta.prova);
  strlcpy(luta.texto, t.curto, sizeof(luta.texto));
  strlcpy(luta.lcd, t.curto, sizeof(luta.lcd));
  luta.aula = false;
  luta.local = !pedalConectado;
  jogo.comecar(luta.prova);
  irPara(fase);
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
  luta.ataque = lroundf(b.ataque * luta.i->ataque * forca * PESO_DO_INIMIGO);
  luta.defesa = b.defesa * luta.i->defesa;
  luta.molhado = clima.molhado();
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
  if (luta.tonto) {                                        // o ícone fica até a rodada virar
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
  luta.prova = provaDeDefesa();
  luta.aula = !luta.muralha && precisaDeAula(luta.prova);
  const char* curto = luta.muralha ? "A muralha segura" : textoDaProva(luta.prova).curto;
  falar(t, curto, D_DEFESA, luta.aula ? 3600 : 1100);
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
      luta.blindado++;
      luta.defesa *= 1.25f;
      strlcpy(luta.texto, "Ele ficou mais duro!", sizeof(luta.texto));
      break;
    default: break;
  }
}

// nota da prova: 88 ou mais é perfeita, 45 ou mais é boa
void resolverDefesa(int nota) {
  if (luta.respondeu) return;
  luta.respondeu = true;
  if (luta.muralha) nota = 100;
  luta.nota = nota;
  luta.acertoDefesa = nota >= NOTA_OTIMA ? 2 : nota >= NOTA_BOA ? 1 : 0;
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
  // perfeita corta quase 80%; daí para baixo, quanto pior a nota, mais dói
  float corte = luta.acertoDefesa == 2 ? 0.22f : luta.acertoDefesa == 1 ? 0.90f - (nota - NOTA_BOA) * 0.013f : 1.0f;
  if (clima.frio()) corte *= 0.90f;                            // no frio a casca endurece
  if (clima.calor() && luta.i->corpo == CARNE) corte *= 1.10f;
  if (corrupcao >= 67) corte *= 1.15f;                         // o Ruído bate forte dos dois lados
  luta.escondeu = luta.intencao == VAI_FORTE && luta.acertoDefesa < 2 && temLuz(LUZ_TAMPADO);
  if (luta.escondeu) {
    corte = CORTE_ESCONDIDO;
    luta.acertoDefesa = 1;
  }
  int dano = calcularDano(atk, poder, defesa, 1.0f, corte);
  vida = treino ? vidaMax : max(0, vida - dano);
  luta.numero = dano;
  luta.critico = luta.acertoDefesa == 0;
  mudarRaiva(100.0f * dano / vidaMax + (luta.acertoDefesa == 0 ? 6 : 0));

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
  if (luta.tonto) luta.tonto--;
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

#define ESMAGAR -2                // raiva cheia

void comecarAtaque(int8_t habilidade) {
  luta.habilidade = habilidade;
  if (habilidade == ESMAGAR) {
    luta.prova = Prova();
    luta.prova.tipo = P_ESMAGA;
    luta.prova.vezes = 34;
    luta.prova.ritmo = 3000;
    luta.prova.semente = random(1, 65000);
  } else {
    luta.prova = provaDeAtaque(habilidade);
  }
  if (precisaDeAula(luta.prova)) {
    luta.aula = true;
    falar("Seu golpe:", textoDaProva(luta.prova).curto, D_ATAQUE, 3600);
    return;
  }
  comecarProva(FASE_BARRA);
}

void resolverAtaque(int nota) {
  if (luta.respondeu) return;
  luta.respondeu = true;
  luta.nota = nota;
  luta.critico = nota >= NOTA_OTIMA;
  float precisao = luta.critico ? 1.5f : nota >= NOTA_BOA ? 0.85f + (nota - NOTA_BOA) * 0.006f : 0.45f;

  float poder = 1.0f, elemento = 1.0f;
  char nota2[24] = "";
  bool raio = luta.habilidade == RAIO, esmaga = luta.habilidade == ESMAGAR;
  if (luta.habilidade >= 0) {
    poder = HABILIDADES[luta.habilidade].poder;
    if (luta.habilidade == GRITO) {
      elemento = 1.25f * clima.som();
      luta.tonto = 1;
      mudarCorrupcao(5);
      chiar(230, 420);
    } else {
      elemento = raio ? contraRaio(luta.i->corpo) : contraFogo(luta.i->corpo);
    }
    if (elemento > 1.3f)      strlcpy(nota2, raio ? " Conduziu!" : " Queimou!", sizeof(nota2));
    else if (elemento < 0.9f) strlcpy(nota2, raio ? " Passou direto" : " Metal aguenta", sizeof(nota2));
  }
  if (esmaga) {
    poder = 1.0f + nota * 0.02f;                               // até 3 vezes
    precisao = 1.0f;
    luta.critico = nota >= 70;
    if (luta.critico) { luta.tonto = 1; strlcpy(nota2, " ATORDOOU!", sizeof(nota2)); }
  }
  float def = luta.defesa * (luta.intencao == VAI_GUARDAR ? 3.0f : 1.0f);
  if (clima.seco() && luta.i->corpo == MAQUINA) def *= 1.15f;
  float forca = ataque * (1 + raiva * RAIVA_NO_ATAQUE) * (corrupcao >= 67 ? 1.15f : 1.0f);
  // o escudo do Subwoofer só abre com golpe perfeito
  bool escudo = numeroDoInimigo() == DO_SUBWOOFER && !luta.critico;
  if (escudo) { precisao *= 0.4f; strlcpy(nota2, " O escudo segurou", sizeof(nota2)); }

  int dano = calcularDano(forca, poder, def, elemento, precisao);
  luta.vida = max(0, luta.vida - dano);
  if (luta.habilidade == FORNALHA) {
    luta.queimaDele = clima.calor() ? 3 : 2;
    luta.danoDaQueima = max(1, dano / 3);
  }
  // chão molhado: o choque pula para ele... ou volta para você
  if (raio && clima.molhado()) {
    if (nota >= NOTA_BOA) {
      if (luta.critico || random(0, 100) < 40) { luta.tonto = 1; strlcpy(nota2, " ATORDOOU!", sizeof(nota2)); }
    } else {
      int choque = max(1, vidaMax * 8 / 100);
      vida = max(1, vida - choque);
      snprintf(nota2, sizeof(nota2), " Choque em voce -%d", choque);
      chiar(200, 340);
    }
  }
  if (esmaga) raiva = 0;
  else mudarRaiva(luta.critico ? 5 : 2);

  luta.numero = dano;
  luta.ultimoDano = dano;
  strlcpy(luta.texto, esmaga ? "ESMAGOU!" : luta.critico ? "PERFEITO!" : nota >= NOTA_BOA ? "Acertou" : "Raspou", sizeof(luta.texto));
  strlcat(luta.texto, nota2, sizeof(luta.texto));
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
    mudarRaiva(clima.calor() ? 34 : 50);                       // mudarRaiva já aumenta no calor
    tocarEfeito(FX_ALTAR);
    falar("A raiva subiu!", "Raiva +50!", D_INIMIGO, 1000);
    return;
  }
  comecarAtaque(h);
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
  if (treino) luta.ganhouXp = luta.ganhouSucata = 0;
  xpTotal += luta.ganhouXp;
  sucata += luta.ganhouSucata;
  calcularAtributos();
  if (nivel > luta.nivelAntes) {
    vida = vidaMax;
    mana = manaMax;
  }
  if (luta.engolidos) itens[0] = min(9, itens[0] + luta.engolidos * 2);   // devolve em dobro
  if (luta.chefe && !treino) {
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
// A prova roda no PEDAL, que manda a nota pronta: o atraso do rádio não atrapalha.
void golpeDoPedal(uint32_t cena, float nota) {
  if (cena != numeroDaCena || luta.local) return;       // chegou tarde: já é outra cena
  if (luta.fase == FASE_BARRA) resolverAtaque(nota);
  else if (luta.fase == FASE_DEFESA) resolverDefesa(nota);
}

// onde você está na prova: só serve para a tela 2.0" desenhar igual ao OLED
void espelhoDoPedal(const Mensagem& m) {
  if ((uint32_t)m.umidade != numeroDaCena || luta.local || !momentoPreciso()) return;
  jogo.pos = m.temperatura;
  jogo.medidor = m.giro;
  memcpy(&jogo.acertos, m.linha1, 2);
  memcpy(&jogo.erros, m.linha1 + 2, 2);
  jogo.passo = m.linha1[4];
  jogo.soma = 100.0f * __builtin_popcount(jogo.acertos);
}

bool peloTeclado = false;          // o botão veio do Monitor Serial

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
        if (o == 0) comecarAtaque(raiva >= 100 ? ESMAGAR : -1);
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
    case FASE_BARRA:                                 // no teclado, a prova é jogada aqui mesmo
    case FASE_DEFESA:
      if (!peloTeclado) return;                      // botão atrasado do PEDAL: a prova é dele
      luta.local = true;
      if (botao == B_ENC_GIRO) jogo.girar(giro, passou);
      else jogo.apertar(botao, passou);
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
        case D_ATAQUE:  comecarProva(FASE_BARRA); break;
        case D_DEFESA:  comecarProva(FASE_DEFESA); break;
        case D_FASE2:   vezDoInimigo(); break;
        case D_RODADA:  novaRodada(); break;
        case D_FUGIR:   sairDaLuta(LUTA_FUGIU); break;
        case D_DERROTA: perder(); break;
      }
      break;
    case FASE_BARRA:
    case FASE_DEFESA: {
      if (luta.local) jogo.andar(passou);
      bool muralha = luta.fase == FASE_DEFESA && luta.muralha && passou > 900;
      bool sumiu = passou > (uint32_t)jogo.dura + 1100;       // a nota do PEDAL não chegou
      if (!muralha && !sumiu && !(luta.local && jogo.acabou)) break;
      int nota = luta.local && jogo.acabou ? jogo.nota : (int)jogo.notaAgora();
      if (luta.fase == FASE_BARRA) resolverAtaque(nota);
      else resolverDefesa(nota);
      break;
    }
    case FASE_GOLPE:
      if (passou < 1000) break;
      if (luta.vida <= 0) vencer();
      else if (luta.chefe && !luta.fase2 && luta.vida * 2 <= luta.vidaMax) {
        luta.fase2 = true;
        chiar(255, 900);
        tocarEfeito(FX_CRITICO);
        falar("ELE FICOU FURIOSO!", "ELE SE ENFURECEU", D_FASE2, 1500);
      }
      else vezDoInimigo();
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
  const char* OPCOES[] = { raiva >= 100 ? "ESMAGAR!" : "Atacar", "Habilidade", "Item", "Fugir" };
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
#define PROVA_Y 218          // onde a prova é desenhada
#define PROVA_A 80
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

// pinta a prova na tela 2.0": os 128 x 48 pontos dela viram 240 x 80
struct TelaProva {
  static uint16_t tinta(uint8_t cor) {
    const uint16_t TINTAS[] = { COR_PAINEL, 0x39E7, 0xC618, COR_LARANJA, 0x2FE6, TFT_RED, TFT_WHITE };
    return TINTAS[cor];
  }
  static int X(int x) { return x * 15 / 8; }
  static int Y(int y) { return PROVA_Y + y * 5 / 3; }
  void caixa(int x, int y, int w, int h, uint8_t cor) {
    if (w <= 0 || h <= 0) return;
    quadro.fillRect(X(x), Y(y), max(1, X(x + w) - X(x)), max(1, Y(y + h) - Y(y)), tinta(cor));
  }
  void borda(int x, int y, int w, int h, uint8_t cor) { quadro.drawRect(X(x), Y(y), X(x + w) - X(x), Y(y + h) - Y(y), tinta(cor)); }
  void bola(int x, int y, int raio, uint8_t cor) { quadro.fillCircle(X(x), Y(y), raio * 7 / 4, tinta(cor)); }
  void tri(int a, int b, int c, int d, int e, int f, uint8_t cor) { quadro.fillTriangle(X(a), Y(b), X(c), Y(d), X(e), Y(f), tinta(cor)); }
  void texto(int x, int y, const char* t, uint8_t tamanho, uint8_t cor) {
    quadro.setFont(tamanho > 1 ? &fonts::Font4 : &fonts::Font2);
    quadro.setTextDatum(top_center);
    quadro.setTextColor(tinta(cor));
    quadro.drawString(t, X(x), Y(y));
  }
};

void desenharProvaNaTela(uint32_t passou) {
  // na prova de sintonia, quanto tempo você ficou na faixa é contado aqui também
  if (!luta.local && jogo.p.tipo == P_SINTONIA && passou > jogo.ultimo) {
    float dt = (passou - jogo.ultimo) / 1000.0f;
    jogo.ultimo = passou;
    if (passou > 800) {
      jogo.total += dt;
      if (fabsf(jogo.pos - jogo.alvo(passou)) <= jogo.p.zona) jogo.dentro += dt;
    }
  }
  quadro.setClipRect(0, PROVA_Y, 240, PROVA_A);
  quadro.fillRect(0, PROVA_Y, 240, PROVA_A, COR_PAINEL);
  TelaProva tela;
  desenharProva(tela, jogo, passou);
  quadro.clearClipRect();
}

// ------------------------------------------------------------------ ÍCONES DE ESTADO
void desenharIcone(uint8_t qual, int x, int y, int numero = 0) {
  uint16_t* tela = (uint16_t*)quadro.getBuffer();
  for (int j = 0; j < ICONE_L; j++) {
    for (int i = 0; i < ICONE_L; i++) {
      uint16_t c = ICONES[qual][j * ICONE_L + i];
      if (c != TRANSPARENTE) tela[(y + j) * 240 + x + i] = __builtin_bswap16(c);
    }
  }
  if (numero < 2) return;
  quadro.setFont(&fonts::Font0);
  quadro.setTextDatum(top_left);
  quadro.setTextColor(TFT_WHITE, TFT_BLACK);
  char t[4];
  snprintf(t, sizeof(t), "%d", numero);
  quadro.drawString(t, x + 13, y + 11);
}

// embaixo da vida dele, o que ele tem. No canto de baixo, o que você tem. À direita, o clima
void desenharIcones(uint32_t ms) {
  int x = 5, y = CENA_Y + 4;
  if (luta.tonto)   { desenharIcone(IC_TONTO, x, y + (int)lroundf(1.5f * sinf(ms * 0.006f)), luta.tonto); x += 21; }
  if (luta.queimaDele) { desenharIcone(IC_FOGO, x, y, luta.queimaDele); x += 21; }
  if (luta.molhado) { desenharIcone(IC_GOTA, x, y); x += 21; }
  if (luta.intencao == VAI_GUARDAR || luta.blindado || numeroDoInimigo() == DO_SUBWOOFER) { desenharIcone(IC_ESCUDO, x, y, luta.blindado); x += 21; }
  if (luta.fase2)   { desenharIcone(IC_FURIA, x, y); x += 21; }

  x = 5;
  y = CENA_Y + CENA_A - ICONE_L - 3;
  if (luta.queima)  { desenharIcone(IC_FOGO, x, y, luta.queima); x += 21; }
  if (luta.preso)   { desenharIcone(IC_PRESO, x, y); x += 21; }
  if (luta.muralha) { desenharIcone(IC_ESCUDO, x, y); x += 21; }
  if (raiva >= 100) { desenharIcone(IC_FURIA, x, y); x += 21; }

  x = 240 - ICONE_L - 5;
  y = CENA_Y + 4;
  if (clima.calor())   { desenharIcone(IC_SOL, x, y); x -= 21; }
  if (clima.frio())    { desenharIcone(IC_GELO, x, y); x -= 21; }
  if (clima.molhado()) { desenharIcone(IC_GOTA, x, y); x -= 21; }
  if (clima.seco())    { desenharIcone(IC_SECO, x, y); x -= 21; }
  if (temLuz(LUZ_ESCURO)) desenharIcone(IC_LUA, x, y);
}

// ------------------------------------------------------------------ RODAPÉ
// a raiva: uma barra que esquenta. Cheia, ela pulsa devagar
void desenharRaiva(int y) {
  quadro.setFont(&fonts::Font0);
  quadro.setTextDatum(top_left);
  quadro.setTextColor(raiva >= 100 ? TFT_YELLOW : raiva >= 50 ? COR_LARANJA : 0x8410);
  quadro.drawString("RAIVA", 5, y);
  quadro.drawRect(40, y, 196, 8, 0x4208);
  int cheio = 194 * raiva / 100;
  for (int i = 0; i < cheio; i++) quadro.drawFastVLine(41 + i, y + 1, 6, quadro.color565(140 + i * 115 / 194, i * 150 / 194, 10));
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
      const char* OPCOES[] = { raiva >= 100 ? "ESMAGAR!" : "ATACAR", "HABILIDADE", "ITEM", "FUGIR" };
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
    case FASE_DEFESA: {
      bool esconde = luta.fase == FASE_DEFESA && luta.intencao == VAI_FORTE && temLuz(LUZ_TEM_MAO);
      quadro.setTextDatum(top_center);
      quadro.setTextColor(TFT_WHITE);
      snprintf(t, sizeof(t), esconde ? "%s ou TAMPE O LDR" : "%s", luta.texto);
      quadro.drawString(t, 120, 202);
      desenharProvaNaTela(passou);
      break;
    }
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
        snprintf(t, sizeof(t), "Aprendeu: %s", HABILIDADES[areaDaLuta + 1].nome);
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
      if (luta.aula && luta.fase == FASE_TEXTO) {              // primeira vez nesta prova: explica
        TextoProva aula = textoDaProva(luta.prova);
        quadro.setTextDatum(top_center);
        quadro.setTextColor(0x8C71);
        quadro.drawString(luta.texto, 120, 203);
        quadro.setFont(&fonts::Font4);
        if (quadro.textWidth(aula.curto) > 234) quadro.setFont(&fonts::Font2);
        quadro.setTextColor(COR_LARANJA);
        quadro.drawString(aula.curto, 120, 221);
        quadro.setFont(&fonts::Font2);
        quadro.setTextColor(TFT_WHITE);
        quadro.drawString(aula.linha1, 120, 250);
        quadro.drawString(aula.linha2, 120, 268);
        break;
      }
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
    if (!momentoPreciso() && luta.fase != FASE_VITORIA) desenharRaiva(289);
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

  // na prova a cena fica parada e só a faixa dela é enviada, bem rápido
  if (momentoPreciso() && !luta.painelMudou) {
    desenharProvaNaTela(passou);
    enviarPedacoDaTela(PROVA_Y, PROVA_A);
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
  if (luta.tonto && luta.fase != FASE_GOLPE) p.luz = min<uint8_t>(p.luz, 22);     // atordoado: apagado
  uint16_t* cena = (uint16_t*)quadro.getBuffer() + CENA_Y * CENA_L;
  desenharCena(cena, agora, p);
  tempoNaCena(cena, agora, clima.molhado(), clima.frio(), clima.calor(), clima.seco());
  if (temLuz(LUZ_ESCURO)) escuroNaCena(cena, agora);

  // com muita Corrupção, a tela chia sozinha de vez em quando
  if (corrupcao >= 34 && luta.fase == FASE_MENU && agora > luta.ruidoAte + 5200 - corrupcao * 25) chiar(60 + corrupcao, 170);
  if (agora < luta.ruidoAte) ruidoDoFio(cena, luta.ruidoForca, agora / 170);

  if (luta.fase == FASE_GOLPE)  desenharNumero(passou, 120, 100, luta.critico ? TFT_YELLOW : TFT_WHITE);
  if (luta.fase == FASE_APANHA) desenharNumero(passou, 120, 170, TFT_RED);
  if (luta.fase != FASE_VITORIA && luta.fase != FASE_DERROTA) desenharIcones(agora);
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
