// ============================================================================
// RUÍDO · PEDAL — o LCD 16x2 como uma telinha de pontos
//
// O display só guarda 8 desenhos próprios. Aqui você desenha livre numa tela de
// 96 x 17 pontos e o programa descobre sozinho como mostrar isso com 8 desenhos:
//   - quadrinho vazio, cheio ou com letra inteira não gasta desenho;
//   - o que se repete gasta um só;
//   - se ainda sobrar, junta os mais parecidos.
//
// O envio é feito aos poucos, uma fatia por volta do loop: a animação nunca
// segura os botões nem o rádio.
// ============================================================================
#pragma once
#include <Wire.h>
#include <Adafruit_GFX.h>

#define TELA_L 96            // 16 letras x 6 (5 pontos + 1 do vão entre elas)
#define TELA_A 17            // 2 linhas de 8 pontos + 1 do vão entre elas

// ------------------------------------------------------------------ LETRAS
uint8_t FONTE[96][8];        // desenho de cada letra, para poder estragar ela

void prepararFonte() {
  GFXcanvas1 papel(8, 8);
  for (int c = 0; c < 95; c++) {
    papel.fillScreen(0);
    papel.drawChar(0, 0, ' ' + c, 1, 1, 1);
    for (int y = 0; y < 8; y++) FONTE[c][y] = papel.getBuffer()[y] >> 3;
  }
}

// ícones que o AMP pede pelo código: "\1Atacar" mostra a espada antes da palavra
const uint8_t ICONES[8][8] = {
  { 0b00001, 0b00011, 0b00110, 0b01100, 0b11000, 0b11000, 0b10100, 0b00000 },   // 1 espada
  { 0b00100, 0b00110, 0b01110, 0b01101, 0b11011, 0b10001, 0b01110, 0b00000 },   // 2 fogo
  { 0b01110, 0b00100, 0b01110, 0b10001, 0b11111, 0b11111, 0b01110, 0b00000 },   // 3 frasco
  { 0b11110, 0b10010, 0b10010, 0b10110, 0b10010, 0b10010, 0b11110, 0b00000 },   // 4 porta
  { 0b10001, 0b01010, 0b00100, 0b01010, 0b10001, 0b00000, 0b00000, 0b00000 },   // 5 golpe cruzado
  { 0b01110, 0b11111, 0b10101, 0b11011, 0b01110, 0b01110, 0b01010, 0b00000 },   // 6 caveira
  { 0b11111, 0b11011, 0b10001, 0b11011, 0b11111, 0b01110, 0b00100, 0b00000 },   // 7 escudo
  { 0b00011, 0b00110, 0b01100, 0b11111, 0b00110, 0b01100, 0b10000, 0b00000 }    // 8 raio
};

// ------------------------------------------------------------------ TELA DE PONTOS
struct Quadro {
  uint8_t cel[2][16][8];
  char letra[2][16];         // letra que está inteira ali (0 = é só desenho)

  void limpa() {
    memset(this, 0, sizeof(*this));
  }

  void ponto(int x, int y, bool aceso = true) {
    if (x < 0 || y < 0 || x >= TELA_L || y >= TELA_A || x % 6 == 5 || y == 8) return;   // vão: não existe ponto
    uint8_t& linha = cel[y > 8][x / 6][y > 8 ? y - 9 : y];
    uint8_t bit = 0b10000 >> (x % 6);
    if (aceso) linha |= bit;
    else linha &= ~bit;
  }

  bool aceso(int x, int y) const {
    if (x < 0 || y < 0 || x >= TELA_L || y >= TELA_A || x % 6 == 5 || y == 8) return false;
    return cel[y > 8][x / 6][y > 8 ? y - 9 : y] & (0b10000 >> (x % 6));
  }

  void risco(float x0, float y0, float x1, float y1, bool liga = true) {
    int passos = max(fabsf(x1 - x0), fabsf(y1 - y0)) + 1;
    for (int i = 0; i <= passos; i++) ponto(lroundf(x0 + (x1 - x0) * i / passos), lroundf(y0 + (y1 - y0) * i / passos), liga);
  }

  void caixa(int x, int y, int l, int a, bool liga = true) {
    for (int j = y; j < y + a; j++)
      for (int i = x; i < x + l; i++) ponto(i, j, liga);
  }

