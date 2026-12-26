# RUÍDO — o "pincel" dos sprites em alta resolução.
# As medidas são em pixels da tela 2.0". Tudo é desenhado 3 vezes maior e reduzido no fim,
# para a borda sair lisa. Luz, sombra, textura de pele e brilho molhado são calculados.

import numpy as np
from PIL import Image, ImageDraw
from scipy import ndimage

S = 3

RAMPAS = {
    "pele": ["#0c0608", "#2c1618", "#5c3330", "#8f5b4c", "#bd8a6c", "#e6c49c"],
    "morta": ["#090a0a", "#1f211d", "#454838", "#74745a", "#a5a27f", "#d9d3ae"],
    "rato": ["#0a0606", "#241412", "#4a2e28", "#755046", "#a37a69", "#d3ab95"],
    "gengiva": ["#0c0204", "#33060c", "#6b1019", "#a02a2c", "#cc5a4c", "#f0a088"],
    "goela": ["#020001", "#0c0204", "#240509", "#480b11", "#74151a", "#a03028"],
    "dente": ["#120c06", "#3c2a12", "#7a5c26", "#b39546", "#dccb86", "#fbf4d0"],
    "ferro": ["#050608", "#15181c", "#2f353b", "#565e65", "#8b9498", "#d2d8d6"],
    "ferrugem": ["#080403", "#24100a", "#522412", "#8a431d", "#bd6b31", "#e8a868"],
    "cobre": ["#080302", "#2c100a", "#642a16", "#a04e28", "#d18046", "#f9c68c"],
    "lodo": ["#040703", "#111c0b", "#293c17", "#4d6325", "#7f8f3d", "#c5cb78"],
    "podre": ["#060408", "#1d1424", "#3f2c48", "#6b4c6c", "#9c7690", "#d3b0b8"],
    "osso": ["#0c0906", "#2c2418", "#5e5038", "#948260", "#c6b48c", "#f2e6c4"],
    "pano": ["#04090b", "#0c1c21", "#19363d", "#2c565c", "#4f807f", "#8fb5ab"],
    "couro": ["#070302", "#1c0e08", "#3c2214", "#623c24", "#8e623e", "#c69a6c"],
    "tecido": ["#030203", "#0d0b10", "#1d1a22", "#322d39", "#524b5a", "#8a8292"],
    "vinho": ["#060103", "#1f050c", "#470d18", "#741a26", "#a33a3e", "#d98a7e"],
    "espectro": ["#03080a", "#0c1f24", "#1f424a", "#437880", "#7fb5b4", "#d8f4e8"],
    "bronze": ["#070402", "#231708", "#4c3714", "#7d6126", "#b39a4c", "#eee0a0"],
    "plastico": ["#040405", "#121216", "#26262c", "#42424a", "#6e6e76", "#b8b8bc"],
    "porcelana": ["#141218", "#3c3a44", "#77757c", "#b0aca8", "#dcd6cc", "#fffdf4"],
    "cera": ["#1a1006", "#4a3414", "#8a6a34", "#c4a462", "#e8d29a", "#fff6d8"],
    "madeira": ["#090301", "#2a0f05", "#5a230c", "#8f4316", "#c0702c", "#f2b869"],
    "patina": ["#030a08", "#0c2620", "#1d4c40", "#3b7a66", "#74ab8e", "#cfe4c0"],
    "laranja": ["#140500", "#4a1a00", "#934000", "#d97200", "#ff9c14", "#ffdc8c"],
}

# quanto cada material aceita de "caroço": pano e metal são mais lisos que pele doente
RUGOSO = {"pano": 0.34, "couro": 0.42, "ferro": 0.34, "ferrugem": 0.5, "laranja": 0.5, "pele": 0.62, "morta": 0.7, "osso": 0.7,
          "lodo": 0.72, "podre": 0.7, "cobre": 0.65, "rato": 0.75, "gengiva": 0.8, "tecido": 0.34, "vinho": 0.34, "espectro": 0.6, "bronze": 0.4, "plastico": 0.22, "porcelana": 0.10, "cera": 0.35, "madeira": 0.22, "patina": 0.5}


