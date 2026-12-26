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


# ------------------------------------------------------------------ ÁREA 3 · RÁDIO ABANDONADA

def locutor_fantasma():
    t = Tela(168, 168, 101)
    # a parte de baixo se desfaz em farrapos
    for x, dx, l in ((52, -26, 17), (68, -12, 20), (86, 4, 22), (104, 16, 19), (118, 30, 15)):
        t.pinta(t.tubo([(x, 116), (x + dx * 0.4, 138), (x + dx * 0.7, 150), (x + dx, 164)], l, 2, 3), "espectro", 7, 1.3, 3, molhado=0.5, manchas=0.6, cor_mancha="#0a1c24")
    # paletó podre
    c = t.pinta(t.forma([(30, 86), (54, 74), (114, 74), (138, 86), (134, 118), (116, 134), (84, 138), (54, 134), (36, 118)], 3), "tecido", 20, 1.2, 3, luz=0.08, molhado=0.15, manchas=0.8, cor_mancha="#2c0a10")
    t.pinta(t.forma([(70, 76), (98, 76), (92, 104), (84, 122), (76, 104)], 1.5), "osso", 7, 1.2, 2, luz=-0.08, manchas=1, cor_mancha="#5c1014")
    for lado in (-1, 1):
        t.pinta(t.forma([(84 + lado * 14, 75), (84 + lado * 30, 78), (84 + lado * 26, 100), (84 + lado * 6, 124)], 1.5), "tecido", 6, 1, 2, luz=0.14)
    t.pinta(t.forma([(66, 80), (82, 86), (82, 92), (66, 99)], 1), "vinho", 5, 0.8, 2, molhado=0.3)
    t.pinta(t.forma([(102, 80), (86, 86), (86, 92), (102, 99)], 1), "vinho", 5, 0.8, 2, molhado=0.3)
    t.pinta(t.elipse(84, 89, 4.5), "vinho", 3, 0.5, molhado=0.4)
    # pescoço esticado e cabeça comprida
    t.pinta(t.tubo([(84, 80), (82, 68)], 24, 20, 2), "espectro", 8, 1.4, 2.5, molhado=0.4)
    f = t.pinta(t.forma([(50, 24), (62, 8), (84, 2), (106, 8), (118, 26), (118, 50), (108, 70), (84, 78), (60, 70), (50, 50)], 3), "espectro", 24, 1.3, 3, molhado=0.35, manchas=0.8, cor_mancha="#24141c")
    t.veias(f, 22, "#0c2030", 0.7)
    t.costura([(60, 16), (72, 12), (82, 18)])
    # cabelo lambido
    k = t.pinta(t.forma([(48, 26), (56, 8), (84, 0), (110, 6), (120, 28), (112, 18), (96, 12), (78, 12), (62, 16)], 2), "tecido", 6, 2, 1.8, molhado=0.8)
    t.pelos(k, 60, "#08060a", 9, 0.2, 0.8)
    # olhos
    t.olho(66, 34, 13, "#e0b010", "redonda", "espectro", olha=(0.35, 0.4), fecha=0.02)
    t.olho(102, 32, 9, palpebra="espectro", cego=True, fecha=0.15)
    t.olho(88, 16, 4, "#e0b010", "redonda", "espectro", olha=(-0.2, 0.5))
    t.escorre(66, 50, 16, "#081a24", 4, 0.8)
    t.escorre(102, 44, 18, "#5c0a10", 3, 0.8)
    # a boca rasgada em volta do microfone
    t.pinta(t.forma([(50, 52), (66, 56), (84, 54), (102, 56), (118, 50), (114, 68), (102, 82), (84, 88), (66, 82), (54, 68)], 2), "gengiva", 5, 1.2, 2, molhado=1)
    t.pinta(t.forma([(56, 56), (70, 60), (84, 58), (98, 60), (112, 55), (108, 68), (98, 77), (84, 82), (70, 77), (60, 68)], 2), "goela", 9, 0.8, luz=-0.1)
    m = t.pinta(t.forma([(70, 58), (76, 52), (92, 52), (98, 58), (99, 80), (92, 92), (76, 92), (69, 80)], 0.4), "ferro", 11, 0.4, 2, luz=0.05, molhado=0.9)
    for i in range(6):
        y = 57 + i * 6
        t.linha([(71, y), (84, y + 2), (97, y)], "#050608", 2.4, forca=0.95)
    t.linha([(84, 53), (84, 91)], "#d2d8d6", 1.6, forca=0.6)
    t.pinta(t.tubo([(84, 92), (82, 112), (96, 130), (90, 150), (70, 160)], 5, 3), "plastico", 2, 0.3, molhado=0.7)
    t.fileira([(56, 57), (70, 61), (98, 61), (112, 56)], 11, 11, 5, falta=0.12)
    t.fileira([(60, 70), (70, 78), (98, 78), (108, 70)], 9, 10, 5, para_baixo=False, falta=0.15)
    for x, y, h in ((60, 72, 22), (72, 82, 30), (100, 80, 26), (109, 68, 16)):
        t.baba(x, y, h, 2, "#a8d0c8")
    # braços compridos
    for lado in (-1, 1):
        X = lambda v: 84 + lado * v
        t.pinta(t.tubo([(X(48), 88), (X(66), 106), (X(62), 128)], 20, 13, 2), "tecido", 8, 1.2, 3, luz=0.08, manchas=0.6, cor_mancha="#2c0a10")
        t.pinta(t.tubo([(X(62), 126), (X(60), 136)], 11, 10, 1), "espectro", 5, 1, molhado=0.3)
        for i, (dx, dy) in enumerate(((-14, 14), (-6, 22), (3, 22), (11, 15))):
            t.pinta(t.tubo([(X(60), 135), (X(60 + dx * 0.7), 135 + dy * 0.5), (X(60 + dx), 135 + dy)], 6, 3.6, 0.8), "espectro", 3, 0.8, molhado=0.3)
            t.dente(X(60 + dx), 134 + dy, 9, 3.4, -dx * lado * 1.2, "osso")
    return t.imagem()


def fita_rebobinada():
    t = Tela(184, 160, 113)
    # patas de inseto feitas de metal torto
    for lado in (-1, 1):
        for i, (y, dx, dy) in enumerate(((66, 26, -22), (88, 30, 2), (106, 28, 30))):
            x = 92 + lado * 62
            t.pinta(t.tubo([(x, y), (x + lado * dx * 0.7, y + dy - 14), (x + lado * dx, y + dy + 22)], 7, 3.6, 0.8), "ferro", 3, 0.6, 2, molhado=0.4, manchas=0.8, cor_mancha="#5a2a10")
            t.dente(x + lado * dx, y + dy + 20, 14, 5, -lado * 14, "osso")
    # fita escorrendo como tripa
    for q in ([(58, 116), (40, 132), (52, 148), (30, 154)], [(78, 120), (74, 140), (92, 148), (80, 158)], [(108, 120), (118, 138), (102, 152), (120, 158)], [(128, 116), (148, 130), (138, 146), (158, 154)]):
        t.pinta(t.tubo(q, 7, 5, 1), "gengiva", 3, 0.7, 2, molhado=1)
        t.linha(q, "#1a0204", 2, 1.4, 0.7)
    # carcaça
    c = t.pinta(t.forma([(20, 24), (30, 14), (154, 14), (164, 24), (166, 104), (156, 116), (28, 116), (18, 104)], 1.4), "plastico", 16, 2.2, 3.5, luz=0.05, molhado=0.5, manchas=0.9, cor_mancha="#4a0c12")
    for q in ([(22, 40), (40, 36), (34, 20)], [(162, 78), (144, 84), (150, 100)], [(92, 14), (96, 26), (88, 34)]):
        t.linha(q, "#020203", 2, 0.8, 1)
        t.linha([(a + 1, b + 1.4) for a, b in q], "#a0a0a8", 0.8, forca=0.4)
    for x, y in ((28, 22), (156, 22), (28, 108), (156, 108)):
        t.pinta(t.elipse(x, y, 3.4), "ferro", 3, 0.2, molhado=0.6)
        t.linha([(x - 2, y), (x + 2, y)], "#050507", 1.2, forca=1, lisa=False)
    # etiqueta rasgada
    e = t.pinta(t.forma([(36, 24), (148, 22), (150, 44), (132, 42), (118, 47), (98, 42), (74, 47), (54, 42), (36, 46)], 1.2, lisa=False), "osso", 5, 1.4, 2.5, luz=0.02, manchas=1, cor_mancha="#6b1a14", sombra=0.4)
    for i, (x0, x1) in enumerate(((44, 90), (100, 140))):
        t.linha([(x0, 31), ((x0 + x1) / 2, 33), (x1, 30)], "#2a0a0a", 1.6, forca=0.8)
    t.linha([(44, 38), (70, 37), (84, 39)], "#2a0a0a", 1.2, forca=0.7)
    # janela rasgada: carne por dentro
    g = t.pinta(t.forma([(30, 54), (52, 48), (92, 53), (132, 48), (154, 54), (156, 82), (134, 92), (92, 86), (50, 92), (28, 82)], 3), "gengiva", 8, 1.6, 2.5, molhado=1)
    t.veias(g, 18, "#1c0210", 0.7, 4, 7)
    # os dois carretéis são olhos
    for x, r, iris in ((58, 19, "#c21a0c"), (126, 17, "#c21a0c")):
        for i in range(6):
            a = i / 6 * 2 * np.pi + (0.3 if x < 92 else 0)
            t.pinta(t.elipse(x + np.cos(a) * (r + 3), 70 + np.sin(a) * (r + 3), 4, 4), "plastico", 3, 0.3, luz=0.12, molhado=0.7)
        t.olho(x, 70, r, iris, "redonda", olha=(0.45 if x < 92 else -0.45, 0.25))
    t.pinta(t.tubo([(76, 62), (92, 58), (110, 62)], 5, 5, 1), "gengiva", 2.5, 0.8, molhado=1)
    t.pinta(t.tubo([(76, 78), (92, 82), (110, 78)], 5, 5, 1), "gengiva", 2.5, 0.8, molhado=1)
    t.brilho(58, 72, 26, "#ff3010", 0.14)
    t.brilho(126, 72, 24, "#ff3010", 0.14)
    # boca embaixo, onde a fita passa
    t.pinta(t.forma([(38, 98), (64, 92), (92, 95), (120, 92), (146, 98), (140, 118), (118, 128), (92, 130), (66, 128), (44, 118)], 2), "gengiva", 5, 1.2, 2, molhado=1)
    t.pinta(t.forma([(45, 101), (66, 97), (92, 99), (118, 97), (139, 101), (133, 115), (114, 122), (92, 124), (70, 122), (51, 115)], 2), "goela", 9, 0.8, luz=-0.12)
    t.fileira([(46, 101), (68, 98), (92, 100), (116, 98), (138, 101)], 15, 15, 7, falta=0.08)
    t.fileira([(52, 115), (70, 121), (92, 123), (114, 121), (132, 115)], 12, 13, 6.5, para_baixo=False, falta=0.1)
    for x, y, h in ((56, 116, 24), (72, 122, 18), (98, 124, 26), (124, 118, 30)):
        t.baba(x, y, h, 2.2)
    return t.imagem()


