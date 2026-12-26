# RUÍDO — monstros em alta resolução (arte original da MIXTAPE).
# Uso: python3 monstros.py pasta_de_saida [nome ...]

import os
import sys
import numpy as np
from pincel import Tela


def rato_fio():
    t = Tela(168, 160, 11)
    # corpo magro e corcunda atrás, com as costelas aparecendo
    corpo = t.pinta(t.forma([(30, 62), (60, 26), (104, 18), (142, 40), (156, 84), (150, 132), (116, 150), (60, 148), (28, 110)], 3), "rato", 34, 0.8, 3, manchas=0.7)
    for i in range(6):
        x = 96 + i * 10
        t.linha([(x - 8, 40 + i * 5), (x + 4, 66 + i * 5), (x - 2, 104 + i * 2)], "#0c0404", 5.0, 2.0, 0.85, 1.0)
        t.linha([(x - 5, 39 + i * 5), (x + 7, 66 + i * 5), (x + 1, 102 + i * 2)], "#e0b49c", 2.0, 0.8, 0.5, 0.7)
    t.veias(corpo, 12)
    t.feridas(corpo, 5, 4)
    # rabo de fio desencapado
    t.pinta(t.tubo([(146, 120), (162, 104), (158, 70), (164, 44), (150, 22)], 6, 4, 1), "couro", 3, 0.5, molhado=0.4)
    for dx, dy in ((-9, -12), (-3, -15), (4, -13), (9, -8)):
        t.pinta(t.tubo([(150, 23), (150 + dx * 0.5, 23 + dy * 0.6), (150 + dx, 23 + dy)], 1.7, 0.9), "cobre", 1, 0.1, molhado=0.8)
    # fios que furam a coluna
    for x, y, dx, dy, r in ((70, 30, -8, -26, "cobre"), (84, 24, 4, -22, "ferro"), (100, 20, 10, -18, "cobre"), (116, 24, 6, -20, "cobre"), (56, 42, -14, -22, "ferro")):
        t.mistura(t.elipse(x, y + 2, 5, 4, torto=1), "#5c0a10", 0.8, 0.8)
        t.pinta(t.tubo([(x, y + 3), (x + dx * 0.4, y + dy * 0.6), (x + dx, y + dy)], 3, 1.6), r, 1.5, 0.1, molhado=0.7)
    # orelhas roídas
    o1 = t.pinta(t.forma([(18, 66), (4, 40), (10, 18), (28, 16), (34, 24), (30, 32), (44, 40), (44, 62)], 2), "rato", 8, 1.2, 3, manchas=0.5)
    t.pinta(t.forma([(20, 60), (11, 40), (15, 26), (25, 26), (24, 36), (36, 44), (37, 60)], 2), "gengiva", 8, 1.0, luz=-0.15, sombra=0.2)
    o2 = t.pinta(t.forma([(82, 62), (84, 34), (102, 18), (110, 34), (104, 40), (116, 48), (108, 68), (92, 76)], 2), "rato", 8, 1.2, 3, manchas=0.5)
    t.pinta(t.forma([(88, 62), (90, 40), (100, 28), (102, 42), (108, 52), (102, 66)], 2), "gengiva", 8, 1.0, luz=-0.15, sombra=0.2)
    t.veias(o1, 5)
    t.veias(o2, 5)
    # cabeça
    cab = t.pinta(t.forma([(16, 72), (32, 50), (62, 46), (92, 54), (106, 78), (100, 104), (84, 122), (62, 132), (40, 126), (22, 108), (12, 90)], 3), "rato", 26, 1.7, 4, molhado=0.15, manchas=0.8)
    t.veias(cab, 14)
    t.pinta(t.forma([(36, 84), (60, 74), (82, 86), (84, 106), (62, 118), (38, 110)], 2), "rato", 16, 1.8, 3, luz=0.08, molhado=0.25, manchas=0.5)
    for i in range(4):
        t.linha([(42 + i * 2, 80 - i * 5), (60, 75 - i * 6), (78 - i * 2, 80 - i * 5)], "#120506", 1.8, forca=0.6, borrado=0.5)
    # nariz
    t.pinta(t.forma([(48, 90), (60, 84), (72, 90), (68, 100), (60, 103), (52, 100)], 1), "gengiva", 7, 0.9, molhado=0.9)
    t.mistura(t.elipse(54, 95, 2.6, 3.4, 20) | t.elipse(66, 95, 2.6, 3.4, -20), "#060002", 1, 0.2)
    # boca aberta demais
    t.pinta(t.forma([(28, 106), (44, 104), (60, 109), (78, 104), (94, 106), (90, 128), (76, 146), (58, 152), (40, 144), (30, 126)], 2), "goela", 12, 1.0, luz=-0.1)
    t.pinta(t.forma([(28, 107), (44, 103), (60, 108), (78, 103), (94, 107), (90, 113), (76, 111), (60, 116), (46, 111), (32, 114)], 1), "gengiva", 4, 0.9, molhado=0.9)
    t.pinta(t.forma([(44, 138), (58, 130), (74, 136), (70, 150), (52, 150)], 2), "gengiva", 8, 1.2, molhado=0.9)
    t.fileira([(33, 113), (46, 111)], 3, 9, 4)
    t.fileira([(74, 111), (90, 112)], 4, 9, 4)
    t.dente(54, 114, 30, 10, 7)
    t.dente(66, 114, 22, 9, -9)
    t.fileira([(38, 143), (56, 151), (78, 144)], 7, 10, 4, para_baixo=False, falta=0.2)
    for x, y, a in ((44, 118, 20), (76, 120, 26), (84, 116, 14)):
        t.baba(x, y, a, 1.7)
    # olhos: um saltado e um cego
    t.olho(36, 70, 13, "#c21a0c", "fenda", "rato", olha=(0.3, 0.3))
    t.olho(83, 74, 8.5, palpebra="rato", cego=True, fecha=0.25)
    t.escorre(82, 84, 18, "#5c5a30")
    t.escorre(32, 86, 14, "#4a0a0c")
    t.costura([(52, 50), (58, 60), (55, 72)])
    for lado in (-1, 1):
        for i in range(4):
            x = 60 + lado * 16
            t.pelos(t.elipse(x, 98 + i * 3, 1), 2, "#c8b8a0", 26, lado * 0.95, -0.15 + i * 0.16)
    t.pelos(cab | corpo, 150, "#1c0e0a", 6)
    # mãos com unhas compridas
    t.pinta(t.tubo([(34, 118), (20, 128), (18, 142)], 13, 9, 1.5), "rato", 6, 0.9, manchas=0.5)
    for x, y, e in ((18, 142, -1), (112, 144, 1)):
        t.pinta(t.elipse(x, y, 11, 8, 0, 2), "rato", 7, 1.2, 2, manchas=0.4)
        for i in range(4):
            dx = (i - 1.5) * 7
            t.pinta(t.tubo([(x + dx * 0.6, y), (x + dx, y + 5), (x + dx * 1.15, y + 10)], 5, 3.4, 0.8), "rato", 2.5, 0.7, molhado=0.2)
            t.dente(x + dx * 1.15, y + 9, 8, 3, -dx * 1.2, "osso")
    return t.imagem()


