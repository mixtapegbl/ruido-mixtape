# Desenha os ícones de estado da luta (18 x 18) e grava em placa_s3_V/amp/icones.h
# Uso: python3 icones.py
import math, os
from PIL import Image, ImageDraw, ImageFilter
N, Z = 18, 10
AQUI = os.path.dirname(os.path.abspath(__file__))

def tela():
    im = Image.new('RGBA', (N * Z, N * Z), (0, 0, 0, 0))
    return im, ImageDraw.Draw(im)

def p(*v):
    return [(x * Z, y * Z) for x, y in v]

def estrela(d, x, y, r, cor):
    pts = [(x + (r if k % 2 == 0 else r * .42) * math.sin(k * math.pi / 5), y - (r if k % 2 == 0 else r * .42) * math.cos(k * math.pi / 5)) for k in range(10)]
    d.polygon(p(*pts), fill=cor)

def tonto():
    im, d = tela()
    pts = [(9 + (1 + a * .62) * math.cos(a), 9.6 + (1 + a * .62) * .8 * math.sin(a)) for a in [k * .2 for k in range(48)]]
    d.line(p(*pts), fill=(236, 214, 120), width=16, joint='curve')
    estrela(d, 3.6, 4.2, 3.2, (255, 236, 90)); estrela(d, 14.6, 5, 2.8, (255, 236, 90)); estrela(d, 13.4, 14.4, 2.8, (255, 214, 60))
    return im

def fogo():
    im, d = tela()
    d.polygon(p((9, 1), (12, 6), (15.5, 9), (15, 14), (11.5, 17), (6, 17), (2.8, 13.5), (3, 9), (5.5, 10), (6, 5)), fill=(226, 62, 24))
    d.polygon(p((9.5, 6), (11.5, 10), (12.8, 13), (10.5, 16.4), (7, 16.4), (5.4, 13.4), (7.5, 12)), fill=(255, 158, 30))
    d.polygon(p((9.2, 11), (10.8, 14), (9.4, 16.2), (7.8, 15.6), (7.6, 13.6)), fill=(255, 240, 150))
    return im

def gota():
    im, d = tela()
    d.polygon(p((9, 1), (14, 9), (4, 9)), fill=(70, 150, 230)); d.ellipse([3.6 * Z, 6 * Z, 14.4 * Z, 16.8 * Z], fill=(70, 150, 230))
    d.ellipse([5.6 * Z, 9 * Z, 8 * Z, 13 * Z], fill=(190, 230, 255))
    return im

def escudo():
    im, d = tela()
    d.polygon(p((2, 2.5), (9, 1), (16, 2.5), (15.4, 10), (9, 17), (2.6, 10)), fill=(120, 150, 180))
    d.polygon(p((9, 3), (14, 4), (13.4, 9.4), (9, 14.4)), fill=(70, 96, 128))
    d.line(p((4.4, 5), (4.8, 9)), fill=(220, 236, 250), width=10)
    return im

def furia():
    im, d = tela()
    for y in (1, 6, 11):
        d.polygon(p((9, y), (16, y + 6), (12.4, y + 6), (9, y + 3), (5.6, y + 6), (2, y + 6)), fill=(255, 60 + y * 10, 40))
    return im

def preso():
    im, d = tela()
    for k, (x, y) in enumerate(((1.5, 1.5), (6, 6), (10.5, 10.5))):
        d.rounded_rectangle([x * Z, y * Z, (x + 6) * Z, (y + 6) * Z], 22, outline=(196, 200, 206) if k % 2 == 0 else (140, 146, 156), width=16)
    return im

def raio():
    im, d = tela()
    d.polygon(p((11, 1), (3.4, 10), (8, 10), (5.6, 17), (14.6, 7), (9.8, 7)), fill=(255, 226, 60))
    d.polygon(p((10, 3.4), (5.8, 8.8), (8.4, 8.8)), fill=(255, 252, 200))
    return im

def sol():
    im, d = tela()
    for k in range(8):
        a = k * math.pi / 4
        d.line(p((9 + 5.6 * math.cos(a), 9 + 5.6 * math.sin(a)), (9 + 8.2 * math.cos(a), 9 + 8.2 * math.sin(a))), fill=(255, 150, 30), width=14)
    d.ellipse([4.6 * Z, 4.6 * Z, 13.4 * Z, 13.4 * Z], fill=(255, 190, 50)); d.ellipse([6 * Z, 6 * Z, 10 * Z, 10 * Z], fill=(255, 236, 160))
    return im

