// ============================================================================
// RUÍDO — as provas da luta
//
// Prova é cada jeito de lutar: girar, segurar o ritmo, repetir botões, ficar quieto...
// O AMP escolhe a prova e manda para o PEDAL. As duas placas usam ESTE arquivo:
//   PEDAL: lê o encoder e os botões, dá a nota e desenha no OLED
//   AMP:   desenha a mesma prova na tela 2.0" e faz o dano com a nota
//
// Tudo que é sorteado sai da "semente". Com a mesma semente, as duas placas
// mostram a mesma coisa sem precisar conversar.
//
// Para mudar a dificuldade de um monstro, mexa na tabela LUTAS do batalha.h.
// ============================================================================
#pragma once
#include <Arduino.h>
#include "mensagem.h"

enum TipoProva : uint8_t {
  // como ELE ataca
  P_FECHA,       // paredes fecham: OK na hora. jeito = fintas antes de cada golpe
  P_LADO,        // vem de um lado: gire para lá. jeito 1 = faça o contrário
  P_DESVIO,      // fique no vão. jeito 1 = esteira puxa, 2 = suga para o meio, 3 = pêndulo
  P_MANIVELA,    // gire sem parar. jeito 1 = vai e volta, 2 = o lado muda
  P_SEQUENCIA,   // repita os botões. jeito 1 = de trás para a frente
  P_RITMO,       // OK quando a nota cruza a linha. jeito 1 = acelera, 2 = quebrado
  P_SINTONIA,    // gire e fique dentro da faixa que anda
  P_SILENCIO,    // gire quando ele não ouve, pare quando ele ouve
  // como VOCÊ ataca
  P_BARRA,       // cursor corre: OK na faixa. jeito 1 = a faixa foge, 2 = o cursor some
  P_MIRA,        // gire para mirar no alvo que anda, OK atira
  P_FORCA,       // gire para carregar o martelo e solte com OK. Passou do limite, estoura
  P_CEGO,        // alvo invisível: ache pelo som e pelo sinal
  P_ESMAGA,      // raiva cheia: gire o mais rápido que der
  P_QUANTAS
};
#define PRIMEIRA_DE_ATAQUE P_BARRA

enum EfeitoProva : uint8_t { EF_GELO = 1, EF_ESCURO = 2 };

// 10 bytes: viaja dentro da linha2 da Mensagem
struct __attribute__((packed)) Prova {
  uint8_t tipo = P_FECHA;
  uint8_t jeito = 0;
  uint8_t vezes = 1;       // quantos golpes, notas, giros...
  uint8_t zona = 14;       // tamanho do acerto, em %
  uint8_t efeito = 0;      // EfeitoProva
  uint8_t livre = 0;
  uint16_t ritmo = 1000;   // ms entre um acontecimento e o próximo
  uint16_t semente = 1;
};

struct TextoProva { const char* curto; const char* linha1; const char* linha2; };
// curto: até 16 letras (LCD e OLED) · as duas linhas aparecem na 2.0" na primeira vez
inline TextoProva textoDaProva(const Prova& p) {
  switch (p.tipo) {
    case P_FECHA:     if (p.jeito) return { "OK SE FECHAR", "OK quando as paredes fecharem.", "Cuidado: ele finge o golpe." };
                      return { "OK SE FECHAR", "As paredes vem dos lados.", "OK na hora que fecharem." };
    case P_LADO:      if (p.jeito) return { "FACA O CONTRARIO", "Ele diz um lado.", "Gire para o OUTRO." };
                      return { "GIRE P/ O LADO", "Ele vem de um lado.", "Gire para la e segure." };
    case P_DESVIO:    if (p.jeito == 1) return { "FUJA DA ESTEIRA", "A esteira puxa voce.", "Gire e fique no vao." };
                      if (p.jeito == 2) return { "NAO SEJA SUGADO", "Ele suga voce para o meio.", "Gire e fique no vao." };
                      if (p.jeito == 3) return { "FUJA DO BADALO", "O badalo vai e volta.", "Gire para o lado vazio." };
                      return { "GIRE E DESVIE", "Vem de cima e so sobra um vao.", "Gire e fique nele." };
    case P_MANIVELA:  if (p.jeito == 1) return { "GIRE VAI E VOLTA", "Sacuda para ele soltar:", "um lado, o outro, bem rapido." };
                      if (p.jeito == 2) return { "SIGA A SETA", "Desenrole: gire para a seta.", "Ela muda de lado!" };
                      return { "GIRE SEM PARAR", "Segure ele no braco:", "gire para a seta, sem parar." };
    case P_SEQUENCIA: if (p.jeito) return { "REPITA AO AVESSO", "Olhe os botoes.", "Repita de tras para frente." };
                      return { "REPITA OS BOTOES", "Olhe e escute os botoes.", "Depois repita na ordem." };
    case P_RITMO:     return { "OK NO RITMO", "OK quando a nota", "cruzar a linha." };
    case P_SINTONIA:  return { "SIGA O SINAL", "A faixa anda sozinha.", "Gire e fique dentro dela." };
    case P_SILENCIO:  return { "PARE SE OUVIR", "Gire para chegar na porta.", "Se ele ouvir, NAO TOQUE." };
    case P_BARRA:     if (p.jeito == 1) return { "OK NA FAIXA", "A faixa foge.", "OK quando o risco entrar nela." };
                      if (p.jeito == 2) return { "OK NA FAIXA", "O risco some perto do meio.", "Conte o tempo e aperte OK." };
                      return { "OK NA FAIXA", "OK quando o risco", "entrar na faixa laranja." };
    case P_MIRA:      return { "GIRE, MIRE, OK", "Gire para seguir o alvo.", "OK atira." };
    case P_FORCA:     return { "GIRE E SOLTE: OK", "Gire para carregar o martelo.", "OK na faixa. Passou, estoura!" };
    case P_CEGO:      return { "ACHE PELO SOM", "O ponto fraco e invisivel.", "Gire: o bip aperta perto. OK." };
    default:          return { "GIRE! GIRE! GIRE!", "Raiva cheia!", "Gire o mais rapido que der." };
  }
}