def operario_oco():
    t = Tela(150, 172, 5)
    # pernas finas
    for x, dx in ((60, -4), (90, 5)):
        t.pinta(t.tubo([(x, 122), (x + dx, 146), (x + dx * 1.4, 164)], 17, 13, 2), "pano", 8, 1.2, 3, manchas=0.6)
        t.pinta(t.forma([(x + dx - 12, 160), (x + dx + 6, 156), (x + dx + 13, 166), (x + dx + 10, 171), (x + dx - 14, 171)], 1), "couro", 6, 0.9)
    # braço de trás, comprido demais
    t.pinta(t.tubo([(106, 62), (128, 88), (126, 118), (132, 138)], 15, 9, 2.5), "morta", 7, 1.1, 3, manchas=0.5)
    # tronco afundado
    c = t.pinta(t.forma([(38, 60), (54, 46), (96, 46), (114, 60), (112, 92), (106, 132), (46, 132), (40, 96)], 3), "morta", 18, 1.0, 3, manchas=0.8)
    for i in range(5):
        for lado in (-1, 1):
            t.linha([(75 + lado * 5, 66 + i * 8), (75 + lado * 20, 62 + i * 9), (75 + lado * 31, 70 + i * 10)], "#0a0a08", 3.2, 1.6, 0.75, 0.8)
            t.linha([(75 + lado * 5, 64 + i * 8), (75 + lado * 20, 60 + i * 9), (75 + lado * 31, 68 + i * 10)], "#cfc9a4", 1.5, 0.6, 0.35, 0.6)
    t.veias(c, 14, "#28182c")
    # macacão rasgado
    m = t.pinta(t.forma([(40, 96), (54, 100), (60, 92), (72, 102), (82, 94), (92, 104), (100, 94), (111, 98), (110, 138), (76, 144), (42, 138)], 3), "pano", 14, 1.3, 3, manchas=0.7, cor_mancha="#1c0c08")
    t.pinta(t.tubo([(48, 48), (54, 74), (58, 100)], 8, 6, 1.5), "pano", 3, 0.8, manchas=0.5)
    t.pinta(t.tubo([(103, 50), (98, 64), (101, 76)], 8, 5, 2), "pano", 3, 0.8, manchas=0.5)
    t.costura([(66, 112), (76, 122), (90, 120)])
    t.pinta(t.forma([(80, 108), (98, 106), (99, 122), (82, 124)], 1.5), "pano", 4, 0.8, luz=0.06)
    # braço da frente com a chave inglesa enfiada na carne
    b = t.pinta(t.tubo([(46, 58), (22, 78), (20, 106), (30, 128)], 17, 12, 2.5), "morta", 8, 1.2, 3, manchas=0.6)
    t.veias(b, 8, "#28182c")
    t.pinta(t.tubo([(32, 146), (22, 108), (14, 62)], 8, 7, 0.5, lisa=False), "ferrugem", 3, 0.6, 2, molhado=0.3)
    t.pinta(t.forma([(4, 58), (0, 38), (8, 32), (9, 45), (17, 44), (17, 30), (27, 36), (26, 54), (18, 64), (10, 65)], 0.6, lisa=False), "ferrugem", 6, 0.8, 2, molhado=0.4)
    t.feridas(b, 3, 4)
    for i in range(5):
        t.pinta(t.tubo([(36, 122 + i * 5), (26, 119 + i * 5), (18, 123 + i * 5)], 6, 4, 0.8), "morta", 3, 0.7, sombra=0.6)
        t.dente(18, 123 + i * 5, 6, 3, 80, "osso")
    # dedos compridos da outra mão
    for i, (dx, dy) in enumerate(((-13, 20), (-6, 27), (2, 28), (9, 23))):
        t.pinta(t.tubo([(132, 136), (132 + dx * 0.7, 136 + dy * 0.45), (132 + dx, 136 + dy)], 6.5, 4, 1), "morta", 3, 0.8)
        t.dente(132 + dx, 135 + dy, 8, 3.4, -dx, "osso")
    # pescoço esticado e cabeça caída para a frente
    t.pinta(t.tubo([(76, 54), (74, 46), (72, 38)], 22, 18, 1.5), "morta", 8, 1.4, 2.5, manchas=0.4)
    for dx in (-6, 0, 6):
        t.linha([(75 + dx, 54), (73 + dx * 0.7, 40)], "#0a0a08", 1.8, forca=0.6, borrado=0.5)
    f = t.pinta(t.forma([(48, 26), (56, 12), (76, 8), (94, 16), (99, 34), (95, 58), (86, 76), (73, 82), (60, 76), (51, 56)], 2.5), "morta", 16, 1.1, 3, manchas=0.6)
    t.veias(f, 10, "#28182c")
    # o rosto é um buraco, com a pele rasgada em volta
    t.pinta(t.forma([(55, 30), (66, 22), (84, 23), (92, 34), (90, 56), (82, 70), (72, 74), (62, 68), (56, 52)], 4), "gengiva", 6, 1.5, 2, molhado=0.7, sombra=0.3)
    t.pinta(t.forma([(60, 34), (68, 27), (83, 28), (88, 37), (86, 54), (79, 65), (72, 68), (65, 62), (60, 50)], 3), "goela", 7, 0.6, luz=-0.35, sombra=0.3, contraluz=0)
    t.mistura(t.elipse(74, 46, 10, 15), "#000000", 0.95, 2)
    for x in (68, 81):
        t.mistura(t.elipse(x, 41, 4.5), "#7a1408", 0.8, 1.6)
        t.mistura(t.elipse(x, 41, 1.7), "#ffe9b0", 1, 0.3)
    t.fileira([(62, 53), (73, 57), (86, 52)], 7, 7, 3.4, falta=0.15)
    t.fileira([(65, 65), (73, 69), (81, 64)], 6, 7, 3.2, para_baixo=False, falta=0.2)
    for x, y, h in ((64, 71, 18), (74, 76, 26), (83, 70, 12)):
        t.baba(x, y, h, 1.6, "#8a3020")
    # fiapos de pele atravessando o buraco
    for a, b2 in (((58, 44), (68, 50)), ((90, 48), (80, 56))):
        t.pinta(t.tubo([a, ((a[0] + b2[0]) / 2, a[1] + 6), b2], 1.8, 1.0), "gengiva", 1, 0.2, molhado=0.8)
    # capacete rachado
    k = t.pinta(t.forma([(44, 24), (47, 9), (60, 1), (80, 0), (95, 6), (102, 22), (88, 18), (72, 16), (56, 19)], 0.8), "laranja", 12, 0.6, 2, molhado=0.45, manchas=1.0, cor_mancha="#2a1206")
    t.pinta(t.tubo([(39, 27), (56, 20), (74, 17), (92, 20), (107, 26)], 5, 5, 0.6), "laranja", 2.5, 0.5, molhado=0.3, manchas=0.8, cor_mancha="#2a1206")
    t.linha([(86, 1), (82, 8), (88, 12), (83, 20)], "#050102", 2.2, 1.0, 1)
    t.linha([(82, 8), (75, 11)], "#050102", 1.2, 0.6, 1)
    t.pinta(t.elipse(67, 9, 7, 6), "ferro", 3, 0.2, molhado=0.6)
    t.pinta(t.elipse(67, 9, 4.6, 4), "dente", 4, 0.1, luz=0.35, molhado=1, sombra=0)
    t.brilho(67, 9, 16, "#ffcf70", 0.5)
    t.pelos(f, 40, "#0c0c0a", 9, -0.3, 0.9)
    return t.imagem()


