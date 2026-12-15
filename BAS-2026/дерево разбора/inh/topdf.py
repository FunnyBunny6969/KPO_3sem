import glob, os, re
from playwright.sync_api import sync_playwright

files = sorted(glob.glob("*.svg"), key=lambda s: [int(t) if t.isdigit() else t for t in re.split(r'(\d+)', s)])

html = """<html><head><style>
@page { size: A3 landscape; margin: 10mm; }
body { margin: 0; }
.page { page-break-after: always; display: flex; flex-direction: column; height: 277mm; font-family: "Times New Roman"; font-size: 14pt; }
img { width: 100%; height: 93%; object-fit: contain; margin: auto; }
</style></head><body>"""

for i, f in enumerate(files, 1):
    abs_path = os.path.abspath(f).replace("\\", "/")
    html += f"<div class='page'><img src='file:///{abs_path}'></div>"
html += "</body></html>"

with open("temp_a3.html", "w", encoding="utf-8") as out:
    out.write(html)

with sync_playwright() as p:
    browser = p.chromium.launch()
    page = browser.new_page()
    page.goto("file:///" + os.path.abspath("temp_a3.html").replace("\\", "/"))
    page.pdf(path="trees_A3_perfect.pdf", format="A3", landscape=True, print_background=True)
    browser.close()

os.remove("temp_a3.html")
print("Готово! Идеальный файл trees_A3_perfect.pdf создан.")
