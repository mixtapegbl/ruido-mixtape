# Transforma o amp.ino e o pedal.ino de verdade em dois programas para o navegador.
# Troca so o que e da placa: telas, radio, cartao e botoes. As regras do jogo nao mudam.
# Roda dentro de navegador/obra (quem chama e o faz.sh).
import re, os
R = '../..'
os.makedirs('ger/amp', exist_ok=True); os.makedirs('ger/pedal', exist_ok=True); os.makedirs('comum', exist_ok=True)
le = lambda p: open(p, encoding='utf8').read()
def grava(p, t): open(p, 'w', encoding='utf8').write(t)
def troca(s, a, b, n=1):
    assert s.count(a) >= 1, a
    return s.replace(a, b) if n == 0 else s.replace(a, b, n)

for n in ('mensagem.h', 'provas.h'):
    t = le(f'{R}/comum/{n}')
    t = re.sub(r'(macPlaca[VE]\[6\] = )\{[^}]*\}', lambda m: m.group(1) + ('{2,0,0,0,0,1}' if 'V[' in m.group(1) else '{2,0,0,0,0,2}'), t)
    grava('comum/' + n, t)

COMUM = '''
double SIM_volt[64]; bool SIM_vazio[64]; static bool SIM_ini = []{ for (double& v : SIM_volt) v = -1; return true; }();
Simu SIM; uint64_t semente = 88172645463325252ULL; PortaUsb Serial; PortaFio Serial1; EspClasse ESP; WifiFalso WiFi;
void (*SIM_env)(const esp_now_send_info_t*, int) = nullptr;
void (*SIM_rec)(const esp_now_recv_info_t*, const uint8_t*, int) = nullptr;
void (*SIM_saida)(double, const uint8_t*, int) = nullptr;
static uint8_t SIM_caixinha[512];
WEB(uint8_t*, sim_caixinha)() { return SIM_caixinha; }
WEB(void, sim_inicio)(double base, double s) { SIM.base = base; semente = 88172645463325252ULL + (uint64_t)s; SIM.perda = 0; SIM_saida = js_radio; setup(); }
// anda ate a hora pedida
WEB(void, sim_ate)(double t) { while (SIM.agora < t) { loop(); SIM.avanca(0.5); } }
WEB(void, sim_loop)() { loop(); SIM.avanca(0.5); }
WEB(double, sim_agora)() { return SIM.agora; }
WEB(void, sim_radio)(double t, int n) {
  std::vector<uint8_t> v(SIM_caixinha, SIM_caixinha + n);
  SIM.marca(std::max(t, SIM.agora), [v] { static uint8_t mac[6]; memcpy(mac, ORIGEM, 6); static rxctrl c{-47}; esp_now_recv_info_t i{mac, nullptr, &c}; if (SIM_rec) SIM_rec(&i, v.data(), v.size()); });
}
WEB(void, sim_pino)(double t, int p, int nivel) { SIM.marca(std::max(t, SIM.agora), [p, nivel] { bool cai = SIM_modo[p] == CHANGE ? SIM.pinos[p] != nivel : SIM.pinos[p] && !nivel; SIM.pinos[p] = nivel; if (cai && SIM.isr.count(p)) SIM.isr[p](); }); }
WEB(void, sim_tecla)(int c) { SIM.entrada += (char)c; }
WEB(const char*, sim_log)() { return SIM.log.c_str(); }
'''

# ------------------------------------------------------------------ AMP
s = le('amp.pre')
i = s.index('class TelaGrande :'); j = s.index('TelaGrande  grande;')
s = s[:i] + '''struct TelaGrande : public LGFX_Sprite { bool init(){ if(!getBuffer()){ setColorDepth(16); createSprite(240,320);} return true; } void setBrightness(int){} };
struct TelaPequena : public LGFX_Sprite { bool init(){ if(!getBuffer()){ setColorDepth(16); createSprite(160,80);} return true; } void setBrightness(int){} void setRotation(int){} };
int SIM_envios=0;
''' + s[j:]
s = troca(s, 'quadro.pushSprite(0, 0)', 'SIM_empurra()', 0)
s = troca(s, 'LGFX_Sprite quadro(&grande);', '''LGFX_Sprite quadro(&grande);
void SIM_empurra(){ int32_t x,y,w,h; grande.getClipRect(&x,&y,&w,&h); SIM.avanca(w*h*16/40000.0); SIM_envios++; quadro.pushSprite(0,0); }''')
s = troca(s, 'uint8_t numeroQuadro = 0;', 'uint8_t numeroQuadro = 0;\n')
s = troca(s, 'void enviarQuadro(uint8_t tipo, const uint8_t* dados, uint16_t n) {', 'void enviarQuadro(uint8_t tipo, const uint8_t* dados, uint16_t n) {\n  if (tipo != 1) js_fio(tipo, n > 0 ? dados[0] : 0, n > 1 ? dados[1] : 0);')
for n in ('batalha.h', 'imagens.h', 'mapas_padrao.h', 'icones.h', 'clima.h'):
    t = le(f'{R}/placa_s3_V/amp/{n}')
    if n == 'batalha.h': t = troca(t, 'quadro.pushSprite(0, 0)', 'SIM_empurra()', 0)
    grava('ger/amp/' + n, t)
