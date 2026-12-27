#pragma once
#include <Arduino.h>
// O cartao de memoria mora na pagina: aqui so se pede "abre" e "le".
#define FILE_READ "r"
extern "C" {
  __attribute__((import_module("js"), import_name("sd_abre"))) int js_sd_abre(const char* nome, int n);
  __attribute__((import_module("js"), import_name("sd_tam"))) int js_sd_tam(int id);
  __attribute__((import_module("js"), import_name("sd_le"))) void js_sd_le(int id, int pos, uint8_t* para, int n);
}
extern bool SIM_cartao;
struct File {
  int id = -1; uint32_t pos = 0, tam = 0;
  explicit operator bool() const { return id >= 0; }
  size_t read(uint8_t* b, size_t n) {
    if (id < 0) return 0;
    if (n > tam - pos) n = tam - pos;
    SIM.avanca(n / 1800.0);
    js_sd_le(id, pos, b, n); pos += n; return n;
  }
  int read() { uint8_t c; return read(&c, 1) == 1 ? c : -1; }
  size_t readBytes(char* b, size_t n) { return read((uint8_t*)b, n); }
  int available() { return tam - pos; }
  bool seek(uint32_t p) { if (p > tam) return false; pos = p; return true; }
  uint32_t position() { return pos; }
  uint32_t size() { return tam; }
  void close() { id = -1; pos = tam = 0; }
};
struct Cartao {
  bool begin(int, SPIClass&, uint32_t) { SIM.avanca(30); return true; }
  void end() {}
  bool exists(const char* c) { return js_sd_abre(c, strlen(c)) >= 0; }
  File open(const char* c, const char* = "r") { File a; SIM.avanca(3); a.id = js_sd_abre(c, strlen(c)); if (a.id >= 0) a.tam = js_sd_tam(a.id); return a; }
};
extern Cartao SD;