def ouvinte_sem_rosto():
    t = Tela(156, 174, 127)
    # pernas e casaco comprido
    t.pinta(t.forma([(48, 84), (78, 76), (108, 84), (122, 124), (132, 172), (24, 172), (34, 124)], 3), "tecido", 24, 1.3, 3.5, luz=0.10, manchas=0.8, cor_mancha="#26100c")
    for x in (52, 66, 90, 106):
        t.linha([(x, 104), (x + (x - 78) * 0.18, 136), (x + (x - 78) * 0.34, 170)], "#030204", 3.4, 1.6, 0.75, 0.8)
    t.pinta(t.forma([(66, 82), (90, 82), (94, 128), (78, 150), (62, 128)], 2), "morta", 9, 1.3, 2.5, luz=-0.05, manchas=0.8)
    for i in range(5):
        for lado in (-1, 1):
            t.linha([(78 + lado * 2, 92 + i * 8), (78 + lado * 12, 90 + i * 9)], "#0a0a08", 2.4, 1.2, 0.7, 0.5)
    # cabeça sem rosto
    t.pinta(t.tubo([(78, 88), (76, 74)], 22, 18, 2), "morta", 8, 1.4, 2.5)
    f = t.pinta(t.forma([(42, 34), (54, 12), (78, 4), (102, 12), (114, 34), (112, 58), (100, 78), (78, 86), (56, 78), (44, 58)], 2.5), "morta", 28, 0.9, 3.5, luz=0.04, molhado=0.3, manchas=0.7)
    t.veias(f, 26, "#2a1430", 0.6)
    # a pele afunda onde deviam estar os olhos
    for x in (62, 94):
        t.mistura(t.elipse(x, 40, 11, 9, torto=2), "#0a0608", 0.75, 3.5)
        t.costura([(x - 9, 42), (x, 38 + (x % 3)), (x + 9, 41)], passo=4)
    # racha vertical cheia de dentes
    t.pinta(t.forma([(78, 20), (87, 36), (90, 56), (84, 74), (78, 80), (71, 72), (66, 54), (70, 36)], 2), "gengiva", 5, 1.3, 2, molhado=1)
    t.pinta(t.forma([(78, 26), (84, 40), (85, 56), (80, 70), (77, 74), (73, 66), (71, 54), (74, 38)], 1.5), "goela", 5, 0.6, luz=-0.15)
    for i in range(7):
        y = 31 + i * 6.4
        l = 5 + 6 * np.sin((i + 0.6) / 7 * np.pi)
        t.dente(78 - l * 0.95, y, 9, 4.4, -90 + t.rng.normal(0, 10))
        t.dente(78 + l * 0.95, y + 3, 9, 4.4, 90 + t.rng.normal(0, 10))
    t.olho(78, 52, 5.5, "#c21a0c", "fenda", olha=(0, 0.1))
    for x, y, h in ((74, 76, 24), (82, 74, 34)):
        t.baba(x, y, h, 2)

    # orelhas por todo lado
    def orelha(x, y, k, lado, giro=0):
        g = np.radians(giro)

        def P(a, b):
            a, b = a * k * lado, b * k
            return (x + a * np.cos(g) - b * np.sin(g), y + a * np.sin(g) + b * np.cos(g))
        t.pinta(t.forma([P(-5, -10), P(2, -14), P(10, -9), P(11, 2), P(6, 11), P(0, 16), P(-5, 9)], 0.8 * k), "pele", 5 * k, 0.9, 2, molhado=0.4, manchas=0.5)
        t.pinta(t.forma([P(-2, -7), P(3, -10), P(7, -5), P(7, 2), P(3, 7), P(-2, 5)], 0.6 * k), "gengiva", 3.5 * k, 0.8, 2, luz=-0.08, molhado=0.8, sombra=0.3)
        t.mistura(t.elipse(*P(1, -1), 2.2 * k, 3.4 * k), "#050002", 0.95, 0.4)
    for q in ((40, 44, 1.5, -1, 0), (116, 44, 1.5, 1, 0), (46, 18, 1.0, -1, 24), (110, 18, 1.0, 1, -24), (78, 4, 0.8, 1, -80), (52, 72, 0.9, -1, -18), (104, 72, 0.9, 1, 18), (60, 104, 0.8, -1, 10), (98, 110, 0.9, 1, -10), (64, 128, 0.7, 1, 20)):
        orelha(*q)
    t.escorre(37, 50, 22, "#5c0a10", 3, 0.9)
    t.escorre(119, 50, 26, "#5c0a10", 3, 0.9)
    # braços compridos com as mãos em concha, para ouvir melhor
    for lado in (-1, 1):
        X = lambda v: 78 + lado * v
        t.pinta(t.tubo([(X(34), 94), (X(60), 112), (X(64), 86), (X(58), 66)], 17, 9, 2), "tecido", 7, 1.2, 3, luz=0.10, manchas=0.5, cor_mancha="#26100c")
        t.pinta(t.elipse(X(57), 60, 8, 9, 0, 1.4), "morta", 5, 1.1, 2, molhado=0.2)
        for i, (dx, dy) in enumerate(((8, -14), (2, -21), (-5, -22), (-12, -17))):
            t.pinta(t.tubo([(X(57 + dx * 0.4), 56), (X(57 + dx * 1.1), 56 + dy * 0.6), (X(57 + dx * 0.8), 56 + dy)], 5.4, 3.4, 0.7), "morta", 3, 0.8, sombra=0.5)
            t.dente(X(57 + dx * 0.8), 57 + dy, -8, 3.2, dx * lado, "osso")
    return t.imagem()


