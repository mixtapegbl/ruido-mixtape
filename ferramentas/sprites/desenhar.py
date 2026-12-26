# RUÍDO — sprites originais da MIXTAPE, desenhados por código.
# Cada monstro é montado com formas simples; a sombra e o contorno saem sozinhos.
# Uso: python3 desenhar.py pasta_de_saida

import sys
import os
import numpy as np
from PIL import Image, ImageDraw
from scipy import ndimage

# cada rampa vai do mais escuro ao mais claro
RAMPAS = {
    "ferro": ["#14171c", "#2a3038", "#444d57", "#6d7780", "#a3aeb3"],
    "ferrugem": ["#2a120c", "#542012", "#8a3a18", "#b7571e", "#e08a3c"],
    "petroleo": ["#08181c", "#10313a", "#1b515b", "#2f7a80", "#62aba6"],
    "carne": ["#2b1a1c", "#573236", "#8a5550", "#b98573", "#e0b89a"],
    "sangue": ["#1e0408", "#48080f", "#7d0f16", "#b0221f", "#e2523a"],
    "laranja": ["#4a1d02", "#8f3c02", "#d06800", "#ff9800", "#ffd06a"],
    "cobre": ["#2d1209", "#612a14", "#a04f24", "#d07c3f", "#f5b878"],
    "lodo": ["#0e1a0c", "#20381a", "#3b6128", "#64903a", "#a5c462"],
    "roxo": ["#160c22", "#2f1a48", "#55307a", "#8350a8", "#bd8bd6"],
    "osso": ["#3a3226", "#6e614a", "#a5967a", "#d6c9a8", "#fbf3dc"],
    "couro": ["#1c100a", "#3a2214", "#5e3a22", "#855838", "#b08358"],
    "gas": ["#0a2420", "#12473c", "#1f7a62", "#3fbf92", "#b0ffd8"],
}

BAYER = np.array([[0, 8, 2, 10], [12, 4, 14, 6], [3, 11, 1, 9], [15, 7, 13, 5]]) / 16.0


def rgb(cor):
    return tuple(int(cor[i:i + 2], 16) for i in (1, 3, 5))


