// ============================================================================
// RUÍDO — uma MIXTAPE de terror
// EXPLORADOR DE ARQUIVOS DO CARTÃO SD (Somente Leitura - Placa V)
// Pinagem: SCK 15 · MOSI 16 · MISO 13 · CS 14 · VCC 5V/3V3 · GND
// ============================================================================

#include <SPI.h>
#include <SD.h>

SPIClass spiSD(HSPI);

#define SD_SCK     15
#define SD_MOSI    16
#define SD_MISO    13
#define SD_CS      14

#define T20_CS     10
#define T09_CS      6
#define LED_PLACA  48

const uint32_t VELOCIDADES[] = { 20000000, 10000000, 4000000, 1000000 };

void led(uint8_t r, uint8_t g, uint8_t b) {
  rgbLedWrite(LED_PLACA, r, g, b);
}

bool montarSD() {
  for (uint32_t freq : VELOCIDADES) {
    Serial.printf("Tentando %lu MHz... ", (unsigned long)(freq / 1000000));
    if (SD.begin(SD_CS, spiSD, freq)) {
      Serial.println("OK!");
      return true;
    }
    Serial.println("falhou");
    SD.end();
    delay(100);
  }
  return false;
}

// Lista todas as pastas e subpastas do cartão
void listarTudo(File dir, String caminhoAtual, int nivel) {
  File entry = dir.openNextFile();
  while (entry) {
    for (int i = 0; i < nivel; i++) Serial.print("  ");
    String nome = String(entry.name());
    String caminhoCompleto = caminhoAtual + (caminhoAtual == "/" ? "" : "/") + nome;

    if (entry.isDirectory()) {
      Serial.printf("[PASTA] %s/\n", caminhoCompleto.c_str());
      listarTudo(entry, caminhoCompleto, nivel + 1);
    } else {
      Serial.printf(" - %s  (%u bytes)\n", caminhoCompleto.c_str(), (unsigned)entry.size());
    }
    entry.close();
    entry = dir.openNextFile();
  }
}

// Lê e exibe o conteúdo de um arquivo (texto ou cabeçalho hexadecimal se for binário)
void lerArquivo(String caminho) {
  if (!caminho.startsWith("/")) caminho = "/" + caminho;

  if (!SD.exists(caminho)) {
    Serial.printf("ERRO: Arquivo '%s' nao encontrado.\n", caminho.c_str());
    return;
  }

  File f = SD.open(caminho, FILE_READ);
  if (!f) {
    Serial.println("ERRO: Nao foi possivel abrir o arquivo.");
    return;
  }

  if (f.isDirectory()) {
    Serial.printf("\nListando pasta %s:\n", caminho.c_str());
    listarTudo(f, caminho, 1);
    f.close();
    return;
  }

  Serial.printf("\n========== CONTEUDO: %s (%u bytes) ==========\n", caminho.c_str(), (unsigned)f.size());

  // Lê os primeiros 128 bytes de uma vez: servem para decidir se é texto
  // e, se for binário, para o HEX
  uint8_t amostra[128];
  size_t lidos = f.read(amostra, sizeof(amostra));
  bool pareceBinario = false;
  for (size_t i = 0; i < lidos && i < 64; i++) {
    if (amostra[i] == 0) {
      pareceBinario = true;
      break;
    }
  }
  f.seek(0);

  if (!pareceBinario) {
    // Imprime como texto completo (limite de segurança de 8 KB no Serial)
    size_t maxBytes = min((size_t)8192, (size_t)f.size());
    size_t cont = 0;
    while (f.available() && cont < maxBytes) {
      Serial.write(f.read());
      cont++;
    }
    if (f.size() > maxBytes) Serial.println("\n... [Arquivo grande, exibidos os primeiros 8 KB] ...");
  } else {
    // Imprime os primeiros 128 bytes em Hexadecimal (útil para .wav, .bin, sprites)
    Serial.println("[Arquivo Binario - Primeiros 128 bytes em HEX]:");
    for (size_t i = 0; i < lidos; i++) {
      if (i % 16 == 0) Serial.printf("\n%04X: ", (unsigned)i);
      Serial.printf("%02X ", amostra[i]);
    }
    Serial.println();
  }

  Serial.println("\n====================================================");
  f.close();
}

void mostrarAjuda() {
  Serial.println("\nComandos no Monitor Serial (115200):");
  Serial.println("  L  -> Listar todos os arquivos e pastas do cartao");
  Serial.println("  /caminho/arquivo.ext -> Ler o conteudo de um arquivo (ex: /log/teste_sd.txt)");
}

void setup() {
  Serial.begin(115200);
  delay(1500);
  led(0, 0, 40);

  // Mantém as telas fora do barramento durante o teste do SD
  pinMode(T20_CS, OUTPUT); digitalWrite(T20_CS, HIGH);
  pinMode(T09_CS, OUTPUT); digitalWrite(T09_CS, HIGH);

  Serial.println("\n========== LEITOR DE ARQUIVOS SD · PLACA V ==========");
  spiSD.begin(SD_SCK, SD_MISO, SD_MOSI, SD_CS);

  if (!montarSD()) {
    Serial.println("FALHA: Cartao SD nao respondeu. Verifique 5V/3V3, GND e pinos 13, 14, 15, 16.");
    while (true) { led(60, 0, 0); delay(300); led(0, 0, 0); delay(300); }
  }

  Serial.printf("Cartao montado! Espaco usado: %llu MB / %llu MB\n\n",
                SD.usedBytes() / (1024ULL * 1024ULL),
                SD.totalBytes() / (1024ULL * 1024ULL));

  Serial.println("--- ARQUIVOS ENCONTRADOS NO CARTAO ---");
  File raiz = SD.open("/");
  listarTudo(raiz, "/", 0);
  raiz.close();

  led(0, 40, 0);
  mostrarAjuda();
}

void loop() {
  if (!Serial.available()) return;
  String cmd = Serial.readStringUntil('\n');
  cmd.trim();
  if (cmd.length() == 0) return;

  if (cmd == "L" || cmd == "l") {
    Serial.println("\n--- ATUALIZANDO LISTA DE ARQUIVOS ---");
    File raiz = SD.open("/");
    listarTudo(raiz, "/", 0);
    raiz.close();
  } else {
    lerArquivo(cmd);
  }
}
