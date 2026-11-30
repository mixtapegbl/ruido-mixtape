// ============================================================================
// RUÍDO — uma MIXTAPE de terror
// TESTE 7 · CAIXA (DevKit V1) falando com o AMP (Placa V) por FIO (UART)
// Responde "PONG n" a cada "PING n" e confirma os comandos de som com "OK ...".
// Ainda não toca som: só prova que o fio e o protocolo funcionam.
// Grave junto com o placa_s3_V/teste/t7_link_caixa no AMP.
//
// LIGAÇÃO (o TX de uma vai no RX da outra):
//   CAIXA GPIO 16 (RX2) <--- AMP GPIO 39 (TX)
//   CAIXA GPIO 17 (TX2) ---> AMP GPIO 40 (RX)
//   CAIXA GND ------------- AMP GND           (obrigatório)
//
// LED RGB da CAIXA (design.md, seção 13): pisca verde no PING, azul num comando,
// vermelho num comando desconhecido. Sem o LED ligado, o teste funciona igual.
//
// Monitor Serial da CAIXA (115200): o que você digitar vai para o AMP como "MSG ...".
//
// Arduino IDE: placa "ESP32 Dev Module" · Monitor Serial 115200
// ============================================================================

#define UART_RX    16     // RX2: vem do TX (39) do AMP
#define UART_TX    17     // TX2: vai no RX (40) do AMP
#define UART_BAUD  115200
#define LED_R      25   // LED RGB de ÂNODO comum: o comum vai no 3V3
#define LED_G      33
#define LED_B      32

uint32_t pings = 0, comandos = 0, desconhecidos = 0;
uint32_t ultimoContato = 0;
uint32_t ledApagarEm = 0;

void led(bool r, bool g, bool b, uint16_t ms = 60) {
  digitalWrite(LED_R, !r); digitalWrite(LED_G, !g); digitalWrite(LED_B, !b);   // ânodo comum: LOW acende
  ledApagarEm = ms ? millis() + ms : 0;
}

bool lerLinha(Stream &s, char *buf, size_t tam, size_t &pos) {
  while (s.available()) {
    char c = s.read();
    if (c == '\r') continue;
    if (c == '\n') { buf[pos] = 0; pos = 0; return true; }
    if (pos < tam - 1) buf[pos++] = c;
  }
  return false;
}

// comandos do protocolo (design.md): S<n> efeito · M<n> música · X para · V<n> volume
bool comandoValido(const char *m) {
  int n;
  if (m[0] == 'X' && m[1] == 0) return true;
  if ((m[0] == 'S' || m[0] == 'M') && sscanf(m + 1, "%d", &n) == 1 && n >= 0) return true;
  if (m[0] == 'V' && sscanf(m + 1, "%d", &n) == 1 && n >= 0 && n <= 10) return true;
  return false;
}

void tratarDoAmp(const char *msg) {
  ultimoContato = millis();
  unsigned long n;
  if (sscanf(msg, "PING %lu", &n) == 1) {
    Serial2.printf("PONG %lu\n", n);
    pings++;
    led(0, 1, 0);
    return;
  }
  if (comandoValido(msg)) {
    comandos++;
    Serial2.printf("OK %s\n", msg);
    Serial.printf("<- AMP: %s  (comando %lu)\n", msg, (unsigned long)comandos);
    led(0, 0, 1, 150);
  } else {
    desconhecidos++;
    Serial2.printf("ERRO %s\n", msg);
    Serial.printf("<- AMP: %s  (desconhecido)\n", msg);
    led(1, 0, 0, 300);
  }
}

void setup() {
  Serial.begin(115200);
  delay(500);
  pinMode(LED_R, OUTPUT); pinMode(LED_G, OUTPUT); pinMode(LED_B, OUTPUT);
  led(0, 0, 0, 0);

  Serial2.begin(UART_BAUD, SERIAL_8N1, UART_RX, UART_TX);
  Serial.println("\n===== TESTE 7 · CAIXA <-> AMP POR FIO =====");
  Serial.printf("UART2: RX2 %d <- TX 39 do AMP | TX2 %d -> RX 40 do AMP | %d baud\n",
                UART_RX, UART_TX, UART_BAUD);
  Serial.println("Esperando PING do AMP... (digite algo para mandar ao AMP)");
}

void loop() {
  uint32_t agora = millis();

  static char bufAmp[64]; static size_t posAmp = 0;
  while (lerLinha(Serial2, bufAmp, sizeof(bufAmp), posAmp)) {
    if (bufAmp[0]) tratarDoAmp(bufAmp);
  }

  static char bufUsb[64]; static size_t posUsb = 0;
  while (lerLinha(Serial, bufUsb, sizeof(bufUsb), posUsb)) {
    if (!bufUsb[0]) continue;
    Serial2.printf("MSG %s\n", bufUsb);
    Serial.printf("-> AMP: MSG %s\n", bufUsb);
  }

  if (ledApagarEm && (int32_t)(agora - ledApagarEm) >= 0) led(0, 0, 0, 0);

  static bool conectadoAntes = false;
  bool conectado = ultimoContato && (agora - ultimoContato < 3000);
  if (conectado != conectadoAntes) {
    conectadoAntes = conectado;
    Serial.println(conectado ? "== AMP CONECTADO ==" : "== AMP SEM SINAL ==");
  }

  static uint32_t ultimoResumo = 0;
  if (agora - ultimoResumo >= 10000) {
    ultimoResumo = agora;
    Serial.printf("Resumo: %lu PING respondidos · %lu comandos · %lu desconhecidos\n",
                  (unsigned long)pings, (unsigned long)comandos, (unsigned long)desconhecidos);
  }
}
