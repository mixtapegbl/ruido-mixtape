# RUÍDO — trilhas originais da Área 1 (Fábrica), geradas por código.
# Saída: WAV PCM 16 bits, 22050 Hz, mono (o formato do cartão SD).
# Cada faixa fecha em loop: o que passa do fim volta para o começo.

import numpy as np
import wave

TAXA = 22050
rng = np.random.default_rng(1313)


def nota(midi):
    return 440.0 * 2 ** ((midi - 69) / 12)


def salvar(nome, sinal, pico=0.6):
    sinal = sinal / np.max(np.abs(sinal)) * pico
    dados = (sinal * 32767).astype(np.int16)
    with wave.open(nome, "wb") as w:
        w.setnchannels(1)
        w.setsampwidth(2)
        w.setframerate(TAXA)
        w.writeframes(dados.tobytes())


def somar_em_loop(pista, som, inicio):
    # coloca "som" a partir de "inicio"; o que passar do fim volta para o começo
    n = len(pista)
    for i in range(0, len(som), n):
        trecho = som[i:i + n]
        a = (inicio + i) % n
        fim = a + len(trecho)
        if fim <= n:
            pista[a:fim] += trecho
        else:
            corte = n - a
            pista[a:] += trecho[:corte]
            pista[:fim - n] += trecho[corte:]


def freq_em_loop(f, duracao):
    # ajusta a frequência para fechar um número inteiro de ciclos no loop (sem estalo)
    return round(f * duracao) / duracao


def passa_baixa(x, corte):
    # filtro simples de um polo (deixa o som mais "abafado")
    a = np.exp(-2 * np.pi * corte / TAXA)
    y = np.empty_like(x)
    acc = 0.0
    for i in range(len(x)):
        acc = (1 - a) * x[i] + a * acc
        y[i] = acc
    return y


def passa_baixa_loop(x, corte):
    # igual ao passa_baixa, mas o começo continua do fim (o loop não estala)
    dobro = passa_baixa(np.concatenate([x, x]), corte)
    return dobro[len(x):]


def envelope(dur, ataque, queda):
    t = np.arange(int(dur * TAXA)) / TAXA
    env = np.minimum(1.0, t / max(ataque, 1e-4)) * np.exp(-t / queda)
    return env


def prensa(forca=1.0):
    # batida grave de prensa hidráulica: seno que cai de 110 Hz para 38 Hz
    dur = 0.45
    t = np.arange(int(dur * TAXA)) / TAXA
    f = 38 + 72 * np.exp(-t * 18)
    fase = 2 * np.pi * np.cumsum(f) / TAXA
    corpo = np.sin(fase) * np.exp(-t * 7)
    estalo = rng.standard_normal(len(t)) * np.exp(-t * 90) * 0.35
    return np.tanh((corpo + estalo) * 1.8) * forca


def metal(base=523.0, dur=0.9, forca=1.0):
    # pancada metálica: parciais fora de escala (soa como chapa de ferro)
    t = np.arange(int(dur * TAXA)) / TAXA
    som = np.zeros_like(t)
    for mult, ganho, queda in [(1.0, 1.0, 0.45), (2.27, 0.6, 0.30), (3.58, 0.45, 0.22), (4.89, 0.3, 0.15), (6.41, 0.2, 0.10)]:
        som += ganho * np.sin(2 * np.pi * base * mult * t + rng.uniform(0, 6.28)) * np.exp(-t / queda)
    som += rng.standard_normal(len(t)) * np.exp(-t * 60) * 0.5
    return som * forca * 0.35


def vapor(dur=0.18, forca=1.0):
    # chiado curto de vapor (faz o papel do chimbal)
    n = int(dur * TAXA)
    ruido = rng.standard_normal(n)
    agudo = ruido - passa_baixa(ruido, 3000)
    return agudo * envelope(dur, 0.005, dur / 3) * forca * 0.25


def pulso_8bit(f, dur, largura=0.125, volume=1.0, vibrato=True):
    # onda de pulso estilo console antigo
    t = np.arange(int(dur * TAXA)) / TAXA
    if vibrato:
        f = f * (1 + 0.006 * np.sin(2 * np.pi * 5.5 * t) * np.minimum(1, t / 0.3))
    fase = np.cumsum(np.ones_like(t) * f) / TAXA
    onda = np.where((fase % 1.0) < largura, 1.0, -1.0)
    env = np.minimum(1, t / 0.01) * np.minimum(1, (dur - t) / 0.05)
    return onda * env * volume


