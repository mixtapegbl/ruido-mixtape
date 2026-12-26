# RUÍDO — uma MIXTAPE de terror

RPG de exploração de salas e batalhas por turnos que roda em **três placas**:

| Placa | Pasta | Papel |
|---|---|---|
| **PEDAL** (ESP32-S3, Placa E) | `placa_s3_E/` | O controle: 5 botões, encoder EC11, LCD 16x2, OLED, buzzer, LED RGB, DHT11, 2 LDR |
| **AMP** (ESP32-S3, Placa V) | `placa_s3_V/` | O console: roda o jogo, telas 2.0" e 0.96", cartão SD, RTC |
| **CAIXA** (ESP32 DevKit V1) | `placa_devkit/` | Áudio 8 bits e rede (portal de Wi-Fi, hora, site) |

PEDAL e AMP conversam por **ESP-NOW** (o "idioma" fica em `comum/mensagem.h`).
AMP e CAIXA conversam por **fio (UART)**.
O mundo do jogo reage à sala real: hora (RTC), temperatura e umidade (DHT11), luz do quarto e a sua mão (LDR).

## Estrutura
```
placa_s3_E/
  pedal/pedal.ino          projeto do PEDAL
  teste/                   testes desta placa (t3_placa_e)
placa_s3_V/
  amp/amp.ino              projeto do AMP
  teste/                   t0_sd, t0_sd_arquivos, t1_placa_v, t2_audio, t3_placa_v_link, t4_mapa_v, t5_calibrar_telas, t7_link_caixa, t7_uart_simples, t8_wav_envia, t9_rtc, t10_placa_v_tudo, t11_mistura_envia
placa_devkit/
  caixa/                   projeto da CAIXA (começa depois do t6)
  teste/                   t6_audio_8bit, t7_link_amp, t7_uart_simples, t8_wav_toca, t11_mistura_toca, t12_wifi_caixa
teste_geral/               raio-X de qualquer placa: chip, clock, memória, MACs, versões, energia, Wi-Fi
comum/mensagem.h           Mensagem do rádio, MACs e canal (AMP e PEDAL)
cartao_sd/                 conteúdo do micro SD do AMP (mapas, dados, sprites)
design.md                  documento de design completo (história, regras, telas, pinos)
CREDITOS.md                bibliotecas e materiais de terceiros
```

## Como gravar
Arduino IDE 2 · placa **ESP32S3 Dev Module** · Flash Size **16MB** · PSRAM **OPI PSRAM** ·
Partition Scheme **16M Flash (3MB APP/9.9MB FATFS)**.

Bibliotecas: LovyanGFX, ArduinoJson (v7), Adafruit SSD1306, LiquidCrystal I2C, DHT sensor library.

1. Copie o conteúdo de `cartao_sd/` para a raiz do cartão (FAT32) do AMP.
2. Grave `placa_s3_V/amp/amp.ino` na Placa V e `placa_s3_E/pedal/pedal.ino` na Placa E.
3. O LED das duas placas fica verde quando elas se conectam.
4. CAIXA: placa **ESP32 Dev Module** na IDE; por enquanto só o teste `t6_audio_8bit`.

Matriz de pinos e MACs: `design.md`, seção 13.

## Testes
| Teste | Placa | O que testa |
|---|---|---|
| `teste_geral` | qualquer | Chip, clock, memória, MACs, versões, último reset, desempenho, energia, Wi-Fi |
| `t0_sd` | AMP | Cartão SD, velocidade, pastas |
| `t0_sd_arquivos` | AMP | Lista as pastas do SD e mostra o conteúdo de um arquivo (texto ou HEX) |
| `t1_placa_v` | AMP | Telas, SD, sprite na PSRAM, MAC |
| `t2_audio` | AMP | Tom, sirene e WAV pelo UDA1334A |
| `t3_placa_e` | PEDAL | Tudo do controle junto: LCD, OLED, 5 botões, encoder, DHT11, buzzer e LED RGB |
| `t16_animacoes_lcd` | PEDAL | Passa as 29 cenas do LCD, uma por uma |
| `t17_media_ldr` | PEDAL | Todas as peças do PEDAL de uma vez, com os LDR em % |
| `t3_placa_v_link` | AMP | Rádio com o PEDAL (use com o `pedal.ino`) |
| `t4_mapa_v` | AMP | Mapa de salas com névoa |
| `t5_calibrar_telas` | AMP | Cores, rotação e SPI da 2.0", game over por software (fade e dissolve); a 0.96" é opcional (`USAR_TELA_PEQUENA`) |
| `t6_audio_8bit` | CAIXA | Sintetizador 8 bits pelo UDA1334A (I2S): músicas, efeitos e o "Ruído" |
| `t7_uart_simples` (nas duas) | AMP + CAIXA | Fio no modo mais simples: PING de um lado, resposta do outro |
| `t7_link_caixa` + `t7_link_amp` | AMP + CAIXA | Fio (UART) entre as placas: PING/PONG, tempo de ida e volta, perdidos, comandos S/M/X/V |
| `t8_wav_envia` + `t8_wav_toca` | AMP + CAIXA | WAV do SD do AMP enviado pelo fio (921600 baud, 22 kHz mono) e tocado no UDA1334A da CAIXA |
| `t9_rtc` | AMP | Relógio DS1302: lê a hora a cada segundo e acerta pelo Monitor |
| `t10_placa_v_tudo` | AMP | As duas telas + SD + RTC juntos: confere se a 0.96" e o SD revezam o SPI3 sem erro |
| `t11_mistura_envia` + `t11_mistura_toca` | AMP + CAIXA | Música do SD + efeitos 8 bits por cima, sem pausar a música (protocolo único) |
| `t12_wifi_caixa` | CAIXA | Guarda até 5 redes, conecta na mais forte que conhece; portal MIXTAPE-RPG pelo celular (ou botão BOOT 3 s); hora pela internet |

Os testes são independentes (cada um tem a sua cópia da Mensagem). O projeto usa `comum/mensagem.h`.