struct Evento { uint16_t t; uint8_t v; };
#define MAX_EVENTOS 16

// limites da nota (0 a 100)
#define NOTA_OTIMA 88
#define NOTA_BOA   45

struct Jogo {
  Prova p;
  Evento ev[MAX_EVENTOS];
  uint8_t n = 0;              // quantos acontecimentos
  uint16_t dura = 1000;       // ms até acabar sozinha
  // o que muda enquanto você joga
  float pos = 50;             // onde você está, de 0 a 100
  float vel = 0;              // no gelo, o passo escorrega
  float medidor = 0;          // 0 a 100
  uint16_t acertos = 0, erros = 0;   // um bit por acontecimento
  uint8_t passo = 0;
  float soma = 0;
  uint32_t ultimo = 0;
  float dentro = 0, total = 0;
  int8_t lado = 0;            // último lado que você girou
  bool estourou = false;
  bool acabou = false;
  uint8_t nota = 0;
  // o PEDAL toca isto no buzzer
  uint16_t somHz = 0, somMs = 0;

  // ---------------------------------------------------------------- sorteio
  uint32_t sorte(uint8_t k) const {
    uint32_t h = (uint32_t)(p.semente + 1) * 2654435761UL + (uint32_t)(k + 1) * 40503UL;
    h ^= h >> 13;
    h *= 1540483477UL;
    h ^= h >> 15;
    return h;
  }
  void marcar(uint32_t t, uint8_t v) { if (n < MAX_EVENTOS) ev[n++] = { (uint16_t)t, v }; }
  void som(uint16_t hz, uint16_t ms) { somHz = hz; somMs = ms; }
  bool resolvido(uint8_t k) const { return (acertos | erros) >> k & 1; }

