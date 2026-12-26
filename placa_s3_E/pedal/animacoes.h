// ============================================================================
// RUÍDO · PEDAL — as animações do LCD 16x2
//
// Cada animação é uma função que desenha UM quadro a partir do tempo que já passou.
// Assim nada para o loop: ele pede o próximo quadro quando o display está livre.
// Quem escolhe a animação é o AMP (AnimLcd, no mensagem.h).
//
// O chiado troca de pontos o tempo todo, mas a claridade do display quase não muda:
// nada aqui pisca a tela inteira em sequência.
//
// Dica para criar uma nova: o display só aguenta 8 quadrinhos diferentes por vez.
// O que se repete a cada 6 ou 12 pontos (a largura de 1 ou 2 letras) gasta poucos.
// ============================================================================
#pragma once
#include "lcd.h"

struct Textos { char l[2][17]; };

struct EstadoLcd {
  Textos antes = {}, agora = {};         // o que estava escrito e o que fica no final
  uint8_t anim = LCD_NADA;
  uint32_t inicio = 0;
  int valor = 0;
  uint8_t area = 1, perigo = SEM_DESCANSO, corrupcao = 0;
};
EstadoLcd lcdE;

// ------------------------------------------------------------------ SORTE
uint32_t sorteLcd = 88675123;
uint32_t sorte() {
  sorteLcd ^= sorteLcd << 13;
  sorteLcd ^= sorteLcd >> 17;
  sorteLcd ^= sorteLcd << 5;
  return sorteLcd;
}

// sorteio fixo: o mesmo ponto dá sempre o mesmo número (0 a 255)
uint8_t fixo(int x, int y, int z = 0) {
  uint32_t h = x * 374761393UL + y * 668265263UL + z * 2246822519UL;
  h = (h ^ (h >> 13)) * 1274126177UL;
  return (h ^ (h >> 16)) & 255;
}

// 0 a 1 entre dois tempos
float trecho(uint32_t ms, uint32_t de, uint32_t ate) {
  if (ms <= de) return 0;
  if (ms >= ate) return 1;
  return (float)(ms - de) / (ate - de);
}

// ------------------------------------------------------------------ PEDAÇOS QUE SE REPETEM
void textos(Quadro& q, const Textos& t) {
  q.escreve(0, 0, t.l[0]);
  q.escreve(1, 0, t.l[1]);
}

// chiado de TV: cobre cada quadrinho com a chance dada (0 a 255)
void chiado(Quadro& q, int chance, int densidade) {
  uint8_t padrao[8][8];
  for (auto& p : padrao)
    for (uint8_t& linha : p) {
      linha = 0;
      for (int b = 0; b < 5; b++) if ((int)(sorte() & 255) < densidade) linha |= 1 << b;
    }
  for (int l = 0; l < 2; l++)
    for (int c = 0; c < 16; c++)
      if ((int)(sorte() & 255) < chance) {
        memcpy(q.cel[l][c], padrao[sorte() & 7], 8);
        q.letra[l][c] = 0;
      }
}

// o texto sai do chiado: f = 0 só chiado, f = 1 texto limpo
void surgir(Quadro& q, const Textos& t, float f) {
  Quadro limpo;
  limpo.limpa();
  textos(limpo, t);
  chiado(q, 255, 110 * (1 - f));
  for (int l = 0; l < 2; l++)
    for (int c = 0; c < 16; c++)
      if (fixo(c, l, 7) < f * 300) {
        memcpy(q.cel[l][c], limpo.cel[l][c], 8);
        q.letra[l][c] = limpo.letra[l][c];
      }
}

// copia a tela com cada fileira de pontos empurrada para o lado
template <typename F>
void entortar(Quadro& q, F empurra) {
  Quadro velho = q;
  for (int y = 0; y < TELA_A; y++) {
    int d = empurra(y);
    if (!d) continue;
    for (int x = 0; x < TELA_L; x++) q.ponto(x, y, velho.aceso(x - d, y));
  }
}

// um rolo de fita girando, com três raios
void rolo(Quadro& q, int x, float giro) {
  q.caixa(x, 0, 11, 17, false);
  q.roda(x + 5, 8, 5.4f);
  for (int i = 0; i < 3; i++) {
    float a = giro + i * 2 * PI / 3;
    q.risco(x + 5 + cosf(a) * 1.4f, 8 + sinf(a) * 1.4f, x + 5 + cosf(a) * 4.2f, 8 + sinf(a) * 4.2f);
  }
}

