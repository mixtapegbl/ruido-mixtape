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
