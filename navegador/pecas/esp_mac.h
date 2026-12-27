#pragma once
#define ESP_MAC_WIFI_STA 0
static inline void esp_read_mac(uint8_t* m, int) { memset(m, 1, 6); }
