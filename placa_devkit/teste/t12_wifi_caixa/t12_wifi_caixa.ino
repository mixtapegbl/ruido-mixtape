// ============================================================================
// RUÍDO — uma MIXTAPE de terror
// TESTE 12 · WI-FI DA CAIXA (DevKit V1): VÁRIAS REDES + PORTAL + HORA CERTA
//
// A CAIXA guarda até 5 redes (casa, SENAI, hotspot do celular...).
// Ao ligar, ela procura as redes que estão por perto e conecta na mais forte
// que ela já conhece. Se não conhecer nenhuma, abre o portal:
//   1. Aparece a rede "MIXTAPE-RPG" (sem senha). Conecte o celular nela.
//   2. A página abre sozinha (se não abrir, acesse 192.168.4.1).
//   3. Escolha a rede, digite a senha e toque em Salvar. A CAIXA reinicia e conecta.
// A rede nova entra na lista; as outras continuam guardadas.
//
// Para abrir o portal mesmo com uma rede funcionando (trocar ou esquecer redes):
//   segure o botão BOOT da DevKit por 3 segundos.
//
// As redes ficam na memória da CAIXA (Preferences), nunca no código nem na internet.
//
// Monitor Serial (115200):  i = situação   l = redes salvas   e = esquecer todas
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
#define BOTAO_BOOT 0

#define MAX_REDES 5

const char* NOME_PORTAL = "MIXTAPE-RPG";
const char* FUSO = "<-03>3";     // Brasília, sem horário de verão

WebServer servidor(80);
DNSServer dns;
Preferences memoria;

String redes[MAX_REDES];
String senhas[MAX_REDES];
int qtdRedes = 0;

bool modoPortal = false;
String redeAtual = "";

// LED de ânodo comum: LOW acende
void led(bool r, bool g, bool b) {
  digitalWrite(LED_R, !r);
  digitalWrite(LED_G, !g);
  digitalWrite(LED_B, !b);
}

// ------------------------------------------------------------- memória
// Cada rede fica em duas chaves: "s0" (nome) e "p0" (senha), "s1" e "p1"...
// A mais nova fica no fim da lista.
void lerRedes() {
  memoria.begin("rede", true);
  qtdRedes = memoria.getInt("qtd", 0);
  if (qtdRedes > MAX_REDES) {
    qtdRedes = MAX_REDES;
  }
  for (int i = 0; i < qtdRedes; i++) {
    redes[i] = memoria.getString(("s" + String(i)).c_str(), "");
    senhas[i] = memoria.getString(("p" + String(i)).c_str(), "");
  }
  memoria.end();
}

void gravarRedes() {
  memoria.begin("rede", false);
  memoria.clear();
  memoria.putInt("qtd", qtdRedes);
  for (int i = 0; i < qtdRedes; i++) {
    memoria.putString(("s" + String(i)).c_str(), redes[i]);
    memoria.putString(("p" + String(i)).c_str(), senhas[i]);
  }
  memoria.end();
}

void adicionarRede(const String& nome, const String& senha) {
  // se já conhece a rede, tira da posição antiga (vai para o fim com a senha nova)
  for (int i = 0; i < qtdRedes; i++) {
    if (redes[i] == nome) {
      esquecerRede(i);
      break;
    }
  }
  // lista cheia: esquece a mais antiga
  if (qtdRedes == MAX_REDES) {
    esquecerRede(0);
  }
  redes[qtdRedes] = nome;
  senhas[qtdRedes] = senha;
  qtdRedes++;
  gravarRedes();
}

void esquecerRede(int indice) {
  if (indice < 0 || indice >= qtdRedes) {
    return;
  }
  for (int i = indice; i < qtdRedes - 1; i++) {
    redes[i] = redes[i + 1];
    senhas[i] = senhas[i + 1];
  }
  qtdRedes--;
  gravarRedes();
}

void listarRedes() {
  Serial.printf("\nRedes salvas (%d de %d):\n", qtdRedes, MAX_REDES);
  for (int i = 0; i < qtdRedes; i++) {
    Serial.printf("  %d. %s\n", i + 1, redes[i].c_str());
  }
}

