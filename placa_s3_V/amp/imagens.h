// ============================================================================
// RUÍDO · AMP — imagens do cartão e desenho da cena da luta
// .spr = "RSPR", largura, altura (2 bytes cada) e os pixels RGB565.
// Quem gera os arquivos: ferramentas/sprites
// ============================================================================
#pragma once

#define TRANSPARENTE 0xF81F
#define CENA_Y 24            // a cena ocupa 240 x 176, a partir desta linha da tela 2.0"
#define CENA_L 240
#define CENA_A 176

struct Imagem {
  uint16_t* pixels = nullptr;
  uint16_t w = 0, h = 0;
};
Imagem fundo, monstro;

void soltarImagem(Imagem& img) {
  if (img.pixels) free(img.pixels);
  img.pixels = nullptr;
  img.w = 0;
  img.h = 0;
}

// por que a última imagem não veio: o jogo escreve isto na tela
char motivoDaImagem[44] = "";

bool lerImagem(const char* caminho, Imagem& img) {
  File f = SD.open(caminho, FILE_READ);
  if (!f) {
    snprintf(motivoDaImagem, sizeof(motivoDaImagem), "falta %s", caminho);
    return false;
  }
  uint8_t cab[8] = {0};
  f.read(cab, 8);
  uint16_t w = cab[4] | (cab[5] << 8), h = cab[6] | (cab[7] << 8);
  uint32_t bytes = (uint32_t)w * h * 2;
  if (memcmp(cab, "RSPR", 4) != 0 || w == 0 || w > 240 || h == 0 || h > 320 || f.size() != bytes + 8) {
    f.close();
    snprintf(motivoDaImagem, sizeof(motivoDaImagem), "estragado %s", caminho);
    return false;
  }
  uint16_t* novo = (uint16_t*)ps_malloc(bytes);
  if (!novo) {
    f.close();
    strlcpy(motivoDaImagem, "sem memoria PSRAM", sizeof(motivoDaImagem));
    return false;
  }
  bool ok = f.read((uint8_t*)novo, bytes) == bytes;
  f.close();
  if (!ok) {
    free(novo);
    strlcpy(motivoDaImagem, "o cartao parou de ler", sizeof(motivoDaImagem));
    return false;
  }
  soltarImagem(img);
  img.pixels = novo;
  img.w = w;
  img.h = h;
  return true;
}

// luz: 0 (preto) a 32 (normal)
uint16_t escurecer(uint16_t c, uint8_t luz) {
  if (luz >= 32) return c;
  uint32_t r = ((c >> 11) * luz) >> 5, g = (((c >> 5) & 63) * luz) >> 5, b = ((c & 31) * luz) >> 5;
  return (r << 11) | (g << 5) | b;
}

uint32_t sorteio = 2463534242UL;
uint32_t sortear() {
  sorteio ^= sorteio << 13;
  sorteio ^= sorteio >> 17;
  sorteio ^= sorteio << 5;
  return sorteio;
}

struct Pose {
  uint8_t luz = 32;       // 0 a 32
  uint8_t branco = 0;     // 1 = silhueta branca (acabou de apanhar)
  uint8_t tremor = 0;     // quantos pixels ele treme
  uint8_t sumico = 0;     // 0 a 255: o quanto já virou estática
  float zoom = 1.0f;      // maior que 1 = avançou para cima de você
};