class Sprite:
    def __init__(self, lado):
        self.lado = lado
        self.cor = np.zeros((lado, lado, 3), np.uint8)
        self.cheio = np.zeros((lado, lado), bool)

    def _mascara(self, desenha):
        im = Image.new("L", (self.lado, self.lado), 0)
        desenha(ImageDraw.Draw(im))
        return np.array(im) > 127

    def pinta(self, mascara, rampa, raio=9, borda=True, brilho=0.0):
        # luz de cima e da esquerda, com pontilhado nas passagens de tom
        if not mascara.any():
            return
        tons = [rgb(c) for c in RAMPAS[rampa]]
        dist = np.minimum(ndimage.distance_transform_edt(np.pad(mascara, 1))[1:-1, 1:-1], raio) / raio
        altura = np.sqrt(np.clip(1 - (1 - dist) ** 2, 0, 1)) * raio
        altura = ndimage.gaussian_filter(altura, 0.8)
        gy, gx = np.gradient(altura)
        tam = np.sqrt(gx ** 2 + gy ** 2 + 1)
        luz = (gx * 0.55 + gy * 0.70 + 0.62) / tam
        y, x = np.mgrid[0:self.lado, 0:self.lado]
        valor = np.clip(luz * 3.1 + 0.55 + brilho, 0, 3.999)
        nivel = np.floor(valor + (BAYER[y % 4, x % 4] - 0.5) * 0.55).astype(int)
        nivel = np.clip(nivel + 1, 1, 4)
        for n in range(1, 5):
            self.cor[mascara & (nivel == n)] = tons[n]
        if borda:
            miolo = ndimage.binary_erosion(np.pad(mascara, 1))[1:-1, 1:-1]
            self.cor[mascara & ~miolo] = tons[0]
        self.cheio |= mascara

    def elipse(self, cx, cy, rx, ry, rampa, **k):
        self.pinta(self._mascara(lambda d: d.ellipse([cx - rx, cy - ry, cx + rx, cy + ry], fill=255)), rampa, **k)

    def poli(self, pontos, rampa, **k):
        self.pinta(self._mascara(lambda d: d.polygon(pontos, fill=255)), rampa, **k)

    def caixa(self, x0, y0, x1, y1, rampa, canto=0, **k):
        self.pinta(self._mascara(lambda d: d.rounded_rectangle([x0, y0, x1, y1], canto, fill=255)), rampa, **k)

    def tubo(self, pontos, grosso, rampa, **k):
        def desenha(d):
            d.line(pontos, fill=255, width=grosso, joint="curve")
            r = grosso / 2 - 0.5
            for px, py in pontos:
                d.ellipse([px - r, py - r, px + r, py + r], fill=255)
        k.setdefault("raio", max(2, grosso // 2))
        self.pinta(self._mascara(desenha), rampa, **k)

    def risco(self, pontos, cor, grosso=1):
        m = self._mascara(lambda d: d.line(pontos, fill=255, width=grosso))
        self.cor[m] = rgb(cor)
        self.cheio |= m

    def ponto(self, x, y, cor, l=1, a=1):
        self.cor[int(y):int(y) + a, int(x):int(x) + l] = rgb(cor)
        self.cheio[int(y):int(y) + a, int(x):int(x) + l] = True

    def bola(self, cx, cy, r, cor):
        m = self._mascara(lambda d: d.ellipse([cx - r, cy - r, cx + r, cy + r], fill=255))
        self.cor[m] = rgb(cor)
        self.cheio |= m

    def olho(self, cx, cy, r, cor="#ff3b22", miolo="#ffe2a0"):
        self.bola(cx, cy, r + 1, "#0a0608")
        self.bola(cx, cy, r, cor)
        self.ponto(cx - (r > 2), cy - (r > 2), miolo, 1 + (r > 2), 1 + (r > 2))

    def dentes(self, x0, x1, y, alto, passo, cor="osso", para_baixo=True):
        x = x0
        while x + passo <= x1 + 1:
            s = 1 if para_baixo else -1
            self.poli([(x, y), (x + passo - 1, y), (x + passo / 2 - 0.5, y + s * alto)], cor, raio=2)
            x += passo

    def rebites(self, pontos, claro="#a3aeb3", escuro="#14171c"):
        for x, y in pontos:
            self.ponto(x, y, claro)
            self.ponto(x + 1, y + 1, escuro)

    def imagem(self):
        # contorno preto por fora de tudo
        fora = ndimage.binary_dilation(self.cheio, np.ones((3, 3))) & ~self.cheio
        rgba = np.zeros((self.lado, self.lado, 4), np.uint8)
        rgba[self.cheio, :3] = self.cor[self.cheio]
        rgba[self.cheio, 3] = 255
        rgba[fora] = (8, 6, 10, 255)
        return Image.fromarray(rgba)


# ------------------------------------------------------------------ ÁREA 1

def rato_fio():
    s = Sprite(64)
    s.tubo([(48, 44), (57, 40), (58, 28), (50, 20), (55, 11)], 3, "cobre")
    s.caixa(51, 5, 59, 11, "ferro", canto=1, raio=3)
    s.ponto(53, 2, "#a3aeb3", 1, 3)
    s.ponto(57, 2, "#a3aeb3", 1, 3)
    for x, alto in ((34, 15), (39, 12), (44, 17)):
        s.tubo([(x, 32), (x + 2, alto + 6), (x - 1, alto)], 2, "cobre")
        s.ponto(x - 2, alto - 2, "#ffe2a0", 2, 2)
    s.elipse(38, 43, 18, 14, "couro")
    s.elipse(43, 52, 9, 7, "couro", raio=6)
    s.caixa(28, 54, 36, 58, "carne", canto=2, raio=2)
    s.caixa(42, 55, 52, 59, "carne", canto=2, raio=2)
    s.elipse(27, 25, 8, 9, "couro", raio=5)
    s.elipse(27, 26, 5, 6, "carne", raio=4, borda=False)
    s.elipse(13, 27, 6, 7, "couro", raio=5)
    s.elipse(13, 28, 3, 4, "carne", raio=3, borda=False)
    s.poli([(30, 32), (24, 28), (12, 31), (3, 42), (4, 47), (12, 51), (24, 51), (31, 44)], "couro", raio=8, brilho=0.3)
    s.elipse(4, 42, 2, 2, "sangue", raio=2)
    s.olho(18, 37, 3)
    s.olho(9, 38, 1)
    s.poli([(5, 47), (20, 48), (15, 55), (7, 53)], "sangue", raio=3)
    s.ponto(6, 47, "#fbf3dc", 3, 6)
    s.ponto(10, 47, "#d6c9a8", 3, 5)
    for x, y in ((38, 36), (44, 40), (50, 45)):
        s.risco([(x, y), (x + 4, y + 2)], "#3a2214")
    s.tubo([(26, 47), (33, 40), (41, 46), (50, 41)], 2, "sangue")
    return s.imagem()


def operario_oco():
    s = Sprite(64)
    s.caixa(20, 48, 29, 62, "petroleo", canto=2, raio=4)
    s.caixa(35, 48, 44, 62, "petroleo", canto=2, raio=4)
    s.caixa(17, 58, 30, 63, "ferro", canto=2, raio=3)
    s.caixa(34, 58, 47, 63, "ferro", canto=2, raio=3)
    s.tubo([(47, 31), (54, 41), (52, 53)], 8, "carne")
    s.poli([(15, 28), (24, 23), (41, 23), (50, 28), (47, 52), (18, 52)], "petroleo", raio=9)
    s.caixa(23, 35, 42, 52, "petroleo", canto=1, raio=5, brilho=0.5)
    s.risco([(24, 24), (25, 35)], "#08181c", 2)
    s.risco([(41, 24), (40, 35)], "#08181c", 2)
    s.caixa(28, 41, 37, 47, "petroleo", canto=1, raio=3, brilho=-0.6)
    s.ponto(26, 37, "#ff9800", 2, 2)
    s.ponto(38, 37, "#ff9800", 2, 2)
    s.tubo([(16, 31), (9, 40), (10, 49)], 8, "carne")
    s.tubo([(9, 50), (6, 26)], 4, "ferro")
    s.poli([(1, 27), (0, 17), (4, 21), (7, 21), (11, 16), (12, 26), (8, 30), (4, 30)], "ferro", raio=4, brilho=0.4)
    s.elipse(10, 50, 5, 4, "carne", raio=4)
    s.elipse(52, 55, 5, 4, "carne", raio=4)
    s.elipse(32, 17, 11, 12, "carne")
    s.elipse(32, 19, 8, 9, "sangue", raio=6, brilho=-2.0)
    s.bola(32, 20, 6, "#050305")
    s.ponto(28, 17, "#fbf3dc", 2, 2)
    s.ponto(35, 17, "#fbf3dc", 2, 2)
    for x in (28, 31, 34):
        s.ponto(x, 24, "#573236", 1, 3)
    s.poli([(19, 13), (21, 6), (28, 1), (36, 1), (43, 6), (45, 13)], "laranja", raio=7)
    s.caixa(16, 11, 48, 14, "laranja", canto=1, raio=2)
    s.elipse(32, 8, 4, 4, "osso", raio=3)
    s.ponto(31, 7, "#ffffff", 2, 2)
    s.risco([(38, 3), (41, 7), (39, 10)], "#4a1d02")
    s.tubo([(23, 29), (32, 33), (42, 29)], 2, "ferrugem")
    return s.imagem()


def drone_solda():
    s = Sprite(64)
    s.tubo([(22, 18), (12, 11)], 4, "ferro")
    s.tubo([(42, 18), (52, 11)], 4, "ferro")
    s.elipse(12, 8, 11, 2, "ferro", raio=2, brilho=0.8)
    s.elipse(52, 8, 11, 2, "ferro", raio=2, brilho=0.8)
    s.caixa(10, 7, 14, 12, "ferrugem", canto=1, raio=2)
    s.caixa(50, 7, 54, 12, "ferrugem", canto=1, raio=2)
    s.tubo([(24, 38), (18, 47), (24, 54)], 4, "cobre")
    s.poli([(21, 51), (28, 55), (25, 60), (19, 56)], "ferro", raio=3)
    s.tubo([(42, 38), (48, 45), (45, 52)], 4, "ferro")
    s.poli([(40, 51), (45, 49), (50, 52), (51, 59), (47, 55), (43, 60)], "ferro", raio=3)
    s.elipse(32, 28, 18, 15, "ferrugem", raio=12)
    s.poli([(14, 26), (50, 26), (50, 31), (14, 31)], "ferro", raio=3)
    s.elipse(32, 28, 10, 10, "ferro", raio=6)
    s.bola(32, 28, 8, "#05080c")
    s.bola(32, 28, 6, "#0b4f7a")
    s.bola(32, 28, 4, "#2ba8e8")
    s.bola(31, 27, 2, "#e4fbff")
    s.rebites([(19, 28), (23, 18), (40, 18), (44, 28), (24, 38), (39, 38)], "#e08a3c", "#2a120c")
    for x in (27, 30, 33, 36):
        s.risco([(x, 15), (x, 17)], "#2a120c")
    s.poli([(19, 58), (24, 60), (20, 63), (15, 63)], "gas", raio=2, brilho=1.0)
    for x, y in ((13, 58), (27, 62), (11, 62), (16, 55)):
        s.ponto(x, y, "#ffd06a", 2, 1)
    return s.imagem()


def esteira_mae():
    s = Sprite(96)
    # chaminés e canos
    for x, alto in ((18, 6), (30, 1), (62, 1), (74, 6)):
        s.caixa(x, alto, x + 8, 30, "ferro", canto=1, raio=4)
        s.caixa(x - 1, alto, x + 9, alto + 3, "ferrugem", canto=1, raio=2)
        s.ponto(x + 2, alto - 1 if alto > 1 else 0, "#e2523a", 5, 1)
    s.tubo([(12, 40), (4, 30), (9, 18)], 5, "cobre")
    s.tubo([(83, 40), (91, 30), (86, 18)], 5, "cobre")
    # braços de prensa
    s.tubo([(16, 46), (6, 56), (8, 70)], 8, "ferrugem")
    s.tubo([(79, 46), (89, 56), (87, 70)], 8, "ferrugem")
    s.poli([(1, 70), (15, 70), (17, 82), (11, 78), (8, 84), (4, 78), (0, 82)], "ferro", raio=5)
    s.poli([(80, 70), (94, 70), (95, 82), (91, 78), (87, 84), (84, 78), (78, 82)], "ferro", raio=5)
    # corpo
    s.poli([(20, 22), (75, 22), (86, 38), (84, 66), (11, 66), (9, 38)], "ferrugem", raio=14)
    s.poli([(26, 20), (69, 20), (74, 27), (21, 27)], "ferro", raio=4)
    s.rebites([(16, 38), (14, 48), (15, 58), (79, 38), (81, 48), (80, 58), (30, 23), (47, 23), (64, 23)], "#e08a3c", "#2a120c")
    # coroa de engrenagem no meio da testa
    for i in range(10):
        a = i / 10 * 2 * np.pi
        cx, cy = 47.5 + np.cos(a) * 11, 30 + np.sin(a) * 9
        s.elipse(cx, cy, 2.6, 2.6, "ferro", raio=2)
    s.elipse(47.5, 30, 10, 8, "ferro", raio=6)
    s.bola(47.5, 30, 5, "#12060a")
    s.bola(47.5, 30, 4, "#b0221f")
    s.bola(47.5, 30, 2, "#ffd06a")
    # olhos
    for cx, r in ((27, 6), (68, 6)):
        s.elipse(cx, 39, r + 2, r + 2, "ferro", raio=4)
        s.bola(cx, 39, r, "#12060a")
        s.bola(cx, 39, r - 2, "#ff6a1a")
        s.bola(cx - 1, 38, 1.5, "#fff0c0")
    for cx, cy in ((18, 32), (77, 32), (39, 42), (56, 42)):
        s.olho(cx, cy, 2, "#e2523a")
    # boca: a esteira sai dela como uma língua
    s.poli([(17, 50), (78, 50), (82, 60), (74, 70), (21, 70), (13, 60)], "sangue", raio=6, brilho=-1.4)
    s.poli([(27, 60), (68, 60), (80, 92), (15, 92)], "ferro", raio=9, brilho=-0.7)
    for i, y in enumerate((64, 70, 77, 85)):
        abre = (y - 60) * 0.37
        s.risco([(28 - abre, y), (67 + abre, y)], "#14171c", 2)
        s.risco([(28 - abre, y + 2), (67 + abre, y + 2)], "#6d7780")
    s.elipse(47, 92, 34, 3, "ferro", raio=3)
    s.dentes(18, 77, 50, 9, 7)
    s.dentes(14, 27, 70, 8, 6, para_baixo=False)
    s.dentes(68, 81, 70, 8, 6, para_baixo=False)
    # o que a esteira carrega: um capacete e uma luva
    s.poli([(36, 78), (39, 72), (47, 72), (50, 78)], "laranja", raio=4)
    s.caixa(34, 78, 52, 80, "laranja", canto=1, raio=2)
    s.caixa(55, 81, 62, 88, "couro", canto=2, raio=3)
    s.ponto(55, 78, "#855838", 2, 4)
    s.ponto(58, 77, "#855838", 2, 5)
    s.ponto(61, 78, "#855838", 2, 4)
    return s.imagem()


# ------------------------------------------------------------------ ÁREA 2

def sanguessuga_cobre():
    s = Sprite(64)
    caminho = [(52, 57), (40, 59), (27, 57), (21, 51), (27, 45), (40, 44), (49, 39), (49, 30), (41, 25)]
    raios = [4, 6, 7, 8, 8, 9, 10, 11, 12]
    for (x, y), r in zip(caminho, raios):
        s.elipse(x, y, r, r * 0.8, "cobre", raio=7)
        s.risco([(x - r * 0.4, y - r * 0.6), (x - r * 0.1, y + r * 0.6)], "#2d1209")
    s.elipse(29, 21, 19, 18, "cobre", raio=9)
    s.elipse(27, 21, 15, 15, "sangue", raio=6)
    s.bola(27, 21, 11, "#1e0408")
    for anel, qtd, tam in ((13, 14, 5), (8, 9, 4)):
        for i in range(qtd):
            a = i / qtd * 2 * np.pi
            x, y = 27 + np.cos(a) * anel, 21 + np.sin(a) * anel
            dx, dy = -np.cos(a), -np.sin(a)
            s.poli([(x - dy * 1.8, y + dx * 1.8), (x + dy * 1.8, y - dx * 1.8), (x + dx * tam, y + dy * tam)], "osso", raio=2, borda=False)
    s.bola(27, 21, 3, "#7d0f16")
    for x, y in ((45, 12), (48, 17), (42, 8)):
        s.olho(x, y, 1, "#a5c462", "#fbf3dc")
    for x, y in ((18, 40), (25, 42), (33, 41)):
        s.ponto(x, y, "#b0221f", 2, 3)
    s.tubo([(52, 57), (59, 52), (61, 58)], 2, "cobre")
    return s.imagem()


def crocodilo_lata():
    s = Sprite(64)
    s.poli([(40, 40), (58, 32), (63, 22), (62, 40), (52, 54)], "lodo", raio=6)
    for x, y in ((57, 27), (52, 33), (46, 36)):
        s.poli([(x - 3, y + 4), (x, y - 4), (x + 4, y + 3)], "ferro", raio=2)
    s.elipse(42, 46, 17, 12, "lodo", raio=9)
    s.caixa(36, 40, 55, 52, "ferro", canto=3, raio=6)
    s.risco([(45, 41), (45, 51)], "#14171c")
    s.rebites([(38, 42), (42, 42), (38, 49), (42, 49), (48, 42), (52, 42), (48, 49), (52, 49)])
    s.caixa(30, 54, 40, 62, "lodo", canto=3, raio=4)
    s.caixa(48, 54, 58, 62, "lodo", canto=3, raio=4)
    for x in (30, 34, 38, 48, 52, 56):
        s.ponto(x, 60, "#d6c9a8", 2, 3)
    # mandíbulas bem abertas
    s.poli([(38, 44), (30, 38), (4, 47), (1, 52), (5, 56), (30, 57), (40, 52)], "lodo", raio=6)
    s.poli([(33, 42), (8, 48), (6, 50), (30, 50)], "sangue", raio=4)
    s.dentes(8, 30, 49, 7, 5, para_baixo=False)
    s.poli([(42, 42), (44, 24), (36, 15), (24, 15), (3, 20), (1, 26), (4, 30), (30, 36)], "lodo", raio=8)
    s.poli([(5, 29), (31, 35), (34, 42), (28, 39)], "sangue", raio=4, brilho=-0.6)
    for i, x in enumerate(range(5, 31, 5)):
        y = 29 + i * 1.3
        s.poli([(x, y), (x + 4, y + 1), (x + 2, y + 8)], "osso", raio=2)
    s.poli([(10, 19), (27, 16), (29, 23), (11, 27)], "ferro", raio=4)
    s.rebites([(13, 21), (18, 20), (24, 19), (14, 25), (25, 22)])
    s.elipse(36, 15, 6, 6, "lodo", raio=5)
    s.olho(36, 15, 3, "#ffc62e", "#1a0a00")
    s.ponto(36, 13, "#120600", 1, 5)
    s.ponto(3, 21, "#0e1a0c", 2, 2)
    s.elipse(40, 38, 5, 5, "ferrugem", raio=4)
    s.rebites([(40, 38)], "#e08a3c", "#2a120c")
    return s.imagem()


def fungo_eco():
    s = Sprite(64)
    s.elipse(32, 60, 22, 4, "roxo", raio=3, brilho=-0.6)
    s.elipse(13, 53, 6, 4, "roxo", raio=4)
    s.caixa(11, 55, 15, 61, "osso", canto=1, raio=2)
    s.elipse(52, 51, 7, 5, "roxo", raio=4)
    s.caixa(50, 54, 54, 61, "osso", canto=1, raio=2)
    s.poli([(23, 30), (41, 30), (45, 61), (19, 61)], "osso", raio=9, brilho=-0.3)
    s.elipse(32, 21, 28, 17, "roxo", raio=13)
    s.poli([(4, 24), (60, 24), (52, 34), (12, 34)], "carne", raio=5, brilho=-0.7)
    for x in range(10, 56, 4):
        s.risco([(x, 26), (32 + (x - 32) * 0.72, 33)], "#2b1a1c")
    # alto-falantes no chapéu
    for cx, cy, r in ((19, 16, 7), (43, 13, 8), (32, 5, 4)):
        s.elipse(cx, cy, r, r * 0.85, "ferro", raio=4)
        s.elipse(cx, cy, r - 2, (r - 2) * 0.85, "roxo", raio=3, brilho=-1.2, borda=False)
        s.bola(cx, cy, max(1, r // 3), "#bd8bd6")
    # rosto
    s.elipse(26, 42, 4, 5, "roxo", raio=3, brilho=-2.0)
    s.elipse(38, 42, 4, 5, "roxo", raio=3, brilho=-2.0)
    s.ponto(25, 42, "#b0ffd8", 2, 2)
    s.ponto(38, 42, "#b0ffd8", 2, 2)
    s.elipse(32, 53, 6, 5, "roxo", raio=3, brilho=-2.0)
    s.bola(32, 53, 3, "#0a0610")
    for r in (3, 6):
        s.risco([(3 + r, 36), (r, 41), (3 + r, 46)], "#3fbf92")
        s.risco([(60 - r, 36), (63 - r, 41), (60 - r, 46)], "#3fbf92")
    return s.imagem()


def boca_bueiro():
    s = Sprite(96)
    # tampa levantada atrás
    s.elipse(48, 24, 36, 22, "ferro", raio=10)
    s.elipse(48, 24, 30, 17, "ferro", raio=5, brilho=-0.7)
    for x in range(26, 72, 9):
        for y in (14, 22, 30):
            s.caixa(x, y, x + 5, y + 3, "ferro", canto=1, raio=2, brilho=0.3)
    # tentáculos
    s.tubo([(20, 62), (8, 52), (6, 36), (13, 26), (18, 30)], 8, "lodo")
    s.tubo([(76, 62), (88, 52), (90, 36), (83, 26), (78, 30)], 8, "lodo")
    for x, y in ((9, 49), (6, 41), (8, 33), (86, 49), (90, 41), (87, 33)):
        s.elipse(x, y, 2, 2, "carne", raio=2)
    # cabeça que sai do buraco
    s.poli([(18, 78), (16, 50), (26, 32), (48, 26), (70, 32), (80, 50), (78, 78)], "lodo", raio=14)
    s.elipse(29, 34, 9, 9, "lodo", raio=7)
    s.elipse(67, 34, 9, 9, "lodo", raio=7)
    s.elipse(48, 28, 8, 8, "lodo", raio=6)
    for cx, cy, r in ((29, 33, 6), (67, 33, 6), (48, 27, 5)):
        s.bola(cx, cy, r, "#0e1a0c")
        s.bola(cx, cy, r - 1, "#fbf3dc")
        s.bola(cx, cy + 1, r - 3, "#b0221f")
        s.ponto(cx, cy, "#120204", 1, 3)
        s.risco([(cx - r + 1, cy - 2), (cx - 1, cy)], "#e2523a")
    # boca enorme
    s.elipse(48, 62, 29, 21, "sangue", raio=8)
    s.elipse(48, 63, 24, 17, "sangue", raio=6, brilho=-2.2)
    s.bola(48, 60, 10, "#0c0204")
    s.poli([(36, 66), (48, 62), (60, 66), (64, 80), (48, 86), (32, 80)], "carne", raio=8)
    s.risco([(48, 65), (48, 82)], "#573236")
    for i in range(11):
        a = np.pi + (i + 0.5) / 11 * np.pi
        x, y = 48 + np.cos(a) * 27, 62 + np.sin(a) * 19
        s.poli([(x - 3, y - 1), (x + 3, y - 1), (x - np.cos(a) * 3, y + 10)], "osso", raio=2)
    # o que ela engoliu
    s.caixa(40, 69, 47, 76, "sangue", canto=1, raio=3, brilho=1.0)
    s.ponto(42, 67, "#d6c9a8", 3, 2)
    s.elipse(55, 73, 4, 4, "laranja", raio=3)
    # borda do bueiro na frente
    s.poli([(6, 78), (90, 78), (95, 90), (84, 95), (12, 95), (1, 90)], "ferro", raio=7)
    for x in range(10, 88, 10):
        s.caixa(x, 84, x + 5, 91, "ferro", canto=1, raio=2, brilho=-1.0)
    s.dentes(20, 76, 79, 9, 7, para_baixo=False)
    s.tubo([(14, 80), (18, 88)], 5, "lodo")
    s.tubo([(82, 80), (78, 88)], 5, "lodo")
    for x in (28, 50, 66):
        s.ponto(x, 79, "#64903a", 3, 5)
        s.ponto(x + 1, 84, "#a5c462", 1, 3)
    return s.imagem()


# ------------------------------------------------------------------ HERÓI

def britador():
    s = Sprite(64)
    # martelo de sucata apoiado no ombro
    s.tubo([(53, 56), (47, 12)], 4, "couro")
    s.caixa(35, 2, 61, 15, "ferro", canto=2, raio=5)
    s.caixa(53, 1, 62, 16, "laranja", canto=2, raio=4, brilho=0.6)
    s.ponto(57, 5, "#fff0c0", 3, 7)
    s.rebites([(45, 5), (50, 5), (45, 11), (50, 11)])
    # pernas e botas
    s.caixa(19, 47, 29, 61, "petroleo", canto=2, raio=4)
    s.caixa(34, 47, 44, 61, "petroleo", canto=2, raio=4)
    s.caixa(16, 57, 30, 63, "couro", canto=2, raio=3)
    s.caixa(33, 57, 47, 63, "couro", canto=2, raio=3)
    # corpo e braços
    s.tubo([(14, 32), (8, 42), (13, 50)], 9, "carne")
    s.poli([(11, 28), (22, 22), (42, 22), (52, 28), (47, 51), (17, 51)], "petroleo", raio=9)
    s.poli([(22, 27), (41, 27), (45, 54), (18, 54)], "couro", raio=8)
    s.risco([(23, 27), (18, 23)], "#1c100a", 2)
    s.risco([(40, 27), (45, 23)], "#1c100a", 2)
    s.caixa(27, 41, 37, 47, "couro", canto=1, raio=3, brilho=-0.5)
    for y in (39, 43):
        s.risco([(5, y), (12, y + 2)], "#fbf3dc", 2)
    s.tubo([(50, 31), (55, 39), (51, 43)], 9, "carne")
    s.risco([(51, 34), (58, 37)], "#fbf3dc", 2)
    s.elipse(51, 45, 4, 4, "couro", raio=3)
    s.elipse(14, 51, 5, 4, "couro", raio=3)
    # cabeça com gola alta
    s.elipse(31, 14, 9, 10, "carne", raio=7)
    s.poli([(21, 8), (24, 2), (32, 0), (39, 3), (41, 10), (37, 7), (29, 7), (25, 11)], "couro", raio=4, brilho=-0.6)
    s.poli([(20, 18), (42, 18), (44, 27), (18, 27)], "petroleo", raio=5, brilho=0.4)
    s.ponto(26, 13, "#fbf3dc", 3, 2)
    s.ponto(33, 13, "#fbf3dc", 3, 2)
    s.ponto(27, 13, "#120204", 1, 2)
    s.ponto(34, 13, "#120204", 1, 2)
    # a marca dele: o fone laranja remendado e o walkman
    s.tubo([(20, 13), (22, 3), (31, -1), (40, 3), (42, 13)], 3, "laranja")
    s.elipse(20, 14, 4, 6, "laranja", raio=4)
    s.elipse(42, 14, 4, 6, "laranja", raio=4)
    s.ponto(18, 13, "#4a1d02", 4, 2)
    s.ponto(41, 11, "#d6c9a8", 3, 2)
    s.tubo([(20, 20), (16, 30), (19, 39)], 1, "laranja", borda=False)
    s.caixa(14, 40, 23, 47, "ferro", canto=1, raio=3, brilho=0.3)
    s.ponto(16, 42, "#ff9800", 2, 2)
    s.ponto(20, 42, "#ff9800", 2, 2)
    return s.imagem()


SPRITES = {
    "rato_fio": rato_fio,
    "operario_oco": operario_oco,
    "drone_solda": drone_solda,
    "esteira_mae": esteira_mae,
    "sanguessuga_cobre": sanguessuga_cobre,
    "crocodilo_lata": crocodilo_lata,
    "fungo_eco": fungo_eco,
    "boca_bueiro": boca_bueiro,
    "britador": britador,
}

if __name__ == "__main__":
    pasta = sys.argv[1] if len(sys.argv) > 1 else "."
    os.makedirs(pasta, exist_ok=True)
    for nome, desenha in SPRITES.items():
        desenha().save(os.path.join(pasta, nome + ".png"))
        print(nome)
