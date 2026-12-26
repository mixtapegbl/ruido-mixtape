// ============================================================================
// RUÍDO · AMP — o clima do seu quarto dentro da luta
//
// O DHT11 do PEDAL manda temperatura e umidade a cada 5 segundos.
// Vale na hora: sopre no sensor e o chão do jogo molha (demora uns 10 a 20 s).
//
//   FRIO  abaixo de 20 C : o fogo perde força, você apanha menos, mas o passo escorrega
//   CALOR acima de 28 C  : o fogo ganha força, a raiva sobe mais rápido e tudo corre
//   SECO  abaixo de 40%  : o Grito ganha força, mas metal fica mais duro e o raio falha
//   MOLHADO acima de 70% : o raio ganha força e atordoa. Errou? O choque volta para você
//
// Sem sensor, ou com leitura ruim, o clima é neutro.
// ============================================================================
#pragma once

struct Clima {
  float temperatura = NAN, umidade = NAN;
  uint32_t quando = 0;
  uint8_t faixaT = 1, faixaU = 1;             // 0 frio/seco · 1 normal · 2 calor/molhado

  bool vale() const { return quando && millis() - quando < 60000; }
  bool frio() const { return vale() && faixaT == 0; }
  bool calor() const { return vale() && faixaT == 2; }
  bool seco() const { return vale() && faixaU == 0; }
  bool molhado() const { return vale() && faixaU == 2; }

  // troca de faixa só quando passa um pouco do limite: assim não fica ligando e desligando
  static uint8_t faixa(float v, uint8_t atual, float baixo, float alto, float folga) {
    if (v < baixo - (atual == 0 ? -folga : 0)) return 0;
    if (v > alto + (atual == 2 ? -folga : 0)) return 2;
    return 1;
  }
  // devolve true quando o clima do jogo mudou
  bool ler(float t, float u) {
    if (isnan(t) || isnan(u) || t < -10 || t > 60 || u < 1 || u > 100) return false;
    bool primeira = !vale();
    temperatura = t;
    umidade = u;
    quando = millis();
    uint8_t antesT = primeira ? 1 : faixaT, antesU = primeira ? 1 : faixaU;
    faixaT = faixa(t, antesT, 20, 28, 1);
    faixaU = faixa(u, antesU, 40, 70, 3);
    return faixaT != antesT || faixaU != antesU;
  }

  float fogo() const { return calor() ? 1.2f : frio() ? 0.8f : 1.0f; }
  // quanto mais úmido, melhor o raio conduz: +25% em 70%, até +55% em 100%
  float raio() const { return molhado() ? 1.25f + (umidade - 70) * 0.01f : seco() ? 0.85f : 1.0f; }
  float som() const { return seco() ? 1.15f : 1.0f; }

  // até 16 letras, para o LCD
  const char* aviso() const {
    if (molhado()) return "O chao molhou!";
    if (calor())   return "Que calor aqui..";
    if (frio())    return "Esfriou do nada.";
    if (seco())    return "O ar secou.";
    return "O tempo acalmou.";
  }
  const char* nome() const {
    if (!vale()) return "sem clima";
    const char* N[3][3] = { { "frio e seco", "frio", "frio molhado" }, { "seco", "ameno", "molhado" }, { "calor seco", "calor", "calor molhado" } };
    return N[faixaT][faixaU];
  }
};
Clima clima;