  void roda(float cx, float cy, float r) {
    int passos = 8 + r * 5;
    for (int i = 0; i < passos; i++) ponto(lroundf(cx + cosf(i * 2 * PI / passos) * r), lroundf(cy + sinf(i * 2 * PI / passos) * r));
  }

  void poeLetra(int linha, int coluna, char c) {
    if (coluna < 0 || coluna > 15) return;
    letra[linha][coluna] = c >= ' ' ? c : 0;
    if (c >= 1 && c <= 8) memcpy(cel[linha][coluna], ICONES[c - 1], 8);
    else memcpy(cel[linha][coluna], FONTE[c >= ' ' && c < 127 ? c - ' ' : 0], 8);
  }

  void escreve(int linha, int coluna, const char* t) {
    for (; *t; t++) poeLetra(linha, coluna++, *t);
  }
};

// ------------------------------------------------------------------ O DISPLAY
class Lcd {
  uint8_t endereco = 0;
  // o que já está dentro do display
  uint8_t guardado[8][8];
  uint8_t naTela[2][16];
  // fila do que falta mandar: bit 8 ligado = é letra ou desenho, desligado = é ordem
  uint16_t fila[8 * 9 + 2 * 17];
  int filaTam = 0, filaPos = 0;

  uint8_t pacote[124];
  int pacoteTam = 0;
  int ultimoRs = -1;

  void fecharPacote() {
    if (!pacoteTam) return;
    Wire.beginTransmission(endereco);
    Wire.write(pacote, pacoteTam);
    Wire.endTransmission();
    pacoteTam = 0;
  }

  // cada valor vai em duas metades; o display lê quando o ENABLE desce
  void juntar(uint8_t valor, uint8_t rs) {
    const uint8_t LUZ = 0x08, ENABLE = 0x04;
    if (pacoteTam > 116) fecharPacote();
    if (rs != ultimoRs) pacote[pacoteTam++] = rs | LUZ;
    ultimoRs = rs;
    for (uint8_t metade : { (uint8_t)(valor & 0xF0), (uint8_t)(valor << 4) }) {
      pacote[pacoteTam++] = metade | rs | LUZ | ENABLE;
      pacote[pacoteTam++] = metade | rs | LUZ;
    }
  }

  void meiaOrdem(uint8_t metade) {
    uint8_t b[2] = { (uint8_t)(metade | 0x0C), (uint8_t)(metade | 0x08) };
    Wire.beginTransmission(endereco);
    Wire.write(b, 2);
    Wire.endTransmission();
  }

  static int diferenca(const uint8_t* a, const uint8_t* b) {
    int d = 0;
    for (int i = 0; i < 8; i++) d += __builtin_popcount(a[i] ^ b[i]);
    return d;
  }

public:
  bool comecar() {
    // 0x3C e 0x3D ficam de fora: é o OLED
    const uint8_t LUGARES[] = { 0x27, 0x3F, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x38, 0x39, 0x3A, 0x3B, 0x3E };
    Wire.setClock(100000);
    for (uint8_t e : LUGARES) {
      Wire.beginTransmission(e);
      if (Wire.endTransmission() == 0) { endereco = e; break; }
    }
    if (!endereco) return false;
    delay(50);
    for (int i = 0; i < 3; i++) { meiaOrdem(0x30); delay(5); }
    meiaOrdem(0x20);
    delay(1);
    for (uint8_t ordem : { 0x28, 0x0C, 0x06, 0x01 }) juntar(ordem, 0);
    fecharPacote();
    delay(3);
    memset(naTela, ' ', sizeof(naTela));
    memset(guardado, 0xFF, sizeof(guardado));
    return true;
  }

  uint8_t onde() { return endereco; }
  bool livre() { return filaPos >= filaTam; }

