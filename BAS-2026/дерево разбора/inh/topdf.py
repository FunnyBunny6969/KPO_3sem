import glob, os, re
from playwright.sync_api import sync_playwright

files = sorted(glob.glob("*.svg"), key=lambda s: [int(t) if t.isdigit() else t for t in re.split(r'(\d+)', s)])

html = """<html><head><style>
@page { size: A3 landscape; margin: 4mm 10mm 6mm 10mm; }
body { margin: 0; }
.page { 
    page-break-after: always; 
    display: flex; 
    justify-content: center; 
    align-items: flex-start;
    width: 100%;
    height: 285mm; 
}
.page:last-child { page-break-after: auto; }
img { 
    width: 100%; 
    height: 100%; 
    object-fit: contain;
    object-position: top center; /* прижимает к верху и гарантированно вписывает низ */
}

</style></head><body>"""

for f in files:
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
print("Готово! Схемы растянуты на 92% площади каждого листа А3.")