s = re.sub(r'^#line.*$', '', s, flags=re.M)
TOPO = '''#define WEB(tipo, nome) extern "C" __attribute__((export_name(#nome))) tipo nome
#define JS(tipo, nome) extern "C" __attribute__((import_module("js"), import_name(#nome))) tipo js_##nome
#define ORIGEM %s
'''
s = '#define LGFX_USE_V1\n#include <LovyanGFX.hpp>\n#include <Arduino.h>\n' + TOPO % 'macPlacaE' + 'JS(void, radio)(double, const uint8_t*, int);\nJS(void, fio)(int, int, int);\n' + s + COMUM + '''
Cartao SD; bool SIM_cartao = true;
WEB(void*, sim_tela)(int q) { return q ? pequena.getBuffer() : grande.getBuffer(); }
WEB(int, sim_envios)() { return SIM_envios; }
WEB(const char*, sim_musica)() { return tocando ? musicaAtual : ""; }
WEB(void, sim_credito)(int n) { uint8_t q[] = {0xA5,0x5A,0x81,0,1,0,(uint8_t)n,0}; for (int i = 2; i < 7; i++) q[7] ^= q[i]; Serial1.rx.append((char*)q, 8); }
WEB(void, sim_treino)(int q) { if (!trocando && !lutando()) treinar(q); }
WEB(void, sim_sai)() { if (lutando() && treino) sairDaLuta(LUTA_FUGIU); }
WEB(void, sim_som)() { if (tocando) avisarInicio(); }
WEB(void, sim_volume)(int m, int e) { volumeMusica = m; volumeEfeitos = e; }
// o que a pagina precisa saber: 0 luta? 1 vida 2 vidaMax 3 corrupcao 4 area 5 fim? 6 menu? 7 inimigo 8 treino? 9 nivel 10 sala 11 fase 12 trocando 13 vida dele
WEB(void, sim_estado)(double* e) { e = (double*)SIM_caixinha; double v[] = { (double)lutando(), (double)vida, (double)vidaMax, (double)corrupcao, (double)area, (double)fimDeJogo, (double)menuAberto, (double)(luta.i ? luta.i - INIMIGOS : -1), (double)treino, (double)nivel, (double)salaAtual, (double)luta.fase, (double)trocando, (double)luta.vida }; memcpy(e, v, sizeof v); }
WEB(const char*, sim_nome)(int q) { return INIMIGOS[q].nome; }
'''
grava('ger/amp/amp.cpp', s)

# ------------------------------------------------------------------ PEDAL
p = re.sub(r'^#line.*$', '', le('pedal.pre'), flags=re.M)
p = p[p.index('#include <Arduino.h>'):]
for n in ('lcd.h', 'animacoes.h', 'luz.h', 'minha_luz.h'): grava('ger/pedal/' + n, le(f'{R}/placa_s3_E/pedal/{n}'))
p = p.replace('tone(BUZZER, freq, ms);', 'js_bip(freq, ms);')
p = p.replace('digitalWrite(LED_R, r); digitalWrite(LED_G, g); digitalWrite(LED_B, b);', 'SIM_led = r | g << 1 | b << 2;')
p = '#include <Arduino.h>\n' + TOPO % 'macPlacaV' + 'JS(void, radio)(double, const uint8_t*, int);\nJS(void, bip)(int, int);\nint SIM_led = 0;\n' + p + COMUM + '''
TwoWire Wire; std::map<std::string,int> NVS;
WEB(void*, sim_tela)(int) { return oled.vis; }
WEB(int, sim_quadros)() { return oled.quadros; }
WEB(int, sim_led)() { return SIM_led; }
// 2x16 quadrinhos de 8 linhas, como o olho ve
WEB(void, sim_lcd)() { uint8_t* o = SIM_caixinha; for (int l = 0; l < 2; l++) for (int c = 0; c < 16; c++) { uint8_t v = Wire.chip.ddram[l * 64 + c]; for (int y = 0; y < 8; y++) *o++ = !Wire.chip.ligado ? 0 : v < 16 ? Wire.chip.cgram[(v & 7) * 8 + y] : v == 255 ? 31 : v >= 32 && v < 127 ? FONTE[v - 32][y] : 0; } }
WEB(void, sim_volt)(int p, double v) { SIM_volt[p] = v; }
WEB(void, sim_dht)(double t, double u) { SIM_temp = t; SIM_umid = u; }
'''
grava('ger/pedal/pedal.cpp', p)