def drone_solda():
    t = Tela(172, 160, 21)
    # hélices tortas
    for lado in (-1, 1):
        x = 86 + lado * 60
        t.pinta(t.tubo([(86 + lado * 34, 46), (86 + lado * 50, 34), (x, 22)], 8, 6, 0.6), "ferro", 3, 0.5, 2, manchas=0.8, cor_mancha="#5a2a10")
        t.pinta(t.forma([(x - 25, 13), (x - 6, 9), (x, 13), (x + 22, 5), (x + 25, 9), (x + 4, 18), (x - 4, 17), (x - 24, 18)], 1, lisa=False), "ferro", 3, 0.6, 2, molhado=0.3, manchas=0.6, cor_mancha="#5a2a10")
        t.pinta(t.elipse(x, 16, 6, 7), "ferrugem", 4, 0.6, 2, molhado=0.3)
    # tripas de cabo penduradas
    for x, dx, alto, r in ((56, -14, 46, "gengiva"), (66, -4, 56, "couro"), (78, 6, 50, "gengiva"), (94, -4, 58, "ferro"), (104, 8, 44, "gengiva"), (114, 16, 50, "couro")):
        t.pinta(t.tubo([(x, 96), (x + dx * 0.3, 96 + alto * 0.4), (x + dx, 96 + alto * 0.7), (x + dx * 0.7, 96 + alto)], 6.5, 3, 0.8), r, 3, 0.6, 2, molhado=0.8)
    # casca de ferro podre
    c = t.pinta(t.forma([(36, 66), (46, 36), (72, 22), (104, 24), (130, 42), (138, 72), (126, 100), (98, 116), (66, 112), (42, 94)], 1.2), "ferrugem", 34, 0.9, 2.5, molhado=0.2, manchas=0.9, cor_mancha="#1a0c06")
    for q in ([(48, 34), (60, 60), (50, 98)], [(126, 38), (116, 66), (122, 102)], [(70, 22), (86, 30), (106, 24)]):
        t.linha(q, "#0a0402", 2.2, forca=0.9)
        t.linha([(a + 1.2, b + 1.2) for a, b in q], "#e8a868", 0.8, forca=0.35)
    t.rebites([(44, 50), (42, 66), (46, 84), (132, 54), (134, 70), (130, 88), (80, 26), (96, 27), (62, 104), (110, 106)], 2)
    # casca arrombada: carne por dentro
    t.pinta(t.forma([(52, 62), (62, 44), (84, 38), (108, 44), (122, 62), (118, 84), (100, 98), (74, 98), (56, 84)], 4), "ferro", 5, 0.8, 2, molhado=0.3, manchas=0.6, cor_mancha="#5a2a10")
    g = t.pinta(t.forma([(57, 62), (66, 48), (85, 43), (105, 48), (117, 63), (113, 82), (98, 93), (76, 93), (61, 82)], 3), "gengiva", 9, 1.6, 2.5, molhado=0.9, sombra=0.4)
    t.veias(g, 16, "#1c0210", 0.7, 3, 7)
    # o olho enorme
    t.olho(87, 68, 21, "#2a86b8", "redonda", "gengiva", olha=(-0.15, 0.2), fecha=0.12)
    t.brilho(84, 72, 26, "#3098d0", 0.18)
    t.olho(120, 86, 5, "#c8a020", "redonda", "gengiva", olha=(-0.6, 0.2))
    t.olho(60, 90, 4, "#c8a020", "redonda", "gengiva", olha=(0.6, -0.2))
    # boquinha embaixo, costurada
    t.pinta(t.forma([(70, 102), (88, 98), (106, 102), (100, 111), (88, 114), (76, 111)], 1), "goela", 4, 0.5, luz=-0.1)
    t.fileira([(72, 102), (88, 100), (104, 102)], 9, 7, 3.4, falta=0.1)
    t.fileira([(77, 111), (88, 113), (99, 111)], 7, 6, 3.2, para_baixo=False)
    for x, h in ((80, 20), (90, 32), (99, 14)):
        t.baba(x, 110, h, 1.6, "#c8a878")
    # braço de solda
    t.pinta(t.tubo([(44, 88), (24, 98), (20, 118), (32, 130)], 10, 7, 0.6), "ferro", 4, 0.6, 2, molhado=0.4, manchas=0.8, cor_mancha="#5a2a10")
    t.pinta(t.elipse(23, 100, 8), "ferrugem", 5, 0.6, 2, molhado=0.4)
    t.pinta(t.forma([(26, 124), (38, 126), (44, 138), (36, 142), (24, 134)], 0.6), "cobre", 5, 0.4, molhado=0.7)
    f = t.elipse(42, 148, 9, 9, torto=3)
    t.alfa |= f
    t.cor[f] = [0.45, 0.85, 1.0]
    t.mistura(t.elipse(41, 146, 5), "#ffffff", 1, 1)
    for a in range(0, 360, 26):
        r = 14 + t.rng.uniform(0, 9)
        x, y = 42 + np.cos(np.radians(a)) * r, 147 + np.sin(np.radians(a)) * r * 0.8
        p = t.tubo([(42 + np.cos(np.radians(a)) * 9, 147 + np.sin(np.radians(a)) * 8), (x, y)], 1.6, 0.7)
        t.alfa |= p
        t.cor[p] = [1.0, 0.82, 0.35]
    t.brilho(42, 144, 40, "#58b8ff", 0.55)
    # garra
    t.pinta(t.tubo([(128, 90), (148, 102), (146, 122)], 9, 7, 0.6), "ferro", 4, 0.6, 2, molhado=0.4, manchas=0.8, cor_mancha="#5a2a10")
    for dx, g2 in ((-12, 22), (0, 0), (12, -22)):
        t.pinta(t.tubo([(146, 120), (146 + dx, 130), (146 + dx * 0.7, 140)], 6, 4), "ferro", 3, 0.5, molhado=0.4)
        t.dente(146 + dx * 0.7, 138, 14, 5, -dx * 0.5, "osso")
    for x, y, h in ((60, 98, 16), (112, 98, 20), (50, 90, 14), (126, 88, 16)):
        t.escorre(x, y, h, "#140604", 3, 0.7)
    return t.imagem()