  // ---------------------------------------------------------------- começo
  void comecar(const Prova& nova) {
    *this = Jogo();
    p = nova;
    if (p.vezes == 0) p.vezes = 1;
    if (p.ritmo < 80) p.ritmo = 80;
    uint32_t t = 500;
    switch (p.tipo) {
      case P_FECHA:
        for (uint8_t k = 0; k < p.vezes; k++) {
          uint8_t fintas = p.jeito ? (sorte(k) >> 4) % (p.jeito + 1) : 0;
          if (k == 0 && p.jeito && !fintas && p.vezes == 1) fintas = 1;      // golpe único sempre tem finta
          while (fintas-- && n < MAX_EVENTOS - 2) { t += p.ritmo * 8 / 10; marcar(t, 1); }
          t += p.ritmo;
          marcar(t, 0);
          t += 150;
        }
        dura = t + 150;
        break;
      case P_LADO:
        for (uint8_t k = 0; k < p.vezes; k++) marcar(t + k * p.ritmo, sorte(k) >> 5 & 1);
        dura = t + p.vezes * p.ritmo;
        break;
      case P_DESVIO: {
        int vao = 50;
        t = 1300;
        for (uint8_t k = 0; k < p.vezes; k++) {
          uint32_t s = sorte(k);
          if (p.jeito == 3) {
            bool repete = k && (s >> 7) % 4 == 0;
            bool direita = k == 0 ? s & 1 : repete ? vao > 50 : vao < 50;
            vao = direita ? 82 : 18;
          } else {
            int anda = 20 + (s >> 3) % 24;
            int novo = (s >> 11 & 1) ? vao + anda : vao - anda;
            if (novo < 14 || novo > 86) novo = novo < 14 ? vao + anda : vao - anda;
            if (abs(novo - 50) < p.zona + 4) novo = novo < 50 ? 50 - p.zona - 6 : 50 + p.zona + 6;   // parado no meio não vale
            vao = novo;
          }
          marcar(t, vao);
          t += p.ritmo;
        }
        dura = ev[n - 1].t + 280;
        break;
      }
      case P_MANIVELA:
        if (p.jeito == 2) for (uint8_t k = 0; k < 4; k++) marcar(t + k * p.ritmo / 4, (k + sorte(0)) & 1);
        else marcar(t, sorte(0) >> 6 & 1);
        dura = t + p.ritmo;
        break;
      case P_ESMAGA:
        marcar(t, 1);
        dura = t + p.ritmo;
        break;
      case P_SEQUENCIA:
        for (uint8_t k = 0; k < p.vezes; k++) marcar(t + k * p.ritmo, (sorte(k) >> 6) % 4);
        dura = suaVez() + p.vezes * 1000 + 500;
        break;
      case P_RITMO: {
        t = 900;
        float passoDaNota = p.ritmo;
        if (p.jeito != 2) { marcar(t, 1); t += passoDaNota; marcar(t, 1); t += passoDaNota; }     // duas de contagem
        for (uint8_t k = 0; k < p.vezes; k++) {
          marcar(t, 0);
          if (p.jeito == 1) passoDaNota *= 0.91f;
          float este = passoDaNota;
          if (p.jeito == 2) {
            const float QUEBRA[] = { 0.62f, 1.0f, 1.0f, 1.5f };
            este *= QUEBRA[(sorte(k) >> 6) % 4];
          }
          t += este < 330 ? 330 : (uint32_t)este;
        }
        dura = ev[n - 1].t + 300;
        break;
      }
      case P_SINTONIA:
        dura = p.vezes * 1000;
        pos = 50;
        break;
      case P_SILENCIO:
        for (uint8_t k = 0; k < p.vezes; k++) {
          uint32_t s = sorte(k);
          t += p.ritmo * (70 + s % 60) / 100;
          uint16_t ouve = 650 + (s >> 9) % 500;
          marcar(t, ouve / 10);
          t += ouve;
        }
        dura = t + p.ritmo * 7 / 10;
        break;
      case P_BARRA:
        dura = p.ritmo * BARRA_PASSADAS + 60;
        break;
      case P_CEGO:
        dura = 6500;
        pos = sorte(1) & 1 ? 8 : 92;
        break;
      default:                         // MIRA e FORCA
        dura = 5000;
        break;
    }
  }

  // ---------------------------------------------------------------- contas de lugar
  uint32_t suaVez() const { return 500 + (uint32_t)p.vezes * p.ritmo + 150; }       // SEQUENCIA: hora de repetir

  // onde está o alvo: SINTONIA e MIRA andam, FORCA e CEGO ficam parados
  float alvo(uint32_t ms) const {
    float a = (sorte(20) & 255) / 40.7f;
    if (p.tipo == P_CEGO) return 14 + sorte(21) % 73;
    if (p.tipo == P_FORCA) return 64 + sorte(22) % 21;
    if (p.tipo == P_BARRA) return p.jeito == 1 ? 50 + 26 * sinf(ms * 0.0023f + a) : 50;
    float r = 6.2832f * ms / p.ritmo;
    return constrain(50 + 30 * sinf(r + a) + 8 * sinf(r * 1.83f + a * 2), 6.0f, 94.0f);
  }
  float cursorDaBarra(uint32_t ms) const { return ms > (uint32_t)p.ritmo * BARRA_PASSADAS ? 100 : 50 + 50 * posicaoBarra(ms, p.ritmo); }

  // quanto falta para as paredes fecharem: 1 longe, 0 fechou
  float falta(uint32_t ms) const {
    for (uint8_t k = 0; k < n; k++) {
      uint32_t antes = k == 0 ? 500 : ev[k - 1].t + (ev[k - 1].v ? 0 : 150);
      if (ms > (uint32_t)ev[k].t + (ev[k].v ? 0 : 120)) continue;
      if (ms < antes) return 1;
      float x = (float)(ms - antes) / p.ritmo;              // a finta anda igual ao golpe de verdade...
      if (!ev[k].v) return max(0.0f, 1 - x);
      return x < 0.62f ? 1 - x : min(1.0f, 0.38f + (x - 0.62f) * 3.45f);     // ...até recuar
    }
    return 1;
  }

  // a direção certa agora: +1 ou -1 (MANIVELA e LADO)
  int direcao(uint32_t ms) const {
    int d = 1;
    for (uint8_t k = 0; k < n; k++) if (ms >= ev[k].t) d = ev[k].v ? 1 : -1;
    return d;
  }
  // SILENCIO: 0 livre, 1 vai ouvir, 2 está ouvindo
  uint8_t ouvindo(uint32_t ms, uint8_t* qual = nullptr) const {
    for (uint8_t k = 0; k < n; k++) {
      if (qual) *qual = k;
      if (ms + 380 >= ev[k].t && ms < ev[k].t) return 1;
      if (ms >= ev[k].t && ms < (uint32_t)ev[k].t + ev[k].v * 10) return 2;
    }
    return 0;
  }
  // para onde a esteira ou a sucção puxa, em % por segundo
  float puxao(uint32_t ms) const {
    if (p.tipo != P_DESVIO) return 0;
    if (p.jeito == 1) {
      int d = sorte(30) & 1 ? 1 : -1;
      if (p.vezes > 4 && (ms / 1900) & 1) d = -d;            // esteira acelerada também inverte
      return d * 17;
    }
    if (p.jeito == 2) return (50 - pos) * 0.75f;
    return 0;
  }

