// ============================================================================
// RUÍDO — uma MIXTAPE de terror
// TESTE DE COMUNICAÇÃO UART · LADO 2: CAIXA (ESP32 DevKit V1)
// Ligações: RX2 (GPIO 16) <- AMP 39 | TX2 (GPIO 17) -> AMP 40 | GND <-> GND
// LED RGB (Ânodo Comum 3.3V): R=25, G=33, B=32
// ============================================================================

#define UART_RX    16
#define UART_TX    17
#define UART_BAUD  921600  // mesma velocidade do teste 8

#define LED_R      25
#define LED_G      33
#define LED_B      32

// Lógica invertida para LED RGB com comum no 3.3V
void led(bool r, bool g, bool b) {
  digitalWrite(LED_R, !r);
  digitalWrite(LED_G, !g);
  digitalWrite(LED_B, !b);
}

void setup() {
  Serial.begin(115200);
  delay(800);

  pinMode(LED_R, OUTPUT);
  pinMode(LED_G, OUTPUT);
  pinMode(LED_B, OUTPUT);
  led(0, 0, 1); // Azul: aguardando sinal do AMP

  // Inicia Serial2 nos pinos 16 (RX2) e 17 (TX2)
  Serial2.begin(UART_BAUD, SERIAL_8N1, UART_RX, UART_TX);

  Serial.println("\n===== TESTE UART · CAIXA (DEVKIT V1) =====");
  Serial.println("Aguardando mensagens do AMP nos pinos 16/17...");
}

void loop() {
  static uint32_t ultimoSinal = 0;

  // Se receber mensagem do AMP no RX2 (GPIO 16)
  if (Serial2.available()) {
    String msg = Serial2.readStringUntil('\n');
    msg.trim();
    if (msg.length() > 0) {
      ultimoSinal = millis();
      led(0, 1, 0); // Verde: comunicação bidirecional ativa!

      Serial.printf("[AMP -> CAIXA] Recebido: %s\n", msg.c_str());

      // Responde de volta pelo TX2 (GPIO 17)
      Serial2.printf("PONG_CAIXA_OK (%s)\n", msg.c_str());
    }
  }

  // Se ficar mais de 2,5 segundos sem receber nada, acende vermelho (falha/fio solto)
  if (ultimoSinal > 0 && (millis() - ultimoSinal > 2500)) {
    led(1, 0, 0);
  }
}