def esteira_mae():
    t = Tela(232, 172, 8)
    # chaminés e canos soltando fuligem
    for x, topo, l in ((44, 14, 17), (70, 5, 19), (146, 5, 19), (174, 13, 17)):
        t.pinta(t.forma([(x, topo), (x + l, topo), (x + l + 1, 60), (x - 1, 60)], 0.8, lisa=False), "ferro", 8, 0.7, 2.5, molhado=0.2, manchas=1, cor_mancha="#4a200c")
        t.pinta(t.elipse(x + l / 2, topo + 1, l / 2 + 2, 4), "ferrugem", 3, 0.5, 2, molhado=0.3)
        t.mistura(t.elipse(x + l / 2, topo + 1, l / 2 - 1, 2), "#ff5a18", 0.9, 0.5)
        t.brilho(x + l / 2, topo + 2, 18, "#ff5010", 0.5)
    for q in ([(36, 78), (12, 60), (16, 34), (34, 26)], [(196, 78), (220, 60), (216, 34), (198, 26)]):
        t.pinta(t.tubo(q, 11, 7, 1), "gengiva", 5, 0.9, 2, molhado=0.9)
    # braços: carne costurada em prensa
    for lado in (-1, 1):
        X = lambda v: 116 + lado * v
        a = t.pinta(t.tubo([(X(72), 74), (X(98), 86), (X(100), 118)], 27, 20, 3), "pele", 12, 1.1, 3, molhado=0.2, manchas=0.8)
        t.veias(a, 10)
        t.costura([(X(86), 74), (X(94), 92), (X(90), 112)])
        t.pinta(t.forma([(X(84), 114), (X(114), 114), (X(115), 134), (X(83), 134)], 0.8, lisa=False), "ferro", 8, 0.8, 2, molhado=0.4, manchas=0.8, cor_mancha="#5a2a10")
        t.rebites([(X(88), 119), (X(110), 119), (X(88), 129), (X(110), 129)], 2)
        for i in range(4):
            t.dente(X(87 + i * 8), 133, 24 + (i % 2) * 6, 8, lado * (i - 1.5) * -5, "ferro")
    # cabeça: pele esticada em cima da máquina
    c = t.pinta(t.forma([(40, 70), (52, 40), (84, 24), (116, 20), (150, 24), (180, 40), (192, 70), (190, 108), (170, 132), (116, 140), (62, 132), (42, 108)], 3), "pele", 44, 1.1, 3.5, molhado=0.25, manchas=0.8)
    t.veias(c, 34)
    t.feridas(c, 7, 5)
    # placas parafusadas na pele
    for q in ([(48, 44), (74, 28), (82, 42), (58, 60)], [(160, 30), (184, 48), (178, 66), (154, 48)], [(48, 96), (64, 90), (66, 116), (52, 116)]):
        p = t.pinta(t.forma(q, 0.8, lisa=False), "ferrugem", 7, 0.9, 2, molhado=0.3, manchas=0.8, cor_mancha="#140804")
        cx, cy = np.mean(q, 0)
        t.rebites([(cx + (a - cx) * 0.74, cy + (b - cy) * 0.74) for a, b in q], 1.9)
        t.escorre(cx + 5, max(b for _, b in q) - 3, 14, "#4a0a0c", 3)
    # engrenagem encravada na testa, com um olho dentro
    for i in range(12):
        a = i / 12 * 2 * np.pi
        t.pinta(t.elipse(116 + np.cos(a) * 23, 47 + np.sin(a) * 19, 4.6, 4.6), "ferro", 3, 0.5, 2, molhado=0.4)
    t.pinta(t.elipse(116, 47, 22, 18), "ferro", 6, 0.8, 2, molhado=0.4, manchas=0.7, cor_mancha="#5a2a10")
    t.pinta(t.elipse(116, 47, 16, 13, torto=1.5), "gengiva", 4, 1, 2, molhado=0.9)
    t.olho(116, 47, 12, "#e0480c", "fenda", "gengiva", olha=(0, 0.25))
    t.brilho(116, 48, 22, "#ff4a10", 0.3)
    # olhos desencontrados
    t.olho(74, 70, 16, "#c21a0c", "redonda", "pele", olha=(0.5, 0.3), fecha=0.05)
    t.olho(160, 74, 12, palpebra="pele", cego=True, fecha=0.2)
    t.olho(96, 80, 5.5, "#d8a010", "redonda", "pele", olha=(0.2, 0.4))
    t.olho(140, 62, 5, "#d8a010", "redonda", "pele", olha=(-0.5, 0.3))
    t.olho(52, 80, 5, "#d8a010", "redonda", "pele", olha=(0.6, -0.2))
    t.olho(178, 88, 6, "#c21a0c", "redonda", "pele", olha=(-0.6, 0.4))
    t.escorre(74, 90, 14, "#5a0a0c", 3)
    t.escorre(159, 88, 14, "#6a6230", 3)
    # boca que toma o rosto inteiro
    t.pinta(t.forma([(48, 100), (76, 92), (116, 96), (156, 92), (184, 100), (180, 126), (160, 144), (116, 150), (72, 144), (52, 126)], 2), "gengiva", 7, 1.3, 2.5, molhado=0.9)
    t.pinta(t.forma([(56, 104), (80, 98), (116, 102), (152, 98), (176, 104), (172, 124), (156, 138), (116, 143), (76, 138), (60, 124)], 2), "goela", 14, 0.8, luz=-0.12)
    # a língua é uma esteira de borracha
    t.pinta(t.forma([(88, 122), (144, 122), (168, 171), (64, 171)], 0.8, lisa=False), "ferro", 16, 0.9, 2.5, luz=-0.06, molhado=0.35, manchas=0.8, cor_mancha="#4a0c10")
    for i, y in enumerate((128, 136, 146, 157, 168)):
        d = (y - 122) * 0.49
        t.linha([(88 - d, y), (144 + d, y)], "#040405", 3.0, forca=1, lisa=False)
        t.linha([(89 - d, y + 2.2), (143 + d, y + 2.2)], "#b8c0c0", 1.0, forca=0.55, lisa=False)
    for lado in (-1, 1):
        t.pinta(t.tubo([(116 + lado * 28, 122), (116 + lado * 40, 146), (116 + lado * 53, 171)], 7, 9, 1), "gengiva", 4, 1, 2, molhado=0.9)
    # sobrou um capacete no caminho
    t.pinta(t.forma([(98, 152), (101, 143), (112, 139), (124, 143), (128, 152)], 0.6), "laranja", 7, 0.5, 2, molhado=0.4, manchas=0.9, cor_mancha="#1c0c04")
    t.pinta(t.tubo([(94, 153), (112, 152), (132, 153)], 3.4), "laranja", 2, 0.4, manchas=0.8, cor_mancha="#1c0c04")
    t.linha([(114, 140), (111, 146), (116, 151)], "#050102", 1.6, 0.8)
    t.fileira([(56, 104), (86, 99), (116, 103), (146, 99), (176, 104)], 15, 19, 8, falta=0.08)
    t.fileira([(60, 128), (70, 138), (84, 142)], 5, 15, 7, para_baixo=False, falta=0.1)
    t.fileira([(148, 142), (162, 138), (172, 128)], 5, 15, 7, para_baixo=False, falta=0.1)
    for x, y, h in ((66, 118, 30), (84, 116, 22), (100, 118, 16), (138, 118, 20), (152, 116, 34), (168, 118, 18)):
        t.baba(x, y, h, 2.2)
    t.costura([(98, 24), (92, 34), (84, 40)])
    t.costura([(176, 98), (186, 90), (190, 78)])
    return t.imagem()


