"""Export bom.csv and build a per-shop shopping list from the KiCad schematic.

Run from anywhere:
    "C:\\Program Files\\KiCad\\10.0\\bin\\python.exe" make_shopping_list.py [boards]

The schematic is the single source of truth for parts and purchase links.
Accessories stored as fields (Holder_URL, Socket_URL, Module_URL) become
their own shopping lines. Pin headers are counted as whole strips that the
parts share. Board-level hardware with no schematic symbol (mounting holes
H1-H4) is listed in EXTRAS below.
"""
import csv
import math
import os
import re
import subprocess
import sys
from collections import OrderedDict

HERE = os.path.dirname(os.path.abspath(__file__))
PROJ = os.path.dirname(HERE)
SCH = os.path.join(PROJ, "dc-power-protection-system.kicad_sch")
KICAD_CLI = r"C:\Program Files\KiCad\10.0\bin\kicad-cli.exe"
BOARDS = int(sys.argv[1]) if len(sys.argv) > 1 else 2

BOM_FIELDS = ["Reference", "Value", "Footprint", "Voltage", "Tolerance", "Power", "MPN",
              "Purchase_URL", "Holder_URL", "Socket_URL", "Module_URL", "${QUANTITY}"]
BOM_LABELS = ["Refs", "Value", "Footprint", "Voltage", "Tolerance", "Power", "MPN",
              "Purchase_URL", "Holder_URL", "Socket_URL", "Module_URL", "Qty"]

FEMALE_1X20 = "https://www.thegioiic.com/hang-rao-cai-don-2-54mm-20-chan-1-hang-cao-11-8mm-xuyen-lo"
MALE_1X40 = "https://www.thegioiic.com/hang-rao-duc-don-2-54mm-40-chan-1-hang-cao-11-2mm-xuyen-lo-mau-den"

# Hardware with no schematic symbol: (item, url, qty per board, kind, note)
EXTRAS = [
    ("Trụ đồng HEX M3 đực-cái 10 mm (chân đế H1-H4)",
     "https://www.thegioiic.com/tru-dong-hex-m3-duc-cai-dai-10mm", 4, "mech",
     "Chân đực xuyên lỗ board từ dưới lên, siết đai ốc ở trên"),
    ("Đai ốc M3 inox 304 (H1-H4)", "https://www.thegioiic.com/dai-oc-m3-inox-304", 4, "mech", ""),
]

SHOP_ORDER = ["Thegioiic", "IC Đây Rồi", "LK Thủ Đức", "Shopee", "HShop"]


def shop_of(url):
    host = re.sub(r"^https?://(www\.)?", "", url).split("/")[0]
    return {"thegioiic.com": "Thegioiic", "icdayroi.com": "IC Đây Rồi",
            "linhkienthuduc.com": "LK Thủ Đức", "shopee.vn": "Shopee",
            "hshop.vn": "HShop"}.get(host, host)


def kind_of(ref):
    p = re.match(r"[A-Z]+", ref).group()
    return {"R": "passive", "C": "passive", "D": "discrete", "Q": "discrete", "U": "ic",
            "L": "ic", "RV": "ic", "J": "conn", "SW": "switch", "F": "fuse", "A": "module"}.get(p, "ic")


def spare_for(kind, need):
    if kind == "passive":
        return max(2, math.ceil(0.2 * need))
    if kind in ("discrete", "mech"):
        return max(1, math.ceil(0.2 * need))
    return {"ic": 1, "conn": 1, "switch": 2, "fuse": 3, "module": 0, "strip": 1}.get(kind, 1)


def describe(r):
    fp = r["Footprint"].split(":")[-1]
    m = re.search(r"_(0805|1206|2512)_", fp)
    if m:
        pkg = m.group(1)
    elif fp.startswith("R_Axial"):
        pkg = "chân cắm " + (r["Power"] or "")
    elif fp.startswith("D_"):
        pkg = re.match(r"D_(DO-\d+|SM[ABC])", fp).group(1)
    elif fp.startswith("Potentiometer_"):
        pkg = "biến trở " + fp.split("_")[2]
    elif fp.startswith("C_Rect"):
        pkg = "tụ film P5"
    else:
        pkg = fp.split("_")[0] if fp.startswith(("SOIC", "SOT", "TO-")) else ""
    value = r["Value"]
    if r["MPN"] and kind_of(r["Refs"].split(",")[0]) not in ("passive",):
        value = r["MPN"]
    extra = " ".join(x for x in (r["Tolerance"], r["Voltage"]) if x)
    return " ".join(x for x in (value, pkg.strip(), extra) if x)