// "tela" é a memória do quadro (240 de largura) já na primeira linha da cena
void desenharCena(uint16_t* tela, uint32_t ms, const Pose& p) {
  for (int i = 0; i < CENA_L * CENA_A; i++) {
    uint16_t c = fundo.pixels ? escurecer(fundo.pixels[i], p.luz) : 0x0841;
    tela[i] = __builtin_bswap16(c);
  }
  if (!monstro.pixels || p.sumico == 255) return;

  // respiração: cresce e encolhe um pouco, com o pé parado no chão
  float escala = p.zoom * (1.0f + 0.018f * sinf(ms * 0.0026f));
  int altura = monstro.h * escala;
  int largura = monstro.w * p.zoom;
  int topo = CENA_A - altura + (int)((p.zoom - 1.0f) * 70);
  int tremor = p.tremor ? (int)(sortear() % (p.tremor * 2 + 1)) - p.tremor : 0;
  int esquerda = (CENA_L - largura) / 2 + tremor;
  uint32_t passoX = ((uint32_t)monstro.w << 16) / largura;

  for (int y = 0; y < altura; y++) {
    int linhaTela = topo + y;
    if (linhaTela < 0 || linhaTela >= CENA_A) continue;
    const uint16_t* linha = monstro.pixels + (y * monstro.h / altura) * monstro.w;
    // a cabeça balança mais que o pé
    int balanco = (int)lroundf(sinf(ms * 0.0017f + y * 0.022f) * 2.6f * (altura - y) / altura);
    if (p.sumico) balanco += (int)(sortear() % (1 + p.sumico / 6)) - p.sumico / 12;
    uint16_t* destino = tela + linhaTela * CENA_L;
    uint32_t fx = 0;
    for (int x = 0; x < largura; x++, fx += passoX) {
      uint16_t c = linha[fx >> 16];
      if (c == TRANSPARENTE) continue;
      int px = esquerda + balanco + x;
      if (px < 0 || px >= CENA_L) continue;
      if (p.sumico) {
        uint32_t s = sortear();
        if ((s & 255) < p.sumico) continue;
        if (((s >> 8) & 255) < p.sumico) c = (s >> 16) & 1 ? 0xBDF7 : 0x0000;
      }
      if (p.branco) c = 0xFFFF;
      destino[px] = __builtin_bswap16(escurecer(c, p.luz));
    }
  }
}

// O RUÍDO: imita por código o mau contato do fio da tela. A partir de uma linha,
// os bits das cores escorregam, e o vermelho vira verde, o verde vira rosa...
// Com o mesmo "padrao" o defeito fica igual; ele muda no máximo 6 vezes por segundo.
void ruidoDoFio(uint16_t* tela, uint8_t forca, uint32_t padrao, int altura = CENA_A) {
  uint32_t s = (padrao + 1) * 2654435761UL;
  s ^= s >> 15;
  int linha = (s & 1023) * (altura * (255 - forca) / 255) / 1024;
  while (linha < altura) {
    s = s * 1664525UL + 1013904223UL;
    int bits = 1 + (s >> 9) % 15;
    int fim = linha + 14 + (s >> 17) % 80;
    if (fim > altura) fim = altura;
    uint16_t* p = tela + linha * CENA_L;
    int quantos = (fim - linha) * CENA_L;
    uint32_t atual = __builtin_bswap16(p[0]);
    for (int i = 0; i < quantos; i++) {
      uint32_t proximo = (i + 1 < quantos) ? __builtin_bswap16(p[i + 1]) : 0;
      p[i] = __builtin_bswap16((uint16_t)(((atual << 16) | proximo) >> (16 - bits)));
      atual = proximo;
    }
    linha = fim;
    if (((s >> 5) & 255) > forca) linha += (s >> 21) % 50;   // um pedaço escapa inteiro
  }
}

// ------------------------------------------------------------------ O TEMPO DO SEU QUARTO NA CENA
// chuva no molhado, geada nas bordas no frio, brasa subindo no calor, poeira no seco
static inline void pontoNaCena(uint16_t* tela, int x, int y, uint16_t cor) {
  if (x >= 0 && x < CENA_L && y >= 0 && y < CENA_A) tela[y * CENA_L + x] = __builtin_bswap16(cor);
}
static inline uint32_t misturar(uint32_t k) {
  k = (k + 1) * 2654435761UL;
  return k ^ (k >> 15);
}