// ------------------------------------------------------------------ LIGAR: a TV acende e escreve RUIDO
// letras de duas linhas montadas com 8 peças, o máximo do display
const uint8_t PECAS_GRANDES[8][8] = {
  { 15, 15, 15, 15, 15, 15, 15, 15 },    // 0 haste
  { 31, 31, 31, 0, 0, 31, 31, 31 },      // 1 barra em cima e embaixo
  { 30, 30, 30, 30, 30, 30, 28, 24 },    // 2 canto de baixo, direita
  { 24, 28, 30, 30, 30, 30, 30, 30 },    // 3 canto de cima, direita
  { 15, 15, 15, 15, 15, 15, 7, 3 },      // 4 canto de baixo, esquerda
  { 0, 0, 0, 0, 0, 31, 31, 31 },         // 5 barra de baixo
  { 31, 31, 31, 0, 0, 0, 0, 0 },         // 6 barra de cima
  { 3, 7, 15, 15, 15, 15, 15, 15 }       // 7 canto de cima, esquerda
};

void ruidoGrande(Quadro& q, int desvioCima = 0, int desvioBaixo = 0) {
  const char* DESENHO[2] = { "012" "0 3" " # " "063" "763",      // R U I D O
                             "0 3" "452" " # " "052" "452" };
  for (int l = 0; l < 2; l++)
    for (int c = 0; c < 15; c++) {
      int onde = c + (l ? desvioBaixo : desvioCima);
      char p = DESENHO[l][c];
      if (onde < 0 || onde > 15 || p == ' ') continue;
      q.letra[l][onde] = 0;
      if (p == '#') memset(q.cel[l][onde], 31, 8);
      else memcpy(q.cel[l][onde], PECAS_GRANDES[p - '0'], 8);
    }
}

void animLigar(Quadro& q, uint32_t ms) {
  if (ms < 300) {                                    // um ponto no meio
    q.caixa(46, 7, 3, 3);
  } else if (ms < 600) {                             // vira uma linha
    int meia = 2 + trecho(ms, 300, 600) * 46;
    q.caixa(48 - meia, 7, meia * 2, 3);
  } else if (ms < 850) {                             // abre como TV antiga
    int meia = 2 + trecho(ms, 600, 850) * 7;
    q.caixa(0, 8 - meia, TELA_L, meia * 2 + 1);
  } else if (ms < 1500) {
    ruidoGrande(q);
    chiado(q, 255 - trecho(ms, 950, 1500) * 255, 128);
  } else if (ms < 3300) {
    // de vez em quando uma metade da palavra sai do lugar
    bool torta = (ms > 1850 && ms < 2000) || (ms > 2750 && ms < 2850);
    ruidoGrande(q, torta ? 1 : 0, torta && ms < 2100 ? -1 : 0);
  } else if (ms < 3600) {
    ruidoGrande(q);
    chiado(q, trecho(ms, 3300, 3600) * 255, 128);
  } else {
    surgir(q, lcdE.agora, trecho(ms, 3600, 4000));   // do nome direto para o jogo
  }
}

// ------------------------------------------------------------------ TROCA DE ÁREA: junto com a tela grande
void animTroca(Quadro& q, uint32_t ms) {
  if (ms < 1000) {                                   // a imagem antiga perde o contato
    float f = trecho(ms, 0, 1000);
    textos(q, lcdE.antes);
    entortar(q, [&](int y) { return (int)((fixo(y / 3, ms / 340, 3) - 128) * f * 0.14f); });
    chiado(q, f * f * 255, 120);
    return;
  }
  // o nome da área abre um buraco limpo no meio do chiado
  float limpo = ms < 2300 ? 0 : trecho(ms, 2300, 3200);
  chiado(q, 255 - limpo * 255, 120 - limpo * 70);
  char t[17];
  snprintf(t, sizeof(t), " AREA %d ", lcdE.area);
  for (int l = 0; l < 2; l++) {
    const char* p = l ? lcdE.agora.l[1] : t;
    int n = strlen(p), c0 = (16 - n) / 2;
    for (int c = 0; c < n; c++)
      if (fixo(c, l, 5) < trecho(ms, 1000, 1350) * 300) q.poeLetra(l, c0 + c, p[c]);
  }
}