// ------------------------------------------------------------- conectar
// Procura as redes por perto (a lista já vem da mais forte para a mais fraca)
// e tenta cada uma que a CAIXA conhece.
bool conectar() {
  if (qtdRedes == 0) {
    Serial.println("Nenhuma rede salva ainda.");
    return false;
  }

  led(1, 1, 0);
  WiFi.mode(WIFI_STA);
  Serial.println("Procurando redes conhecidas...");
  int encontradas = WiFi.scanNetworks();

  for (int i = 0; i < encontradas; i++) {
    for (int j = 0; j < qtdRedes; j++) {
      if (WiFi.SSID(i) != redes[j]) {
        continue;
      }

      Serial.printf("Tentando \"%s\" (%d dBm)...", redes[j].c_str(), WiFi.RSSI(i));
      WiFi.begin(redes[j].c_str(), senhas[j].c_str());
      uint32_t inicio = millis();
      while (WiFi.status() != WL_CONNECTED && millis() - inicio < 12000) {
        delay(250);
        Serial.print(".");
      }
      Serial.println();

      if (WiFi.status() == WL_CONNECTED) {
        redeAtual = redes[j];
        Serial.printf("Conectado! IP %s · canal %d · sinal %d dBm\n",
                      WiFi.localIP().toString().c_str(), WiFi.channel(), WiFi.RSSI());
        WiFi.scanDelete();
        return true;
      }
      Serial.println("Não conectou (senha mudou?).");
      WiFi.disconnect();
    }
  }

  WiFi.scanDelete();
  Serial.println("Nenhuma rede conhecida por perto.");
  return false;
}

void pedirHora() {
  configTzTime(FUSO, "a.st1.ntp.br", "pool.ntp.org");
  Serial.print("Pegando a hora da internet...");
  struct tm agora;
  if (getLocalTime(&agora, 10000)) {
    Serial.printf(" OK: %02d/%02d/%04d %02d:%02d:%02d\n",
                  agora.tm_mday, agora.tm_mon + 1, agora.tm_year + 1900,
                  agora.tm_hour, agora.tm_min, agora.tm_sec);
  } else {
    Serial.println(" não respondeu (tenta de novo no 'i').");
  }
}

// ------------------------------------------------------------- portal
// Nomes de rede vêm de fora: entram na página escapados
String escapar(const String& t) {
  String s = t;
  s.replace("&", "&amp;");
  s.replace("<", "&lt;");
  s.replace(">", "&gt;");
  s.replace("\"", "&quot;");
  return s;
}

const char* ESTILO =
  "<style>"
  "body{background:#0b0909;color:#ece3dc;font:17px monospace;margin:0;padding:24px}"
  "h1{color:#8a0d0d;font-size:22px}h2{color:#c35a22;font-size:19px;margin-top:28px}"
  "label{display:block;margin:14px 0 4px;color:#a1948b}"
  "select,input,button{width:100%;font:17px monospace;padding:12px;border-radius:6px;"
  "border:1px solid #2c2320;background:#151111;color:#ece3dc;box-sizing:border-box}"
  "button{background:#8a0d0d;border-color:#b31515;margin-top:18px}"
  ".rede{display:flex;gap:10px;align-items:center;justify-content:space-between;"
  "border-bottom:1px solid #2c2320;padding:8px 0}"
  ".rede form{margin:0}.rede button{width:auto;margin:0;padding:8px 14px;background:#151111}"
  "</style>";

void paginaInicial() {
  int n = WiFi.scanNetworks();
  String opcoes = "";
  for (int i = 0; i < n; i++) {
    String nome = escapar(WiFi.SSID(i));
    opcoes += "<option value=\"" + nome + "\">" + nome + " (" + String(WiFi.RSSI(i)) + " dBm)</option>";
  }
  WiFi.scanDelete();

  String salvas = "";
  for (int i = 0; i < qtdRedes; i++) {
    salvas += "<div class='rede'><span>" + escapar(redes[i]) + "</span>"
              "<form method='POST' action='/esquecer'><input type='hidden' name='i' value='" + String(i) + "'>"
              "<button type='submit'>Esquecer</button></form></div>";
  }
  if (qtdRedes == 0) {
    salvas = "<p>Nenhuma ainda.</p>";
  }

  String html =
    "<!DOCTYPE html><html lang='pt-BR'><head><meta charset='utf-8'>"
    "<meta name='viewport' content='width=device-width,initial-scale=1'>"
    "<title>RUIDO · Wi-Fi</title>" + String(ESTILO) + "</head><body>"
    "<h1>RUIDO · conectar a CAIXA</h1>"
    "<form method='POST' action='/salvar'>"
    "<label for='rede'>Rede</label><select id='rede' name='rede'>" + opcoes + "</select>"
    "<label for='outra'>Ou digite o nome (rede oculta)</label><input id='outra' name='outra'>"
    "<label for='senha'>Senha</label><input id='senha' name='senha' type='password'>"
    "<button type='submit'>Salvar e reiniciar</button>"
    "</form>"
    "<h2>Redes guardadas (" + String(qtdRedes) + " de " + String(MAX_REDES) + ")</h2>" + salvas +
    "</body></html>";

  servidor.send(200, "text/html", html);
}

