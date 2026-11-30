// ============================================================================
// RUÍDO — uma MIXTAPE de terror
// TESTE 9 · RELÓGIO RTC DS1302 (Placa V)
// Pinagem: VCC 3V3 · GND · CLK 41 · DAT 21 · RST 38
// (não usar o 37 para o CLK: na N16R8 os pinos 33 a 37 são da PSRAM;
//  e o 39 é o TX do fio com a CAIXA)
//
// Monitor Serial 115200, "Nova linha". Para acertar a hora, envie:
//   AAAA-MM-DD HH:MM:SS     exemplo: 2026-11-30 02:07:00
// ============================================================================

#define RTC_CLK   41
#define RTC_DAT   21
#define RTC_RST   38

struct DataHora {
  uint8_t seg;
  uint8_t min;
  uint8_t hora;
  uint8_t dia;
  uint8_t mes;
  uint8_t diaSemana; // 1=Dom .. 7=Sab
  uint16_t ano;
};

uint8_t decParaBcd(uint8_t val) {
  return ((val / 10) << 4) | (val % 10);
}

uint8_t bcdParaDec(uint8_t val) {
  return ((val >> 4) * 10) + (val & 0x0F);
}

void rtcEscreverByte(uint8_t dado) {
  pinMode(RTC_DAT, OUTPUT);
  for (int i = 0; i < 8; i++) {
    digitalWrite(RTC_DAT, (dado >> i) & 1);
    delayMicroseconds(2);
    digitalWrite(RTC_CLK, HIGH);
    delayMicroseconds(2);
    digitalWrite(RTC_CLK, LOW);
    delayMicroseconds(2);
  }
}

uint8_t rtcLerByte() {
  uint8_t dado = 0;
  pinMode(RTC_DAT, INPUT);
  for (int i = 0; i < 8; i++) {
    if (digitalRead(RTC_DAT)) dado |= (1 << i);
    digitalWrite(RTC_CLK, HIGH);
    delayMicroseconds(2);
    digitalWrite(RTC_CLK, LOW);
    delayMicroseconds(2);
  }
  return dado;
}

void rtcGravarRegistrador(uint8_t reg, uint8_t valor) {
  digitalWrite(RTC_RST, LOW);
  digitalWrite(RTC_CLK, LOW);
  delayMicroseconds(4);
  digitalWrite(RTC_RST, HIGH);
  delayMicroseconds(4);
  rtcEscreverByte(reg);
  rtcEscreverByte(valor);
  digitalWrite(RTC_RST, LOW);
}

uint8_t rtcLerRegistrador(uint8_t reg) {
  digitalWrite(RTC_RST, LOW);
  digitalWrite(RTC_CLK, LOW);
  delayMicroseconds(4);
  digitalWrite(RTC_RST, HIGH);
  delayMicroseconds(4);
  rtcEscreverByte(reg | 0x01);
  uint8_t val = rtcLerByte();
  digitalWrite(RTC_RST, LOW);
  return val;
}

void rtcIniciar() {
  pinMode(RTC_CLK, OUTPUT);
  pinMode(RTC_RST, OUTPUT);
  digitalWrite(RTC_CLK, LOW);
  digitalWrite(RTC_RST, LOW);

  rtcGravarRegistrador(0x8E, 0x00);          // tira a proteção contra escrita

  uint8_t seg = rtcLerRegistrador(0x81);
  if (seg & 0x80) {                          // relógio parado (bit CH): liga
    rtcGravarRegistrador(0x80, seg & 0x7F);
  }
}

void rtcDefinirDataHora(uint16_t ano, uint8_t mes, uint8_t dia, uint8_t hora, uint8_t min, uint8_t seg, uint8_t diaSemana = 2) {
  rtcGravarRegistrador(0x8E, 0x00);
  rtcGravarRegistrador(0x80, decParaBcd(seg) & 0x7F);
  rtcGravarRegistrador(0x82, decParaBcd(min));
  rtcGravarRegistrador(0x84, decParaBcd(hora) & 0x3F);
  rtcGravarRegistrador(0x86, decParaBcd(dia));
  rtcGravarRegistrador(0x88, decParaBcd(mes));
  rtcGravarRegistrador(0x8A, decParaBcd(diaSemana));
  rtcGravarRegistrador(0x8C, decParaBcd(ano % 100));
  rtcGravarRegistrador(0x8E, 0x80);          // protege de novo
}

DataHora rtcLerDataHora() {
  DataHora dt;
  uint8_t rawSeg = rtcLerRegistrador(0x81);
  dt.seg       = bcdParaDec(rawSeg & 0x7F);
  dt.min       = bcdParaDec(rtcLerRegistrador(0x83) & 0x7F);
  dt.hora      = bcdParaDec(rtcLerRegistrador(0x85) & 0x3F);
  dt.dia       = bcdParaDec(rtcLerRegistrador(0x87) & 0x3F);
  dt.mes       = bcdParaDec(rtcLerRegistrador(0x89) & 0x1F);
  dt.diaSemana = bcdParaDec(rtcLerRegistrador(0x8B) & 0x07);
  dt.ano       = 2000 + bcdParaDec(rtcLerRegistrador(0x8D));
  return dt;
}

void mostrarAjudaRTC() {
  Serial.println("\nComandos no Monitor Serial (115200):");
  Serial.println("  Para acertar a hora, envie no formato: AAAA-MM-DD HH:MM:SS");
  Serial.println("  Exemplo: 2026-11-30 02:07:00");
}

void setup() {
  Serial.begin(115200);
  delay(1500);

  Serial.println("\n========== TESTE DO RTC DS1302 · PLACA V ==========");
  rtcIniciar();

  DataHora agora = rtcLerDataHora();
  if (agora.ano < 2025 || agora.mes == 0 || agora.mes > 12) {
    Serial.println("RTC sem hora valida detectado. Gravando horario inicial...");
    rtcDefinirDataHora(2026, 11, 30, 2, 7, 0, 2);
  }

  mostrarAjudaRTC();
}

void loop() {
  if (Serial.available()) {
    String entrada = Serial.readStringUntil('\n');
    entrada.trim();
    int ano, mes, dia, hora, min, seg;
    if (sscanf(entrada.c_str(), "%d-%d-%d %d:%d:%d", &ano, &mes, &dia, &hora, &min, &seg) == 6) {
      rtcDefinirDataHora(ano, mes, dia, hora, min, seg);
      Serial.printf("OK! Novo horario gravado: %02d/%02d/%04d %02d:%02d:%02d\n",
                    dia, mes, ano, hora, min, seg);
    } else if (entrada.length() > 0) {
      Serial.println("Formato invalido. Use: AAAA-MM-DD HH:MM:SS");
    }
  }

  static uint32_t ultimoTick = 0;
  if (millis() - ultimoTick >= 1000) {
    ultimoTick = millis();
    DataHora dt = rtcLerDataHora();
    Serial.printf("RTC -> %02d/%02d/%04d  %02d:%02d:%02d\n",
                  dt.dia, dt.mes, dt.ano, dt.hora, dt.min, dt.seg);
  }
}
