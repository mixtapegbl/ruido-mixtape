#pragma once
#include <Arduino.h>
struct LiquidCrystal_I2C : Print { char t[2][17]; int x = 0, y = 0;
  LiquidCrystal_I2C(int, int, int) { limpa(); } void limpa() { memset(t, ' ', sizeof t); t[0][16] = t[1][16] = 0; }
  void init() {} void backlight() {} void clear() { limpa(); x = y = 0; } void setCursor(int a, int b) { x = a; y = b; }
  size_t write(uint8_t c) override { SIM.avanca(0.45); if (x < 16 && c >= 32) t[y][x++] = c; return 1; } };