def main():
    bom_path = os.path.join(PROJ, "bom.csv")
    subprocess.run([KICAD_CLI, "sch", "export", "bom", "-o", bom_path,
                    "--fields", ",".join(BOM_FIELDS), "--labels", ",".join(BOM_LABELS),
                    "--group-by", "Value,Footprint,MPN,Purchase_URL",
                    "--ref-range-delimiter", "", "--exclude-dnp", SCH],
                   check=True, capture_output=True)
    rows = list(csv.DictReader(open(bom_path, encoding="utf-8")))

    lines = OrderedDict()

    def add(url, item, refs, per_board, kind, note=""):
        if url in lines:
            lines[url]["refs"] += refs
            lines[url]["per_board"] += per_board
        else:
            lines[url] = dict(shop=shop_of(url), item=item, url=url, refs=list(refs),
                              per_board=per_board, kind=kind, note=note)

    female_pins = male_pins = 0
    for r in rows:
        refs = r["Refs"].split(",")
        q = int(r["Qty"])
        if refs[0] == "J3":
            female_pins += 4 * q
        elif refs[0] == "J4":
            male_pins += 3 * q
        else:
            note = "Bán theo gói, mua 1 gói" if "shopee" in r["Purchase_URL"] else ""
            if refs[0] == "F1":
                note = "Dư ống để thay khi đứt"
            if refs[0] == "A1":
                note = "Hỏi shop module có kèm header đực không"
            item = "Nút nhấn 6x6 mm SMD 4 chân" if refs[0].startswith("SW") else describe(r)
            add(r["Purchase_URL"], item, refs, q, kind_of(refs[0]), note)
        if r.get("Holder_URL"):
            add(r["Holder_URL"], "Kẹp cầu chì 5x20 mm hàn PCB (cặp)", ["F1"], q, "conn",
                "Đo khoảng chân với footprint trước khi đặt PCB")
        if r.get("Socket_URL"):
            female_pins += 40 * q  # two 1x20 strips per Blue Pill, kept whole
        if r.get("Module_URL"):
            add(r["Module_URL"], "Màn OLED 0.96 in I2C SSD1315", ["J3"], q, "module",
                "Kiểm thứ tự chân GND VCC SCL SDA khi nhận")

    for item, url, per_board, kind, note in EXTRAS:
        add(url, item, ["H1-H4"], per_board, kind, note)

    # Header strips: Blue Pill sockets use whole 1x20 strips; J3/J4 are cut from leftovers.
    f_strips = 2 * BOARDS + math.ceil(4 * BOARDS / 20)
    m_strips = math.ceil(3 * BOARDS / 40)
    strips = [(FEMALE_1X20, "Header cái 1x20 2.54 mm cao 11.8 mm", "A1 socket, J3", f_strips,
               "2 thanh/board cho Blue Pill + cắt 4 chân/board cho J3"),
              (MALE_1X40, "Header đực 1x40 2.54 mm", "J4", m_strips,
               "Bẻ 3 chân/board cho J4. Nếu Blue Pill chưa kèm header đực: mua thêm %d thanh" % BOARDS)]

    out = os.path.join(HERE, "shopping_list.csv")
    rows_out = []
    for ln in lines.values():
        need = ln["per_board"] * BOARDS
        spare = spare_for(ln["kind"], need)
        rows_out.append([ln["shop"], ln["item"], ",".join(ln["refs"]), ln["per_board"], need, spare,
                         need + spare, ln["url"], ln["note"]])
    for url, item, refs, need, note in strips:
        spare = spare_for("strip", need)
        rows_out.append([shop_of(url), item, refs, "-", need, spare, need + spare, url, note])
    rows_out.sort(key=lambda x: (SHOP_ORDER.index(x[0]) if x[0] in SHOP_ORDER else 99, x[1].lower()))
    with open(out, "w", encoding="utf-8-sig", newline="") as fh:
        w = csv.writer(fh)
        w.writerow(["Shop", "Món hàng", "Dùng cho", "SL/board", "Cần cho %d board" % BOARDS,
                    "Dư phòng", "SL mua", "Link", "Ghi chú"])
        w.writerows(rows_out)
    print("bom.csv: %d lines; shopping_list.csv: %d lines for %d boards" % (len(rows), len(rows_out), BOARDS))


if __name__ == "__main__":
    main()