def ultima_transmissao():
    t = Tela(232, 174, 139)
    # antenas tortas
    for q in ([(104, 26), (84, 10), (70, 2)], [(126, 26), (150, 12), (160, 3)], [(52, 48), (34, 32), (38, 18)], [(186, 46), (204, 30), (198, 14)]):
        t.pinta(t.tubo(q, 4, 2.4, 0.5), "ferro", 2, 0.3, molhado=0.7)
        t.pinta(t.elipse(*q[-1], 3.4), "bronze", 2.5, 0.3, molhado=0.9)
    # carne que junta as televisões
    c = t.pinta(t.forma([(24, 66), (56, 44), (90, 26), (142, 26), (178, 42), (210, 66), (216, 116), (204, 160), (150, 172), (80, 172), (28, 160), (16, 116)], 5), "podre", 36, 1.5, 4, molhado=0.6, manchas=1, cor_mancha="#5a1018")
    t.veias(c, 40, "#1c0818")
    t.feridas(c, 9, 5)

    def tv(x, y, w, h, giro, caixa, cor_tela):
        g = np.radians(giro)
        R = lambda a, b: (x + a * np.cos(g) - b * np.sin(g), y + a * np.sin(g) + b * np.cos(g))
        t.pinta(t.forma([R(-w, -h), R(w, -h), R(w, h), R(-w, h)], 1.2, lisa=False), caixa, 9, 1.2, 2.5, luz=0.03, molhado=0.3, manchas=0.9, cor_mancha="#1a0a06")
        m = t.forma([R(-w * 0.76, -h * 0.72), R(0, -h * 0.84), R(w * 0.76, -h * 0.72), R(w * 0.84, 0), R(w * 0.76, h * 0.72), R(0, h * 0.84), R(-w * 0.76, h * 0.72), R(-w * 0.84, 0)])
        t.pinta(m, "plastico", 6, 0.2, luz=-0.12, molhado=0.5)
        dentro = t.forma([R(-w * 0.66, -h * 0.62), R(0, -h * 0.74), R(w * 0.66, -h * 0.62), R(w * 0.74, 0), R(w * 0.66, h * 0.62), R(0, h * 0.74), R(-w * 0.66, h * 0.62), R(-w * 0.74, 0)])
        t.mistura(dentro, cor_tela, 1.0, 0.4)
        return dentro, R

    def chiado(m, forca=0.8):
        n = t.rng.random((t.H // 3 + 1, t.W // 5 + 1)).repeat(3, 0).repeat(5, 1)[:t.H, :t.W]
        for i in range(3):
            t.cor[..., i] = np.where(m & (n > 0.5), t.cor[..., i] * (1 - forca) + forca * (n * 1.3 - 0.45), t.cor[..., i])

    def linhas(m):
        faixa = np.zeros((t.H, t.W), bool)
        faixa[::6] = faixa[1::6] = True
        t.mistura(m & faixa, "#000000", 0.45)
    m, R = tv(42, 88, 27, 23, -9, "couro", "#26343a")
    chiado(m)
    linhas(m)
    m, R = tv(192, 92, 26, 22, 8, "bronze", "#30060a")
    t.pinta(t.forma([R(-14, -4), R(0, -9), R(14, -4), R(10, 8), R(0, 12), R(-10, 8)], 1), "goela", 5, 0.6, luz=-0.1, sombra=0)
    t.fileira([R(-13, -4), R(0, -8), R(13, -4)], 7, 8, 4, falta=0.05)
    t.fileira([R(-9, 7), R(0, 11), R(9, 7)], 5, 7, 4, para_baixo=False, falta=0.05)
    linhas(m)
    m, R = tv(48, 140, 25, 20, 7, "plastico", "#3c2c08")
    t.olho(*R(-7, -1), 7, "#d8a010", "redonda", olha=(0.5, -0.2))
    t.olho(*R(10, 1), 6, "#d8a010", "redonda", olha=(0.5, -0.2))
    linhas(m)
    m, R = tv(186, 142, 26, 20, -6, "couro", "#1c2a30")
    chiado(m)
    for a in (-10, 9):
        t.mistura(t.elipse(*R(a, -4), 4, 5), "#000000", 0.95, 0.6)
    t.mistura(t.elipse(*R(0, 8), 9, 4), "#000000", 0.95, 0.6)
    linhas(m)
    # a televisão do meio
    m, R = tv(116, 80, 50, 44, 2, "bronze", "#3a0408")
    t.pinta(t.elipse(116, 78, 34, 28, 0, 2), "gengiva", 6, 1.2, 2, molhado=1, sombra=0.2)
    t.olho(116, 78, 25, "#d02808", "fenda", olha=(0, 0.1))
    t.brilho(116, 78, 46, "#ff3010", 0.35)
    linhas(m)
    for q in ([(74, 52), (92, 66), (86, 78), (100, 88)], [(158, 104), (142, 94), (146, 84)]):
        t.linha(q, "#e8f4f8", 1.3, 0.6, 0.85)
    for i, x in enumerate((84, 98, 134, 148)):
        t.pinta(t.elipse(x, 119, 4), "ferro", 3, 0.3, molhado=0.7)
    # boca embaixo da televisão do meio
    t.pinta(t.forma([(70, 130), (92, 124), (116, 127), (142, 124), (164, 130), (160, 152), (142, 166), (116, 170), (90, 166), (74, 152)], 2.5), "gengiva", 7, 1.4, 2.5, molhado=1)
    t.pinta(t.forma([(78, 134), (96, 130), (116, 132), (136, 130), (156, 134), (152, 150), (136, 160), (116, 163), (96, 160), (82, 150)], 2), "goela", 14, 0.9, luz=-0.1)
    t.fileira([(78, 133), (96, 130), (116, 133), (136, 130), (156, 133)], 14, 18, 8, falta=0.06)
    t.fileira([(84, 152), (98, 160), (116, 163), (134, 160), (150, 152)], 11, 15, 7.5, para_baixo=False, falta=0.08)
    for x, y, h in ((88, 150, 20), (104, 150, 22), (128, 152, 20), (144, 148, 24)):
        t.baba(x, y, h, 2.4)
    # cabos que são braços
    for lado in (-1, 1):
        X = lambda v: 116 + lado * v
        for k, q in enumerate(([(X(88), 116), (X(110), 126), (X(106), 150), (X(98), 166)], [(X(84), 122), (X(98), 138), (X(90), 158), (X(80), 170)])):
            t.pinta(t.tubo(q, 9, 5, 1), "plastico" if k else "gengiva", 4, 0.7, 2, luz=0.04, molhado=0.9)
        t.pinta(t.forma([(X(92), 160), (X(104), 160), (X(105), 172), (X(91), 172)], 0.5, lisa=False), "ferro", 4, 0.4, molhado=0.6)
    for x, y, r in ((86, 34, 5), (146, 36, 6), (18, 118, 4), (212, 118, 5)):
        t.olho(x, y, r, "#d8a010", "redonda", "podre", olha=(0.1, 0.4))
    return t.imagem()


# ------------------------------------------------------------------ ÁREA 4 · CATEDRAL DO RUÍDO

def freira_metronomo():
    t = Tela(156, 174, 149)
    # hábito comprido
    t.pinta(t.forma([(50, 74), (78, 66), (106, 74), (120, 116), (138, 172), (18, 172), (36, 116)], 3), "tecido", 26, 1.2, 4, luz=0.06, manchas=0.7, cor_mancha="#1c0608")
    for x in (40, 56, 100, 116):
        t.linha([(78 + (x - 78) * 0.7, 100), (x, 140), (78 + (x - 78) * 1.3, 171)], "#020103", 4, 2, 0.8, 0.9)
    # véu
    t.pinta(t.forma([(34, 60), (38, 26), (58, 6), (78, 2), (98, 6), (118, 26), (122, 60), (130, 98), (112, 90), (44, 90), (26, 98)], 2.5), "tecido", 14, 1.2, 3.5, luz=0.10, manchas=0.5, cor_mancha="#1c0608")
    t.pinta(t.forma([(46, 44), (54, 20), (78, 12), (102, 20), (110, 44), (108, 72), (98, 90), (78, 96), (58, 90), (48, 72)], 1.5), "osso", 6, 1.1, 2, luz=0.02, manchas=1, cor_mancha="#5c1014")
    f = t.pinta(t.forma([(54, 42), (60, 26), (78, 20), (96, 26), (102, 42), (100, 64), (92, 80), (78, 86), (64, 80), (56, 64)], 2), "morta", 18, 1.1, 3, luz=0.06, molhado=0.3, manchas=0.7)
    t.veias(f, 16, "#241430", 0.65)
    # olhos fundos chorando preto
    t.olho(67, 44, 8.5, palpebra="morta", cego=True, fecha=0.05)
    t.olho(91, 45, 7, "#c21a0c", "redonda", "morta", olha=(-0.3, 0.3), fecha=0.1)
    for x, h in ((63, 34), (69, 26), (89, 30), (94, 22)):
        t.escorre(x, 51, h, "#060205", 3, 0.95)
    t.pinta(t.forma([(76, 48), (80, 48), (83, 60), (78, 63), (73, 60)], 0.6), "morta", 4, 0.6, sombra=0.4)
    # boca costurada que está arrebentando
    t.pinta(t.forma([(60, 70), (70, 66), (78, 68), (88, 66), (96, 70), (90, 78), (78, 81), (66, 78)], 1.5), "goela", 4, 0.6, luz=-0.1)
    t.fileira([(63, 70), (78, 69), (93, 70)], 8, 6, 3.6, falta=0.05)
    t.fileira([(66, 78), (78, 80), (90, 78)], 7, 6, 3.6, para_baixo=False, falta=0.05)
    for x in (64, 70, 77, 84, 91):
        t.linha([(x, 64), (x + 1, 72), (x - 1, 82)], "#120406", 1.2, forca=1)
    # metrônomo enfiado no peito
    t.mistura(t.elipse(78, 128, 36, 36, torto=3), "#5c0a10", 0.8, 3)
    t.pinta(t.forma([(48, 162), (62, 98), (94, 98), (108, 162)], 1, lisa=False), "gengiva", 6, 1.4, 2, molhado=1)
    t.pinta(t.forma([(53, 158), (65, 102), (91, 102), (103, 158)], 0.6, lisa=False), "couro", 9, 0.9, 2.5, luz=0.05, molhado=0.4, manchas=0.8, cor_mancha="#1a0604")
    t.pinta(t.forma([(62, 150), (70, 108), (86, 108), (94, 150)], 0.4, lisa=False), "plastico", 5, 0.4, luz=-0.12)
    for i in range(8):
        t.linha([(75, 112 + i * 5), (81, 112 + i * 5)], "#d9c98a", 1.1, forca=0.8, lisa=False)
    t.pinta(t.tubo([(78, 150), (64, 104), (58, 84)], 3, 2.4), "ferro", 1.6, 0.1, luz=0.2, molhado=1)
    t.pinta(t.forma([(60, 108), (72, 104), (74, 116), (64, 120)], 0.4), "bronze", 4, 0.4, molhado=1)
    t.pinta(t.elipse(78, 152, 6), "bronze", 4, 0.4, molhado=1)
    t.costura([(46, 120), (50, 138), (47, 156)])
    t.costura([(110, 120), (106, 138), (109, 156)])
    # mãos postas ao contrário, dedos compridos demais
    for lado in (-1, 1):
        X = lambda v: 78 + lado * v
        t.pinta(t.tubo([(X(32), 96), (X(58), 118), (X(54), 146)], 21, 15, 2.5), "tecido", 8, 1.2, 3, luz=0.10, manchas=0.5, cor_mancha="#1c0608")
        t.pinta(t.elipse(X(53), 150, 8, 7, 0, 1.4), "morta", 5, 1, 2)
        for i, (dx, dy) in enumerate(((14, 13), (6, 19), (-3, 19), (-11, 14))):
            t.pinta(t.tubo([(X(53 + dx * 0.4), 150), (X(53 + dx * 1.2), 150 + dy * 0.5), (X(53 + dx), 150 + dy)], 5.4, 3.4, 0.7), "morta", 3, 0.8, sombra=0.5)
    # auréola de ferro torto
    for i in range(9):
        a = np.pi + (i + 0.5) / 9 * np.pi
        t.dente(78 + np.cos(a) * 45, 34 + np.sin(a) * 32, -11, 4.5, np.degrees(a) + 90, "ferro")
    return t.imagem()


def orgao_ossos():
    t = Tela(184, 170, 157)
    # tubos de osso
    alturas = [46, 30, 16, 6, 2, 8, 20, 34, 50]
    for i in t.rng.permutation(9):
        x = 28 + i * 16
        t.pinta(t.tubo([(x, 104), (x + (i % 3 - 1) * 1.5, (104 + alturas[i]) / 2), (x, alturas[i] + 7)], 13, 11, 1.4), "osso", 6, 1.2, 2.5, molhado=0.25, manchas=0.9, cor_mancha="#4a1a10")
        t.pinta(t.elipse(x - 3.5, alturas[i] + 7, 5, 5.4, 0, 0.8), "osso", 4, 0.8, 2)
        t.pinta(t.elipse(x + 3.5, alturas[i] + 7, 5, 5.4, 0, 0.8), "osso", 4, 0.8, 2)
        t.pinta(t.forma([(x - 4, 84), (x + 4, 84), (x + 3, 95), (x - 3, 95)], 0.6), "goela", 3, 0.3, luz=-0.15, sombra=0.2)
    # carne segurando tudo
    c = t.pinta(t.forma([(12, 92), (40, 84), (64, 92), (92, 82), (120, 92), (146, 84), (172, 92), (174, 138), (152, 160), (92, 168), (32, 160), (10, 138)], 4), "pele", 24, 1.5, 3.5, molhado=0.5, manchas=0.9)
    t.veias(c, 34, "#340a18", 0.65)
    t.feridas(c, 6, 5)
    # caveira no meio
    k = t.pinta(t.forma([(58, 74), (66, 52), (92, 42), (118, 52), (126, 74), (120, 94), (110, 104), (74, 104), (64, 94)], 1.6), "osso", 22, 1.0, 3, luz=0.04, molhado=0.35, manchas=0.8, cor_mancha="#4a1a10")
    t.linha([(88, 43), (94, 54), (86, 62), (92, 70)], "#120804", 2, 0.8, 1)
    for x in (77, 107):
        t.pinta(t.elipse(x, 76, 12, 11, 0, 1.6), "goela", 7, 0.6, luz=-0.15, sombra=0.4)
    t.olho(77, 76, 8, "#c21a0c", "fenda", olha=(0.3, 0.2))
    t.olho(107, 76, 5, "#e0b010", "redonda", olha=(-0.3, 0.2))
    t.pinta(t.forma([(92, 84), (98, 96), (92, 94), (86, 96)], 0.5), "goela", 3, 0.3, luz=-0.15, sombra=0.2)
    t.escorre(77, 88, 14, "#5c0a10", 4, 0.9)
    # teclado que é dentadura, em duas fileiras
    t.pinta(t.forma([(22, 112), (56, 104), (92, 107), (128, 104), (162, 112), (160, 146), (128, 160), (92, 164), (56, 160), (24, 146)], 2.5), "gengiva", 7, 1.4, 2.5, molhado=1)
    t.pinta(t.forma([(30, 118), (60, 112), (92, 114), (124, 112), (154, 118), (150, 142), (124, 152), (92, 155), (60, 152), (34, 142)], 2), "goela", 12, 0.8, luz=-0.1)
    for i in range(15):
        x = 33 + i * 8.4
        y = 116 - 4 * np.sin(i / 14 * np.pi)
        t.dente(x, y, 19 + t.rng.uniform(-3, 4), 8.6, t.rng.normal(0, 5))
    for i in range(14):
        if i % 7 in (2, 6):
            continue
        x = 37 + i * 8.4
        y = 114 - 4 * np.sin(i / 14 * np.pi)
        t.pinta(t.forma([(x - 2, y - 2), (x + 2.4, y - 2), (x + 2, y + 9), (x - 1.6, y + 9)], 0.3, lisa=False), "plastico", 2, 0.2, molhado=0.8, sombra=0.5)
    t.fileira([(36, 142), (62, 151), (92, 155), (122, 151), (148, 142)], 13, 15, 8, para_baixo=False, falta=0.1)
    for x, y, h in ((48, 142, 22), (70, 148, 18), (104, 150, 18), (134, 144, 24)):
        t.baba(x, y, h, 2.4)
    # mãos que tocam sozinhas
    for lado in (-1, 1):
        X = lambda v: 92 + lado * v
        t.pinta(t.tubo([(X(82), 122), (X(88), 144), (X(66), 146)], 13, 10, 2), "pele", 6, 1.1, 2.5, molhado=0.3, manchas=0.5)
        for i in range(5):
            x = 66 - i * 7
            t.pinta(t.tubo([(X(66 - i * 3), 144), (X(x), 137), (X(x - 2), 147)], 5.4, 3.8, 0.7), "pele", 3, 0.8, sombra=0.6)
            t.dente(X(x - 2), 146, 8, 3.4, lado * 6, "osso")
    return t.imagem()


def sino_rachado():
    t = Tela(168, 172, 163)
    # a carne onde ele está pendurado
    for q in ([(84, 26), (60, 10), (38, 2)], [(84, 26), (106, 8), (132, 2)], [(84, 28), (82, 12), (88, 0)]):
        t.pinta(t.tubo(q, 13, 9, 2), "gengiva", 6, 1.2, 2.5, molhado=1)
    t.pinta(t.forma([(66, 20), (84, 12), (102, 20), (100, 34), (68, 34)], 1), "bronze", 7, 0.8, 2, molhado=0.6, manchas=0.6, cor_mancha="#1c2c1c")
    # sino
    c = t.pinta(t.forma([(62, 32), (84, 26), (106, 32), (120, 58), (128, 92), (146, 122), (140, 132), (84, 138), (28, 132), (22, 122), (40, 92), (48, 58)], 1.4), "bronze", 40, 1.1, 3.5, luz=0.02, molhado=0.55, manchas=1, cor_mancha="#16301f")
    for y, w in ((46, 30), (104, 50), (112, 54)):
        t.linha([(84 - w, y), (84, y + 5), (84 + w, y)], "#120a02", 2.6, forca=0.85)
        t.linha([(84 - w, y + 2.6), (84, y + 7.6), (84 + w, y + 2.6)], "#eee0a0", 1.0, forca=0.5)
    # rachadura: por dentro ele é vivo
    g = t.pinta(t.forma([(90, 34), (100, 46), (94, 56), (112, 66), (116, 84), (104, 98), (110, 118), (98, 132), (88, 116), (74, 100), (58, 88), (58, 70), (72, 58), (80, 48)], 3), "gengiva", 9, 1.6, 2.5, molhado=1)
    t.veias(g, 14, "#1c0210", 0.7, 4, 6)
    t.olho(86, 77, 20, "#e0b010", "fenda", "gengiva", olha=(-0.1, 0.15), fecha=0.08)
    t.brilho(86, 78, 30, "#ffc020", 0.2)
    t.olho(101, 110, 6, "#c21a0c", "redonda", "gengiva", olha=(-0.4, -0.3))
    t.olho(88, 46, 4.4, "#c21a0c", "redonda", "gengiva", olha=(-0.2, 0.5))
    for q in ([(48, 60), (40, 70), (46, 82), (36, 96)], [(118, 62), (126, 74), (122, 86)], [(58, 88), (44, 100), (48, 116), (38, 128)]):
        t.linha(q, "#050301", 2.4, 0.8, 1)
        t.linha([(a + 1.4, b + 1) for a, b in q], "#eee0a0", 0.8, forca=0.4)
    # borda com dentes e o badalo que é língua
    t.pinta(t.forma([(24, 124), (54, 131), (84, 133), (114, 131), (144, 124), (138, 140), (112, 148), (84, 150), (56, 148), (30, 140)], 2), "gengiva", 6, 1.2, 2, molhado=1)
    t.pinta(t.forma([(34, 133), (84, 139), (134, 133), (126, 142), (84, 146), (42, 142)], 1.5), "goela", 4, 0.5, luz=-0.12, sombra=0.3)
    l = t.pinta(t.tubo([(84, 138), (88, 150), (80, 158)], 13, 17, 2), "gengiva", 7, 1.4, 2.5, molhado=1.1, luz=0.04)
    t.pinta(t.elipse(80, 160, 13, 10, 0, 1), "bronze", 9, 0.7, 2, molhado=0.8, manchas=0.6, cor_mancha="#5c0a10")
    t.fileira([(30, 134), (56, 141), (84, 143), (112, 141), (138, 134)], 17, 16, 7.4, falta=0.08)
    for x, y, h in ((44, 146, 20), (62, 150, 18), (106, 150, 18), (124, 146, 22)):
        t.baba(x, y, h, 2.2)
    # braços que saem dos lados
    for lado in (-1, 1):
        X = lambda v: 84 + lado * v
        a = t.pinta(t.tubo([(X(42), 92), (X(66), 78), (X(74), 104), (X(66), 124)], 14, 10, 2), "morta", 6, 1.1, 2.5, manchas=0.6)
        t.veias(a, 5, "#28182c")
        for i, (dx, dy) in enumerate(((10, 14), (3, 20), (-5, 20), (-12, 14))):
            t.pinta(t.tubo([(X(66), 123), (X(66 + dx * 0.8), 123 + dy * 0.5), (X(66 + dx), 123 + dy)], 5.6, 3.4, 0.8), "morta", 3, 0.8)
            t.dente(X(66 + dx), 122 + dy, 9, 3.4, -dx * lado * 1.2, "osso")
    return t.imagem()


def soprano_cega():
    t = Tela(232, 174, 173)
    # vestido que parece cortina de teatro
    t.pinta(t.forma([(50, 118), (82, 100), (150, 100), (182, 118), (206, 146), (222, 174), (10, 174), (26, 146)], 3), "vinho", 26, 1.4, 4, luz=0.05, molhado=0.2, manchas=0.7, cor_mancha="#0c0204")
    for x in (40, 62, 84, 148, 170, 192):
        t.linha([(116 + (x - 116) * 0.72, 122), (x, 150), (116 + (x - 116) * 1.2, 173)], "#0a0104", 4.4, 2, 0.8, 1)
    # cabelo armado com ossos
    h = t.pinta(t.forma([(58, 62), (50, 34), (70, 12), (98, 2), (134, 2), (162, 12), (182, 34), (174, 62), (150, 40), (82, 40)], 5), "tecido", 16, 2.6, 3, luz=0.08, molhado=0.6)
    t.pelos(h, 120, "#050306", 12, 0, -0.7)
    for x, y, g in ((70, 20, -34), (92, 8, -14), (140, 8, 14), (164, 20, 34)):
        t.dente(x, y + 8, -24, 7, g, "osso")
    # pescoço inchado
    c = t.pinta(t.forma([(74, 96), (90, 78), (142, 78), (158, 96), (164, 124), (142, 142), (116, 146), (90, 142), (68, 124)], 3), "pele", 22, 1.4, 3.5, molhado=0.4, manchas=0.8)
    t.veias(c, 24, "#4a0c20", 0.7)
    for lado in (-1, 1):
        t.pinta(t.elipse(116 + lado * 32, 118, 17, 15, 0, 2), "pele", 13, 1.2, 3, molhado=0.7, manchas=0.6)
    # gola de babado sujo
    for i in range(15):
        a = np.pi * (0.04 + 0.92 * i / 14)
        x, y = 116 - np.cos(a) * 66, 128 + np.sin(a) * 18
        t.pinta(t.elipse(x, y, 9.5, 8, 0, 1.6), "osso", 5, 1.2, 2, manchas=0.9, cor_mancha="#6b1a14")
        t.mistura(t.elipse(x, y + 1, 3.4, 3), "#1c0c08", 0.8, 1)
    # rosto esticado
    f = t.pinta(t.forma([(66, 52), (74, 28), (96, 16), (136, 16), (158, 28), (166, 52), (168, 88), (156, 118), (134, 134), (98, 134), (76, 118), (64, 88)], 2.5), "pele", 34, 1.1, 3.5, luz=0.03, molhado=0.35, manchas=0.7)
    t.veias(f, 34, "#4a0c20", 0.6)
    t.feridas(f, 5, 4)
    # olhos costurados, com os pontos arrebentando
    for x, r in ((90, 15), (142, 15)):
        t.pinta(t.elipse(x, 44, r, r * 0.8, 0, 2), "pele", 9, 1.2, 2.5, luz=0.05, molhado=0.5, manchas=0.6, cor_mancha="#6b1019")
        t.linha([(x - r + 2, 45), (x, 49), (x + r - 2, 44)], "#160306", 3, forca=1)
        for i in range(6):
            a = x - r + 5 + i * (2 * r - 10) / 5
            t.linha([(a - 1.5, 38), (a + 0.5, 47), (a - 0.5, 55)], "#0a0608", 1.5, forca=1)
        for dx, hh in ((-6, 32), (1, 44), (7, 28)):
            t.escorre(x + dx, 52, hh, "#5c0a10", 3.4, 0.9)
    t.olho(116, 27, 5, palpebra="pele", cego=True, fecha=0.2)
    # a boca, que tem outra boca dentro
    b = t.pinta(t.forma([(76, 82), (92, 66), (116, 62), (140, 66), (156, 82), (158, 106), (144, 128), (116, 136), (88, 128), (74, 106)], 2), "gengiva", 8, 1.5, 2.5, molhado=1.1)
    t.veias(b, 14, "#1c0210", 0.7, 4, 6)
    t.pinta(t.forma([(84, 86), (98, 74), (116, 71), (134, 74), (148, 86), (149, 104), (137, 120), (116, 127), (95, 120), (83, 104)], 2), "goela", 14, 1, luz=-0.03, molhado=0.4)
    t.pinta(t.forma([(98, 94), (106, 86), (116, 84), (126, 86), (134, 94), (134, 106), (126, 114), (116, 117), (106, 114), (98, 106)], 1.5), "gengiva", 5, 1.3, 2, molhado=1.1)
    t.pinta(t.forma([(103, 96), (110, 90), (116, 89), (122, 90), (129, 96), (128, 105), (122, 110), (116, 112), (110, 110), (104, 105)], 1), "goela", 5, 0.4, luz=-0.15, sombra=0.2)
    t.olho(116, 100, 7, "#c21a0c", "fenda", olha=(0, 0))
    for raio, qtd, alto, largo in ((1.0, 24, 15, 7), (0.46, 14, 8, 4)):
        for i in t.rng.permutation(qtd):
            if t.rng.random() < 0.06:
                continue
            a = i / qtd * 2 * np.pi
            x, y = 116 + np.cos(a) * 35 * raio, 99 + np.sin(a) * 30 * raio
            t.dente(x, y, alto * t.rng.uniform(0.75, 1.25), largo, np.degrees(a) + 90 + t.rng.normal(0, 8))
    for x, y, hh in ((94, 118, 28), (104, 124, 38), (126, 124, 32), (138, 116, 24)):
        t.baba(x, y, hh, 2.4)
    # mãos abertas procurando você
    for lado in (-1, 1):
        X = lambda v: 116 + lado * v
        t.pinta(t.tubo([(X(62), 138), (X(90), 130), (X(94), 98), (X(90), 78)], 19, 12, 2.5), "pele", 8, 1.2, 3, molhado=0.3, manchas=0.6)
        t.pinta(t.elipse(X(90), 70, 11, 12, 0, 1.6), "pele", 7, 1.1, 2.5, molhado=0.3)
        t.pinta(t.elipse(X(90), 71, 6, 6.6, 0, 1), "gengiva", 4, 1, molhado=1, sombra=0.3)
        t.olho(X(90), 71, 4.6, "#e0b010", "fenda", olha=(0, 0))
        for i, (dx, dy) in enumerate(((16, -12), (9, -27), (-1, -32), (-11, -26), (-17, -10))):
            t.pinta(t.tubo([(X(90 + dx * 0.4), 64), (X(90 + dx * 1.1), 64 + dy * 0.6), (X(90 + dx * 0.95), 64 + dy)], 7, 4.2, 1), "pele", 4, 0.9, sombra=0.5)
            t.dente(X(90 + dx * 0.95), 66 + dy, -11, 4.4, dx * lado * 1.3, "osso")
    return t.imagem()


# ------------------------------------------------------------------ ÁREA 5 · NÚCLEO

def cabo_serpente():
    from pincel import curva
    t = Tela(184, 166, 181)
    # corpo: um feixe de cabos enrolado
    caminho = [(176, 126), (160, 152), (120, 158), (76, 156), (40, 146), (30, 126), (56, 112), (100, 116), (136, 106), (146, 84), (128, 66), (104, 58)]
    c = curva(caminho, False, 5)
    n = len(c)
    rampas = ["plastico", "vinho", "plastico", "cobre", "ferro"]
    for i in range(0, n, 1):
        x, y = c[i]
        r = np.interp(i / (n - 1), [0, 0.15, 0.6, 1], [3, 10, 17, 19])
        t.pinta(t.elipse(x, y, r, r * 0.92, 0, 0.8), "plastico", r * 0.8, 0.8, 2, luz=0.06, molhado=0.5, sombra=0.2)
    d = np.array(c)
    tang = np.gradient(d, axis=0)
    nor = np.stack([-tang[:, 1], tang[:, 0]], 1) / (np.linalg.norm(tang, axis=1)[:, None] + 1e-6)
    for k, desl in enumerate((-0.72, -0.36, 0.0, 0.36, 0.72)):
        r = np.interp(np.linspace(0, 1, n), [0, 0.15, 0.6, 1], [3, 10, 17, 19])
        onda = np.sin(np.linspace(0, 16, n) + k * 1.25) * 0.16
        q = d + nor * (r * (desl + onda))[:, None]
        t.pinta(t.tubo([tuple(v) for v in q[2:]], 5.4, 7.4, 0.5, lisa=False), rampas[k], 3, 0.5, 2, luz=0.06, molhado=0.9, sombra=0.35)
    t.feridas(t.elipse(80, 136, 40, 16) | t.elipse(138, 96, 14, 20), 7, 4)
    for x, y, dx, dy in ((58, 112, -12, -14), (84, 116, 4, -16), (150, 92, 18, -8), (40, 140, -16, 4), (110, 156, 8, 8)):
        t.pinta(t.tubo([(x, y), (x + dx * 0.6, y + dy * 0.4), (x + dx, y + dy)], 2.6, 1.4), "cobre", 1.3, 0.1, molhado=1)
    # cabeça
    t.pinta(t.forma([(130, 66), (118, 38), (94, 18), (62, 10), (30, 20), (8, 40), (2, 58), (14, 66), (50, 66), (86, 76), (110, 90)], 2.5), "gengiva", 22, 1.5, 3.5, luz=0.02, molhado=0.8, manchas=0.6, cor_mancha="#14040c")
    k = t.pinta(t.forma([(124, 60), (110, 34), (86, 18), (60, 14), (36, 24), (50, 36), (78, 40), (100, 58)], 2), "plastico", 9, 1.2, 2.5, luz=0.05, molhado=0.7)
    for q in ([(48, 18), (70, 26), (98, 34), (118, 56)], [(60, 13), (86, 22), (110, 42)]):
        t.pinta(t.tubo(q, 4.6, 4.6, 0.6), "vinho", 2.2, 0.4, molhado=0.9)
    # goela e mandíbula
    t.pinta(t.forma([(108, 84), (84, 72), (50, 66), (16, 64), (22, 82), (40, 98), (68, 108), (96, 106)], 2.5), "goela", 13, 1, luz=-0.04, molhado=0.4)
    t.pinta(t.forma([(116, 90), (100, 100), (72, 106), (44, 100), (24, 88), (22, 98), (40, 114), (72, 122), (102, 116), (120, 104)], 2.5), "gengiva", 10, 1.5, 3, molhado=1)
    # presas que são plugues
    for x, y, a, g in ((24, 66, 30, 6), (50, 68, 24, 2)):
        t.pinta(t.tubo([(x, y - 2), (x + g * 0.2, y + 8)], 10, 9), "plastico", 4, 0.3, luz=0.08, molhado=0.9)
        for dx in (-3, 3):
            t.dente(x + dx, y + 8, a, 5, g, "ferro")
    t.fileira([(36, 68), (62, 71), (84, 77), (104, 86)], 9, 13, 5.4, falta=0.1)
    t.fileira([(34, 96), (56, 106), (82, 108), (104, 103)], 11, 13, 6, para_baixo=False, falta=0.1)
    t.pinta(t.tubo([(84, 100), (58, 96), (34, 104), (22, 118), (10, 116)], 6, 2.4, 0.8), "gengiva", 3, 0.6, molhado=1.1)
    t.pinta(t.tubo([(22, 118), (16, 128)], 3, 1.6), "gengiva", 1.6, 0.4, molhado=1.1)
    # olhos
    t.olho(66, 42, 14, "#3fd040", "fenda", "gengiva", olha=(-0.35, 0.25), fecha=0.05)
    t.olho(94, 56, 7, "#3fd040", "fenda", "gengiva", olha=(-0.35, 0.25))
    t.olho(40, 42, 5, "#3fd040", "fenda", "gengiva", olha=(-0.35, 0.25))
    t.brilho(66, 44, 26, "#40ff50", 0.14)
    t.mistura(t.elipse(11, 48, 3, 2, 20) | t.elipse(20, 42, 3, 2, 20), "#050002", 1, 0.3)
    for x, y, h in ((36, 82, 26), (62, 88, 22), (80, 90, 20), (30, 100, 20)):
        t.baba(x, y, h, 2.2)
    return t.imagem()


def guardiao_subwoofer():
    t = Tela(184, 174, 191)
    # pernas curtas
    for x in (62, 122):
        t.pinta(t.tubo([(x, 136), (x + (x - 92) * 0.12, 156)], 27, 25, 2), "pele", 11, 1.2, 3, molhado=0.3, manchas=0.7)
        t.pinta(t.forma([(x - 19, 160), (x + 18, 158), (x + 22, 172), (x - 22, 172)], 1), "ferro", 7, 0.8, 2, molhado=0.4, manchas=0.8, cor_mancha="#5a2a10")
    # braços enormes
    for lado in (-1, 1):
        X = lambda v: 92 + lado * v
        a = t.pinta(t.tubo([(X(56), 46), (X(78), 70), (X(74), 104)], 31, 24, 3), "pele", 13, 1.3, 3.5, molhado=0.3, manchas=0.8)
        t.veias(a, 12)
        t.costura([(X(66), 48), (X(76), 62), (X(72), 78)])
        t.pinta(t.forma([(X(58), 100), (X(90), 100), (X(91), 130), (X(57), 130)], 1, lisa=False), "plastico", 9, 0.8, 2, luz=0.04, molhado=0.6)
        t.pinta(t.elipse(X(74), 115, 12, 12), "ferro", 5, 0.3, molhado=0.7)
        t.pinta(t.elipse(X(74), 115, 9, 9), "goela", 5, 0.4, luz=-0.1, sombra=0.2)
        t.olho(X(74), 115, 6, "#e0b010", "redonda", olha=(-lado * 0.4, -0.2))
        for i in range(4):
            t.dente(X(62 + i * 8), 130, 15, 7, lado * (i - 1.5) * -5, "ferro")
    # caixa de som rachada
    t.pinta(t.forma([(38, 10), (146, 10), (152, 146), (32, 146)], 1.6, lisa=False), "couro", 18, 1.3, 3.5, luz=0.02, molhado=0.25, manchas=1, cor_mancha="#0c0402")
    for q in ([(40, 12), (56, 34), (48, 52)], [(146, 100), (132, 116), (140, 134)], [(38, 122), (54, 130), (50, 144)]):
        t.pinta(t.tubo(q, 4.6, 2, 1), "gengiva", 2, 0.6, molhado=1)
        t.linha(q, "#0a0204", 1.2, forca=0.9)
    for q in ([(38, 10), (56, 10), (54, 24), (38, 26)], [(146, 10), (128, 10), (130, 24), (146, 26)], [(32, 146), (52, 146), (50, 130), (33, 130)], [(152, 146), (132, 146), (134, 130), (151, 130)]):
        t.pinta(t.forma(q, 0.4, lisa=False), "ferro", 5, 0.6, 2, molhado=0.6, manchas=0.5, cor_mancha="#5a2a10")
        t.rebites([tuple(np.mean(q, 0))], 2)
    # corneta de cima: três olhos
    t.pinta(t.forma([(62, 18), (122, 18), (128, 46), (56, 46)], 1), "ferro", 6, 0.5, 2, molhado=0.5)
    t.pinta(t.forma([(66, 21), (118, 21), (123, 43), (61, 43)], 1), "gengiva", 5, 1.2, 2, luz=-0.05, molhado=1)
    t.olho(92, 32, 10, "#c21a0c", "fenda", "gengiva", olha=(0, 0.2))
    t.olho(73, 33, 6, "#c21a0c", "redonda", "gengiva", olha=(0.3, 0.2))
    t.olho(111, 33, 6, palpebra="gengiva", cego=True, fecha=0.1)
    # o cone é uma boca
    t.pinta(t.elipse(92, 97, 46, 43), "ferro", 6, 0.5, 2, molhado=0.7)
    t.rebites([(92 + np.cos(a) * 42.5, 97 + np.sin(a) * 39.5) for a in np.linspace(0, 2 * np.pi, 10, endpoint=False)], 1.8)
    g = t.pinta(t.elipse(92, 97, 39, 36, 0, 2), "gengiva", 9, 1.5, 2.5, molhado=1)
    t.veias(g, 16, "#1c0210", 0.7, 4, 6)
    t.pinta(t.elipse(92, 97, 31, 28, 0, 2), "goela", 18, 1.0, luz=0.0, molhado=0.4)
    for r in (24, 17):
        t.linha([(92 + np.cos(a) * r, 97 + np.sin(a) * r * 0.92) for a in np.linspace(0, 2 * np.pi, 18)], "#040001", 1.6, forca=0.7)
    t.olho(92, 98, 12, "#e0480c", "fenda", olha=(0, 0))
    t.brilho(92, 98, 34, "#ff5010", 0.22)
    for i in t.rng.permutation(22):
        if t.rng.random() < 0.06:
            continue
        a = i / 22 * 2 * np.pi
        t.dente(92 + np.cos(a) * 33, 97 + np.sin(a) * 30, 16 * t.rng.uniform(0.75, 1.2), 7.6, np.degrees(a) + 90 + t.rng.normal(0, 8))
    for x, y, h in ((72, 118, 32), (86, 124, 40), (102, 124, 28), (114, 116, 34)):
        t.baba(x, y, h, 2.4)
    return t.imagem()


def mixer_carniceiro():
    t = Tela(172, 174, 199)
    # pernas
    for x, dx in ((66, -4), (104, 5)):
        t.pinta(t.tubo([(x, 134), (x + dx, 156)], 25, 21, 2), "pano", 10, 1.2, 3, luz=0.04, manchas=0.8, cor_mancha="#3a0c0c")
        t.pinta(t.forma([(x + dx - 16, 158), (x + dx + 12, 156), (x + dx + 17, 172), (x + dx - 18, 172)], 1), "couro", 7, 0.9)
    # tronco gordo
    c = t.pinta(t.forma([(36, 62), (62, 46), (108, 46), (134, 62), (142, 102), (128, 142), (86, 150), (44, 142), (30, 102)], 3.5), "pele", 34, 1.2, 3.5, molhado=0.4, manchas=0.9)
    t.veias(c, 26)
    # avental de couro imundo
    t.pinta(t.forma([(54, 66), (118, 66), (126, 106), (130, 154), (86, 160), (42, 154), (46, 106)], 1.6), "osso", 16, 1.4, 3, luz=-0.03, manchas=1.2, cor_mancha="#7a1210")
    for x, y, h in ((60, 128, 22), (78, 136, 18), (98, 132, 22), (114, 124, 26)):
        t.escorre(x, y, h, "#5c0a0c", 4, 0.8)
    for q in ([(56, 68), (48, 52)], [(116, 68), (124, 52)]):
        t.pinta(t.tubo(q, 5, 5, 0.6), "couro", 2.2, 0.4)
    # mesa de som enfiada na barriga
    t.mistura(t.elipse(86, 104, 40, 28, torto=3), "#5c0a10", 0.85, 3)
    t.pinta(t.forma([(48, 80), (124, 80), (128, 126), (44, 126)], 1.4, lisa=False), "gengiva", 5, 1.3, 2, molhado=1)
    t.pinta(t.forma([(53, 84), (119, 84), (122, 122), (50, 122)], 0.6, lisa=False), "plastico", 8, 0.7, 2, luz=0.05, molhado=0.5, manchas=0.5, cor_mancha="#4a0c10")
    for i in range(6):
        x = 60 + i * 10.4
        t.linha([(x, 98), (x, 118)], "#020203", 2.6, forca=1, lisa=False)
        y = 101 + (i * 7) % 14
        t.pinta(t.forma([(x - 4, y - 2.5), (x + 4, y - 2.5), (x + 4, y + 3), (x - 4, y + 3)], 0.2, lisa=False), "laranja" if i % 3 == 1 else "ferro", 2.4, 0.2, luz=0.08, molhado=0.9)
        t.pinta(t.elipse(x, 91, 3.6), "ferro", 3, 0.2, molhado=0.9)
        t.linha([(x, 91), (x + 2 - (i % 3), 88.4)], "#ffffff", 1, forca=0.8, lisa=False)
    for i in range(4):
        t.mistura(t.elipse(113, 101 + i * 5, 1.6), ("#ff3020", "#ffb020", "#40e040", "#40e040")[i], 1, 0.2)
    # cabeça afundada nos ombros, com um saco costurado
    t.pinta(t.tubo([(86, 58), (86, 46)], 32, 28, 2), "pele", 11, 1.3, 3, manchas=0.6)
    f = t.pinta(t.forma([(56, 26), (64, 8), (86, 2), (108, 8), (116, 26), (114, 46), (104, 60), (86, 64), (68, 60), (58, 46)], 2.5), "couro", 20, 1.8, 3, luz=0.04, molhado=0.2, manchas=0.8, cor_mancha="#1c0604")
    t.costura([(86, 2), (84, 14), (87, 26)], passo=5)
    t.costura([(58, 44), (66, 52), (70, 60)], passo=5)
    t.pinta(t.elipse(70, 28, 11, 10, 0, 2), "gengiva", 5, 1.1, 2, molhado=1)
    t.olho(70, 28, 8.6, "#c21a0c", "redonda", olha=(0.3, 0.3))
    t.pinta(t.elipse(101, 27, 9, 9), "ferro", 6, 0.3, 2, molhado=0.8)
    for i in range(11):
        a = np.radians(-220 + i * 26)
        t.linha([(101 + np.cos(a) * 11, 27 + np.sin(a) * 11), (101 + np.cos(a) * 13.4, 27 + np.sin(a) * 13.4)], "#e8d8b0", 1, forca=0.8, lisa=False)
    t.linha([(101, 27), (106, 21)], "#ffffff", 1.8, forca=1, lisa=False)
    t.pinta(t.forma([(66, 43), (78, 40), (94, 41), (106, 43), (102, 55), (88, 60), (72, 56)], 1.5), "gengiva", 4, 1.1, 2, molhado=1)
    t.pinta(t.forma([(70, 45), (80, 43), (94, 44), (102, 45), (98, 53), (87, 56), (75, 53)], 1), "goela", 5, 0.5, luz=-0.12)
    t.fileira([(70, 45), (86, 43), (102, 45)], 9, 9, 4.6, falta=0.1)
    t.fileira([(74, 53), (87, 56), (99, 53)], 7, 8, 4.4, para_baixo=False, falta=0.1)
    for x, y, h in ((76, 55, 20), (92, 56, 26)):
        t.baba(x, y, h, 2)
    # braço do cutelo
    a = t.pinta(t.tubo([(40, 66), (18, 80), (20, 104)], 28, 20, 2.5), "pele", 11, 1.3, 3, molhado=0.3, manchas=0.8)
    t.veias(a, 8)
    t.pinta(t.tubo([(22, 128), (20, 96)], 7, 7), "couro", 3, 0.5)
    t.pinta(t.forma([(4, 44), (40, 40), (42, 88), (30, 94), (6, 90)], 0.8, lisa=False), "ferro", 9, 0.9, 2.5, luz=0.06, molhado=0.9, manchas=0.8, cor_mancha="#6b1210")
    t.pinta(t.elipse(33, 50, 3.4), "goela", 2, 0.1, luz=-0.15, sombra=0.2)
    t.linha([(5, 48), (4.5, 68), (7, 88)], "#eef4f4", 1.6, forca=0.8)
    t.escorre(12, 88, 22, "#7a1210", 3.4, 0.9)
    for i in range(4):
        t.pinta(t.tubo([(30, 106 + i * 6), (20, 104 + i * 6), (12, 108 + i * 6)], 7, 5.4, 0.8), "pele", 3.4, 0.8, sombra=0.6)
    # outro braço, com cabos no lugar dos dedos
    a = t.pinta(t.tubo([(132, 66), (154, 84), (150, 112)], 28, 18, 2.5), "pele", 11, 1.3, 3, molhado=0.3, manchas=0.8)
    t.veias(a, 8)
    for i, (dx, dy) in enumerate(((-15, 34), (-6, 42), (5, 44), (14, 34))):
        q = [(150, 112), (150 + dx * 0.5 + 3, 112 + dy * 0.5), (150 + dx, 112 + dy)]
        t.pinta(t.tubo(q, 6, 4, 0.6), "plastico" if i % 2 else "vinho", 3, 0.3, luz=0.06, molhado=0.9)
        t.pinta(t.tubo([q[-1], (q[-1][0], q[-1][1] + 7)], 4.4, 3), "bronze", 2, 0.1, molhado=1)
    return t.imagem()


def maestro():
    t = Tela(232, 176, 211)
    # leque de cabos e tubos atrás, como uma auréola
    for i in t.rng.permutation(15):
        a = np.pi + (i + 0.5) / 15 * np.pi
        r = 82 + (i % 3) * 13
        x, y = 116 + np.cos(a) * r, 78 + np.sin(a) * r * 0.80
        t.pinta(t.tubo([(116, 84), (116 + np.cos(a) * r * 0.55, 78 + np.sin(a) * r * 0.5 - 4), (x, max(6, y))], 8, 5, 1), ["gengiva", "plastico", "bronze"][i % 3], 3.4, 0.7, 2, luz=0.02, molhado=0.9, sombra=0.4)
        if i % 3 == 2:
            t.pinta(t.elipse(x, max(7, y), 6, 6), "bronze", 4, 0.3, molhado=1)
            t.mistura(t.elipse(x, max(7, y), 3.4), "#0a0402", 1, 0.3)
        elif i % 3 == 0:
            t.olho(x, max(8, y), 5.4, "#e0b010", "redonda", olha=(-np.cos(a) * 0.5, 0.5))
    # casaca
    t.pinta(t.forma([(66, 92), (92, 78), (140, 78), (166, 92), (178, 130), (196, 176), (36, 176), (54, 130)], 3), "tecido", 26, 1.2, 4, luz=0.10, molhado=0.2, manchas=0.7, cor_mancha="#2c060c")
    # peito aberto: um alto-falante vivo entre as costelas
    g = t.pinta(t.forma([(90, 88), (116, 82), (142, 88), (150, 124), (138, 160), (116, 172), (94, 160), (82, 124)], 3), "gengiva", 9, 1.5, 2.5, molhado=1)
    t.veias(g, 16, "#1c0210", 0.7, 4, 6)
    t.pinta(t.elipse(116, 126, 27, 27), "ferro", 5, 0.5, 2, molhado=0.8)
    t.rebites([(116 + np.cos(a) * 24, 126 + np.sin(a) * 24) for a in np.linspace(0, 2 * np.pi, 8, endpoint=False)], 1.6)
    t.pinta(t.elipse(116, 126, 21, 21, 0, 1), "goela", 14, 0.9, luz=0.03, molhado=0.5)
    for r in (16, 11):
        t.linha([(116 + np.cos(a) * r, 126 + np.sin(a) * r) for a in np.linspace(0, 2 * np.pi, 16)], "#040001", 1.5, forca=0.7)
    t.olho(116, 126, 9, "#ff7a10", "fenda", olha=(0, -0.1))
    t.brilho(116, 126, 42, "#ff6a10", 0.35)
    for lado in (-1, 1):
        X = lambda v: 116 + lado * v
        for i in range(4):
            y = 96 + i * 17
            t.pinta(t.tubo([(X(38), y - 3), (X(30), y + 4), (X(24 - i * 2), y + 9)], 6.4, 3.4, 0.8), "osso", 3, 0.9, 2, molhado=0.4, manchas=0.6, cor_mancha="#5c1014")
        t.pinta(t.forma([(X(24), 78), (X(50), 92), (X(56), 130), (X(42), 168), (X(36), 128), (X(36), 100)], 1.6), "tecido", 7, 1.1, 3, luz=0.17, molhado=0.3)
    t.pinta(t.forma([(98, 82), (114, 87), (114, 92), (98, 98)], 0.8), "osso", 5, 0.8, 2, manchas=0.8, cor_mancha="#6b1210")
    t.pinta(t.forma([(134, 82), (118, 87), (118, 92), (134, 98)], 0.8), "osso", 5, 0.8, 2, manchas=0.8, cor_mancha="#6b1210")
    # cabeça: caveira com pele esticada
    t.pinta(t.tubo([(116, 88), (116, 74)], 20, 18, 2), "morta", 7, 1.4, 2.5)
    f = t.pinta(t.forma([(78, 40), (84, 16), (102, 4), (130, 4), (148, 16), (154, 40), (150, 58), (142, 70), (134, 84), (116, 88), (98, 84), (90, 70), (82, 58)], 2), "morta", 24, 1.1, 3, luz=0.06, molhado=0.35, manchas=0.7)
    t.veias(f, 26, "#241430", 0.65)
    # cabelo de fio desencapado
    for i in range(26):
        a = np.pi * (1.03 + 0.94 * i / 25)
        x, y = 116 + np.cos(a) * 37, 36 + np.sin(a) * 31
        l = t.rng.uniform(9, 19)
        t.pinta(t.tubo([(x, y), (x + np.cos(a) * l * 0.6 + t.rng.normal(0, 2), y + np.sin(a) * l * 0.5), (x + np.cos(a) * l, max(1, y + np.sin(a) * l * 0.7))], 2.4, 1.0), ["cobre", "ferro", "plastico"][i % 3], 1.2, 0.1, luz=0.05, molhado=1, sombra=0.2)
    # cinco olhos, como uma pauta
    t.olho(97, 40, 12, "#ff5a10", "fenda", "morta", olha=(0.25, 0.3), fecha=0.02)
    t.olho(136, 40, 12, "#ff5a10", "fenda", "morta", olha=(-0.25, 0.3), fecha=0.02)
    t.olho(116, 22, 8, "#ff5a10", "fenda", "morta", olha=(0, 0.3))
    t.olho(101, 18, 4.4, "#e0b010", "redonda", "morta", olha=(0.2, 0.4))
    t.olho(131, 18, 4.4, "#e0b010", "redonda", "morta", olha=(-0.2, 0.4))
    t.brilho(97, 42, 20, "#ff5010", 0.2)
    t.brilho(136, 42, 20, "#ff5010", 0.2)
    t.pinta(t.forma([(116, 46), (121, 56), (116, 54), (111, 56)], 0.4), "goela", 3, 0.2, luz=-0.15, sombra=0.2)
    for x, h in ((92, 26), (99, 32), (134, 30), (141, 24)):
        t.escorre(x, 51, h, "#0a0406", 3, 0.9)
    # sorriso de orelha a orelha
    t.pinta(t.forma([(84, 54), (100, 64), (116, 66), (132, 64), (148, 54), (144, 70), (132, 81), (116, 85), (100, 81), (88, 70)], 1.4), "gengiva", 4, 1.1, 2, molhado=1)
    t.pinta(t.forma([(89, 60), (102, 68), (116, 70), (130, 68), (143, 60), (138, 70), (128, 77), (116, 80), (104, 77), (94, 70)], 1), "goela", 5, 0.5, luz=-0.12)
    t.fileira([(88, 59), (102, 67), (116, 69), (130, 67), (144, 59)], 17, 10, 5, falta=0.04)
    t.fileira([(95, 71), (105, 78), (116, 80), (127, 78), (137, 71)], 12, 9, 4.8, para_baixo=False, falta=0.05)
    for x, y, h in ((104, 80, 20), (124, 80, 16)):
        t.baba(x, y, h, 2)
    # seis braços regendo
    maos = []
    for lado in (-1, 1):
        X = lambda v: 116 + lado * v
        for k, q in enumerate(([(X(46), 96), (X(80), 90), (X(92), 56)], [(X(50), 112), (X(88), 122), (X(104), 98)], [(X(52), 132), (X(84), 152), (X(104), 146)])):
            t.pinta(t.tubo(q[:2] + [((q[1][0] + q[2][0]) / 2, (q[1][1] + q[2][1]) / 2)], 17 - k * 2, 11, 2), "tecido", 7, 1.1, 3, luz=0.15, molhado=0.2)
            t.pinta(t.tubo([((q[1][0] + q[2][0]) / 2, (q[1][1] + q[2][1]) / 2), q[2]], 9, 8, 1.4), "morta", 4, 1.1, 2, molhado=0.3)
            x, y = q[2]
            maos.append((lado, k, x, y))
            t.pinta(t.elipse(x, y, 6.6, 6.6, 0, 1.2), "morta", 5, 1, 2, molhado=0.3)
            base = (-90, -50, 10)[k]
            for i in range(4):
                a = np.radians(base + (i - 1.5) * 26)
                dx, dy = np.cos(a) * lado, np.sin(a)
                l = 13 + (i in (1, 2)) * 5
                t.pinta(t.tubo([(x, y), (x + dx * l * 0.6, y + dy * l * 0.6 - 1), (x + dx * l, y + dy * l)], 4.6, 3, 0.6), "morta", 2.6, 0.8, sombra=0.5)
    # a batuta é um osso afiado
    x, y = 116 + 92, 56
    t.pinta(t.tubo([(x + 8, y + 12), (x - 6, y - 14), (x - 22, y - 48)], 5.4, 1.8, 0.5), "osso", 2.4, 0.4, luz=0.12, molhado=0.8)
    t.brilho(x - 21, max(4, y - 46), 14, "#ffb040", 0.8)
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
    "locutor_fantasma": locutor_fantasma,
    "fita_rebobinada": fita_rebobinada,
    "ouvinte_sem_rosto": ouvinte_sem_rosto,
    "ultima_transmissao": ultima_transmissao,
    "freira_metronomo": freira_metronomo,
    "orgao_ossos": orgao_ossos,
    "sino_rachado": sino_rachado,
    "soprano_cega": soprano_cega,
    "cabo_serpente": cabo_serpente,
    "guardiao_subwoofer": guardiao_subwoofer,
    "mixer_carniceiro": mixer_carniceiro,
    "maestro": maestro,
    "britador": britador,
}

if __name__ == "__main__":
    pasta = sys.argv[1]
    os.makedirs(pasta, exist_ok=True)
    for nome in sys.argv[2:] or MONSTROS:
        MONSTROS[nome]().save(os.path.join(pasta, nome + ".png"))
        print(nome)