  // ---------------------------------------------------------------- pontos
  void pontuar(uint8_t k, float pontos) {
    if (resolvido(k)) return;
    soma += pontos;
    if (pontos >= 50) acertos |= 1 << k; else erros |= 1 << k;
  }
  void terminar(float quanto) {
    if (acabou) return;
    acabou = true;
    nota = constrain((int)lroundf(quanto), 0, 100);
    som(nota >= NOTA_OTIMA ? 2300 : nota >= NOTA_BOA ? 1500 : 220, nota >= NOTA_BOA ? 60 : 180);
  }
  float notaAgora() const {
    switch (p.tipo) {
      case P_MANIVELA: return medidor * 0.8f;
      case P_ESMAGA:   return medidor;
      case P_SILENCIO: return max(0.0f, medidor * 0.7f - 15 * __builtin_popcount(erros));
      case P_SINTONIA: return total > 0 ? min(100.0f, 118 * dentro / total) : 0;
      case P_SEQUENCIA: return 60.0f * passo / p.vezes;
      case P_MIRA: case P_FORCA: case P_CEGO: return 0;      // não atirou
      default: return max(0.0f, soma) / p.vezes;
    }
  }
  // erro em %, comparado com o tamanho da faixa
  float porDistancia(float erro) const { return erro <= p.zona ? 100 : erro <= p.zona * 2.4f ? 65 : 30; }

  // ---------------------------------------------------------------- o que você faz
  void girar(int quanto, uint32_t ms) {
    if (acabou || !quanto) return;
    int d = quanto > 0 ? 1 : -1, forca = abs(quanto);
    switch (p.tipo) {
      case P_LADO:
        for (uint8_t k = 0; k < n; k++) {
          if (resolvido(k) || ms < (uint32_t)ev[k].t + 140 || ms > (uint32_t)ev[k].t + p.ritmo * 86 / 100) continue;
          bool certo = (d > 0) == (ev[k].v != 0);
          if (p.jeito) certo = !certo;
          pontuar(k, certo ? 100 : 0);
          som(certo ? 1900 : 240, 45);
        }
        break;
      case P_DESVIO:
      case P_SINTONIA:
      case P_MIRA:
      case P_CEGO: {
        float passada = p.tipo == P_DESVIO ? 6.5f : p.tipo == P_CEGO ? 3.0f : 4.0f;
        if (p.efeito & EF_GELO) vel += d * forca * passada * 2.6f;          // no gelo vira embalo
        pos = constrain(pos + quanto * passada * (p.efeito & EF_GELO ? 0.6f : 1), 0.0f, 100.0f);
        break;
      }
      case P_MANIVELA:
        if (ms < 350) return;
        if (p.jeito == 1) {
          if (d != lado) { medidor += 100.0f / p.vezes; som(700 + medidor * 8, 14); }
        } else if (d == direcao(ms)) {
          medidor += forca * 100.0f / p.vezes;
          som(500 + medidor * 10, 10);
        } else medidor -= forca * 50.0f / p.vezes;
        medidor = max(0.0f, medidor);
        if (medidor >= 100) terminar(100);
        break;
      case P_ESMAGA:
        if (ms < 350) return;
        medidor = min(100.0f, medidor + forca * 100.0f / p.vezes);
        som(300 + medidor * 14, 10);
        if (medidor >= 100) terminar(100);
        break;
      case P_FORCA:
        medidor += forca * 6.0f;
        som(300 + medidor * 12, 10);
        if (medidor > 100) { estourou = true; terminar(12); }
        break;
      case P_SILENCIO: {
        uint8_t k = 0;
        if (ouvindo(ms, &k) == 2) { flagrado(k, ms); break; }
        if (ms < 400) return;
        medidor += forca * 100.0f / p.zona;
        if (medidor >= 100) terminar(100 - 28 * __builtin_popcount(erros));
        break;
      }
      default: break;
    }
    lado = d;
  }

  void flagrado(uint8_t k, uint32_t ms) {
    if (ms < (uint32_t)ev[k].t + 170 || resolvido(k)) return;       // 170 ms para a mão parar
    erros |= 1 << k;
    medidor = max(0.0f, medidor - 18);
    som(180, 220);
  }

  // o alvo de tempo mais perto, ainda sem resposta (só os que valem: v == 0)
  int maisPerto(uint32_t ms, int32_t* erro) const {
    int melhor = -1;
    int32_t menor = 1000000;
    for (uint8_t k = 0; k < n; k++) {
      if (ev[k].v || resolvido(k)) continue;
      int32_t e = (int32_t)ms - ev[k].t;
      if (abs(e) < menor) { menor = abs(e); melhor = k; *erro = e; }
    }
    return melhor;
  }