// ------------------------------------------------------------------ GARRA: um monstro rasga a tela
void animGarra(Quadro& q, uint32_t ms) {
  if (ms >= 850) {
    surgir(q, lcdE.agora, trecho(ms, 850, 1450));
    return;
  }
  textos(q, lcdE.antes);
  float cai = trecho(ms, 330, 850);
  if (cai > 0) {                                     // o texto rasgado despenca
    Quadro velho = q;
    q.limpa();
    for (int x = 0; x < TELA_L; x++) {
      int queda = cai * cai * (22 + fixo(x / 9, 1) / 10);
      for (int y = 0; y < TELA_A; y++) if (velho.aceso(x, y)) q.ponto(x, y + queda);
    }
  }
  // quatro cortes a cada 12 pontos: iguais, para o desenho caber no display
  float some = trecho(ms, 520, 850);
  for (int i = 0; i < 4; i++) {
    float f = trecho(ms, i * 50, i * 50 + 160);
    if (f <= 0) continue;
    int x0 = 42 + i * 12;
    for (int g = -4; g <= 5; g++) q.risco(x0 + g, 0, x0 + g - 18 * f, 17 * f, false);
    for (int g = 0; g < 3; g++) q.risco(x0 + g - 18 * some, 17 * some, x0 + g - 18 * f, 17 * f);
  }
}

// ------------------------------------------------------------------ CHEFES: cada área tem a sua entrada
// Área 1: a prensa da Esteira-Mãe esmaga o texto
void chefePrensa(Quadro& q, uint32_t ms) {
  float y;
  if (ms < 260)       y = trecho(ms, 0, 260) * 17;
  else if (ms < 470)  y = 17 - trecho(ms, 260, 470) * 9;
  else if (ms < 620)  y = 8 + trecho(ms, 470, 620) * 9;
  else if (ms < 850)  y = 17 - trecho(ms, 620, 850) * 9;
  else if (ms < 980)  y = 8 + trecho(ms, 850, 980) * 9;
  else                y = 17 - trecho(ms, 1080, 1550) * 21;
  textos(q, ms < 980 ? lcdE.antes : lcdE.agora);
  if (ms > 260 && ms < 980) q.caixa(0, 0, TELA_L, 13, false);      // só sobrou o farelo no chão
  for (int x = 0; x < TELA_L; x++) {
    int dente = abs(x % 6 - 2);                      // os dentes de ferro
    for (int k = 0; k <= y + 3 - dente && k < TELA_A; k++) q.ponto(x, k);
    for (int k = y - 6; k < y - 4; k++) if (x % 12 < 5) q.ponto(x, k, false);
  }
}

// Área 2: a Boca do Bueiro morde a tela
void chefeBoca(Quadro& q, uint32_t ms) {
  float aberta;
  if (ms < 300)       aberta = 1 - trecho(ms, 0, 300);
  else if (ms < 560)  aberta = trecho(ms, 300, 560) * 0.55f;
  else if (ms < 720)  aberta = 0.55f - trecho(ms, 560, 720) * 0.55f;
  else if (ms < 950)  aberta = 0;
  else                aberta = trecho(ms, 950, 1550) * 1.2f;
  textos(q, ms < 720 ? lcdE.antes : lcdE.agora);
  int recuo = aberta * 13;
  for (int x = 0; x < TELA_L; x++) {
    int ponta = abs(x % 12 - 6);                     // 0 na ponta do dente, 6 na gengiva
    int cima = 9 - ponta - recuo, baixo = 7 + (6 - ponta) + recuo;
    for (int y = 0; y <= cima; y++) q.ponto(x, y);
    q.ponto(x, cima + 1, false);
    for (int y = baixo; y < TELA_A; y++) q.ponto(x, y);
    q.ponto(x, baixo - 1, false);
  }
}

// Área 3: uma mão comprida desce pelo vidro da Última Transmissão
void chefeDedos(Quadro& q, uint32_t ms) {
  if (ms >= 1120) {
    surgir(q, lcdE.agora, trecho(ms, 1120, 1550));
    return;
  }
  const int ONDE[] = { 24, 36, 48, 60, 78 };         // cada dedo em cima de uma coluna de letras
  const int TAMANHO[] = { 11, 15, 16, 13, 7 };
  textos(q, lcdE.antes);
  for (int i = 0; i < 5; i++) {
    float f = trecho(ms, i * 70, 520 + i * 70);      // descem aos trancos
    f = (floorf(f * 3) + min(1.0f, (f * 3 - floorf(f * 3)) * 2)) / 3;
    int fim = f * TAMANHO[i] - 2 * trecho(ms, 820, 1000);
    int x = ONDE[i];
    q.caixa(x - 6, 0, 17, min(17, fim + 3), false);
    for (int y = 0; y <= fim; y++) {
      int falta = fim - y;
      if (falta == 0) q.caixa(x + 1, y, 3, 1);       // a ponta é mais fina
      else q.caixa(x, y, 5, 1);
      if (falta == 2 || falta == 3) q.caixa(x + 1, y, 3, 1, false);      // a unha
      if (falta == 8) q.caixa(x + 1, y, 3, 1, false);                    // a dobra do dedo
    }
  }
}

