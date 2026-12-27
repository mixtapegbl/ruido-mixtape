#pragma once
#include <Adafruit_GFX.h>
#include <Wire.h>
#define SSD1306_BLACK 0
#define SSD1306_WHITE 1
#define SSD1306_INVERSE 2
#define SSD1306_SWITCHCAPVCC 2
struct Adafruit_SSD1306 : Adafruit_GFX { uint8_t b[64][128], vis[64][128]; int quadros = 0;
  Adafruit_SSD1306(int, int, TwoWire*, int) : Adafruit_GFX(128, 64) { memset(b, 0, sizeof b); memset(vis, 0, sizeof vis); }
  bool begin(int, int) { return true; } void clearDisplay() { memset(b, 0, sizeof b); } void display() { SIM.avanca(24); Wire.setClock(100000); memcpy(vis, b, sizeof b); quadros++; }
  void drawPixel(int16_t x, int16_t y, uint16_t c) override { if (x < 0 || y < 0 || x > 127 || y > 63) return; b[y][x] = c == 2 ? !b[y][x] : c; } };
