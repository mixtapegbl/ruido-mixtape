#!/bin/bash
# Refaz o ruido.html a partir do codigo das placas. Precisa de: arduino-cli com o core esp32,
# as bibliotecas do jogo e o compilador zig (pip install ziglang). Uso: bash faz.sh
set -e
cd "$(dirname "$0")"; mkdir -p obra/o; cd obra
CLI="${ARDUINO_CLI:-arduino-cli}"; L="${BIBLIOTECAS:-$HOME/Arduino/libraries}"
PLACA=esp32:esp32:esp32s3:PSRAM=opi,FlashSize=16M,PartitionScheme=app3M_fat9M_16MB
Z="python3 -m ziglang"; F="-target wasm32-wasi -O2 -w -fno-exceptions -ffunction-sections -fdata-sections"
S="-mexec-model=reactor -std=gnu++20 -s -Wl,--gc-sections -Wl,-z,stack-size=524288 -I../pecas"

# 1. a biblioteca das telas, sem a parte que fala com a placa (so na primeira vez)
if [ ! -f o/pronta ]; then
  rm -rf lg; cp -r "$L/LovyanGFX/src" lg
  sed -i 's/defined (__linux__) && defined(LGFX_LINUX_FB)/defined(LGFX_LINUX_FB)/' lg/lgfx/v1/platforms/common.hpp
  sed -i '/framebuffer\/Panel_fb.inl/d' lg/lgfx/v1/lgfx_v1_platforms.cpp
  python3 ../tira_relogio.py lg/lgfx/v1/platforms/framebuffer/common.inl
  for f in lg/lgfx/v1/{lgfx_v1_panel,lgfx_v1,lgfx_fonts,LGFXBase,lgfx_v1_platforms}.cpp; do $Z c++ $F -std=c++17 -DLGFX_LINUX_FB -Ilg -c $f -o o/$(basename $f).o; done
  for f in lg/lgfx/utility/lgfx_{tjpgd,pngle,qoi,miniz,qrcode}.c; do $Z cc $F -DLGFX_LINUX_FB -Ilg -c $f -o o/$(basename $f).o; done
  touch o/pronta
fi
# 2. o codigo das placas, do jeito que a Arduino IDE entrega para o compilador
"$CLI" compile --preprocess --fqbn $PLACA ../../placa_s3_V/amp > amp.pre 2>/dev/null
"$CLI" compile --preprocess --fqbn $PLACA ../../placa_s3_E/pedal > pedal.pre 2>/dev/null
python3 ../ajusta.py
J="-DARDUINOJSON_ENABLE_ARDUINO_STRING=0 -DARDUINOJSON_ENABLE_ARDUINO_STREAM=0 -DARDUINOJSON_ENABLE_ARDUINO_PRINT=0 -DARDUINOJSON_ENABLE_PROGMEM=0"
$Z c++ $F $S $J -DLGFX_LINUX_FB -Ilg -I"$L/ArduinoJson/src" ger/amp/amp.cpp o/*.o -o amp.wasm
$Z c++ $F $S -I"$L/Adafruit-GFX-Library/src" ger/pedal/pedal.cpp "$L/Adafruit-GFX-Library/src/Adafruit_GFX.cpp" -o pedal.wasm
# 3. a pagina
python3 ../fecha.py