// Área 4: o grito da Soprano abre em ondas e racha o vidro
void chefeGrito(Quadro& q, uint32_t ms) {
  if (ms >= 1150) surgir(q, lcdE.agora, trecho(ms, 1150, 1500));
  float racha = trecho(ms, 700, 1050);
  if (racha <= 0) {
    int anda = ms / 11;
    for (int k = 0; k < 4; k++) {                    // uma onda a cada 3 letras, para os dois lados
      int d = anda - k * 18;
      if (d < 0) continue;
      for (int y = 0; y < TELA_A; y++) {
        int curva = (y - 8) * (y - 8) / 14;
        for (int g = 0; g < 2; g++) {
          q.ponto(50 + d - curva + g, y);
          q.ponto(44 - d + curva - g, y);
        }
      }
    }
    q.caixa(45, 5, 5, 7);                            // a boca aberta
    return;
  }
  if (ms > 1420) return;
  const int8_t PONTAS[6][4] = { { -14, -4, -46, -8 }, { 12, -5, 28, 1 }, { 28, 1, 47, -7 }, { -10, 5, -26, 2 }, { -26, 2, -47, 8 }, { 8, 5, 24, 8 } };
  for (const auto& p : PONTAS) {
    q.risco(48 + p[0], 8 + p[1], 48 + p[0] + (p[2] - p[0]) * racha, 8 + p[1] + (p[3] - p[1]) * racha);
    if (abs(p[0]) < 20) q.risco(48, 8, 48 + p[0], 8 + p[1]);
  }
}

// Área 5: as cordas do Maestro vibram e arrebentam, uma por uma
void chefeCordas(Quadro& q, uint32_t ms) {
  if (ms >= 1200) {
    surgir(q, lcdE.agora, trecho(ms, 1200, 1550));
    return;
  }
  const int CORDA[] = { 2, 6, 11, 15 };
  const int ARREBENTA[] = { 900, 600, 750, 1000 };
  float forca = 1.8f * trecho(ms, 0, 150) * (1 - 0.3f * trecho(ms, 100, 900));
  for (int i = 0; i < 4; i++) {
    float solta = trecho(ms, ARREBENTA[i], ARREBENTA[i] + 200);
    for (int x = 0; x < TELA_L; x++) {
      if (abs(x - 48) < solta * 50) continue;        // as duas pontas encolhem para os lados
      // a onda se repete a cada 12 pontos
      q.ponto(x, lroundf(CORDA[i] + sinf(x * PI / 6) * cosf(ms * 0.05f + i % 2 * PI) * forca));
    }
  }
}

void animChefe(Quadro& q, uint32_t ms) {
  switch (lcdE.area) {
    case 1:  chefePrensa(q, ms); break;
    case 2:  chefeBoca(q, ms); break;
    case 3:  chefeDedos(q, ms); break;
    case 4:  chefeGrito(q, ms); break;
    default: chefeCordas(q, ms); break;
  }
}

// ------------------------------------------------------------------ GOLPES
// o número do dano se solta em pontos, igual na tela grande
void soltarNumero(Quadro& q, uint32_t ms) {
  float f = trecho(ms, 460, 1000);
  const char* sinal = strchr(lcdE.agora.l[1], '-');
  if (f <= 0 || !sinal) return;
  int x0 = (sinal - lcdE.agora.l[1]) * 6;
  Quadro velho = q;
  q.caixa(x0, 9, TELA_L - x0, 8, false);
  for (int y = 9; y < TELA_A; y++)
    for (int x = x0; x < TELA_L; x++) {
      if (!velho.aceso(x, y) || fixo(x, y) < f * 255) continue;
      q.ponto(x + (fixo(x, y, 1) - 128) * f * 0.16f, y - fixo(x, y, 2) * f * 0.05f);
    }
}

void animGolpe(Quadro& q, uint32_t ms) {
  textos(q, lcdE.agora);
  bool critico = lcdE.anim == LCD_CRITICO;
  if (ms < (critico ? 260 : 150)) {                  // treme com a pancada
    int lado = ms / 60 % 2 ? 1 : -1;
    entortar(q, [&](int y) { return lado * (critico && y % 5 < 2 ? 2 : 1); });
  }
  if (critico && ms < 420) {                         // estilhaços voam para as pontas
    float f = trecho(ms, 0, 420);
    for (int i = 0; i < 12; i++) {
      float a = i * PI / 6 + 0.2f, r = 8 + f * 46;
      q.risco(48 + cosf(a) * r, 8 + sinf(a) * r * 0.5f, 48 + cosf(a) * (r + 7), 8 + sinf(a) * (r + 7) * 0.5f);
    }
  }
  soltarNumero(q, ms);
}

