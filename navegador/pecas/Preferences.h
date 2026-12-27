#pragma once
#include <Arduino.h>
extern std::map<std::string,int> NVS;
struct Preferences { std::string n; bool so = false;
  bool begin(const char* a, bool ro) { n = a; so = ro; return true; } void end() {}
  uint16_t getUShort(const char* k, uint16_t d) { auto i = NVS.find(n + "/" + k); return i == NVS.end() ? d : i->second; }
  size_t putUShort(const char* k, uint16_t v) { if (so) abort(); if (strlen(k) > 15) abort(); NVS[n + "/" + k] = v; return 2; }
  void clear() { NVS.clear(); } };
