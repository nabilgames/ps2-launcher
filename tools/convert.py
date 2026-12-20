#!/usr/bin/env python3
"""Convertit logo.png / logo.jpg en logo_data.c (RGB 640x448)."""
import glob, sys
from PIL import Image

W, H = 640, 448
cands = []
for ext in ("png", "PNG", "jpg", "JPG", "jpeg", "JPEG"):
    cands += glob.glob("logo." + ext)
if not cands:
    sys.exit("ERREUR : aucun fichier logo.png ou logo.jpg a la racine du depot")

img = Image.open(cands[0]).convert("RGB")
# on garde les proportions, bandes noires si besoin
ratio = min(W / img.width, H / img.height)
nw, nh = max(1, int(img.width * ratio)), max(1, int(img.height * ratio))
img = img.resize((nw, nh), Image.LANCZOS)
canvas = Image.new("RGB", (W, H), (0, 0, 0))
canvas.paste(img, ((W - nw) // 2, (H - nh) // 2))
data = canvas.tobytes()

with open("logo_data.c", "w") as f:
    f.write("/* genere par tools/convert.py - ne pas modifier */\n")
    f.write("const unsigned char logo_data[%d] __attribute__((aligned(128))) = {\n" % len(data))
    for i in range(0, len(data), 32):
        f.write(",".join(str(b) for b in data[i:i + 32]) + ",\n")
    f.write("};\n")
print("OK :", cands[0], "->", W, "x", H)