// sangue escorrendo de cima; f = 0 nada, 1 chega embaixo
void sangue(Quadro& q, float f, int quantos) {
  for (int c = 0; c < 16; c++) {
    if (fixo(c, 3, 9) > quantos) continue;
    int fim = f * (5 + fixo(c, 4, 9) % 13);
    int x = c * 6 + 1;
    q.caixa(x - 1, 0, 5, fim ? 1 : 0);
    q.caixa(x, 0, 3, fim, true);
    if (fim > 3) q.caixa(x - 1, fim - 3, 5, 2);      // a gota engorda na ponta
  }
}

// valor: 0 errou a defesa, 1 boa, 2 perfeita, 3 se escondeu (tampou o LDR)
void animApanha(Quadro& q, uint32_t ms) {
  textos(q, lcdE.agora);
  if (lcdE.valor == 2) {                             // o escudo empurra o golpe para fora
    float f = trecho(ms, 0, 420);
    if (f >= 1) return;
    for (int s = -1; s <= 1; s += 2)
      for (int k = 0; k < 3; k++)
        for (int y = 0; y < TELA_A; y++) {
          int curva = (y - 8) * (y - 8) / 12;
          q.ponto(48 + s * (4 + f * 48 - curva - k), y);
          q.ponto(48 + s * (4 + f * 48 - curva + 2), y, false);
        }
    return;
  }
  if (lcdE.valor == 3) {                             // o escuro fecha, a garra passa e ele abre de novo
    float fecha = trecho(ms, 0, 160) - trecho(ms, 620, 900);
    int meia = fecha * 48;
    q.caixa(0, 0, meia, TELA_A, false);
    q.caixa(TELA_L - meia, 0, meia, TELA_A, false);
    for (int i = 0; i < 3; i++) {
      float f = trecho(ms, 220 + i * 50, 480 + i * 50), some = trecho(ms, 380 + i * 50, 620 + i * 50);
      if (f > 0 && some < 1) q.risco(90 - some * 84, 2 + i * 6 + some * 3, 90 - f * 84, 2 + i * 6 + f * 3);
    }
    return;
  }
  bool errou = lcdE.valor == 0;
  if (ms < (errou ? 300 : 120)) {
    int lado = ms / 60 % 2 ? 1 : -1;
    entortar(q, [&](int y) { return lado * (errou && y % 4 < 2 ? 3 : 1); });
  }
  // o sangue fica na linha de cima para não tapar a sua vida
  Quadro baixo = q;
  sangue(q, trecho(ms, 60, 800), errou ? 190 : 60);
  memcpy(q.cel[1], baixo.cel[1], sizeof(q.cel[1]));
}

// ------------------------------------------------------------------ VITÓRIA
// o nome do monstro vira pó e cai
void virarPo(Quadro& q, uint32_t ms) {
  Quadro nome;
  nome.limpa();
  nome.escreve(0, 0, lcdE.antes.l[0]);
  for (int x = 0; x < TELA_L; x++)
    for (int y = 0; y < 8; y++) {
      if (!nome.aceso(x, y)) continue;
      float t = ((int)ms - 80 - x * 3 - fixo(x, y) * 0.7f) / 1000.0f;
      if (t <= 0) q.ponto(x, y);
      else if (y + t * t * 90 < 15) q.ponto(x + (fixo(x, y, 1) - 128) * t * 0.05f, y + t * t * 90);
      else if (fixo(x, y, 3) < 110 - (int)ms / 14) q.ponto(x, 16);       // a poeira some aos poucos
    }
}

void animVitoria(Quadro& q, uint32_t ms) {
  if (ms < 1050) virarPo(q, ms);
  else surgir(q, lcdE.agora, trecho(ms, 1050, 1450));
}

// subiu de nível: as barras de som crescem até encher e o texto aparece atrás delas
void animNivel(Quadro& q, uint32_t ms) {
  if (ms < 850) { virarPo(q, ms); return; }
  float enche = trecho(ms, 850, 1650), abre = trecho(ms, 1700, 2150);
  if (abre > 0) textos(q, lcdE.agora);
  for (int c = 0; c < 16; c++) {
    if (abs(c * 2 - 15) < abre * 17) continue;       // abre do meio para as pontas
    int altura = enche * 17 + (1 - enche) * sinf(ms * 0.012f + c * 1.7f) * 6 + (1 - enche) * 5;
    q.caixa(c * 6, 17 - constrain(altura, 1, 17), 5, 17);
  }
}

