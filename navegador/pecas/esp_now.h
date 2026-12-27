#pragma once
#include <Arduino.h>
#define ESP_OK 0
#define ESP_IDF_VERSION_VAL(a,b,c) ((a)*10000+(b)*100+(c))
#define ESP_IDF_VERSION 50501
typedef int esp_now_send_status_t; typedef int esp_err_t;
#define ESP_NOW_SEND_SUCCESS 0
struct rxctrl { int rssi; };
struct esp_now_recv_info_t { uint8_t* src_addr; uint8_t* des_addr; rxctrl* rx_ctrl; };
struct esp_now_send_info_t { int x; };
struct esp_now_peer_info_t { uint8_t peer_addr[6]; int channel; bool encrypt; };
extern void (*SIM_env)(const esp_now_send_info_t*, int);
extern void (*SIM_rec)(const esp_now_recv_info_t*, const uint8_t*, int);
extern void (*SIM_saida)(double t, const uint8_t* d, int n);
static inline int esp_now_init() { return 0; }
static inline int esp_now_register_send_cb(void (*f)(const esp_now_send_info_t*, int)) { SIM_env = f; return 0; }
static inline int esp_now_register_recv_cb(void (*f)(const esp_now_recv_info_t*, const uint8_t*, int)) { SIM_rec = f; return 0; }
static inline int esp_now_add_peer(void*) { return 0; }
static inline int esp_now_send(const uint8_t*, const uint8_t* d, int n) {
  bool perdeu = (r32() % 1000) < SIM.perda * 1000;
  double lat = 1.0 + (r32() % 30) / 10.0;
  if (!perdeu && SIM_saida) SIM_saida(SIM.agora + lat, d, n);
  SIM.marca(SIM.agora + lat + 0.3, [perdeu] { if (SIM_env) SIM_env(nullptr, perdeu ? 1 : 0); });
  SIM.avanca(0.15);
  return 0;
}