def gelo():
    im, d = tela()
    for k in range(6):
        a = k * math.pi / 3 + math.pi / 6
        x, y = 9 + 8 * math.cos(a), 9 + 8 * math.sin(a)
        d.line(p((9, 9), (x, y)), fill=(170, 226, 255), width=12)
        for s in (-.5, .5):
            d.line(p((9 + 5 * math.cos(a), 9 + 5 * math.sin(a)), (9 + 7.6 * math.cos(a + s * .8), 9 + 7.6 * math.sin(a + s * .8))), fill=(214, 244, 255), width=9)
    return im

def seco():
    im, d = tela()
    d.rounded_rectangle([1.4 * Z, 4 * Z, 16.6 * Z, 15.4 * Z], 26, fill=(178, 138, 84))
    for l in (((9, 4), (8, 8), (10.4, 10), (9, 15.4)), ((1.4, 9), (5, 8.4), (8, 8)), ((10.4, 10), (14, 9), (16.6, 11)), ((5, 8.4), (5.6, 12), (4, 15))):
        d.line(p(*l), fill=(70, 46, 24), width=9)
    return im

def lua():
    im, d = tela()
    d.ellipse([2 * Z, 1.6 * Z, 16 * Z, 15.6 * Z], fill=(176, 140, 230)); d.ellipse([6.4 * Z, 0 * Z, 19 * Z, 12.6 * Z], fill=(0, 0, 0, 0))
    estrela(d, 12.6, 6, 2.4, (230, 214, 255))
    return im

TODOS = [('IC_TONTO', tonto), ('IC_FOGO', fogo), ('IC_GOTA', gota), ('IC_ESCUDO', escudo), ('IC_FURIA', furia), ('IC_PRESO', preso),
         ('IC_RAIO', raio), ('IC_SOL', sol), ('IC_GELO', gelo), ('IC_SECO', seco), ('IC_LUA', lua)]

def pequeno(im):
    a = im.getchannel('A').resize((N, N), Image.LANCZOS)
    rgb = Image.new('RGB', im.size); rgb.paste(im, mask=im.getchannel('A'))
    m = im.getchannel('A'); base = im.convert('RGB')
    # média só do que está pintado, para a borda não escurecer
    q = base.filter(ImageFilter.BoxBlur(1)).resize((N, N), Image.LANCZOS)
    out = []
    A, Q = a.load(), q.load()
    for y in range(N):
        for x in range(N):
            if A[x, y] > 110: out.append(Q[x, y])
            else:
                perto = any(0 <= x + i < N and 0 <= y + j < N and A[x + i, y + j] > 110 for i in (-1, 0, 1) for j in (-1, 0, 1))
                out.append((12, 10, 14) if perto else None)
    return out

linhas = ['// Ícones de estado da luta, 18 x 18, cores RGB565 (F81F = transparente).', '// Feito por ferramentas/sprites/icones.py: não mexa aqui, mexa lá.', '#pragma once', '#define ICONE_L %d' % N,
          'enum Icone : uint8_t { ' + ', '.join(n for n, _ in TODOS) + ' };', 'const uint16_t ICONES[][ICONE_L * ICONE_L] PROGMEM = {']
folha = Image.new('RGB', (len(TODOS) * (N + 4), N + 4), (40, 34, 40))
for k, (nome, f) in enumerate(TODOS):
    pts = pequeno(f())
    v = []
    for i, c in enumerate(pts):
        if c is None: v.append(0xF81F); continue
        folha.putpixel((k * (N + 4) + 2 + i % N, 2 + i // N), c)
        v.append((c[0] >> 3) << 11 | (c[1] >> 2) << 5 | c[2] >> 3)
    linhas.append('  { ' + ','.join('0x%04X' % x for x in v) + ' },')
linhas.append('};')
open(os.path.join(AQUI, '../../placa_s3_V/amp/icones.h'), 'w').write('\n'.join(linhas) + '\n')
folha.resize((folha.width * 5, folha.height * 5), 0).save('/tmp/icones.png')
