import os, fitz

doc = fitz.open("trees_A3_perfect.pdf")
os.makedirs("a3_png", exist_ok=True)

for i, page in enumerate(doc, 1):
    # dpi=300 — идеальное типографское качество для печати на листе А3 без пикселей
    pix = page.get_pixmap(dpi=300)
    pix.save(f"a3_png/page_{i:02d}.png")

print(f"Готово! {len(doc)} чётких PNG-листов лежат в папке a3_png")
