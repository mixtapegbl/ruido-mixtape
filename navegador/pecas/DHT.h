#pragma once
#define DHT11 11
inline float SIM_temp=24.3f, SIM_umid=61;
struct DHT { int pino; DHT(int p, int) : pino(p) {} void begin() {} float readTemperature() { SIM.avanca(25); return SIM_temp; } float readHumidity() { return SIM_umid; } };
