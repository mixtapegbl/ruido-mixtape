# RUÍDO — fundos da batalha (240 x 176), arte original da MIXTAPE.
# Ficam escuros e um pouco desfocados de propósito: quem aparece é o monstro.

import numpy as np
from scipy import ndimage
from pincel import Tela, S


def termina(t, luz_x, luz_y, cor_luz, forca, escuro=0.62):
    t.alfa[:] = True
    t.cor = ndimage.gaussian_filter(t.cor, (0.5 * S, 0.5 * S, 0))
    t.brilho(luz_x, luz_y, 120, cor_luz, forca)
    yy, xx = np.mgrid[0:t.H, 0:t.W]
    d = np.sqrt(((xx / t.W - 0.5) * 1.5) ** 2 + ((yy / t.H - 0.48) * 1.5) ** 2)
    t.cor *= (np.clip(1.12 - d * 0.85, 0.12, 1) * escuro)[..., None]
    return t.imagem(0.01).convert("RGB")


def fabrica():
    t = Tela(240, 176, 3)
    t.cor[:] = [0.05, 0.03, 0.03]
    for linha in range(11):
        for col in range(-1, 9):
            x, y = col * 30 + (linha % 2) * 15, linha * 13
            if t.rng.random() < 0.06:
                continue
            t.pinta(t.forma([(x + 1, y + 1), (x + 28, y + 1), (x + 28, y + 11), (x + 1, y + 11)], 0.8, lisa=False), "ferrugem", 5, 1.6, 2, luz=t.rng.uniform(-0.12, 0.02), manchas=0.9, cor_mancha="#0c0808", sombra=0.2, contraluz=0)
    for x, l in ((14, 17), (38, 9), (206, 15), (228, 9)):
        t.pinta(t.tubo([(x, -10), (x, 150)], l, l, 0.4, lisa=False), "ferro", l / 2, 0.8, 2, molhado=0.3, manchas=1, cor_mancha="#4a200c", contraluz=0)
        for y in (24, 88, 132):
            t.pinta(t.forma([(x - l * 0.7, y), (x + l * 0.7, y), (x + l * 0.7, y + 7), (x - l * 0.7, y + 7)], 0.4, lisa=False), "ferrugem", 3, 0.6, 2, molhado=0.2, contraluz=0)
    for x in (70, 108, 150, 186):
        t.escorre(x, t.rng.uniform(5, 40), t.rng.uniform(50, 90), "#080404", 6, 0.7)
    for i in range(6):
        y = 138 + i * 8
        t.pinta(t.forma([(-4, y), (244, y), (244, y + 9), (-4, y + 9)], 0.5, lisa=False), "ferro", 5, 1.4, 3, luz=-0.06 + i * 0.012, molhado=0.3, manchas=1, cor_mancha="#2c120a", sombra=0.3, contraluz=0)
    return termina(t, 120, 40, "#c04a10", 0.30)


def esgoto():
    t = Tela(240, 176, 9)
    t.cor[:] = [0.02, 0.04, 0.03]
    # túnel em arcos, um dentro do outro
    for k, r in enumerate((150, 122, 97, 75, 56)):
        for i in range(17):
            a0, a1 = np.pi + i / 17 * np.pi, np.pi + (i + 0.93) / 17 * np.pi
            p = [(120 + np.cos(a) * q, 118 + np.sin(a) * q * 0.84) for a, q in ((a0, r), (a1, r), (a1, r * 0.83), (a0, r * 0.83))]
            t.pinta(t.forma(p, 0.9, lisa=False), "lodo" if t.rng.random() < 0.35 else "osso", 7, 1.8, 2.5, luz=-0.12 - k * 0.05, molhado=0.3, manchas=1, cor_mancha="#0c1a0c", sombra=0.25, contraluz=0)
    t.mistura(t.elipse(120, 118, 47, 40), "#000000", 0.96, 3)
    for x, y in ((30, 20), (72, 8), (168, 8), (206, 24), (104, 4)):
        t.pinta(t.tubo([(x, y - 14), (x + 2, y + 10), (x - 1, y + 34)], 5, 1.4, 1.4), "lodo", 2.5, 1, 2, molhado=0.7, contraluz=0)
    # água suja
    t.pinta(t.forma([(-4, 124), (244, 124), (244, 180), (-4, 180)], 0.6, lisa=False), "lodo", 30, 1.2, 5, luz=-0.12, molhado=0.7, manchas=1, cor_mancha="#141006", sombra=0.4, contraluz=0)
    for i in range(20):
        x, y = t.rng.uniform(0, 240), 128 + (i / 20) ** 1.2 * 46
        l = 14 + i * 1.6
        t.linha([(x - l, y), (x, y + 1.5), (x + l, y)], "#b9c88a", 0.9, 0.4, 0.4)
    return termina(t, 120, 70, "#3a8a40", 0.24, 0.72)


if __name__ == "__main__":
    import sys
    fabrica().save(sys.argv[1] + "/fundo1.png")
    esgoto().save(sys.argv[1] + "/fundo2.png")