# =============================================================================
# FAIXA 1 · fabrica.wav — exploração (84 BPM, 16 compassos)
# =============================================================================
def fabrica():
    bpm = 84
    tempo = 60 / bpm
    compassos = 16
    dur = compassos * 4 * tempo
    n = int(round(dur * TAXA))
    dur = n / TAXA
    t = np.arange(n) / TAXA
    pista = np.zeros(n)

    # zumbido das máquinas: duas serras graves desafinadas + respiração lenta
    for f, ganho in [(55.0, 0.5), (55.35, 0.5), (110.2, 0.18)]:
        f = freq_em_loop(f, dur)
        serra = 2 * ((t * f) % 1.0) - 1
        pista += serra * ganho
    pista = passa_baixa_loop(pista, 260)
    respira = 0.75 + 0.25 * np.sin(2 * np.pi * freq_em_loop(1 / (8 * tempo), dur) * t)
    pista *= respira * 0.55

    # prensa nos tempos 1 e 3 (o "coração" da fábrica)
    for c in range(compassos):
        for b in (0, 2):
            somar_em_loop(pista, prensa(1.0 if b == 0 else 0.7), int((c * 4 + b) * tempo * TAXA))

    # vapor no contratempo
    for c in range(compassos):
        for b in range(4):
            somar_em_loop(pista, vapor(forca=0.8 if b % 2 else 0.45), int((c * 4 + b + 0.5) * tempo * TAXA))

    # chapa de metal no tempo 4 de cada 2 compassos (às vezes mais grave)
    for c in range(1, compassos, 2):
        base = 523.0 if c % 4 == 1 else 392.0
        somar_em_loop(pista, metal(base, forca=0.9), int((c * 4 + 3) * tempo * TAXA))

    # melodia 8 bits, frígio em Lá (a escala "de terror": Lá, Si bemol, Dó, Ré, Mi, Fá, Sol)
    frase = [
        (57, 2), (58, 1), (60, 1), (57, 4),
        (64, 2), (65, 1), (64, 1), (58, 4),
        (57, 2), (58, 1), (60, 1), (63, 2), (62, 2),
        (58, 3), (57, 5),
    ]
    pos = 8 * 4  # a melodia entra na metade (compasso 9) e volta no loop
    for midi, tempos in frase:
        somar_em_loop(pista, pulso_8bit(nota(midi), tempos * tempo * 0.92, 0.125, 0.16), int(pos * tempo * TAXA))
        pos += tempos

    # eco curto metálico em tudo (corredor de galpão)
    atraso = int(0.19 * TAXA)
    eco = np.roll(pista, atraso) * 0.28
    pista = pista + eco

    return pista


# =============================================================================
# FAIXA 2 · chefe.wav — Núcleo da fábrica (132 BPM, 16 compassos)
# =============================================================================
def chefe():
    bpm = 132
    tempo = 60 / bpm
    compassos = 16
    dur = compassos * 4 * tempo
    n = int(round(dur * TAXA))
    dur = n / TAXA
    t = np.arange(n) / TAXA
    pista = np.zeros(n)

    # baixo em colcheias: Lá grave com saltos de trítono (Mi bemol)
    raizes = [33, 33, 33, 39, 33, 33, 36, 39]  # uma raiz por compasso, repetindo
    for c in range(compassos):
        raiz = raizes[c % len(raizes)]
        for k in range(8):
            midi = raiz + (12 if k % 2 else 0)
            somar_em_loop(pista, pulso_8bit(nota(midi), tempo / 2 * 0.9, 0.5, 0.38, vibrato=False), int((c * 4 + k / 2) * tempo * TAXA))
    pista = passa_baixa_loop(pista, 900)

    # prensa em todos os tempos
    for c in range(compassos):
        for b in range(4):
            somar_em_loop(pista, prensa(1.1), int((c * 4 + b) * tempo * TAXA))

    # metal nos tempos 2 e 4 (faz o papel da caixa)
    for c in range(compassos):
        for b in (1, 3):
            somar_em_loop(pista, metal(660.0, dur=0.5, forca=1.1), int((c * 4 + b) * tempo * TAXA))

    # vapor em semicolcheias
    for c in range(compassos):
        for k in range(16):
            somar_em_loop(pista, vapor(0.08, 0.55 if k % 2 else 0.3), int((c * 4 + k / 4) * tempo * TAXA))

    # sirene de alarme: sobe e desce a cada 2 compassos
    f_lfo = freq_em_loop(1 / (8 * tempo), dur)
    f_sirene = 620 + 260 * np.sin(2 * np.pi * f_lfo * t)
    fase = 2 * np.pi * np.cumsum(f_sirene) / TAXA
    pista += np.sin(fase) * 0.10

    # melodia que sobe: Lá, Dó, Mi bemol, Ré (trítono no meio = tensão)
    frase = [(69, 2), (72, 2), (75, 3), (74, 1), (69, 2), (72, 2), (70, 4)]
    for volta in (0, 8):
        pos = volta * 4
        for midi, tempos in frase:
            somar_em_loop(pista, pulso_8bit(nota(midi), tempos * tempo * 0.9, 0.25, 0.22), int(pos * tempo * TAXA))
            pos += tempos

    # saturação leve (som "sujo" de máquina no limite)
    return np.tanh(pista * 1.4)


if __name__ == "__main__":
    import sys
    pasta = sys.argv[1] if len(sys.argv) > 1 else "."
    for nome, funcao in [("fabrica.wav", fabrica), ("chefe.wav", chefe)]:
        sinal = funcao()
        salvar(f"{pasta}/{nome}", sinal)
        print(f"{nome}: {len(sinal) / TAXA:.1f} s")