  void apertar(uint8_t botao, uint32_t ms) {
    if (acabou) return;
    bool ok = botao == B_OK || botao == B_ENC_SW;
    int32_t e = 0;
    switch (p.tipo) {
      case P_FECHA: {
        if (!ok || ms < 450) return;
        int k = maisPerto(ms, &e);
        if (k < 0) return;
        pontuar(k, abs(e) <= 85 ? 100 : abs(e) <= 165 ? 62 : 0);     // apertou na finta: já era
        som(resolvido(k) && (acertos >> k & 1) ? 2100 : 200, 50);
        break;
      }
      case P_RITMO: {
        if (!ok || ms < 450) return;
        int k = maisPerto(ms, &e);
        if (k < 0) return;
        if (abs(e) <= 170) pontuar(k, abs(e) <= 80 ? 100 : 62);
        else soma -= 22;                                              // bater à toa custa
        break;
      }
      case P_SEQUENCIA: {
        if (ms < suaVez() - 60) return;
        int qual = botao == B_CIMA ? 0 : botao == B_BAIXO ? 1 : ok ? 2 : botao == B_VOLTAR ? 3 : -1;
        if (qual < 0) return;
        uint8_t certo = ev[p.jeito ? n - 1 - passo : passo].v;
        tocarBotao(qual);
        if (qual != certo) { erros |= 1 << passo; terminar(60.0f * passo / p.vezes); return; }
        acertos |= 1 << passo;
        passo++;
        if (passo >= n) terminar(100);
        break;
      }
      case P_SILENCIO: {
        uint8_t k = 0;
        if (ouvindo(ms, &k) == 2) flagrado(k, ms);
        break;
      }
      case P_BARRA: {
        if (!ok || ms < 120) return;
        pontuar(passo, porDistancia(fabsf(cursorDaBarra(ms) - alvo(ms)) * 2));   // zona vale em % de meia barra
        medidor = cursorDaBarra(ms);
        som(acertos >> passo & 1 ? 1900 : 400, 30);
        passo++;
        if (passo >= p.vezes) terminar(soma / p.vezes);
        break;
      }
      case P_MIRA:
      case P_CEGO:
        if (!ok || ms < 300) return;
        terminar(porDistancia(fabsf(pos - alvo(ms))));
        break;
      case P_FORCA:
        if (!ok || medidor < 1) return;
        terminar(porDistancia(fabsf(medidor - alvo(ms))));
        break;
      default: break;
    }
  }
  void tocarBotao(uint8_t qual) {
    const uint16_t NOTA[] = { 784, 523, 659, 392 };                    // cima, baixo, ok, voltar
    som(NOTA[qual & 3], 170);
  }

  // ---------------------------------------------------------------- o tempo passa
  void andar(uint32_t ms) {
    if (acabou) return;
    float dt = ms > ultimo ? min((uint32_t)200, ms - ultimo) / 1000.0f : 0;
    uint32_t antes = ultimo;
    if (ms > ultimo) ultimo = ms;
    auto passou = [&](uint32_t t) { return antes < t && ms >= t; };

    if (vel != 0) {
      pos = constrain(pos + vel * dt, 0.0f, 100.0f);
      vel *= max(0.0f, 1 - 3.2f * dt);
      if (fabsf(vel) < 1 || pos <= 0 || pos >= 100) vel = 0;
    }
    switch (p.tipo) {
      case P_FECHA:
        for (uint8_t k = 0; k < n; k++) if (!ev[k].v && ms > (uint32_t)ev[k].t + 170) pontuar(k, 0);
        break;
      case P_LADO:
        for (uint8_t k = 0; k < n; k++) {
          if (passou(ev[k].t)) som(ev[k].v ? 1250 : 850, 40);
          if (ms > (uint32_t)ev[k].t + p.ritmo * 9 / 10) pontuar(k, 0);
        }
        break;
      case P_DESVIO:
        if (ms > 500) pos = constrain(pos + puxao(ms) * dt, 0.0f, 100.0f);
        for (uint8_t k = 0; k < n; k++)
          if (ms >= ev[k].t && !resolvido(k)) {
            bool salvo = fabsf(pos - ev[k].v) <= p.zona;
            pontuar(k, salvo ? 100 : 0);
            som(salvo ? 1400 : 190, salvo ? 25 : 120);
          }
        break;
      case P_MANIVELA:
        medidor = max(0.0f, medidor - 7 * dt);
        break;
      case P_FORCA:
        if (medidor > 0) medidor = max(0.0f, medidor - 16 * dt);
        break;
      case P_SEQUENCIA:
        for (uint8_t k = 0; k < n; k++) if (passou(ev[k].t)) tocarBotao(ev[k].v);
        break;
      case P_RITMO:
        for (uint8_t k = 0; k < n; k++) {
          if (passou(ev[k].t)) som(ev[k].v ? 1300 : 900, 30);
          if (!ev[k].v && ms > (uint32_t)ev[k].t + 175) pontuar(k, 0);
        }
        break;
      case P_SINTONIA:
        if (ms > 800) {
          total += dt;
          if (fabsf(pos - alvo(ms)) <= p.zona) dentro += dt;
        }
        break;
      case P_SILENCIO:
        for (uint8_t k = 0; k < n; k++) if (passou(ev[k].t - 380)) som(620, 70);
        break;
      case P_CEGO: {
        // o bip aperta e afina perto do alvo
        float longe = fabsf(pos - alvo(ms));
        if (ms - (uint32_t)dentro >= 70 + longe * 8) { dentro = ms; som(2200 - longe * 18, 18); }
        break;
      }
      default: break;
    }
    if (ms >= dura) terminar(notaAgora());
  }
};

