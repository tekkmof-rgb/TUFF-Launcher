from pathlib import Path
import math
import random
from PIL import Image

OUT = Path("build/Stonewake_Data/Textures")
OUT.mkdir(parents=True, exist_ok=True)
SIZE = 2048
random.seed(24051)

def make_texture(name, base, palette, style):
    im = Image.new("RGB", (SIZE, SIZE))
    px = im.load()
    # Keep sample coordinates below the final grid index so x0+1/y0+1
    # always remain inside the interpolation grids, including the last pixel.
    coarse = [[random.random() for _ in range(129)] for _ in range(129)]
    mid = [[random.random() for _ in range(513)] for _ in range(513)]
    for y in range(SIZE):
        cy, my = y * 128 / SIZE, y * 512 / SIZE
        y0, yf = int(cy), cy % 1
        m0, mf = int(my), my % 1
        for x in range(SIZE):
            cx, mx = x * 128 / SIZE, x * 512 / SIZE
            x0, xf = int(cx), cx % 1
            n0, nf = int(mx), mx % 1
            a = (coarse[y0][x0] * (1-xf) * (1-yf)
                 + coarse[y0][x0+1] * xf * (1-yf)
                 + coarse[y0+1][x0] * (1-xf) * yf
                 + coarse[y0+1][x0+1] * xf * yf)
            b = (mid[m0][n0] * (1-mf) * (1-nf)
                 + mid[m0][n0+1] * (1-mf) * nf
                 + mid[m0+1][n0] * mf * (1-nf)
                 + mid[m0+1][n0+1] * mf * nf)
            grain = random.random()
            if style == "bark":
                grain = 0.62 * grain + 0.38 * (0.5 + 0.5 * math.sin(x * 0.075 + math.sin(y * 0.012) * 3.0))
            elif style == "leaf":
                grain = 0.55 * grain + 0.45 * (0.5 + 0.5 * math.sin(x * 0.035 + y * 0.027))
            elif style == "cloth":
                grain = 0.5 * grain + 0.5 * (0.5 + 0.5 * math.sin(x * 0.18) * math.sin(y * 0.18))
            v = max(0.0, min(1.0, 0.46 * a + 0.34 * b + 0.20 * grain))
            idx = min(len(palette)-1, int(v * len(palette)))
            c = palette[idx]
            shade = 0.78 + 0.42 * v
            px[x, y] = tuple(max(0, min(255, int(k * shade))) for k in c)
    im.save(OUT / name, format="PNG", optimize=False, compress_level=1)

make_texture("tree_bark_albedo.png", (90, 59, 38), [(53,36,26),(83,55,36),(112,77,49),(145,105,68)], "bark")
make_texture("tree_leaves_albedo.png", (42, 91, 48), [(24,58,31),(35,82,39),(52,111,51),(81,137,65)], "leaf")
make_texture("sleeve_fabric_albedo.png", (44, 53, 47), [(23,30,27),(39,48,42),(57,67,57),(78,87,72)], "cloth")
make_texture("hand_skin_albedo.png", (174, 119, 86), [(126,79,58),(158,104,75),(188,135,101),(218,168,132)], "skin")
make_texture("rock_albedo.png", (108, 111, 108), [(65,68,67),(91,95,93),(126,129,124),(158,159,151)], "rock")
print("Generated 5 seamless 2048x2048 texture maps in", OUT)