// ------------------------------------------------------------------ MORTE E FITA
void animMorte(Quadro& q, uint32_t ms) {
  if (ms < 2000) {                                   // o sangue desce e cobre tudo
    textos(q, lcdE.antes);
    float f = trecho(ms, 0, 1500);
    for (int c = 0; c < 16; c++) {
      int fim = f * (20 + fixo(c, 2) % 12) - fixo(c, 2) % 12;
      if (fim <= 0) continue;
      q.caixa(c * 6, 0, 5, fim);
      if (fim < 17) q.caixa(c * 6 + 1, fim, 3, 2);
    }
    return;
  }
  textos(q, lcdE.agora);
  for (int c = 0; c < 16; c++) {                     // e escorre para fora
    int topo = trecho(ms, 2000, 2700) * (18 + fixo(c, 6) % 10);
    q.caixa(c * 6, topo, 5, 17);
  }
}

// parado no FIM DA FITA: os dois rolos giram devagar
void fitaParada(Quadro& q, uint32_t ms) {
  q.escreve(0, 2, "FIM DA FITA");
  q.escreve(1, 2, "OK rebobina");
  rolo(q, 0, ms * 0.0022f);
  rolo(q, 84, ms * 0.0022f);
}

void animRebobina(Quadro& q, uint32_t ms) {
  // o texto passa voando para trás, esticado como na fita cassete
  if (ms < 900) {
    Quadro velho;
    velho.limpa();
    textos(velho, ms < 450 ? lcdE.antes : lcdE.agora);
    int anda = ms / 6;
    for (int y = 0; y < TELA_A; y++)
      for (int x = 12; x < 84; x++) {
        int de = (x + anda + y / 4 * 5) % TELA_L;
        if (velho.aceso(de, y) || (y % 4 == 1 && velho.aceso((de + 3) % TELA_L, y))) q.ponto(x, y);
      }
    rolo(q, 0, -(ms * 0.02f));
    rolo(q, 84, -(ms * 0.02f));
    return;
  }
  surgir(q, lcdE.agora, trecho(ms, 900, 1250));
}

void animFita(Quadro& q, uint32_t ms) {
  if (ms < 1000) {
    q.escreve(0, 3, "SUA  FITA");
    q.escreve(1, 3, "VOLTOU!");
    rolo(q, 0, ms * 0.012f);
    rolo(q, 84, ms * 0.012f);
  } else {
    surgir(q, lcdE.agora, trecho(ms, 1000, 1300));
  }
}

// ------------------------------------------------------------------ O QUE SE ACHA NO MAPA
void animBau(Quadro& q, uint32_t ms) {
  if (ms >= 1050) { surgir(q, lcdE.agora, trecho(ms, 1050, 1400)); return; }
  float abre = trecho(ms, 300, 520);
  int x = 36, treme = ms > 120 && ms < 300 ? (int)(ms / 50 % 3) - 1 : 0;
  x += treme;
  q.caixa(x, 10, 23, 7);                             // a caixa
  q.caixa(x + 1, 12, 21, 1, false);
  q.caixa(x + 10, 11, 3, 3, false);
  int sobe = abre * 5;                               // a tampa
  q.caixa(x + 1, 6 - sobe, 21, 3);
  q.caixa(x, 7 - sobe, 23, 2);
  if (abre >= 1) {
    for (int i = 0; i < 9; i++) {                    // as moedas pulam
      float t = trecho(ms, 480 + i * 35, 1050 + i * 35);
      if (t <= 0) continue;
      float mx = 47 + (i - 4) * 10.5f * t, my = 8 - sinf(t * PI) * 9 + t * 8;
      q.caixa(mx, my, 2, 2);
    }
  }
}

void chave(Quadro& q, int x, bool virada) {
  q.roda(x + 4, 8, 3.6f);
  q.caixa(x + 8, 7, 17, 1);
  q.caixa(x + 8, 9, 17, 1);
  for (int k = 0; k < 2; k++) q.caixa(x + 17 + k * 4, virada ? 4 : 10, 2, 3);
}