void tempoNaCena(uint16_t* tela, uint32_t ms, bool molhado, bool frio, bool calor, bool seco) {
  if (molhado) {
    for (int k = 0; k < 42; k++) {
      uint32_t s = misturar(k);
      int y = ((s >> 8) % CENA_A + ms * (30 + s % 20) / 100) % (CENA_A + 12) - 6;
      int x = (s >> 17) % CENA_L - y / 7;
      for (int c = 0; c < 6; c++) pontoNaCena(tela, x - c / 3, y + c, c < 2 ? 0x3A2B : 0x7D9C);
    }
  }
  if (frio) {
    for (int x = 0; x < CENA_L; x++) {                        // cristais nas bordas de cima e de baixo
      int h = 3 + misturar(x / 3) % 9;
      for (int y = 0; y < h; y++) {
        if (misturar(x * 7 + y) % 3 == 0) continue;
        pontoNaCena(tela, x, y, y < h / 2 ? 0xCF3F : 0x7DBC);
        pontoNaCena(tela, CENA_L - 1 - x, CENA_A - 1 - y, y < h / 2 ? 0xCF3F : 0x7DBC);
      }
    }
  }
  if (calor) {
    for (int k = 0; k < 22; k++) {
      uint32_t s = misturar(k + 90);
      int y = CENA_A - (int)(((s >> 6) % CENA_A + ms * (12 + s % 12) / 200) % CENA_A);
      int x = (s >> 16) % CENA_L + (int)(4 * sinf(ms * 0.002f + k));
      uint16_t cor = y > 90 ? 0xFD60 : y > 40 ? 0xDA00 : 0x7900;
      pontoNaCena(tela, x, y, cor);
      pontoNaCena(tela, x + 1, y, cor);
      pontoNaCena(tela, x, y + 1, 0x7900);
    }
  }
  if (seco) {
    for (int k = 0; k < 40; k++) {
      uint32_t s = misturar(k + 300);
      int x = ((s >> 5) % CENA_L + ms * (8 + s % 14) / 150) % CENA_L;
      pontoNaCena(tela, x, (s >> 14) % CENA_A + (int)(3 * sinf(ms * 0.0013f + k)), k % 3 ? 0x6A86 : 0xA48E);
    }
  }
}

// ------------------------------------------------------------------ O QUARTO ESCURO NA CENA
// Só o meio fica iluminado, como uma lanterna fraca, e a fita ondula. O pedaço que
// escorrega muda menos de 3 vezes por segundo, por causa de quem tem epilepsia.
void escuroNaCena(uint16_t* tela, uint32_t ms) {
  static uint8_t* lanterna = nullptr;
  if (!lanterna) {
    lanterna = (uint8_t*)ps_malloc(CENA_L * CENA_A);
    if (!lanterna) return;
    for (int y = 0; y < CENA_A; y++)
      for (int x = 0; x < CENA_L; x++) {
        float d = hypotf((x - 120) / 1.2f, y - 92);
        lanterna[y * CENA_L + x] = d < 46 ? 30 : d > 118 ? 5 : 30 - (int)((d - 46) * 25 / 72);
      }
  }
  uint32_t s = misturar(ms / 380);
  int rasgo = (s >> 6) % CENA_A, alto = 5 + (s >> 14) % 16, empurra = 4 + (s >> 20) % 7;
  int chama = (int)lroundf(1.6f * sinf(ms * 0.0027f) + sinf(ms * 0.0061f));
  uint16_t linha[CENA_L];
  for (int y = 0; y < CENA_A; y++) {
    uint16_t* l = tela + y * CENA_L;
    int des = (int)lroundf(1.9f * sinf(y * 0.052f + ms * 0.0017f));
    if (y >= rasgo && y < rasgo + alto) des += empurra;
    memcpy(linha, l, sizeof(linha));
    const uint8_t* luz = lanterna + y * CENA_L;
    for (int x = 0; x < CENA_L; x++) {
      int o = constrain(x + des, 0, CENA_L - 1);
      l[x] = __builtin_bswap16(escurecer(__builtin_bswap16(linha[o]), constrain(luz[x] + chama, 3, 32)));
    }
  }
}
