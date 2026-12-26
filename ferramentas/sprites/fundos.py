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


def radio():
    t = Tela(240, 176, 17)
    t.cor[:] = [0.03, 0.02, 0.03]
    # parede de espuma acústica, com pedaços faltando
    for linha in range(8):
        for col in range(12):
            x, y = col * 20, linha * 18
            if t.rng.random() < 0.10:
                continue
            t.pinta(t.forma([(x + 1, y + 1), (x + 19, y + 1), (x + 10, y + 9)], 0.4, lisa=False), "podre", 4, 0.8, 2, luz=-0.05, manchas=0.8, cor_mancha="#0c0608", sombra=0, contraluz=0)
            t.pinta(t.forma([(x + 1, y + 17), (x + 19, y + 17), (x + 10, y + 9)], 0.4, lisa=False), "tecido", 4, 0.8, 2, luz=-0.02, manchas=0.8, cor_mancha="#0c0608", sombra=0, contraluz=0)
    # vidro da técnica, trincado, com alguém atrás
    t.pinta(t.forma([(52, 14), (188, 14), (188, 78), (52, 78)], 0.5, lisa=False), "ferro", 6, 0.8, 2, luz=-0.05, molhado=0.2, contraluz=0)
    t.mistura(t.forma([(58, 20), (182, 20), (182, 72), (58, 72)], lisa=False), "#0c1c20", 1)
    for x in (84, 122, 158):
        t.mistura(t.elipse(x, 46, 8, 11) | t.forma([(x - 17, 74), (x - 10, 58), (x + 10, 58), (x + 17, 74)]), "#020406", 0.9, 1.2)
        t.mistura(t.elipse(x - 3, 45, 1.1) | t.elipse(x + 3, 45, 1.1), "#c8e0d8", 0.8, 0.4)
    for q in ([(120, 20), (108, 38), (124, 50), (110, 72)], [(108, 38), (84, 44), (58, 36)], [(124, 50), (150, 46), (182, 58)]):
        t.linha(q, "#a8c0c4", 0.9, 0.5, 0.7)
    # a luz de NO AR
    t.pinta(t.forma([(94, 2), (146, 2), (146, 13), (94, 13)], 0.4, lisa=False), "gengiva", 4, 0.3, luz=0.35, sombra=0.2, contraluz=0)
    for i in range(6):
        y = 138 + i * 8
        t.pinta(t.forma([(-4, y), (244, y), (244, y + 9), (-4, y + 9)], 0.6, lisa=False), "couro", 5, 1.4, 3, luz=-0.04, molhado=0.2, manchas=1, cor_mancha="#1c060a", sombra=0.3, contraluz=0)
    for q in ([(0, 150), (60, 142), (110, 156), (170, 146), (240, 158)], [(20, 176), (70, 160), (140, 170), (210, 160)]):
        t.pinta(t.tubo(q, 4, 4, 0.6), "plastico", 2, 0.2, molhado=0.5, contraluz=0)
    return termina(t, 120, 12, "#d02018", 0.42, 0.72)


