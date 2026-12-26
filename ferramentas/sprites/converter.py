# Transforma os PNG em .spr, o formato que o AMP lê direto do cartão.
# Arquivo .spr: "RSPR", largura e altura (2 bytes cada) e os pixels RGB565, 2 bytes cada.
# A cor 0xF81F (rosa choque) é o transparente.
# Uso: python3 converter.py pasta_dos_png pasta_de_saida

import glob
import os
import sys
import numpy as np
from PIL import Image

BAYER = np.array([[0, 8, 2, 10], [12, 4, 14, 6], [3, 11, 1, 9], [15, 7, 13, 5]]) / 16.0

for arquivo in sorted(glob.glob(sys.argv[1] + "/*.png")):
    im = np.array(Image.open(arquivo).convert("RGBA")).astype(float)
    h, w = im.shape[:2]
    y, x = np.mgrid[0:h, 0:w]
    grao = BAYER[y % 4, x % 4]                      # disfarça as faixas do RGB565
    r = np.clip(im[..., 0] / 255 * 31 + grao, 0, 31).astype(int)
    g = np.clip(im[..., 1] / 255 * 63 + grao, 0, 63).astype(int)
    b = np.clip(im[..., 2] / 255 * 31 + grao, 0, 31).astype(int)
    p = (r << 11) | (g << 5) | b
    p[p == 0xF81F] = 0xF81E
    p[im[..., 3] < 128] = 0xF81F
    nome = os.path.join(sys.argv[2], os.path.basename(arquivo)[:-4] + ".spr")
    with open(nome, "wb") as f:
        f.write(b"RSPR" + np.array([w, h], "<u2").tobytes() + p.astype("<u2").tobytes())
    print(os.path.basename(nome), w, h, os.path.getsize(nome))
