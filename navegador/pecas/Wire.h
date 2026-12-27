#pragma once
#include <Arduino.h>
// LCD 16x2 (HD44780) atras de um PCF8574, como o de verdade
struct ChipLcd {
  uint8_t ddram[128], cgram[64]; int ac = 0; bool noCg = false, quatro = false, meio = false, ligado = false; uint8_t alta = 0, ultimo = 0;
  double livreEm = 0; long ordens = 0, erroTempo = 0, erroRs = 0, erroAcesso = 0; bool luz = false;
  ChipLcd() { memset(ddram, ' ', 128); for (auto& c : cgram) c = r0(); }
  static uint8_t r0() { static uint8_t x = 7; x = x * 33 + 11; return x & 31; }
  void byte(uint8_t b) {
    bool en = b & 4, antes = ultimo & 4;
    if (en && !antes && ((b ^ ultimo) & 1)) erroRs++;          // o RS tem que estar parado antes do ENABLE subir
    if (en && antes && ((b ^ ultimo) & 0xF1)) erroAcesso++;
    if (!en && antes) pega(ultimo);
    luz = b & 8; ultimo = b;
  }
  void pega(uint8_t b) {
    uint8_t n = b & 0xF0; bool rs = b & 1;
    if (!quatro) { executa(n, rs); return; }
    if (!meio) { alta = n; meio = true; return; }
    meio = false; executa(alta | n >> 4, rs);
  }
  void executa(uint8_t v, bool rs) {
    ordens++; double leva = 0.037;
    if (SIM.agora < livreEm) erroTempo++;
    if (rs) { if (noCg) { cgram[ac & 63] = v & 31; ac = (ac + 1) & 63; } else { ddram[ac & 127] = v; ac = ac == 0x27 ? 0x40 : ac == 0x67 ? 0 : ac + 1; } }
    else if (v & 0x80) { ac = v & 127; noCg = false; }
    else if (v & 0x40) { ac = v & 63; noCg = true; }
    else if (v & 0x20) { quatro = !(v & 0x10); meio = false; }
    else if (v & 0x10) {}
    else if (v & 0x08) ligado = v & 4;
    else if (v & 0x04) {}
    else if (v & 0x02) { ac = 0; leva = 1.52; }
    else if (v & 0x01) { memset(ddram, ' ', 128); ac = 0; noCg = false; leva = 1.52; }
    livreEm = SIM.agora + leva;
  }
};
struct TwoWire { ChipLcd chip; int para = 0, n = 0; uint8_t buf[256]; double khz = 100; long bytes = 0; int maior = 0;
  void begin(int, int) {} void setClock(int h) { khz = h / 1000.0; }
  void beginTransmission(int e) { para = e; n = 0; }
  size_t write(uint8_t b) { if (n >= 128) abort(); buf[n++] = b; return 1; }
  size_t write(const uint8_t* b, size_t q) { for (size_t i = 0; i < q; i++) write(b[i]); return q; }
  int endTransmission() {
    double um = 9 / khz; SIM.avanca(um + 0.02); if (para != 0x27 && para != 0x3C) return 2;
    maior = std::max(maior, n);
    for (int i = 0; i < n; i++) { SIM.avanca(um); if (para == 0x27) chip.byte(buf[i]); } bytes += n; return 0; }
};
extern TwoWire Wire;
