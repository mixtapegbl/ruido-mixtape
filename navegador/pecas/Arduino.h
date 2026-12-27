#pragma once
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdarg>
#include <cmath>
#include <algorithm>
#include <functional>
#include <map>
#include <string>
#include <vector>
#include <type_traits>
using std::min; using std::max; using std::isnan;
typedef uint8_t byte; typedef bool boolean;
#define ARDUINO 10800
#define HIGH 1
#define LOW 0
#define INPUT 0
#define OUTPUT 1
#define INPUT_PULLUP 2
#define INPUT_PULLDOWN 3
#define CHANGE 3
#define FALLING 2
#define RISING 1
#define SERIAL_8N1 0
#define HSPI 1
#define IRAM_ATTR
#define PROGMEM
#define F(x) (x)
#define PSTR(x) (x)
#define pgm_read_byte(a) (*(const uint8_t*)(a))
#define pgm_read_word(a) (*(const uint16_t*)(a))
#define pgm_read_dword(a) (*(const uint32_t*)(a))
#define pgm_read_pointer(a) (*(void* const*)(a))
#define constrain(a,l,h) ((a)<(l)?(l):((a)>(h)?(h):(a)))
class __FlashStringHelper;
// ---- relogio virtual e eventos desta placa
struct SimEvento { double t; uint64_t ordem; std::function<void()> f; };
struct Simu {
  double agora = 0, base = 0; uint64_t ordem = 0; bool dentro = false;
  std::vector<SimEvento> ev; int pinos[64]; std::map<int, void(*)()> isr; std::map<int,int> modo;
  std::string entrada; bool falaSerial = false; double perda = 0; std::string log;
  void marca(double t, std::function<void()> f) { ev.push_back({t, ordem++, f}); }
  void avanca(double ms) {
    double fim = agora + ms;
    if (dentro) { agora = fim; return; }
    for (;;) {
      int m = -1;
      for (int i = 0; i < (int)ev.size(); i++) if (ev[i].t <= fim && (m < 0 || ev[i].t < ev[m].t || (ev[i].t == ev[m].t && ev[i].ordem < ev[m].ordem))) m = i;
      if (m < 0) break;
      SimEvento e = ev[m]; ev.erase(ev.begin() + m);
      double guarda = agora; if (e.t > agora) agora = e.t; (void)guarda;
      dentro = true; e.f(); dentro = false;
      if (agora > fim) fim = agora;
    }
    agora = fim;
  }
};
extern Simu SIM;
static inline uint32_t sim_millis() { return (uint32_t)(int64_t)(SIM.agora + SIM.base); }
#define millis sim_millis
static inline void sim_delay(uint32_t m) { SIM.avanca(m); }
#define delay sim_delay
static inline void sim_us(uint32_t m) { SIM.avanca(m / 1000.0); }
#define delayMicroseconds sim_us
static inline void pinMode(int p, int m) { SIM.modo[p] = m; if (m == INPUT_PULLUP) SIM.pinos[p] = 1; }
extern double SIM_volt[64]; extern bool SIM_vazio[64];
static inline int digitalRead(int p) { if (SIM_vazio[p]) return SIM.modo[p] == INPUT_PULLUP; if (SIM_volt[p] >= 0) return SIM_volt[p] > 1.65; return SIM.pinos[p]; }
static inline void digitalWrite(int, int) {}
static inline int digitalPinToInterrupt(int p) { return p; }
inline std::map<int,int> SIM_modo;
static inline void attachInterrupt(int p, void (*f)(), int modo) { SIM.isr[p] = f; SIM_modo[p] = modo; }
static inline void noInterrupts() {}
static inline void interrupts() {}
static inline void tone(int, unsigned, unsigned long = 0) {}
static inline void rgbLedWrite(int, int, int, int) {}
extern uint64_t semente;
static inline uint32_t r32() { semente ^= semente << 13; semente ^= semente >> 7; semente ^= semente << 17; return semente >> 16; }
static inline long sim_random(long a) { return a <= 0 ? 0 : r32() % a; }
static inline long sim_random(long a, long b) { return a >= b ? a : a + r32() % (b - a); }
#define random sim_random
static inline int analogRead(int p) { SIM.avanca(0.06); if (SIM_vazio[p]) return r32() % 1200; double v = SIM_volt[p] < 0 ? (SIM.pinos[p] ? 3.3 : 0) : SIM_volt[p]; return std::max(0, std::min(4095, (int)(v / 3.1 * 4095) + (int)(r32() % 41) - 20)); }
static inline void* ps_malloc(size_t n) { return malloc(n); }
typedef int portMUX_TYPE;
#define portMUX_INITIALIZER_UNLOCKED 0
#define portENTER_CRITICAL(x) (void)(x)
#define portEXIT_CRITICAL(x) (void)(x)
#define PI 3.14159265358979f
#define radians(d) ((d)*0.017453292519943295)
class String { public: std::string s; String(const char* c = "") : s(c) {} const char* c_str() const { return s.c_str(); } unsigned length() const { return s.size(); } };
class Print { public:
  virtual size_t write(uint8_t) = 0;
  virtual size_t write(const uint8_t* b, size_t n) { for (size_t i = 0; i < n; i++) write(b[i]); return n; }
  size_t print(const char* t) { return write((const uint8_t*)t, strlen(t)); }
  size_t print(int v) { char b[16]; snprintf(b, 16, "%d", v); return print(b); }
  size_t println(const char* t = "") { return print(t) + print("\n"); }
  size_t printf(const char* f, ...) { char b[512]; va_list a; va_start(a, f); vsnprintf(b, 512, f, a); va_end(a); return print(b); }
  virtual ~Print() {}
};
struct PortaUsb : Print {
  size_t write(uint8_t c) override { SIM.log += (char)c; if (SIM.log.size() > 8000) SIM.log.erase(0, 4000); return 1; }
  void begin(int) {}
  int available() { return SIM.entrada.size(); }
  int read() { if (SIM.entrada.empty()) return -1; char c = SIM.entrada[0]; SIM.entrada.erase(0, 1); return c; }
};
extern PortaUsb Serial;
struct PortaFio : Print {   // o fio da CAIXA: esvazia a 92 bytes por ms
  double cheio = 0, ultimo = 0; uint64_t total = 0; int menor = 99999; std::string rx; double prox = 0; int som = 0;
  void drena() { double q = SIM.agora - ultimo; ultimo = SIM.agora; cheio = std::max(0.0, cheio - q * 92.16); }
  size_t write(uint8_t) override { drena(); cheio += 1; total++; if (cheio > 8192) { SIM.avanca((cheio - 8192) / 92.16); drena(); } return 1; }
  size_t write(const uint8_t* b, size_t n) override { drena(); cheio += n; total += n; if (cheio > 8192) { SIM.avanca((cheio - 8192) / 92.16); drena(); } return n; }
  int availableForWrite() { drena(); return 8192 - (int)cheio; }
  int available() { return rx.size(); }
  int read() { char c = rx[0]; rx.erase(0, 1); return (uint8_t)c; }
  void setRxBufferSize(int) {} void setTxBufferSize(int) {} void begin(int, int, int, int) {}
};
extern PortaFio Serial1;
struct EspClasse { uint32_t getPsramSize() { return 8388608; } uint32_t getFreeHeap() { return 200000; } };
extern EspClasse ESP;