def sanguessuga_cobre():
    t = Tela(168, 160, 31)
    # corpo enrolado
    caminho = [(158, 146), (134, 152), (104, 150), (76, 144), (58, 130), (70, 116), (98, 114), (126, 108), (140, 90), (132, 68), (112, 56)]
    raios = [6, 11, 16, 19, 20, 21, 23, 26, 29, 32, 35]
    from pincel import curva
    c = curva(caminho, False, 4)
    n = len(c)
    for i, (x, y) in enumerate(c):
        r = np.interp(i / (n - 1) * 10, range(11), raios)
        m = t.pinta(t.elipse(x, y, r, r * 0.84, 0, 1.2), "cobre", r * 0.75, 1.0, 2.5, luz=0.10, molhado=0.65, sombra=0.16, manchas=0.8, cor_mancha="#3a0c14")
        if i % 3 == 0:
            t.veias(m, 2, "#2c0814")
    t.feridas(t.elipse(126, 100, 24, 18) | t.elipse(90, 130, 30, 14), 6, 4)
    # anéis de cobre apertando a carne
    for q in ([(112, 128), (120, 112), (116, 98)], [(60, 140), (72, 128), (70, 114)]):
        t.pinta(t.tubo(q, 5, 5), "ferro", 2.5, 0.4, molhado=0.6)
    # cabeça: um ralo de dentes
    t.pinta(t.forma([(14, 60), (22, 26), (52, 6), (90, 6), (118, 26), (126, 58), (114, 92), (84, 110), (48, 108), (22, 90)], 4), "cobre", 20, 1.3, 3, molhado=0.7, manchas=0.8, cor_mancha="#3a0c14")
    b = t.pinta(t.elipse(68, 58, 46, 43, 0, 4), "gengiva", 10, 1.7, 2.5, molhado=1.0)
    t.veias(b, 20, "#1c0210", 0.7, 4, 6)
    t.pinta(t.elipse(68, 59, 34, 31, 0, 3), "goela", 16, 1.0, molhado=0.4)
    t.mistura(t.elipse(68, 60, 13, 12), "#000000", 0.95, 4)
    for raio, qtd, alto, largo in ((40, 19, 15, 8), (28, 14, 12, 6.4), (18, 10, 8, 5)):
        for i in t.rng.permutation(qtd):
            if t.rng.random() < 0.07:
                continue
            a = i / qtd * 2 * np.pi + t.rng.normal(0, 0.05)
            t.dente(68 + np.cos(a) * raio, 59 + np.sin(a) * raio * 0.93, alto * t.rng.uniform(0.75, 1.25), largo, np.degrees(a) + 90 + t.rng.normal(0, 9))
    # olhinhos espalhados na testa
    for x, y, r in ((106, 22, 5), (117, 36, 4), (96, 12, 3.6), (122, 52, 5.5), (120, 70, 3.4), (30, 18, 4), (18, 34, 3.4), (108, 48, 3)):
        t.olho(x, y, r, "#a8b820", "redonda", "cobre", olha=(-0.5, 0.4))
    for x, y, h in ((44, 96, 30), (58, 102, 42), (74, 102, 26), (90, 97, 36), (34, 88, 18)):
        t.baba(x, y, h, 2.4, "#b87868")
    # tentáculos em volta da boca
    for i in range(9):
        a = np.radians(20 + i * 20)
        x, y = 68 + np.cos(a) * 50, 58 + np.sin(a) * 47
        k = t.rng.uniform(10, 19)
        if y + k < 156:
            t.pinta(t.tubo([(x, y), (x + np.cos(a) * k * 0.5 + 3, y + np.sin(a) * k * 0.5), (x + np.cos(a) * k, y + k)], 6, 1.8, 0.6), "gengiva", 3, 0.6, molhado=0.9, sombra=0.4)
    return t.imagem()


def crocodilo_lata():
    t = Tela(184, 160, 44)
    # corpo e rabo
    t.pinta(t.tubo([(126, 118), (158, 110), (174, 84), (168, 56), (178, 38)], 42, 6, 2), "lodo", 14, 1.4, 3.5, molhado=0.3, manchas=0.7, cor_mancha="#3a1c14")
    c = t.pinta(t.forma([(84, 92), (116, 78), (150, 88), (166, 114), (156, 146), (110, 154), (78, 142)], 3), "lodo", 26, 1.5, 3.5, molhado=0.35, manchas=0.8, cor_mancha="#3a1c14")
    for x, y, g in ((118, 80, -8), (134, 82, 8), (150, 92, 24), (163, 104, 40), (172, 84, 62), (168, 62, 84)):
        t.dente(x, y + 4, -19, 11, g, "ferrugem")
    # latas rebitadas direto na pele
    for q in ([(110, 100), (138, 98), (142, 124), (112, 128)], [(142, 104), (160, 110), (156, 134), (144, 128)]):
        t.pinta(t.forma(q, 0.8, lisa=False), "ferro", 8, 0.8, 2, molhado=0.5, manchas=1, cor_mancha="#5a2a10")
        cx, cy = np.mean(q, 0)
        t.rebites([(cx + (a - cx) * 0.78, cy + (b - cy) * 0.78) for a, b in q], 1.9)
        t.escorre(cx, q[2][1] - 1, 16, "#5a0c10", 3)
    t.veias(c, 10, "#141c04")
    # patas
    for x in (92, 140):
        t.pinta(t.tubo([(x + 6, 130), (x, 144), (x - 4, 150)], 24, 18, 2), "lodo", 9, 1.3, 3, molhado=0.3, manchas=0.6, cor_mancha="#3a1c14")
        for i in range(4):
            t.dente(x - 14 + i * 8, 150, 9, 5, (1.5 - i) * -8, "osso")
    # mandíbula de baixo
    t.pinta(t.forma([(104, 104), (84, 112), (44, 116), (12, 112), (3, 122), (10, 134), (50, 142), (90, 138), (112, 124)], 2.5), "lodo", 13, 1.4, 3, molhado=0.4, manchas=0.8, cor_mancha="#3a1c14")
    t.pinta(t.forma([(102, 102), (84, 108), (46, 112), (16, 110), (18, 119), (50, 124), (88, 121), (106, 114)], 1.5), "gengiva", 5, 1.2, 2, molhado=1)
    # fundo da boca
    t.pinta(t.forma([(108, 66), (86, 74), (60, 90), (64, 110), (92, 112), (112, 104)], 2), "goela", 14, 1.0, luz=-0.05, molhado=0.3)
    t.pinta(t.forma([(96, 98), (72, 100), (42, 106), (30, 113), (46, 118), (78, 116), (102, 110)], 2), "gengiva", 8, 1.5, 2.5, molhado=1)
    # cabeça de cima, erguida
    k = t.pinta(t.forma([(124, 100), (134, 72), (130, 42), (112, 22), (88, 20), (64, 32), (34, 34), (10, 38), (1, 50), (6, 62), (36, 66), (72, 74), (100, 86), (112, 100)], 2.5), "lodo", 22, 1.6, 3.5, molhado=0.35, manchas=0.9, cor_mancha="#3a1c14")
    t.veias(k, 14, "#141c04")
    t.pinta(t.forma([(8, 58), (36, 63), (72, 71), (100, 84), (108, 98), (98, 94), (72, 82), (38, 73), (10, 67)], 1.2), "gengiva", 4, 1.1, 2, molhado=1)
    t.fileira([(16, 66), (42, 73), (72, 82), (96, 93)], 13, 19, 7, falta=0.08, giro=4)
    t.fileira([(16, 115), (44, 120), (74, 119), (96, 115)], 12, 17, 7, para_baixo=False, falta=0.1, giro=-4)
    # placa de lata no focinho e costura
    p = [(26, 34), (62, 30), (68, 50), (30, 56)]
    t.pinta(t.forma(p, 0.8, lisa=False), "ferrugem", 7, 0.9, 2, molhado=0.4, manchas=0.8, cor_mancha="#140804")
    t.rebites([(31, 38), (58, 35), (62, 47), (34, 52), (46, 36), (48, 50)], 1.8)
    t.costura([(72, 30), (80, 44), (76, 60)])
    t.mistura(t.elipse(9, 45, 3.4, 2.4, -20) | t.elipse(17, 40, 3, 2, -20), "#040502", 1, 0.3)
    t.feridas(k, 6, 4)
    # olhos saltados
    t.pinta(t.elipse(98, 26, 19, 17, 0, 2.5), "lodo", 11, 1.3, 2.5, molhado=0.4, manchas=0.5)
    t.olho(95, 26, 12, "#d8a010", "fenda", "lodo", olha=(-0.5, 0.2), fecha=0.1)
    t.olho(119, 42, 7, palpebra="lodo", cego=True, fecha=0.3)
    t.olho(110, 58, 3.6, "#d8a010", "redonda", "lodo", olha=(-0.5, 0.2))
    t.escorre(94, 40, 16, "#6a6230", 3)
    for x, y, h in ((30, 82, 26), (48, 88, 20), (66, 94, 18), (20, 80, 22), (84, 98, 14), (30, 136, 18), (62, 140, 16)):
        t.baba(x, y, h, 2.2)
    return t.imagem()


