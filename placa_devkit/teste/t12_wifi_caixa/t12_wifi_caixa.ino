// ============================================================================
// RUÍDO — uma MIXTAPE de terror
// TESTE 12 · WI-FI DA CAIXA (DevKit V1): PORTAL DE CONFIGURAÇÃO + HORA CERTA
//
// Primeira vez (sem rede salva):
//   1. A CAIXA cria a rede "MIXTAPE-RPG" (sem senha).
//   2. Conecte o celular nela. A página abre sozinha (se não abrir, acesse 192.168.4.1).
//   3. Escolha a sua rede, digite a senha e toque em Salvar. A CAIXA reinicia e conecta.
// Depois disso ela conecta sozinha toda vez que ligar.
//
// O nome e a senha ficam na memória da CAIXA (Preferences), nunca no código.
// Com a rede conectada, ela pega a hora certa da internet (horário de Brasília).
//
// Monitor Serial (115200):  i = situação   e = esquecer a rede   h = ajuda
// LED RGB (ânodo comum: 25/33/32):
//   azul = portal aberto, amarelo = conectando, verde = conectado, vermelho = falhou
// ============================================================================

#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>
#include <Preferences.h>
#include <time.h>

#define LED_R 25
#define LED_G 33
#define LED_B 32

const char* NOME_PORTAL = "MIXTAPE-RPG";
const char* FUSO = "<-03>3";     // Brasília, sem horário de verão

WebServer servidor(80);
DNSServer dns;
Preferences memoria;

bool modoPortal = false;
bool horaCerta = false;
String redeSalva = "";
String senhaSalva = "";

// LED de ânodo comum: LOW acende
void led(bool r, bool g, bool b) {
  digitalWrite(LED_R, !r);
  digitalWrite(LED_G, !g);
  digitalWrite(LED_B, !b);
}

// ------------------------------------------------------------- memória
void lerRedeSalva() {
  memoria.begin("rede", true);
  redeSalva = memoria.getString("ssid", "");
  senhaSalva = memoria.getString("senha", "");
  memoria.end();
}

void salvarRede(const String& ssid, const String& senha) {
  memoria.begin("rede", false);
  memoria.putString("ssid", ssid);
  memoria.putString("senha", senha);
  memoria.end();
}

void esquecerRede() {
  memoria.begin("rede", false);
  memoria.clear();
  memoria.end();
}

// ------------------------------------------------------------- conectar
bool conectar() {
  if (redeSalva.length() == 0) {
    return false;
  }

  Serial.printf("Conectando em \"%s\"...", redeSalva.c_str());
  led(1, 1, 0);
  WiFi.mode(WIFI_STA);
  WiFi.begin(redeSalva.c_str(), senhaSalva.c_str());

  uint32_t inicio = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - inicio < 15000) {
    delay(250);
    Serial.print(".");
  }
  Serial.println();

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Não conectou (senha errada ou rede longe).");
    return false;
  }

  Serial.printf("Conectado! IP %s · canal %d · sinal %d dBm\n",
                WiFi.localIP().toString().c_str(), WiFi.channel(), WiFi.RSSI());
  return true;
}

void pedirHora() {
  configTzTime(FUSO, "a.st1.ntp.br", "pool.ntp.org");
  Serial.print("Pegando a hora da internet...");
  struct tm agora;
  if (getLocalTime(&agora, 10000)) {
    horaCerta = true;
    Serial.printf(" OK: %02d/%02d/%04d %02d:%02d:%02d\n",
                  agora.tm_mday, agora.tm_mon + 1, agora.tm_year + 1900,
                  agora.tm_hour, agora.tm_min, agora.tm_sec);
  } else {
    Serial.println(" não respondeu (tenta de novo no 'i').");
  }
}

// ------------------------------------------------------------- portal
// Texto de fora (nomes de rede) entra na página escapado
String escapar(const String& t) {
  String s = t;
  s.replace("&", "&amp;");
  s.replace("<", "&lt;");
  s.replace(">", "&gt;");
  s.replace("\"", "&quot;");
  return s;
}

void paginaInicial() {
  int n = WiFi.scanNetworks();
  String opcoes = "";
  for (int i = 0; i < n; i++) {
    String nome = escapar(WiFi.SSID(i));
    opcoes += "<option value=\"" + nome + "\">" + nome + " (" + String(WiFi.RSSI(i)) + " dBm)</option>";
  }

  String html =
    "<!DOCTYPE html><html lang='pt-BR'><head><meta charset='utf-8'>"
    "<meta name='viewport' content='width=device-width,initial-scale=1'>"
    "<title>RUIDO · Wi-Fi</title><style>"
    "body{background:#0b0909;color:#ece3dc;font:17px monospace;margin:0;padding:24px}"
    "h1{color:#8a0d0d;font-size:22px}label{display:block;margin:14px 0 4px;color:#a1948b}"
    "select,input,button{width:100%;font:17px monospace;padding:12px;border-radius:6px;border:1px solid #2c2320;"
    "background:#151111;color:#ece3dc;box-sizing:border-box}"
    "button{background:#8a0d0d;border-color:#b31515;margin-top:20px}"
    "</style></head><body>"
    "<h1>RUIDO · conectar a CAIXA</h1>"
    "<form method='POST' action='/salvar'>"
    "<label for='rede'>Rede</label><select id='rede' name='rede'>" + opcoes + "</select>"
    "<label for='outra'>Ou digite o nome (rede oculta)</label><input id='outra' name='outra'>"
    "<label for='senha'>Senha</label><input id='senha' name='senha' type='password'>"
    "<button type='submit'>Salvar e reiniciar</button>"
    "</form></body></html>";

  servidor.send(200, "text/html", html);
}