def cor(h):
    return np.array([int(h[i:i + 2], 16) / 255 for i in (1, 3, 5)])


def curva(pontos, fechada=True, passos=14):
    # passa uma linha suave por todos os pontos (Catmull-Rom)
    p = [np.array(q, float) for q in pontos]
    n = len(p)
    saida = []
    for i in range(n if fechada else n - 1):
        if fechada:
            a, b, c, d = p[(i - 1) % n], p[i], p[(i + 1) % n], p[(i + 2) % n]
        else:
            a, b, c, d = p[max(i - 1, 0)], p[i], p[i + 1], p[min(i + 2, n - 1)]
        for t in np.linspace(0, 1, passos, endpoint=False):
            q = 0.5 * (2 * b + (c - a) * t + (2 * a - 5 * b + 4 * c - d) * t ** 2 + (3 * b - a - 3 * c + d) * t ** 3)
            saida.append((q[0], q[1]))
    if not fechada:
        saida.append(tuple(p[-1]))
    return saida


class Tela:
    def __init__(self, w, h, semente=1):
        self.w, self.h = w, h
        self.W, self.H = w * S, h * S
        self.rng = np.random.default_rng(semente)
        self.cor = np.zeros((self.H, self.W, 3))
        self.alfa = np.zeros((self.H, self.W), bool)
        self.guardado = {}

    # ---------------------------------------------------------- ruído
    def ruido(self, escala, qual=0):
        k = (escala, qual)
        if k not in self.guardado:
            passo = max(1, int(escala * S / 4))
            g = self.rng.normal(size=(self.H // passo + 4, self.W // passo + 4))
            g = ndimage.gaussian_filter(g, escala * S / passo / 2)
            g = ndimage.zoom(g, passo, order=1)[:self.H, :self.W]
            self.guardado[k] = (g - g.mean()) / (g.std() + 1e-9)
        return self.guardado[k]

    # ---------------------------------------------------------- formas
    def forma(self, pontos, torto=0.0, lisa=True):
        pontos = curva(pontos) if lisa else pontos
        im = Image.new("L", (self.W, self.H), 0)
        ImageDraw.Draw(im).polygon([(x * S, y * S) for x, y in pontos], fill=255)
        return self._entorta(np.array(im) > 127, torto)

    def elipse(self, cx, cy, rx, ry=None, giro=0, torto=0.0):
        ry = rx if ry is None else ry
        a = np.linspace(0, 2 * np.pi, 60, endpoint=False)
        g = np.radians(giro)
        x, y = np.cos(a) * rx, np.sin(a) * ry
        return self.forma(list(zip(cx + x * np.cos(g) - y * np.sin(g), cy + x * np.sin(g) + y * np.cos(g))), torto, lisa=False)

    def tubo(self, pontos, grosso0, grosso1=None, torto=0.0, lisa=True):
        grosso1 = grosso0 if grosso1 is None else grosso1
        c = curva(pontos, False) if lisa else pontos
        im = Image.new("L", (self.W, self.H), 0)
        d = ImageDraw.Draw(im)
        n = len(c)
        for i, (x, y) in enumerate(c):
            r = (grosso0 + (grosso1 - grosso0) * i / max(1, n - 1)) / 2 * S
            d.ellipse([x * S - r, y * S - r, x * S + r, y * S + r], fill=255)
            if i:
                px, py = c[i - 1]
                d.line([px * S, py * S, x * S, y * S], fill=255, width=max(1, int(r * 2)))
        return self._entorta(np.array(im) > 127, torto)

    def _entorta(self, m, torto):
        if torto <= 0:
            return m
        y, x = np.mgrid[0:self.H, 0:self.W].astype(float)
        x += self.ruido(7, 1) * torto * S * 0.5 + self.ruido(2.5, 3) * torto * S * 0.2
        y += self.ruido(7, 2) * torto * S * 0.5 + self.ruido(2.5, 4) * torto * S * 0.2
        return ndimage.map_coordinates(m.astype(np.float32), [y, x], order=1) > 0.5

    # ---------------------------------------------------------- tinta
    def pinta(self, m, rampa, raio=14, textura=1.0, escala=3.0, molhado=0.0, luz=0.0, sombra=0.75, manchas=0.0, cor_mancha="#4c1418", contraluz=0.5):
        if not m.any():
            return m
        textura *= RUGOSO.get(rampa, 1)
        if sombra > 0:
            s = ndimage.gaussian_filter(np.roll(m, (4 * S, 2 * S), (0, 1)).astype(np.float32), 4 * S)
            self.cor *= (1 - np.clip(s * 1.3, 0, 1) * sombra)[..., None]
        ys, xs = np.where(m)
        a, b, c, d = max(ys.min() - 3, 0), ys.max() + 4, max(xs.min() - 3, 0), xs.max() + 4
        r = (slice(a, b), slice(c, d))
        mm = m[r]
        dist = ndimage.distance_transform_edt(np.pad(mm, 1))[1:-1, 1:-1] / S
        t = np.clip(dist / raio, 0, 1)
        alt = np.sqrt(1 - (1 - t) ** 2) * raio * 0.9
        entra = np.clip(dist / 3, 0, 1)
        alt = alt + entra * textura * (self.ruido(escala)[r] * 0.75 + self.ruido(escala * 0.4, 5)[r] * 0.28)
        alt = ndimage.gaussian_filter(alt, 0.35 * S)
        gy, gx = np.gradient(alt * S)
        nz = 1 / np.sqrt(gx ** 2 + gy ** 2 + 1)
        nx, ny = -gx * nz, -gy * nz
        dif = np.clip(nx * -0.46 + ny * -0.62 + nz * 0.64, 0, 1)
        oclui = 0.35 + 0.65 * np.clip(dist / (raio * 0.35 + 1), 0, 1)
        v = np.clip(dif * 1.02 * oclui + 0.03 + luz, 0, 1)
        tons = np.array([cor(x) for x in RAMPAS[rampa]])
        pos = np.linspace(0, 1, len(tons))
        tinta = np.stack([np.interp(v, pos, tons[:, i]) for i in range(3)], -1)
        if manchas > 0:
            k = np.clip((self.ruido(6, 7)[r] - 0.35) * 1.4, 0, 1) * manchas * (0.4 + 0.6 * v)
            tinta = tinta * (1 - k[..., None]) + cor(cor_mancha) * (0.5 + v[..., None]) * k[..., None]
        if contraluz > 0:
            borda = np.clip(nx * 0.85 - ny * 0.1, 0, 1) * (1 - nz) ** 1.2 * np.clip(dist / 1.2, 0, 1)
            tinta = tinta + borda[..., None] * np.array([0.95, 0.20, 0.10]) * contraluz * 0.75
        if molhado > 0:
            hx, hy, hz = -0.27, -0.36, 0.893
            esp = np.clip(nx * hx + ny * hy + nz * hz, 0, 1) ** 46
            tinta = tinta + esp[..., None] * molhado * np.array([1, 0.97, 0.9])
        self.cor[r][mm] = np.clip(tinta, 0, 1)[mm]
        self.alfa |= m
        return m

    def mistura(self, m, c, forca=1.0, borrado=0.0):
        k = m.astype(np.float32)
        if borrado > 0:
            k = ndimage.gaussian_filter(k, borrado * S)
        k = (k * forca * self.alfa)[..., None]
        self.cor = self.cor * (1 - k) + cor(c) * k

    def linha(self, pontos, c, grosso=1.0, grosso1=None, forca=1.0, borrado=0.0, lisa=True):
        self.mistura(self.tubo(pontos, grosso, grosso1, lisa=lisa), c, forca, borrado)

    def brilho(self, x, y, raio, c, forca=1.0):
        # luz que vaza em volta (só em cima do que já existe)
        yy, xx = np.mgrid[0:self.H, 0:self.W]
        d = np.sqrt((xx - x * S) ** 2 + (yy - y * S) ** 2) / (raio * S)
        self.cor = np.clip(self.cor + (np.clip(1 - d, 0, 1) ** 2 * forca * self.alfa)[..., None] * cor(c), 0, 1)

    # ---------------------------------------------------------- coisas feias
    def veias(self, m, quantas, c="#3c0c1c", forca=0.55, passo=5, tamanho=9):
        ys, xs = np.where(ndimage.binary_erosion(m, iterations=2 * S))
        if len(ys) == 0:
            return
        for _ in range(quantas):
            i = self.rng.integers(len(ys))
            x, y = xs[i] / S, ys[i] / S
            a = self.rng.uniform(0, 2 * np.pi)
            pts = [(x, y)]
            for _ in range(tamanho):
                a += self.rng.normal(0, 0.65)
                x, y = x + np.cos(a) * passo, y + np.sin(a) * passo
                if not (0 <= x < self.w and 0 <= y < self.h and m[int(y * S), int(x * S)]):
                    break
                pts.append((x, y))
            if len(pts) > 2:
                t = self.tubo(pts, 1.8, 0.5) & m
                self.mistura(t, c, forca, 0.25)
                self.mistura(np.roll(t, (-S, -S), (0, 1)) & m, "#e0a890", forca * 0.22, 0.3)

    def feridas(self, m, quantas, tam=3.0, c="#6b1019", pus="#c9b45a"):
        ys, xs = np.where(ndimage.binary_erosion(m, iterations=int(tam * S)))
        if len(ys) == 0:
            return
        for _ in range(quantas):
            i = self.rng.integers(len(ys))
            x, y, r = xs[i] / S, ys[i] / S, tam * self.rng.uniform(0.5, 1.2)
            self.mistura(self.elipse(x, y, r * 1.7, r * 1.5, torto=1.5), c, 0.55, 0.9)
            self.pinta(self.elipse(x, y, r, r * 0.85, torto=0.8), "gengiva", raio=r, textura=0.3, molhado=0.8, sombra=0, contraluz=0)
            self.mistura(self.elipse(x, y, r * 0.5, r * 0.4), pus, 0.8, 0.3)

    def olho(self, x, y, r, iris="#b01810", pupila="fenda", palpebra=None, cego=False, olha=(0, 0), fecha=0.0, irritado=True):
        self.mistura(self.elipse(x, y, r * 1.5, r * 1.4, torto=1), "#080204", 0.85, r * 0.22)
        g = self.elipse(x, y, r, r * 0.95)
        yy, xx = np.mgrid[0:self.H, 0:self.W]
        d = np.sqrt((xx / S - x) ** 2 + (yy / S - y) ** 2) / r
        sombra = np.clip(1.12 - d ** 2 * 0.75 - np.clip((yy / S - y) / r, -1, 0) * -0.28, 0, 1)
        base = cor("#d8d2c4") if not cego else cor("#a9b3ae")
        self.cor[g] = (base * sombra[..., None])[g]
        self.alfa |= g
        for _ in range(int(9 + r) if irritado else 0):
            a = self.rng.uniform(0, 2 * np.pi)
            p = [(x + np.cos(a) * r * 0.97, y + np.sin(a) * r * 0.9)]
            for k in (0.78, 0.62, 0.5):
                a += self.rng.normal(0, 0.16)
                p.append((x + np.cos(a) * r * k, y + np.sin(a) * r * k * 0.95))
            self.mistura(self.tubo(p, max(0.5, r * 0.07), 0.3) & g, "#a3141a", 0.75)
        ix, iy = x + olha[0] * r * 0.35, y + olha[1] * r * 0.35
        if cego:
            self.mistura(self.elipse(ix, iy, r * 0.5) & g, "#dfe6df", 0.75, r * 0.08)
            self.mistura(self.elipse(ix, iy, r * 0.17) & g, "#66706c", 0.7, r * 0.06)
        else:
            self.mistura(self.elipse(ix, iy, r * 0.52) & g, "#140204", 0.95, 0.15)
            self.mistura(self.elipse(ix, iy, r * 0.45) & g, iris, 1.0, 0.2)
            self.mistura(self.elipse(ix, iy, r * 0.30) & g, "#ffb060", 0.35, r * 0.1)
            if pupila == "fenda":
                self.mistura(self.elipse(ix, iy, max(0.5, r * 0.10), r * 0.40) & g, "#040000", 1.0)
            else:
                self.mistura(self.elipse(ix, iy, r * 0.17) & g, "#040000", 1.0)
        self.mistura(self.elipse(x - r * 0.34, y - r * 0.38, r * 0.17, r * 0.12, -30) & g, "#ffffff", 0.95, 0.12)
        if palpebra:
            alto = r * (0.75 - fecha)
            self.pinta(self.forma([(x - r * 1.35, y + r * 0.25), (x - r * 0.8, y - alto), (x, y - alto * 1.15), (x + r * 0.8, y - alto * 0.8), (x + r * 1.35, y + r * 0.2),
                                   (x + r * 1.0, y - r * 1.25), (x, y - r * 1.6), (x - r * 1.05, y - r * 1.2)], 0.6), palpebra, raio=r * 0.45, textura=0.8, molhado=0.25, sombra=0.5)
            self.pinta(self.forma([(x - r * 1.35, y + r * 0.1), (x - r * 0.7, y + r * 0.8), (x, y + r * 0.98), (x + r * 0.8, y + r * 0.72), (x + r * 1.35, y + r * 0.1),
                                   (x + r * 0.95, y + r * 1.35), (x, y + r * 1.6), (x - r * 0.95, y + r * 1.4)], 0.6), palpebra, raio=r * 0.45, textura=0.8, molhado=0.3, sombra=0.3)

    def dente(self, x, y, alto, largo, giro=0.0, rampa="dente"):
        # nasce em (x, y) e aponta para baixo; alto negativo aponta para cima
        g = np.radians(giro)
        f = [(-0.5, -0.12), (-0.46, 0.3), (-0.26, 0.72), (0.04, 1.0), (0.22, 0.7), (0.42, 0.3), (0.5, -0.12), (0, -0.22)]
        pts = []
        for a, b in f:
            px, py = a * largo, b * alto
            pts.append((x + px * np.cos(g) - py * np.sin(g), y + px * np.sin(g) + py * np.cos(g)))
        m = self.pinta(self.forma(pts, 0.35), rampa, raio=largo * 0.5, textura=0.5, escala=1.6, molhado=0.6, sombra=0.45, contraluz=0.15)
        s = 1 if alto > 0 else -1
        self.mistura(self.elipse(x, y, largo * 0.62, abs(alto) * 0.24) & m, "#3a1a08", 0.75, 0.8)
        if self.rng.random() < 0.35:
            self.linha([(x + largo * 0.1, y + alto * 0.2), (x - largo * 0.08, y + alto * 0.5), (x + largo * 0.05, y + alto * 0.7)], "#20100a", 0.6, forca=0.8)
        return s

    def fileira(self, pontos, quantos, alto, largo, para_baixo=True, falta=0.12, bagunca=1.0, giro=0):
        c = curva(pontos, False)
        ordem = self.rng.permutation(quantos)
        for i in ordem:
            if self.rng.random() < falta:
                continue
            x, y = c[int((i + 0.5) / quantos * (len(c) - 1))]
            a = alto * self.rng.uniform(1 - 0.45 * bagunca, 1 + 0.35 * bagunca) * (1 if para_baixo else -1)
            self.dente(x + self.rng.normal(0, 0.8) * bagunca, y, a, largo * self.rng.uniform(0.8, 1.2), giro + self.rng.normal(0, 11) * bagunca)

    def baba(self, x, y, alto, largo=2.0, c="#c8d0a8"):
        x2 = x + self.rng.normal(0, 1.2)
        m = self.tubo([(x, y), (x + 0.4, y + alto * 0.5), (x2, y + alto)], largo, largo * 0.35) | self.elipse(x2, y + alto, largo * 0.62, largo * 0.95)
        tem = self.alfa.copy()
        self.alfa |= m
        self.cor[m & ~tem] = cor("#4a4c34")
        self.mistura(m, c, 0.55)
        self.mistura(np.roll(m, (0, -S // 2), (0, 1)) & ndimage.binary_erosion(m, iterations=max(1, S // 2)), "#ffffff", 0.65, 0.25)

    def costura(self, pontos, c="#0c0406", passo=6):
        cc = curva(pontos, False)
        self.linha(pontos, "#2a0608", 1.6, forca=0.9)
        for i in range(3, len(cc) - 3, max(2, int(passo * 14 / 12))):
            (x0, y0), (x1, y1) = cc[i - 2], cc[i + 2]
            a = np.arctan2(y1 - y0, x1 - x0) + np.pi / 2 + self.rng.normal(0, 0.2)
            x, y = cc[i]
            self.linha([(x - np.cos(a) * 3, y - np.sin(a) * 3), (x + np.cos(a) * 3, y + np.sin(a) * 3)], c, 1.0, lisa=False)

    def rebites(self, pontos, r=1.7, rampa="ferro"):
        for x, y in pontos:
            self.pinta(self.elipse(x, y, r), rampa, raio=r, textura=0.1, molhado=0.5, sombra=0.5, contraluz=0)

    def escorre(self, x, y, alto, c="#1c0a06", largo=2.2, forca=0.6):
        self.linha([(x, y), (x + self.rng.normal(0, 0.8), y + alto * 0.5), (x + self.rng.normal(0, 1), y + alto)], c, largo, 0.5, forca, 0.4)

    def pelos(self, m, quantos, c="#120a08", alto=6, dx=0.3, dy=-1.0):
        borda = m & ~ndimage.binary_erosion(m, iterations=2 * S)
        ys, xs = np.where(borda)
        for _ in range(quantos):
            i = self.rng.integers(len(ys))
            x, y = xs[i] / S, ys[i] / S
            a = alto * self.rng.uniform(0.5, 1.3)
            fio = self.tubo([(x, y), (x + dx * a * 0.5 + self.rng.normal(0, 0.8), y + dy * a * 0.5), (x + dx * a + self.rng.normal(0, 1.8), y + dy * a)], 0.9, 0.35)
            self.alfa |= fio
            self.cor[fio] = cor(c)

    # ---------------------------------------------------------- truques especiais
    def relevo(self, area, altura, forca=1.0):
        # faz algo parecer empurrado por baixo da superfície que já está pintada
        gy, gx = np.gradient(ndimage.gaussian_filter(altura, 0.7 * S) * S)
        nz = 1 / np.sqrt(gx ** 2 + gy ** 2 + 1)
        luz = (-gx * -0.50 - gy * -0.66) * nz
        k = np.clip(1 + luz * 1.25 * forca, 0.10, 2.3)
        brilho = np.clip(luz - 0.42, 0, 1) * 0.55 * forca
        for i in range(3):
            self.cor[..., i] = np.where(area, np.clip(self.cor[..., i] * k + brilho, 0, 1), self.cor[..., i])

    def bolha(self, x, y, rx, ry, alto):
        yy, xx = np.mgrid[0:self.H, 0:self.W]
        d = ((xx / S - x) / rx) ** 2 + ((yy / S - y) / ry) ** 2
        return np.sqrt(np.clip(1 - d, 0, 1)) * alto

    def rosto_gritando(self, x, y, k):
        # mapa de altura de um rosto: serve para o relevo
        a = self.bolha(x, y, 13 * k, 18 * k, 8 * k)
        a += self.bolha(x, y - 7 * k, 11 * k, 4 * k, 2.4 * k) + self.bolha(x, y + 1 * k, 2.6 * k, 6 * k, 3.4 * k)
        for lado in (-1, 1):
            a -= self.bolha(x + lado * 5.4 * k, y - 3 * k, 4 * k, 3.4 * k, 6 * k)
            a += self.bolha(x + lado * 8 * k, y + 3 * k, 3.6 * k, 3 * k, 1.6 * k)
        a -= self.bolha(x, y + 10 * k, 5 * k, 6.4 * k, 8 * k)
        return np.clip(a, -2 * k, None)

    def fatiar(self, y0, forca, some=0.5):
        # a imagem falha em linhas, como sinal de TV ruim, cada vez mais para baixo
        for y in range(y0 * S, self.H, 3 * S):
            f = (y - y0 * S) / (self.H - y0 * S)
            d = int(self.rng.normal(0, 1) * forca * f * S)
            corte = slice(y, y + 3 * S)
            self.cor[corte] = np.roll(self.cor[corte], d, 1)
            self.alfa[corte] = np.roll(self.alfa[corte], d, 1)
            if self.rng.random() < f * some:
                self.alfa[slice(y, y + int(1.5 * S))] = False

    def vela(self, x, y, alto=12, largo=6):
        self.pinta(self.tubo([(x, y - alto), (x + 0.4, y)], largo, largo * 1.25, 0.8), "cera", largo * 0.5, 0.8, 1.6, luz=0.10, molhado=0.7)
        for dx in (-0.35, 0.3):
            h = self.rng.uniform(0.5, 1.1) * alto
            self.pinta(self.tubo([(x + dx * largo, y - alto + 1), (x + dx * largo * 1.3, y - alto + h)], 2.4, 1.6), "cera", 1.2, 0.2, luz=0.16, molhado=0.9, sombra=0.2)
        c = self.elipse(x, y - alto - 5, 2.3, 5.4)
        self.alfa |= c
        self.cor[c] = cor("#ff9c20")
        self.mistura(self.elipse(x, y - alto - 3.6, 1.3, 3.2), "#fff4b8", 1, 0.3)
        self.brilho(x, y - alto - 4, 26, "#ff9428", 0.55)

    def raio(self, a, b, c="#9fd8ff", tremor=5, partes=6):
        p = [np.array(a, float)]
        for i in range(1, partes):
            t = i / partes
            p.append(np.array(a) * (1 - t) + np.array(b) * t + self.rng.normal(0, tremor, 2))
        p.append(np.array(b, float))
        for grosso, co, f in ((4.0, "#2050c0", 0.45), (2.0, c, 0.9), (0.9, "#ffffff", 1.0)):
            m = self.tubo([tuple(q) for q in p], grosso, grosso * 0.6, lisa=False)
            if grosso < 3:
                self.alfa |= m
            self.mistura(m, co, f, 0.2)

    # ---------------------------------------------------------- saída
    def imagem(self, contorno=1.0):
        fora = ndimage.binary_dilation(self.alfa, iterations=max(1, int(contorno * S))) & ~self.alfa
        rgba = np.zeros((self.H, self.W, 4), np.float32)
        rgba[..., :3] = np.clip(self.cor, 0, 1) * self.alfa[..., None] + np.array([0.015, 0.008, 0.015]) * fora[..., None]
        rgba[..., 3] = self.alfa | fora
        p = rgba.copy()
        p = p.reshape(self.h, S, self.w, S, 4).mean((1, 3))
        a = p[..., 3:4]
        p[..., :3] = np.where(a > 0, p[..., :3] / np.maximum(a, 1e-6), 0)
        p[..., :3] = np.clip((p[..., :3] - 0.5) * 1.08 + 0.52, 0, 1) ** 0.92
        # a tela não tem meia transparência: borda com mais da metade fica, o resto sai
        p[..., 3] = p[..., 3] > 0.5
        return Image.fromarray((p * 255 + 0.5).astype(np.uint8))