  // transforma o quadro em códigos e enfileira só o que mudou
  void mostrar(const Quadro& q) {
    struct Peca { uint8_t d[8]; char letra; uint8_t quantas; int8_t vira; uint8_t codigo; };
    static Peca pecas[32];
    uint8_t dono[2][16];     // peça usada em cada quadrinho; 255 = já resolvido
    uint8_t nova[2][16];
    static const uint8_t VAZIO[8] = { 0 }, CHEIO[8] = { 31, 31, 31, 31, 31, 31, 31, 31 };
    int n = 0;

    for (int l = 0; l < 2; l++) {
      for (int c = 0; c < 16; c++) {
        const uint8_t* d = q.cel[l][c];
        char letra = q.letra[l][c];
        dono[l][c] = 255;
        if (letra && !memcmp(d, FONTE[letra - ' '], 8)) { nova[l][c] = letra; continue; }
        if (!memcmp(d, VAZIO, 8)) { nova[l][c] = ' '; continue; }
        if (!memcmp(d, CHEIO, 8)) { nova[l][c] = 0xFF; continue; }
        int p = 0;
        while (p < n && (memcmp(pecas[p].d, d, 8) || pecas[p].letra != letra)) p++;
        if (p == n) {
          memcpy(pecas[n].d, d, 8);
          pecas[n].letra = letra;
          pecas[n].quantas = 0;
          pecas[n].vira = -1;
          n++;
        }
        pecas[p].quantas++;
        dono[l][c] = p;
      }
    }

    // passou de 8: troca a peça que menos faz falta pela coisa mais parecida
    int vivas = n;
    while (vivas > 8) {
      int melhorCusto = 99999, melhor = 0, para = -1;
      uint8_t codigo = ' ';
      for (int p = 0; p < n; p++) {
        if (pecas[p].vira != -1) continue;
        auto tenta = [&](int dif, int alvo, uint8_t cod) {
          int custo = dif * pecas[p].quantas;
          if (custo < melhorCusto) { melhorCusto = custo; melhor = p; para = alvo; codigo = cod; }
        };
        tenta(diferenca(pecas[p].d, VAZIO), 32, ' ');
        tenta(diferenca(pecas[p].d, CHEIO), 32, 0xFF);
        if (pecas[p].letra) tenta(diferenca(pecas[p].d, FONTE[pecas[p].letra - ' ']), 32, pecas[p].letra);
        for (int k = 0; k < n; k++)
          if (k != p && pecas[k].vira == -1) tenta(diferenca(pecas[p].d, pecas[k].d), k, 0);
      }
      pecas[melhor].vira = para;
      pecas[melhor].codigo = codigo;
      if (para < 32) pecas[para].quantas += pecas[melhor].quantas;
      vivas--;
    }

    // peça que já está no display fica onde está; as outras pegam os lugares livres
    bool ocupado[8] = { false };
    for (int volta = 0; volta < 2; volta++) {
      for (int p = 0; p < n; p++) {
        if (pecas[p].vira != -1) continue;
        for (int e = 0; e < 8; e++) {
          if (ocupado[e] || (volta == 0 && memcmp(guardado[e], pecas[p].d, 8))) continue;
          ocupado[e] = true;
          pecas[p].codigo = e;
          pecas[p].vira = 33;                      // resolvida
          break;
        }
      }
    }

    filaTam = filaPos = 0;
    for (int p = 0; p < n; p++) {
      if (pecas[p].vira != 33 || !memcmp(guardado[pecas[p].codigo], pecas[p].d, 8)) continue;
      fila[filaTam++] = 0x40 | (pecas[p].codigo << 3);
      for (int i = 0; i < 8; i++) fila[filaTam++] = 0x100 | pecas[p].d[i];
      memcpy(guardado[pecas[p].codigo], pecas[p].d, 8);
    }
    for (int l = 0; l < 2; l++) {
      for (int c = 0; c < 16; c++) {
        if (dono[l][c] == 255) continue;
        int p = dono[l][c];
        while (pecas[p].vira < 32) p = pecas[p].vira;
        nova[l][c] = pecas[p].codigo;
      }
      int primeira = 0, ultima = 15;               // só o trecho da linha que mudou
      while (primeira < 16 && nova[l][primeira] == naTela[l][primeira]) primeira++;
      if (primeira == 16) continue;
      while (nova[l][ultima] == naTela[l][ultima]) ultima--;
      fila[filaTam++] = (l ? 0xC0 : 0x80) + primeira;
      for (int c = primeira; c <= ultima; c++) fila[filaTam++] = 0x100 | nova[l][c];
      memcpy(naTela[l], nova[l], 16);
    }
  }

  // manda uma fatia de uns 8 ms; chame em toda volta do loop
  void cuidar() {
    if (livre() || !endereco) { filaPos = filaTam; return; }
    Wire.setClock(100000);                         // o chip do display é feito para 100 kHz
    for (int i = 0; i < 22 && filaPos < filaTam; i++, filaPos++) juntar(fila[filaPos] & 0xFF, fila[filaPos] >> 8);
    fecharPacote();
  }
};