void salvarDoPortal() {
  String rede = servidor.arg("outra");
  if (rede.length() == 0) {
    rede = servidor.arg("rede");
  }
  String senha = servidor.arg("senha");

  if (rede.length() == 0) {
    servidor.send(400, "text/plain", "Escolha uma rede.");
    return;
  }

  salvarRede(rede, senha);
  servidor.send(200, "text/html",
    "<meta charset='utf-8'><body style='background:#0b0909;color:#ece3dc;font:18px monospace;padding:24px'>"
    "Salvo! A CAIXA vai reiniciar e conectar. Pode voltar para o seu Wi-Fi.</body>");
  Serial.printf("Rede salva pelo portal: \"%s\". Reiniciando...\n", rede.c_str());
  delay(1500);
  ESP.restart();
}

void abrirPortal() {
  modoPortal = true;
  WiFi.mode(WIFI_AP_STA);
  WiFi.softAP(NOME_PORTAL);
  IPAddress ip = WiFi.softAPIP();

  dns.start(53, "*", ip);     // qualquer endereço cai na página da CAIXA
  servidor.on("/", paginaInicial);
  servidor.on("/salvar", HTTP_POST, salvarDoPortal);
  servidor.onNotFound(paginaInicial);
  servidor.begin();

  led(0, 0, 1);
  Serial.printf("PORTAL ABERTO: conecte o celular na rede \"%s\" e acesse %s\n",
                NOME_PORTAL, ip.toString().c_str());
}

// ------------------------------------------------------------- situação
void situacao() {
  Serial.println();
  if (modoPortal) {
    Serial.printf("Portal aberto em \"%s\" · %d aparelho(s) conectado(s)\n",
                  NOME_PORTAL, WiFi.softAPgetStationNum());
    return;
  }
  if (WiFi.status() == WL_CONNECTED) {
    Serial.printf("Rede \"%s\" · IP %s · canal %d · sinal %d dBm\n", redeSalva.c_str(),
                  WiFi.localIP().toString().c_str(), WiFi.channel(), WiFi.RSSI());
  } else {
    Serial.println("Sem conexão.");
  }

  struct tm agora;
  if (getLocalTime(&agora, 100)) {
    Serial.printf("Hora: %02d/%02d/%04d %02d:%02d:%02d\n",
                  agora.tm_mday, agora.tm_mon + 1, agora.tm_year + 1900,
                  agora.tm_hour, agora.tm_min, agora.tm_sec);
  } else if (WiFi.status() == WL_CONNECTED) {
    pedirHora();
  }
}

void ajuda() {
  Serial.println("\ni = situação   e = esquecer a rede (abre o portal)   h = ajuda");
}

// ------------------------------------------------------------- setup e loop
void setup() {
  Serial.begin(115200);
  delay(500);
  pinMode(LED_R, OUTPUT);
  pinMode(LED_G, OUTPUT);
  pinMode(LED_B, OUTPUT);
  led(0, 0, 0);

  Serial.println("\n===== TESTE 12 · WI-FI DA CAIXA =====");
  lerRedeSalva();

  if (conectar()) {
    led(0, 1, 0);
    pedirHora();
  } else {
    if (redeSalva.length() > 0) {
      led(1, 0, 0);
      delay(1500);
    }
    abrirPortal();
  }
  ajuda();
}

void loop() {
  if (modoPortal) {
    dns.processNextRequest();
    servidor.handleClient();
  }

  // mostra a hora a cada 10 s
  static uint32_t ultimo = 0;
  if (!modoPortal && millis() - ultimo >= 10000) {
    ultimo = millis();
    struct tm agora;
    if (getLocalTime(&agora, 50)) {
      Serial.printf("%02d:%02d:%02d · sinal %d dBm\n", agora.tm_hour, agora.tm_min, agora.tm_sec, WiFi.RSSI());
    }
  }

  if (Serial.available()) {
    char c = Serial.read();
    if (c == 'i') {
      situacao();
    } else if (c == 'e') {
      esquecerRede();
      Serial.println("Rede esquecida. Reiniciando no modo portal...");
      delay(500);
      ESP.restart();
    } else if (c == 'h') {
      ajuda();
    }
  }
}