void mensagem(const String& texto) {
  servidor.send(200, "text/html",
    "<meta charset='utf-8'><meta name='viewport' content='width=device-width,initial-scale=1'>"
    + String(ESTILO) + "<body><p>" + texto + "</p><p><a href='/' style='color:#c35a22'>Voltar</a></p></body>");
}

void salvarDoPortal() {
  String rede = servidor.arg("outra");
  if (rede.length() == 0) {
    rede = servidor.arg("rede");
  }
  if (rede.length() == 0) {
    mensagem("Escolha uma rede.");
    return;
  }

  adicionarRede(rede, servidor.arg("senha"));
  mensagem("Salvo! A CAIXA vai reiniciar e conectar. Pode voltar para o seu Wi-Fi.");
  Serial.printf("Rede salva pelo portal: \"%s\". Reiniciando...\n", rede.c_str());
  delay(1500);
  ESP.restart();
}

void esquecerDoPortal() {
  int i = servidor.arg("i").toInt();
  if (i >= 0 && i < qtdRedes) {
    Serial.printf("Rede esquecida pelo portal: \"%s\"\n", redes[i].c_str());
    esquecerRede(i);
  }
  paginaInicial();
}

void abrirPortal() {
  modoPortal = true;
  WiFi.disconnect();
  WiFi.mode(WIFI_AP_STA);
  WiFi.softAP(NOME_PORTAL);
  IPAddress ip = WiFi.softAPIP();

  dns.start(53, "*", ip);     // qualquer endereço cai na página da CAIXA
  servidor.on("/", paginaInicial);
  servidor.on("/salvar", HTTP_POST, salvarDoPortal);
  servidor.on("/esquecer", HTTP_POST, esquecerDoPortal);
  servidor.onNotFound(paginaInicial);
  servidor.begin();

  led(0, 0, 1);
  Serial.printf("PORTAL ABERTO: conecte o celular na rede \"%s\" e acesse %s\n",
                NOME_PORTAL, ip.toString().c_str());
}

// ------------------------------------------------------------- botão BOOT
// Segurar 3 s abre o portal (para trocar de rede sem o PC)
void lerBotaoBoot() {
  static uint32_t apertouEm = 0;
  if (digitalRead(BOTAO_BOOT) == LOW) {
    if (apertouEm == 0) {
      apertouEm = millis();
    }
    if (!modoPortal && millis() - apertouEm > 3000) {
      Serial.println("\nBotão BOOT segurado: abrindo o portal.");
      abrirPortal();
    }
  } else {
    apertouEm = 0;
  }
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
    Serial.printf("Rede \"%s\" · IP %s · canal %d · sinal %d dBm\n", redeAtual.c_str(),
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
  Serial.println("\ni = situação   l = redes salvas   e = esquecer todas   h = ajuda");
  Serial.println("Botão BOOT por 3 s = abrir o portal");
}

// ------------------------------------------------------------- setup e loop
void setup() {
  Serial.begin(115200);
  delay(500);
  pinMode(LED_R, OUTPUT);
  pinMode(LED_G, OUTPUT);
  pinMode(LED_B, OUTPUT);
  pinMode(BOTAO_BOOT, INPUT_PULLUP);
  led(0, 0, 0);

  Serial.println("\n===== TESTE 12 · WI-FI DA CAIXA =====");
  lerRedes();
  listarRedes();

  if (conectar()) {
    led(0, 1, 0);
    pedirHora();
  } else {
    if (qtdRedes > 0) {
      led(1, 0, 0);
      delay(1500);
    }
    abrirPortal();
  }
  ajuda();
}

void loop() {
  lerBotaoBoot();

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
    } else if (c == 'l') {
      listarRedes();
    } else if (c == 'e') {
      qtdRedes = 0;
      gravarRedes();
      Serial.println("Todas as redes esquecidas. Reiniciando no modo portal...");
      delay(500);
      ESP.restart();
    } else if (c == 'h') {
      ajuda();
    }
  }
}