def fungo_eco():
    t = Tela(168, 164, 53)
    # raízes
    for x, dx in ((60, -40), (70, -22), (84, 2), (98, 24), (108, 42)):
        t.pinta(t.tubo([(x, 134), (x + dx * 0.5, 150), (x + dx, 158)], 13, 4, 1.8), "podre", 5, 1.1, 2.5, molhado=0.5)
    # corpo que derrete
    c = t.pinta(t.forma([(54, 66), (114, 66), (120, 100), (128, 138), (112, 154), (84, 148), (56, 156), (40, 138), (48, 100)], 4), "osso", 22, 1.4, 3, molhado=0.4, manchas=1, cor_mancha="#4a2c48")
    t.veias(c, 20, "#2c1430")
    # chapéu inchado
    k = t.pinta(t.forma([(6, 58), (10, 34), (34, 14), (72, 7), (112, 9), (146, 25), (162, 52), (152, 74), (118, 68), (84, 74), (48, 68), (18, 76)], 2.5), "podre", 34, 1.5, 4, molhado=0.55, manchas=1, cor_mancha="#5a1018")
    t.veias(k, 24, "#22081c")
    # lâminas por baixo, escorrendo
    t.pinta(t.forma([(20, 68), (50, 62), (84, 67), (118, 62), (148, 68), (128, 82), (84, 88), (40, 82)], 2), "gengiva", 8, 1.4, 2, luz=-0.05, molhado=0.7)
    for i in range(23):
        x = 28 + i * 5
        t.linha([(x, 67), (84 + (x - 84) * 0.78, 84)], "#1a0208", 1.8, forca=0.85, lisa=False)
    # bolhas e caras presas no chapéu
    for x, y, r in ((34, 34, 9), (132, 32, 11), (58, 16, 6), (108, 14, 7), (148, 52, 6), (16, 56, 6)):
        t.pinta(t.elipse(x, y, r, r * 0.9, 0, 1), "dente", r * 0.9, 0.5, 2, molhado=1.2, manchas=0.8, cor_mancha="#6b1019", sombra=0.5)
        t.mistura(t.elipse(x, y, r * 0.35), "#5c1014", 0.7, 1)
    for x, y, e in ((82, 34, 1.0), (56, 46, 0.72), (112, 46, 0.78)):
        t.pinta(t.elipse(x, y, 17 * e, 21 * e, 0, 2), "podre", 9 * e, 1.0, 2, luz=0.1, molhado=0.5, sombra=0.5)
        for lado in (-1, 1):
            t.mistura(t.elipse(x + lado * 6.5 * e, y - 6 * e, 4 * e, 5 * e, torto=1), "#050006", 1, 0.5)
            t.mistura(t.elipse(x + lado * 6.5 * e, y - 5 * e, 1.1 * e), "#ff7a40", 1, 0.3)
        t.pinta(t.elipse(x, y + 9 * e, 6 * e, 9 * e, 0, 1.4), "goela", 5 * e, 0.5, luz=-0.15, sombra=0.4)
        t.fileira([(x - 4.5 * e, y + 3 * e), (x, y + 1.5 * e), (x + 4.5 * e, y + 3 * e)], 4, 5 * e, 2.6 * e, falta=0)
    # o rosto principal
    t.olho(66, 101, 10, "#6a30a8", "redonda", "osso", olha=(0.2, 0.3), fecha=0.1)
    t.olho(103, 98, 13, "#6a30a8", "redonda", "osso", olha=(-0.3, 0.3))
    t.escorre(66, 112, 18, "#2c1030", 4, 0.8)
    t.escorre(104, 112, 14, "#2c1030", 4, 0.8)
    t.pinta(t.forma([(60, 124), (84, 116), (108, 122), (110, 140), (86, 150), (62, 142)], 2.5), "gengiva", 5, 1.2, 2, molhado=0.9)
    t.pinta(t.forma([(65, 126), (84, 120), (103, 125), (104, 138), (86, 145), (67, 139)], 2), "goela", 9, 0.6, luz=-0.1)
    t.fileira([(66, 126), (84, 121), (103, 125)], 9, 11, 4.6, falta=0.1)
    t.fileira([(69, 139), (86, 144), (102, 137)], 8, 10, 4.4, para_baixo=False, falta=0.1)
    for x, y, h in ((30, 76, 26), (44, 80, 16), (124, 80, 30), (138, 74, 20), (74, 136, 20), (94, 138, 16)):
        t.baba(x, y, h, 2.4, "#b890c0")
    # orelhas no lugar dos braços: ele escuta e repete
    for lado in (-1, 1):
        X = lambda v: 84 + lado * v
        t.pinta(t.forma([(X(38), 100), (X(48), 88), (X(66), 88), (X(72), 104), (X(64), 122), (X(52), 134), (X(42), 124)], 2), "pele", 9, 1.0, 2.5, molhado=0.4, manchas=0.5)
        t.pinta(t.forma([(X(44), 103), (X(52), 95), (X(63), 96), (X(66), 106), (X(58), 118), (X(50), 124)], 1.5), "gengiva", 6, 1, 2, luz=-0.1, molhado=0.7, sombra=0.3)
        t.mistura(t.elipse(X(52), 109, 4, 6), "#060002", 0.95, 0.8)
    return t.imagem()