void animChave(Quadro& q, uint32_t ms) {
  if (ms >= 1150) { surgir(q, lcdE.agora, trecho(ms, 1150, 1450)); return; }
  int x = -24 + (int)(trecho(ms, 0, 500) * 10) * 6;       // anda de letra em letra
  float gira = trecho(ms, 560, 700);
  chave(q, x, gira >= 0.5f);
  q.caixa(60, 0, 12, 17);                            // a fechadura
  q.caixa(60, 6, 6, 5, false);
  if (ms > 760) {                                    // destrancou: ela se abre em duas
    int d = trecho(ms, 760, 1100) * 9;
    q.caixa(60, 0, 36, 17, false);
    q.caixa(60, 0 - d, 12, 8);
    q.caixa(60, 9 + d, 12, 8);
  }
}

void animTrancada(Quadro& q, uint32_t ms) {
  if (ms >= 800) { surgir(q, lcdE.agora, trecho(ms, 800, 1050)); return; }
  int x = 40 + (ms < 550 ? (ms / 70 % 2 ? 2 : -2) : 0);
  for (int k = 0; k < TELA_L; k += 6) {              // a corrente atravessa a tela
    q.caixa(k, 10, 4, 1);
    q.caixa(k, 13, 4, 1);
    q.ponto(k + 4, 11);
    q.ponto(k + 4, 12);
  }
  q.caixa(x - 1, 0, 18, 17, false);
  q.roda(x + 7, 5, 4.6f);                            // o cadeado
  q.roda(x + 7, 5, 3.6f);
  q.caixa(x, 7, 16, 10);
  q.caixa(x + 6, 10, 3, 4, false);
}

// uma vela acende e a luz dela revela o texto
void animAltar(Quadro& q, uint32_t ms) {
  float luz = trecho(ms, 700, 1600);
  if (luz > 0) {
    textos(q, lcdE.agora);
    int alcance = luz * 52;
    q.caixa(0, 0, 47 - alcance, 17, false);
    q.caixa(48 + alcance, 0, TELA_L, 17, false);
  }
  if (ms > 1350) return;
  q.caixa(36, 0, 17, 17, false);
  q.caixa(42, 10, 5, 7);                             // a vela
  q.ponto(41, 13);
  q.ponto(47, 11);
  q.ponto(42, 10, false);
  if (ms < 220) {
    q.caixa(44, 7, 1, 1);                            // só o pavio
    return;
  }
  const uint8_t CHAMAS[3][8] = {                     // a chama dança entre três desenhos
    { 0b00100, 0b00100, 0b01100, 0b01110, 0b11110, 0b11011, 0b01110, 0b00100 },
    { 0b00010, 0b00110, 0b00110, 0b01111, 0b01111, 0b11011, 0b01110, 0b00100 },
    { 0b01000, 0b01000, 0b01100, 0b11110, 0b11111, 0b11011, 0b01110, 0b00100 }
  };
  const uint8_t ORDEM[] = { 0, 1, 0, 2 };
  int nasce = trecho(ms, 220, 500) * 8;
  for (int y = 8 - nasce; y < 8; y++)
    for (int b = 0; b < 5; b++) if (CHAMAS[ORDEM[ms / 130 % 4]][y] & (0b10000 >> b)) q.ponto(42 + b, y);
}

void animFugiu(Quadro& q, uint32_t ms) {
  if (ms >= 700) { surgir(q, lcdE.agora, trecho(ms, 700, 950)); return; }
  int passos = ms / 90;                              // pegadas que se afastam
  for (int i = 0; i <= passos; i++) {
    int x = 8 + i * 11, y = i % 2 ? 12 : 3;
    q.caixa(x, y, 3, 3);
    q.caixa(x + 4, y, 2, 2);
  }
}

// ------------------------------------------------------------------ FINAL: a TV desliga de vez
void animFim(Quadro& q, uint32_t ms) {
  const Textos SILENCIO = { { "", "   SILENCIO." } };
  if (ms < 500) {
    textos(q, lcdE.antes);
    chiado(q, trecho(ms, 0, 500) * 255, 128);
  } else if (ms < 900) {
    int meia = 8 - trecho(ms, 500, 900) * 8;
    q.caixa(0, 7 - meia, TELA_L, meia * 2 + 1);
  } else if (ms < 1300) {
    int meia = 48 - trecho(ms, 900, 1300) * 47;
    q.caixa(48 - meia, 7, meia * 2, 1);
  } else if (ms < 1700) {
    q.caixa(47, 7, 2, 1);
  } else if (ms < 2600) {
    return;                                          // escuro
  } else if (ms < 4400) {
    int letras = trecho(ms, 2600, 3600) * 13;
    for (int c = 0; c < letras; c++) if (SILENCIO.l[1][c]) q.poeLetra(1, c, SILENCIO.l[1][c]);
  } else {
    surgir(q, lcdE.agora, trecho(ms, 4400, 4800));
  }
}

