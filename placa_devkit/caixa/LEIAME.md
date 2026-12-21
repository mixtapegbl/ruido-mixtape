# CAIXA · ESP32 DevKit V1 (clássica)

Placa do **áudio e da rede** do RUÍDO. O `caixa.ino` ainda não existe:
ele vai juntar os dois testes que já foram feitos na bancada.

| Teste | O que já faz | Vai para o caixa.ino |
|---|---|---|
| `teste/t11_mistura_toca` | Recebe a música do SD do AMP pelo fio e toca efeitos 8 bits por cima | Toda a parte de som |
| `teste/t12_wifi_caixa` | Guarda até 5 redes, portal MIXTAPE-RPG pelo celular, hora pela internet | Toda a parte de rede |

Enquanto o `caixa.ino` não fica pronto, grave na CAIXA o teste que você
quer usar (`t11` para som, `t12` para Wi-Fi).

O que o `caixa.ino` vai fazer:
- **Música** que chega do SD do AMP pelo fio (UART 921600) e **efeitos 8 bits** por cima, sem pausar a música.
- Saída pelo DAC I2S UDA1334A (BCLK 27, WSEL 14, DIN 13).
- **Wi-Fi**: portal no celular, hora pela internet (manda para o AMP pôr no RTC), baixar mapas publicados do Supabase.
- As senhas do Wi-Fi ficam só na memória da placa (Preferences), nunca no código nem no banco.

Protocolo do fio e matriz de pinos: `design.md`, seções 13 e 17.