def boca_bueiro():
    t = Tela(232, 172, 77)
    # tampa jogada para trás
    t.pinta(t.elipse(116, 42, 92, 41, 0, 0.6), "ferro", 16, 0.8, 2.5, molhado=0.3, manchas=1, cor_mancha="#4a240c")
    t.pinta(t.elipse(116, 42, 78, 32), "ferro", 6, 0.8, 2.5, luz=-0.1, manchas=1, cor_mancha="#4a240c", sombra=0.3)
    # carne inchada que sobe do cano
    c = t.pinta(t.forma([(34, 164), (28, 120), (36, 76), (58, 42), (90, 24), (124, 28), (150, 20), (182, 44), (200, 82), (204, 124), (198, 164)], 5), "lodo", 46, 1.5, 4, molhado=0.5, manchas=1, cor_mancha="#3c1420")
    t.veias(c, 40, "#101a04")
    t.feridas(c, 10, 5)
    for x, y, r in ((44, 90, 8), (190, 100, 9), (104, 30, 6), (176, 58, 6), (40, 118, 6)):
        t.pinta(t.elipse(x, y, r, r * 0.9, 0, 1), "dente", r * 0.9, 0.5, 2, molhado=1.2, manchas=0.8, cor_mancha="#6b1019", sombra=0.5)
    # olhos em caroços, cada um de um tamanho
    for x, y, r, iris, cego, olha in ((74, 48, 17, "#c21a0c", False, (0.3, 0.45)), (156, 44, 13, "#c21a0c", False, (-0.4, 0.4)), (118, 38, 9, None, True, (0, 0)), (180, 74, 7, "#d8a010", False, (-0.6, 0.2)), (50, 74, 6, "#d8a010", False, (0.6, 0.2)), (134, 58, 4.4, "#d8a010", False, (0, 0.5)), (100, 60, 4, "#d8a010", False, (0.2, 0.5))):
        t.pinta(t.elipse(x, y, r * 1.55, r * 1.5, 0, 3), "lodo", r * 0.8, 1.2, 2.5, molhado=0.5, manchas=0.5, cor_mancha="#3c1420", sombra=0.6)
        if cego:
            t.olho(x, y, r, palpebra="lodo", cego=True, fecha=0.2)
        else:
            t.olho(x, y, r, iris, "fenda" if r > 9 else "redonda", "lodo", olha=olha, fecha=0.05)
    t.escorre(74, 68, 16, "#5a0a0c", 4)
    t.escorre(118, 50, 14, "#8a8248", 3)
    # a boca
    b = t.pinta(t.forma([(38, 112), (52, 84), (86, 70), (118, 74), (150, 69), (182, 84), (196, 112), (190, 146), (166, 166), (66, 166), (44, 146)], 3), "gengiva", 11, 1.6, 2.5, molhado=1)
    t.veias(b, 26, "#1c0210", 0.7, 4, 6)
    t.pinta(t.forma([(52, 114), (64, 94), (90, 82), (118, 86), (146, 81), (172, 94), (182, 114), (176, 142), (156, 160), (78, 160), (58, 142)], 3), "goela", 24, 1.2, 3, luz=-0.03, molhado=0.4)
    t.mistura(t.elipse(117, 116, 34, 22), "#000000", 0.95, 8)
    # campainha pendurada e língua
    t.pinta(t.tubo([(118, 86), (116, 98), (119, 110)], 9, 13, 1.5), "gengiva", 5, 0.8, molhado=1)
    l = t.pinta(t.forma([(82, 164), (80, 140), (98, 128), (118, 134), (140, 127), (156, 142), (152, 166)], 3), "gengiva", 16, 1.9, 2.5, molhado=1.1, luz=0.04)
    t.linha([(118, 136), (116, 150), (118, 164)], "#2a0408", 3, forca=0.8, borrado=0.8)
    t.feridas(l, 3, 4)
    # duas fileiras de dentes
    t.fileira([(62, 100), (88, 87), (118, 91), (148, 86), (174, 100)], 13, 14, 7, falta=0.15)
    t.fileira([(48, 106), (62, 86), (92, 74), (118, 78), (146, 73), (174, 86), (188, 106)], 17, 25, 9.5, falta=0.06)
    t.fileira([(50, 142), (66, 160), (90, 166)], 6, 23, 9, para_baixo=False, falta=0.05)
    t.fileira([(146, 166), (170, 160), (186, 142)], 6, 23, 9, para_baixo=False, falta=0.05)
    for x, y, h in ((70, 112, 34), (86, 104, 46), (104, 108, 24), (134, 106, 36), (152, 104, 48), (166, 112, 28)):
        t.baba(x, y, h, 2.6)
    # borda do bueiro
    t.pinta(t.forma([(4, 154), (228, 154), (232, 172), (0, 172)], 0.8, lisa=False), "ferro", 9, 1, 2.5, molhado=0.3, manchas=1, cor_mancha="#4a240c")
    for i in range(11):
        t.mistura(t.forma([(14 + i * 20, 161), (24 + i * 20, 161), (25 + i * 20, 168), (13 + i * 20, 168)], lisa=False), "#040405", 0.9, 0.3)
    # mãos compridas agarrando a borda
    for lado in (-1, 1):
        X = lambda v: 116 + lado * v
        a = t.pinta(t.tubo([(X(80), 128), (X(106), 112), (X(108), 134), (X(92), 150)], 17, 13, 2.5), "lodo", 7, 1.3, 2.5, molhado=0.5, manchas=0.6, cor_mancha="#3c1420")
        t.veias(a, 6, "#101a04")
        for i in range(5):
            x = 110 - i * 11
            t.pinta(t.tubo([(X(92 + (x - 92) * 0.3), 148), (X(x), 150), (X(x + 1), 161)], 9, 6, 1), "lodo", 4, 1, 2, molhado=0.5, sombra=0.6)
            t.dente(X(x + 1), 159, 12, 5, 0, "osso")
    return t.imagem()


