// ============================================================================
// RUÍDO — uma MIXTAPE de terror
// TESTE DE COMUNICAÇÃO UART · LADO 1: AMP (ESP32-S3)
// Ligações: TX (GPIO 39) -> CAIXA 16 | RX (GPIO 40) <- CAIXA 17 | GND <-> GND
// ============================================================================

#define UART_TX    39
#define UART_RX    40
#define UART_BAUD  921600  // mesma velocidade do teste 8

uint32_t contador = 0;

void setup() {
  Serial.begin(115200);
  delay(1200);

  // Inicia Serial1 nos pinos 40 (RX) e 39 (TX)
  Serial1.begin(UART_BAUD, SERIAL_8N1, UART_RX, UART_TX);

  Serial.println("\n===== TESTE UART · AMP (ESP32-S3) =====");
  Serial.println("Enviando PING a cada 1 segundo e aguardando PONG da CAIXA...");
}

void loop() {
  // 1. Envia um pacote de teste para a CAIXA a cada 1 segundo
  static uint32_t ultimoEnvio = 0;
  if (millis() - ultimoEnvio >= 1000) {
    ultimoEnvio = millis();
    contador++;
    Serial1.printf("PING_AMP_%lu\n", (unsigned long)contador);
    Serial.printf("[AMP -> CAIXA] Enviado: PING_AMP_%lu\n", (unsigned long)contador);
  }

  // 2. Lê qualquer resposta que voltar da CAIXA pelo fio (GPIO 40)
  if (Serial1.available()) {
    String resposta = Serial1.readStringUntil('\n');
    resposta.trim();
    if (resposta.length() > 0) {
      Serial.printf("[CAIXA -> AMP] Recebido OK: %s\n", resposta.c_str());
    }
  }
}
