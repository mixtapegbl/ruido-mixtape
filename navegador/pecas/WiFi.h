#pragma once
#include <Arduino.h>
#define WIFI_STA 1
struct WifiFalso { void mode(int) {} void disconnect() {} void setSleep(bool) {} };
extern WifiFalso WiFi;