// ============================================================================
// DESENHO: um só para as duas telas. A prova é desenhada em 128 x 48 pontos.
// Cada placa diz como pintar uma caixa, uma bola, um triângulo e um texto.
// ============================================================================
enum CorProva : uint8_t { CP_FUNDO, CP_FRACA, CP_NORMAL, CP_FAIXA, CP_BOA, CP_RUIM, CP_VOCE };

static inline int px(float pos) { return 4 + (int)(pos * 1.2f); }      // 0 a 100 vira 4 a 124

template <class T> void setaProva(T& t, int x, int y, int lado, int tam, uint8_t cor) {
  t.tri(x + lado * tam, y, x - lado * tam / 2, y - tam, x - lado * tam / 2, y + tam, cor);
}

template <class T> void simboloProva(T& t, uint8_t qual, int x, int y, int r, uint8_t cor) {
  if (qual == 0)      t.tri(x, y - r, x - r, y + r / 2, x + r, y + r / 2, cor);      // cima
  else if (qual == 1) t.tri(x, y + r, x - r, y - r / 2, x + r, y - r / 2, cor);      // baixo
  else if (qual == 2) t.bola(x, y, r * 3 / 4, cor);                                  // ok
  else {                                                                              // voltar
    t.tri(x - r, y, x, y - r, x, y + r, cor);
    t.caixa(x, y - r / 3, r, r * 2 / 3, cor);
  }
}

template <class T> void placarProva(T& t, const Jogo& j) {
  int quantos = 0, i = 0;
  for (uint8_t k = 0; k < j.n; k++) if (j.p.tipo == P_DESVIO || j.p.tipo == P_LADO || !j.ev[k].v) quantos++;
  for (uint8_t k = 0; k < j.n; k++) {
    if (!(j.p.tipo == P_DESVIO || j.p.tipo == P_LADO) && j.ev[k].v) continue;
    int x = 64 - quantos * 4 + i++ * 8;
    if (j.acertos >> k & 1)    t.caixa(x, 45, 6, 3, CP_BOA);
    else if (j.erros >> k & 1) t.caixa(x + 2, 46, 2, 1, CP_RUIM);
    else                       t.caixa(x, 46, 6, 1, CP_FRACA);
  }
}