// ------------------------------------------------------------------ QUANDO NINGUÉM APERTA NADA
// O coração: bate devagar em sala segura, rápido se tem monstro ao lado,
// e disparado se o vizinho é o chefe.
void coracao(Quadro& q, uint32_t ms) {
  const int ESPACO[] = { 60, 36, 24 };               // pontos entre uma batida e outra
  const int8_t FORMA[] = { 0, -1, 0, 1, -9, 5, 2, 0, -2, 0 };
  int espaco = ESPACO[min((int)lcdE.perigo, 2)];
  int cabeca = ms / 17 % (TELA_L + 14);              // a luz que varre da esquerda para a direita
  int yAntes = 11;
  for (int x = 0; x < TELA_L; x++) {
    int fase = x % espaco - 8;
    int y = 11 + (fase >= 0 && fase < 10 ? FORMA[fase] : 0);
    int atras = (cabeca - x + TELA_L + 14) % (TELA_L + 14);
    if (atras < TELA_L - 14 && (ms / 17 >= (uint32_t)x)) q.risco(x, yAntes, x, y);
    yAntes = y;
  }
  if (cabeca < TELA_L) q.caixa(cabeca - 1, 10, 3, 3);
}

// Com o Ruído na cabeça, o texto da sala vira outra coisa por um instante
const char* SUSSURROS[] = { "ELE TE OUVE", "NAO E SO O VENTO", "OLHE PARA TRAS", "ESTA GRAVANDO", "TEM MAIS ALGUEM",
                            "QUEM APERTOU?", "FALE MAIS BAIXO", "VOCE JA PASSOU" };

void sussurro(Quadro& q, uint32_t ms, int qual) {
  Textos t = lcdE.agora;
  const char* s = SUSSURROS[qual % 8];
  memset(t.l[1], ' ', 16);
  memcpy(t.l[1] + (16 - strlen(s)) / 2, s, strlen(s));
  if (ms < 200)       { textos(q, lcdE.agora); chiado(q, 60 + ms, 110); }
  else if (ms < 1100) { textos(q, t); chiado(q, 14, 90); }
  else                surgir(q, lcdE.agora, trecho(ms, 1100, 1350));
}

// procurando o AMP: a antena manda ondas e ninguém responde
void semSinal(Quadro& q, uint32_t ms) {
  q.escreve(0, 4, "SEM SINAL");
  q.escreve(1, 4, "Ligue o AMP");
  q.caixa(5, 6, 1, 11);
  q.caixa(6, 6, 1, 11);
  q.risco(2, 16, 9, 16);
  q.caixa(4, 4, 4, 3);
  for (int k = 0; k < 3; k++) {
    float r = (ms / 90 + k * 5) % 15;
    if (r < 3) continue;
    for (float a = -0.75f; a <= 0.75f; a += 0.12f) q.ponto(6 + cosf(a) * r, 5 + sinf(a) * r);
  }
  q.caixa(24, 0, TELA_L, 17, false);
  q.escreve(0, 4, "SEM SINAL");
  q.escreve(1, 4, "Ligue o AMP");
}

// ------------------------------------------------------------------ QUEM CHAMA QUEM
struct Animacao { void (*desenha)(Quadro&, uint32_t); uint16_t dura; };
const Animacao ANIMACOES[] = {           // na mesma ordem de AnimLcd
  { nullptr, 0 },          { animTroca, 3250 },   { animGarra, 1500 },   { animChefe, 1600 },
  { animGolpe, 1000 },     { animGolpe, 1000 },   { animApanha, 1150 },  { animVitoria, 1500 },
  { animNivel, 2200 },     { animMorte, 2750 },   { animRebobina, 1300 }, { animBau, 1450 },
  { animChave, 1500 },     { animTrancada, 1100 }, { animAltar, 1650 },  { animFita, 1350 },
  { animFugiu, 1000 },     { animFim, 4850 },     { animLigar, 4050 }
};
static_assert(sizeof(ANIMACOES) / sizeof(ANIMACOES[0]) == LCD_QUANTAS, "faltou uma animacao na tabela");

void comecarAnimacao(uint8_t qual, int valor = 0) {
  if (qual >= LCD_QUANTAS) return;
  lcdE.anim = qual;
  lcdE.valor = valor;
  lcdE.inicio = millis();
}

bool animando() {
  if (lcdE.anim != LCD_NADA && millis() - lcdE.inicio >= ANIMACOES[lcdE.anim].dura) lcdE.anim = LCD_NADA;
  return lcdE.anim != LCD_NADA;
}