def catedral():
    t = Tela(240, 176, 29)
    t.cor[:] = [0.02, 0.015, 0.03]
    for linha in range(12):
        for col in range(-1, 8):
            x, y = col * 34 + (linha % 2) * 17, linha * 13
            t.pinta(t.forma([(x + 1, y + 1), (x + 32, y + 1), (x + 32, y + 12), (x + 1, y + 12)], 0.8, lisa=False), "tecido", 5, 1.8, 2.5, luz=t.rng.uniform(-0.05, 0.05), manchas=0.7, cor_mancha="#0c0608", sombra=0.2, contraluz=0)
    # vitral quebrado
    arco = [(82, 124), (82, 56), (92, 28), (120, 4), (148, 28), (158, 56), (158, 124)]
    t.pinta(t.forma([(76, 128), (76, 54), (88, 22), (120, -4), (152, 22), (164, 54), (164, 128)], 0.6), "osso", 5, 1.2, 2.5, luz=-0.12, manchas=0.8, cor_mancha="#1c0c0c", contraluz=0)
    v = t.forma(arco)
    t.mistura(v, "#100408", 1)
    cores = ["#a01810", "#c04a10", "#5c1040", "#1c4a6a", "#8a1010", "#b08018"]
    pts = [(t.rng.uniform(82, 158), t.rng.uniform(6, 124)) for _ in range(46)]
    yy, xx = np.mgrid[0:t.H, 0:t.W]
    dist = np.stack([(xx / S - a) ** 2 + (yy / S - b) ** 2 for a, b in pts])
    dono = dist.argmin(0)
    ord2 = np.sort(dist, 0)[:2]
    risco = (np.sqrt(ord2[1]) - np.sqrt(ord2[0])) < 1.5
    for i in range(len(pts)):
        if t.rng.random() < 0.13:
            continue
        t.mistura(v & (dono == i) & ~risco, cores[i % 6], 0.85)
    # colunas
    for x in (28, 212):
        t.pinta(t.tubo([(x, -10), (x, 160)], 30, 30, 0.6, lisa=False), "osso", 14, 1.6, 3, luz=-0.14, manchas=1, cor_mancha="#1c0c0c", contraluz=0)
        for dx in (-8, 0, 8):
            t.linha([(x + dx, 0), (x + dx, 150)], "#050304", 2.6, forca=0.7, borrado=0.6)
    # velas
    for x, y in ((56, 134), (66, 128), (176, 130), (186, 136)):
        t.pinta(t.tubo([(x, y), (x, y + 16)], 6, 7, 0.6), "osso", 3, 0.8, luz=0.05, contraluz=0)
        t.mistura(t.elipse(x, y - 4, 2, 4.4), "#ffe090", 1, 0.5)
        t.brilho(x, y - 3, 26, "#ff9020", 0.6)
    t.pinta(t.forma([(-4, 146), (244, 146), (250, 180), (-10, 180)], 0.6, lisa=False), "vinho", 14, 1.4, 4, luz=-0.03, molhado=0.25, manchas=0.8, cor_mancha="#08040a", sombra=0.4, contraluz=0)
    for x in (30, 75, 120, 165, 210):
        t.linha([(120 + (x - 120) * 0.9, 146), (120 + (x - 120) * 1.5, 176)], "#050204", 1.6, forca=0.7)
    return termina(t, 120, 60, "#c03018", 0.26, 0.74)


def nucleo():
    t = Tela(240, 176, 41)
    t.cor[:] = [0.03, 0.015, 0.01]
    # paredão de alto-falantes
    for linha in range(4):
        for col in range(6):
            x, y = 20 + col * 40, 18 + linha * 38
            t.pinta(t.forma([(x - 19, y - 18), (x + 19, y - 18), (x + 19, y + 18), (x - 19, y + 18)], 0.4, lisa=False), "plastico", 5, 1.2, 2.5, luz=0.02, molhado=0.2, manchas=0.8, cor_mancha="#2c0c04", sombra=0.2, contraluz=0)
            t.pinta(t.elipse(x, y, 15.5, 14.5), "ferro", 3, 0.3, molhado=0.4, sombra=0.2, contraluz=0)
            t.pinta(t.elipse(x, y, 13, 12), "goela", 9, 0.8, luz=0.0, molhado=0.3, sombra=0.2, contraluz=0)
            if t.rng.random() < 0.30:
                t.olho(x, y, 5, "#ff7a10", "fenda", olha=((120 - x) / 120, 0.3))
            else:
                t.pinta(t.elipse(x, y, 5, 4.6), "plastico", 4, 0.3, luz=0.05, molhado=0.7, sombra=0.3, contraluz=0)
    # cabos escorrendo pela parede
    for i in range(11):
        x = t.rng.uniform(0, 240)
        q = [(x, -8), (x + t.rng.normal(0, 14), 50), (x + t.rng.normal(0, 18), 105), (x + t.rng.normal(0, 26), 164)]
        t.pinta(t.tubo(q, 6, 5, 0.8), ["gengiva", "plastico", "vinho"][i % 3], 3, 0.5, molhado=0.7, contraluz=0)
    # chão de grade com a brasa por baixo
    t.mistura(t.forma([(-4, 146), (244, 146), (244, 180), (-4, 180)], lisa=False), "#a03408", 0.95, 1)
    for i in range(5):
        t.pinta(t.forma([(-4, 146 + i * 8), (244, 146 + i * 8), (244, 150.6 + i * 8), (-4, 150.6 + i * 8)], 0.3, lisa=False), "ferro", 2, 0.6, 2, luz=-0.06, sombra=0.3, contraluz=0)
    for i in range(-8, 9):
        t.pinta(t.forma([(120 + i * 15 - 2, 146), (120 + i * 15 + 2, 146), (120 + i * 25 + 3, 180), (120 + i * 25 - 3, 180)], 0.2, lisa=False), "ferro", 2, 0.4, 2, luz=-0.06, sombra=0.3, contraluz=0)
    return termina(t, 120, 150, "#ff5a10", 0.36, 0.72)


if __name__ == "__main__":
    import sys
    for n, faz in enumerate((fabrica, esgoto, radio, catedral, nucleo), 1):
        faz().save(sys.argv[1] + f"/fundo{n}.png")
        print("fundo", n)