def britador():
    t = Tela(156, 172, 90)
    # martelo de sucata em brasa
    t.pinta(t.tubo([(128, 150), (118, 90), (110, 24)], 7, 7, 0.5, lisa=False), "couro", 3, 0.6, 2)
    t.pinta(t.forma([(80, 9), (118, 5), (121, 34), (84, 39)], 0.8, lisa=False), "ferro", 10, 0.9, 2, molhado=0.4, manchas=1, cor_mancha="#5a2a10")
    m = t.pinta(t.forma([(116, 4), (142, 3), (146, 34), (119, 37)], 0.8, lisa=False), "laranja", 9, 0.9, 2, luz=0.22, molhado=0.3, manchas=0.6, cor_mancha="#5a1002")
    t.mistura(t.elipse(133, 17, 9, 13), "#fff0b0", 0.7, 3)
    t.brilho(132, 18, 48, "#ff7a10", 0.45)
    t.rebites([(88, 11), (110, 8), (90, 32), (112, 29)], 2.2)
    # pernas
    for x, dx in ((58, -3), (90, 4)):
        t.pinta(t.tubo([(x, 122), (x + dx, 144), (x + dx, 160)], 24, 20, 1.2), "pano", 10, 1, 3, manchas=0.6, cor_mancha="#1c0c08")
        t.pinta(t.forma([(x + dx - 15, 154), (x + dx + 6, 150), (x + dx + 15, 160), (x + dx + 14, 171), (x + dx - 17, 171)], 0.6), "couro", 7, 0.8, 2, molhado=0.2)
    # tronco e avental
    t.pinta(t.forma([(24, 66), (46, 52), (102, 52), (124, 66), (122, 100), (112, 134), (36, 134), (28, 100)], 1.2), "pano", 24, 1, 3, manchas=0.7, cor_mancha="#1c0c08")
    a = t.pinta(t.forma([(48, 64), (74, 60), (100, 64), (106, 104), (112, 146), (74, 151), (36, 146), (42, 104)], 1), "couro", 18, 1, 2.5, molhado=0.15, manchas=1, cor_mancha="#140804")
    t.costura([(52, 118), (60, 130), (58, 142)])
    t.pinta(t.forma([(62, 106), (90, 105), (92, 124), (62, 126)], 0.6, lisa=False), "couro", 5, 0.8, 2, luz=-0.04)
    for q in ([(50, 68), (40, 56)], [(98, 68), (108, 56)]):
        t.pinta(t.tubo(q, 6, 6, 0.4), "couro", 2.5, 0.4)
    # braço esquerdo enfaixado
    t.pinta(t.tubo([(32, 70), (16, 92), (22, 118)], 25, 18, 1), "pele", 10, 1, 2.5, manchas=0.5)
    for i in range(7):
        y = 88 + i * 5
        t.pinta(t.tubo([(7 + (i % 2), y + 2), (17, y + 4), (30, y)], 5, 5, 0.6), "osso", 2.2, 0.6, 2, luz=0.02, sombra=0.4, manchas=0.6)
    t.pinta(t.forma([(12, 118), (28, 114), (36, 124), (32, 136), (18, 138), (10, 130)], 1), "couro", 8, 0.9, 2)
    # braço direito segurando o cabo
    b = t.pinta(t.tubo([(116, 70), (136, 88), (124, 108)], 25, 17, 1), "pele", 10, 1, 2.5, manchas=0.5)
    t.veias(b, 4)
    t.linha([(130, 76), (138, 90)], "#6b1a18", 2.2, 1, 0.8, 0.4)
    t.pinta(t.forma([(112, 100), (126, 98), (134, 108), (130, 120), (116, 121), (110, 112)], 1), "couro", 8, 0.9, 2)
    for i in range(4):
        t.linha([(113, 103 + i * 5), (122, 102 + i * 5)], "#0a0402", 1.5, forca=0.8)
    # cabeça
    t.pinta(t.forma([(50, 60), (74, 52), (98, 60), (102, 74), (74, 82), (46, 74)], 1), "pano", 9, 1, 2.5, luz=0.06, manchas=0.4)
    f = t.pinta(t.forma([(53, 28), (62, 14), (76, 11), (89, 16), (96, 30), (94, 48), (84, 62), (74, 66), (63, 62), (54, 48)], 0.8), "pele", 14, 0.9, 2.5, molhado=0.2, manchas=0.35)
    t.pinta(t.forma([(55, 50), (64, 54), (74, 52), (85, 54), (94, 49), (88, 62), (74, 69), (60, 62)], 1.4), "couro", 5, 1.5, 1.6, luz=-0.1, sombra=0.3)
    t.linha([(66, 57), (74, 55.5), (83, 57)], "#0a0202", 1.8, forca=0.9)
    t.pinta(t.forma([(71, 34), (77, 34), (80, 47), (74, 50), (68, 47)], 0.5), "pele", 4, 0.5, luz=0.05, sombra=0.4)
    for x in (64, 84):
        t.mistura(t.elipse(x, 38, 7, 5), "#1c0a0c", 0.75, 1.4)
        t.olho(x, 38, 4.2, "#4a7a84", "redonda", olha=(0.1, 0.1), irritado=False)
        t.linha([(x - 7, 33 + (x > 74) * -1), (x + 6, 33 + (x < 74) * -1 + 1)], "#120806", 3, 2, 1)
    t.linha([(88, 26), (83, 36), (88, 48)], "#7a1c1a", 1.8, 0.8, 0.9, 0.3)
    k = t.pinta(t.forma([(50, 32), (52, 14), (66, 4), (84, 4), (97, 14), (99, 32), (92, 22), (84, 18), (74, 21), (64, 17), (57, 24)], 2), "couro", 7, 1.8, 1.8, luz=-0.08)
    t.pelos(k, 60, "#120806", 6, -0.2, -0.8)
    # o fone laranja remendado
    t.pinta(t.tubo([(50, 38), (51, 16), (74, 5), (97, 16), (99, 38)], 6, 6, 0.4), "laranja", 3, 0.4, molhado=0.5)
    for x in (49, 100):
        t.pinta(t.elipse(x, 39, 9, 13, 0, 0.5), "ferro", 5, 0.5, molhado=0.4)
        t.pinta(t.elipse(x + (2 if x < 74 else -2), 39, 7, 11), "laranja", 5, 0.6, molhado=0.6, manchas=0.5, cor_mancha="#2a1206")
    t.pinta(t.forma([(43, 33), (56, 31), (57, 37), (44, 39)], 0.4, lisa=False), "osso", 2, 0.4, sombra=0.3)
    # cabo e walkman
    t.pinta(t.tubo([(48, 52), (42, 72), (46, 96), (40, 112)], 2.4), "laranja", 1.2, 0.1)
    t.pinta(t.forma([(28, 110), (50, 108), (52, 128), (30, 130)], 0.4, lisa=False), "ferro", 5, 0.5, 2, molhado=0.5)
    for x in (35.5, 44.5):
        t.pinta(t.elipse(x, 118, 3.4), "laranja", 2, 0.2, molhado=0.4, sombra=0.3)
        t.mistura(t.elipse(x, 118, 1.2), "#050202", 1)
    return t.imagem()


MONSTROS = {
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
    pasta = sys.argv[1]
    os.makedirs(pasta, exist_ok=True)
    for nome in sys.argv[2:] or MONSTROS:
        MONSTROS[nome]().save(os.path.join(pasta, nome + ".png"))
        print(nome)