template <class T> void desenharProva(T& t, const Jogo& j, uint32_t ms) {
  const Prova& p = j.p;
  bool escuro = p.efeito & EF_ESCURO;
  if (j.acabou) {
    t.texto(64, 16, j.estourou ? "ESTOUROU!" : j.nota >= NOTA_OTIMA ? "PERFEITO!" : j.nota >= NOTA_BOA ? "BOM" : "ERROU!", 2,
            j.nota >= NOTA_OTIMA ? CP_BOA : j.nota >= NOTA_BOA ? CP_NORMAL : CP_RUIM);
    return;
  }
  switch (p.tipo) {
    case P_FECHA: {
      float f = j.falta(ms);
      int d = 7 + (int)(f * 52);
      bool agora = f < 0.09f;
      t.bola(64, 21, 6, agora ? CP_BOA : CP_FAIXA);
      t.caixa(64 - d - 5, 2, 5, 38, agora ? CP_BOA : CP_NORMAL);
      t.caixa(64 + d, 2, 5, 38, agora ? CP_BOA : CP_NORMAL);
      if (p.vezes > 1) placarProva(t, j);
      break;
    }
    case P_LADO:
      for (uint8_t k = 0; k < j.n; k++) {
        uint32_t fim = j.ev[k].t + p.ritmo * 86 / 100;
        if (ms < j.ev[k].t || ms > fim) continue;
        int lado = j.ev[k].v ? 1 : -1;
        float x = (float)(ms - j.ev[k].t) / (fim - j.ev[k].t);
        if (p.jeito) {                                        // a palavra mente
          t.texto(64, 14, lado > 0 ? "DIREITA" : "ESQUERDA", 2, j.resolvido(k) ? CP_FRACA : CP_NORMAL);
        } else {
          int gx = 64 + lado * (58 - (int)(x * 46));          // três garras vindo
          uint8_t cor = j.acertos >> k & 1 ? CP_BOA : j.erros >> k & 1 ? CP_RUIM : CP_NORMAL;
          for (int g = -1; g <= 1; g++) setaProva(t, gx, 20 + g * 13, -lado, 7, cor);
          t.bola(64, 20, 4, CP_FAIXA);
        }
        t.caixa(4, 40, (int)(120 * (1 - x)), 2, CP_FRACA);
      }
      placarProva(t, j);
      break;
    case P_DESVIO: {
      const uint32_t QUEDA = 1250;
      int alto = escuro ? 14 : 0;                             // no escuro só dá para ver de perto
      for (uint8_t k = 0; k < j.n; k++) {
        if (ms > j.ev[k].t || ms + QUEDA < j.ev[k].t) continue;
        int y = 36 - (int)((j.ev[k].t - ms) * 38 / QUEDA);
        if (y < alto) continue;
        int a = px(j.ev[k].v - p.zona) - 3, b = px(j.ev[k].v + p.zona) + 3;
        if (a > 0) t.caixa(0, y, a, 4, CP_RUIM);
        if (b < 128) t.caixa(b, y, 128 - b, 4, CP_RUIM);
      }
      float puxa = j.puxao(ms);
      if (p.jeito == 1) for (int x = 0; x < 136; x += 16)     // os dentes da esteira
        t.caixa(((x + (int)(ms * puxa / 1000 * 1.2f)) % 128 + 128) % 128, 43, 7, 1, CP_FRACA);
      if (p.jeito == 2) t.bola(64, 41, 3 + (ms / 200) % 3, CP_FRACA);
      t.caixa(px(j.pos) - 4, 36, 9, 6, CP_VOCE);
      placarProva(t, j);
      break;
    }
    case P_MANIVELA:
    case P_ESMAGA: {
      t.borda(4, 32, 120, 12, CP_NORMAL);
      t.caixa(6, 34, (int)(j.medidor * 1.16f), 8, p.tipo == P_ESMAGA ? CP_RUIM : CP_BOA);
      int vai = (ms / 90) % 5 * 3;
      if (p.tipo == P_MANIVELA && p.jeito == 1) {
        setaProva(t, 34 - vai / 2, 15, -1, 9, j.lado < 0 ? CP_FRACA : CP_NORMAL);
        setaProva(t, 94 + vai / 2, 15, 1, 9, j.lado > 0 ? CP_FRACA : CP_NORMAL);
      } else {
        int d = j.direcao(ms);
        for (int k = -1; k <= 1; k++) setaProva(t, 64 + k * 26 + d * vai, 15, d, 9, CP_NORMAL);
      }
      break;
    }
    case P_SEQUENCIA:
      if (ms < j.suaVez()) {
        for (uint8_t k = 0; k < j.n; k++) {
          if (ms >= j.ev[k].t && ms < (uint32_t)j.ev[k].t + p.ritmo * 78 / 100) simboloProva(t, j.ev[k].v, 64, 18, 16, CP_NORMAL);
          t.caixa(64 - j.n * 5 + k * 10, 42, 7, 3, ms >= j.ev[k].t ? CP_FAIXA : CP_FRACA);
        }
      } else {
        t.texto(64, 2, "SUA VEZ", 1, CP_BOA);
        int largo = j.n > 5 ? 19 : 23;
        for (uint8_t k = 0; k < j.n; k++) {
          int x = 64 - (j.n - 1) * largo / 2 + k * largo;
          uint8_t qual = j.ev[p.jeito ? j.n - 1 - k : k].v;
          if (k < j.passo) simboloProva(t, qual, x, 26, 8, CP_BOA);
          else t.borda(x - 7, 19, 15, 15, k == j.passo ? CP_NORMAL : CP_FRACA);
        }
        uint32_t resta = j.dura > ms ? j.dura - ms : 0;
        t.caixa(4, 45, (int)(120 * resta / (j.dura - j.suaVez())), 2, CP_FRACA);
      }
      break;
    case P_RITMO: {
      t.caixa(0, 20, 128, 1, CP_FRACA);
      bool bate = false;
      for (uint8_t k = 0; k < j.n; k++) {
        int x = 26 + (int)(((int32_t)j.ev[k].t - (int32_t)ms) * 0.062f);
        if (x < -8 || x > (escuro ? 74 : 134)) continue;
        if (j.resolvido(k) && (j.acertos >> k & 1)) { if (x > 8) t.borda(x - 6, 14, 13, 13, CP_BOA); continue; }
        if (abs(x - 26) < 5) bate = true;
        if (j.ev[k].v) t.borda(x - 5, 15, 11, 11, CP_FRACA);
        else t.bola(x, 20, 6, j.erros >> k & 1 ? CP_RUIM : CP_NORMAL);
      }
      t.caixa(24, 2, 2, 36, bate ? CP_BOA : CP_FAIXA);
      t.caixa(28, 2, 2, 36, bate ? CP_BOA : CP_FAIXA);
      placarProva(t, j);
      break;
    }
    case P_SINTONIA: {
      float c = j.alvo(ms);
      bool bom = fabsf(j.pos - c) <= p.zona;
      t.caixa(px(c - p.zona), 6, (int)(p.zona * 2.4f), 26, bom ? CP_BOA : CP_FAIXA);
      for (int x = 4; x <= 124; x += 6) t.caixa(x, 34, 1, (x - 4) % 30 ? 3 : 6, CP_FRACA);
      t.caixa(px(j.pos) - 1, 0, 3, 40, CP_VOCE);
      if (!bom) for (int k = 0; k < 9; k++) t.caixa((j.sorte(k + ms / 60) >> 3) % 128, (j.sorte(k + 40 + ms / 60) >> 3) % 34, 3, 1, CP_NORMAL);
      t.caixa(4, 45, j.total > 0 ? (int)(120 * j.dentro / (p.vezes - 0.8f)) : 0, 3, CP_BOA);
      break;
    }
    case P_SILENCIO: {
      uint8_t k = 0, ouve = j.ouvindo(ms, &k);
      t.caixa(0, 43, 128, 1, CP_FRACA);
      t.borda(112, 22, 13, 21, CP_BOA);                       // a porta
      int x = 6 + (int)(j.medidor * 1.02f);
      t.bola(x, 29, 3, CP_NORMAL);
      t.caixa(x - 2, 33, 5, 9, CP_NORMAL);
      if (ouve == 2) {
        bool pego = j.erros >> k & 1;
        t.texto(64, 4, pego ? "TE OUVIU!" : "PARADO!", 2, CP_RUIM);
      } else if (ouve == 1) t.texto(64, 6, "...", 2, CP_FAIXA);
      else t.texto(64, 8, "GIRE", 1, CP_BOA);
      break;
    }
    case P_BARRA: {
      float c = j.alvo(ms), z = p.zona / 2.0f, x = j.cursorDaBarra(ms);
      t.borda(3, 9, 122, 26, CP_NORMAL);
      t.caixa(px(c - z * 2.4f), 11, (int)(z * 5.76f), 22, CP_FRACA);
      t.caixa(px(c - z), 11, (int)(z * 2.4f), 22, CP_FAIXA);
      bool some = p.jeito == 2 && fabsf(x - 50) < 27;
      if (!some) t.caixa(px(x) - 2, 4, 4, 36, CP_VOCE);
      if (p.vezes > 1) for (uint8_t k = 0; k < p.vezes; k++) t.caixa(54 + k * 12, 44, 8, 3, j.acertos >> k & 1 ? CP_BOA : j.erros >> k & 1 ? CP_RUIM : CP_FRACA);
      break;
    }
    case P_MIRA: {
      int c = px(j.alvo(ms)), m = px(j.pos);
      t.bola(c, 20, 9, CP_FAIXA);
      t.bola(c, 20, 4, CP_FUNDO);
      t.caixa(m - 1, 2, 2, 12, CP_VOCE);
      t.caixa(m - 1, 26, 2, 12, CP_VOCE);
      t.caixa(m - 14, 19, 8, 2, CP_VOCE);
      t.caixa(m + 6, 19, 8, 2, CP_VOCE);
      t.caixa(4, 45, (int)(120 * (1 - (float)ms / j.dura)), 2, CP_FRACA);
      break;
    }
    case P_FORCA: {
      float c = j.alvo(ms);
      t.borda(3, 14, 122, 20, CP_NORMAL);
      t.caixa(px(c - p.zona), 16, (int)(p.zona * 2.4f), 16, CP_FAIXA);
      t.caixa(5, 22, (int)(j.medidor * 1.18f), 5, j.medidor > c + p.zona ? CP_RUIM : CP_VOCE);
      t.caixa(124, 10, 2, 28, CP_RUIM);
      t.caixa(4, 45, (int)(120 * (1 - (float)ms / j.dura)), 2, CP_FRACA);
      break;
    }
    case P_CEGO: {
      float perto = 1 - min(1.0f, fabsf(j.pos - j.alvo(ms)) / 70);
      for (int k = 0; k < 9; k++) {                          // o sinal cresce perto do alvo
        int h = 2 + (int)(perto * perto * 30 * (0.55f + (j.sorte(k + ms / 90) & 255) / 560.0f));
        t.caixa(20 + k * 10, 34 - h, 7, h, perto > 0.86f ? CP_BOA : CP_NORMAL);
      }
      t.caixa(4, 39, 120, 1, CP_FRACA);
      t.caixa(px(j.pos) - 2, 36, 5, 7, CP_VOCE);
      t.caixa(4, 46, (int)(120 * (1 - (float)ms / j.dura)), 1, CP_FRACA);
      break;
    }
  }
}
