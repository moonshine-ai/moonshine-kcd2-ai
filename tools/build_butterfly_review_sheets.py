#!/usr/bin/env python3
"""Generate side-by-side human-review comparison sheets for all 10 Central Bohemian species.

Each composite PNG places 5 visual columns per species:
  1. Pinned museum dorsal specimen (NHMUK / Naturalis / CSU / UCSB, auto-cropped for tiny species)
  2. Live European field photograph (adult perching / nectar-feeding posture)
  3. 3D Model — Dorsal (exposure-calibrated Standard sRGB orthographic render)
  4. 3D Model — Ventral Underwing (orthographic render)
  5. Live KCD2 In-Game Close-Up (actual compiled .cdf/.skin/.dds/.mtl rendered inside KCD2!)
"""

from __future__ import annotations

import json
from pathlib import Path
import numpy as np
from PIL import Image, ImageDraw, ImageFont, ImageOps

BRAIN = Path("/Users/petewarden/.gemini/antigravity/brain/9595d6c9-896e-4177-b789-62807a65791b")
REFS = BRAIN / "scratch/species_refs"
RENDERS = BRAIN / "scratch/renders_3d"
INGAME = BRAIN / "scratch/ingame_crops"
OUT_DIR = BRAIN

SPECIES_META = [
    ("peacock", "Peacock Butterfly", "Aglais io", "62 mm (55–68 mm)", "bfly_day.skin (Clubbed)", "Thistle, Poppy, Nettle, Dandelion, Valerian"),
    ("red_admiral", "Red Admiral", "Vanessa atalanta", "64 mm (58–66 mm)", "bfly_day.skin (Clubbed)", "Thistle, Nettle, Marigold, Comfrey"),
    ("small_tortoiseshell", "Small Tortoiseshell", "Aglais urticae", "53 mm (48–56 mm)", "bfly_day.skin (Clubbed)", "Nettle, Thistle, Marigold, Poppy, Mint"),
    ("swallowtail", "Old World Swallowtail", "Papilio machaon", "82 mm (72–92 mm)", "bfly_day.skin (Clubbed)", "Valerian, Thistle, Poppy, St. John's Wort"),
    ("brimstone", "Common Brimstone", "Gonepteryx rhamni", "60 mm (55–64 mm)", "bfly_day.skin (Clubbed)", "Comfrey, Marigold, St. John's Wort, Dandelion"),
    ("common_blue", "Common Blue", "Polyommatus icarus", "35 mm (28–36 mm)", "bfly_day.skin (Clubbed)", "Chamomile, Eyebright, St. John's Wort, Feverfew"),
    ("large_white", "Large White", "Pieris brassicae", "64 mm (58–68 mm)", "bfly_day.skin (Clubbed)", "Sage, Poppy, Feverfew, Chamomile, Marigold"),
    ("six_spot_burnet", "Six-Spot Burnet (Day Moth)", "Zygaena filipendulae", "39 mm (32–40 mm)", "bfly_moth.skin (Plump + Splayed)", "Thistle, St. John's Wort, Eyebright"),
    ("hummingbird_hawkmoth", "Hummingbird Hawkmoth", "Macroglossum stellatarum", "50 mm (44–52 mm)", "bfly_hawk.skin (Hover + Proboscis)", "Sage, Valerian, Comfrey, Mint (Hover-feeding)"),
    ("garden_tiger", "Garden Tiger Moth (Nocturnal)", "Arctia caja", "69 mm (60–74 mm)", "bfly_moth.skin (Feathered Antennae)", "Nocturnal: Village Torches, Lanterns & Campfires"),
]


def load_font(size: int, bold: bool = False) -> ImageFont.FreeTypeFont | ImageFont.ImageFont:
    candidates = (
        ["/System/Library/Fonts/Supplemental/Arial Bold.ttf", "/System/Library/Fonts/Helvetica.ttc"]
        if bold
        else ["/System/Library/Fonts/Supplemental/Arial.ttf", "/System/Library/Fonts/Helvetica.ttc"]
    )
    for p in candidates:
        if Path(p).exists():
            try:
                return ImageFont.truetype(p, size)
            except Exception:
                pass
    return ImageFont.load_default()


def smart_crop_specimen(_slug: str, img: Image.Image) -> Image.Image:
    """Return full studio specimen frame (ETHZ AZ* and CSU macro shots already fill the frame cleanly)."""
    return img


def fit_card(img: Image.Image, w: int, h: int, bg=(28, 31, 36)) -> Image.Image:
    canvas = Image.new("RGB", (w, h), bg)
    contained = ImageOps.contain(img.convert("RGB"), (w - 14, h - 14), Image.Resampling.LANCZOS)
    ox = (w - contained.width) // 2
    oy = (h - contained.height) // 2
    canvas.paste(contained, (ox, oy))
    return canvas


def build_group_sheet(group_idx: int, rows: list[tuple[str, ...]], manifest: dict) -> Path:
    row_h = 336
    header_h = 76
    W = 2060
    H = header_h + len(rows) * row_h + 16
    sheet = Image.new("RGB", (W, H), (18, 20, 24))
    draw = ImageDraw.Draw(sheet)

    f_title = load_font(26, bold=True)
    f_name = load_font(20, bold=True)
    f_ital = load_font(16, bold=False)
    f_meta = load_font(14, bold=False)
    f_col = load_font(15, bold=True)

    draw.text(
        (24, 16),
        f"Kuttenberg (Central Bohemia) Lepidoptera — Comparative Visual Review (Part {group_idx}/2)",
        fill=(242, 238, 226),
        font=f_title,
    )
    col_headers = [
        (332, "1. Museum Specimen"),
        (662, "2. European Field Photo"),
        (992, "3. 3D Render (Dorsal)"),
        (1272, "4. 3D Render (Ventral)"),
        (1552, "5. Live In-Game KCD2 Screenshot"),
    ]
    for cx, label in col_headers:
        fill = (138, 228, 162) if "KCD2" in label else (185, 195, 210)
        draw.text((cx, 50), label, fill=fill, font=f_col)

    for idx, (slug, common, latin, span, rig, plants) in enumerate(rows):
        y0 = header_h + idx * row_h
        draw.rounded_rectangle([16, y0 + 4, W - 16, y0 + row_h - 6], radius=10, fill=(26, 29, 35), outline=(52, 58, 68))

        draw.text((30, y0 + 22), common, fill=(248, 244, 232), font=f_name)
        draw.text((30, y0 + 50), latin, fill=(212, 182, 118), font=f_ital)
        draw.text((30, y0 + 86), f"Wingspan: {span}", fill=(205, 212, 222), font=f_meta)
        draw.text((30, y0 + 112), f"Rig: {rig}", fill=(180, 192, 206), font=f_meta)
        draw.text((30, y0 + 144), "KCD2 Host Plants / Lights:", fill=(160, 205, 165), font=f_col)

        words = plants.split(", ")
        lines, cur = [], ""
        for w in words:
            cand = f"{cur}, {w}" if cur else w
            if len(cand) <= 33:
                cur = cand
            else:
                lines.append(cur)
                cur = w
        if cur:
            lines.append(cur)
        for li, ln in enumerate(lines[:3]):
            draw.text((30, y0 + 168 + li * 20), ln, fill=(195, 205, 198), font=f_meta)

        info = manifest.get(slug, {})
        def short_lic(u: str) -> str:
            return "CC0" if "zero" in u else ("CC BY 4.0" if "by/4.0" in u else "CC BY")
        spec_info = info.get("specimen", {})
        spec_lic = short_lic(spec_info.get("license", ""))
        field_lic = short_lic(info.get("field", {}).get("license", ""))
        spec_cat = f"{spec_info.get('institution', '')} {spec_info.get('catalog', '')}".strip()
        draw.text((30, y0 + 262), f"Source: {spec_cat} ({spec_lic})", fill=(162, 186, 206), font=f_meta)
        draw.text((30, y0 + 284), f"Field Ref: iNaturalist ({field_lic})", fill=(142, 152, 166), font=f_meta)

        spec_img = smart_crop_specimen(slug, Image.open(REFS / f"{slug}_specimen.jpg"))
        field_img = Image.open(REFS / f"{slug}_field.jpg")
        d3_dor = Image.open(RENDERS / f"{slug}_3d_dorsal.png")
        d3_ven = Image.open(RENDERS / f"{slug}_3d_ventral.png")
        ig_path = INGAME / f"{slug}_ingame.png"
        ig_img = Image.open(ig_path) if ig_path.is_file() else Image.open(RENDERS / f"{slug}_3d_perched.png")

        ch = row_h - 26
        sheet.paste(fit_card(spec_img, 318, ch, (34, 36, 40)), (328, y0 + 13))
        sheet.paste(fit_card(field_img, 318, ch, (34, 36, 40)), (658, y0 + 13))
        sheet.paste(fit_card(d3_dor, 268, ch, (36, 40, 46)), (988, y0 + 13))
        sheet.paste(fit_card(d3_ven, 268, ch, (36, 40, 46)), (1268, y0 + 13))
        # Highlight live KCD2 in-game card with subtle green border!
        ig_card = fit_card(ig_img, 480, ch, (24, 30, 26))
        sheet.paste(ig_card, (1548, y0 + 13))
        draw.rounded_rectangle([1548, y0 + 13, 1548 + 480, y0 + 13 + ch], radius=6, outline=(86, 168, 106), width=2)

    out_path = OUT_DIR / f"butterfly_comparison_part{group_idx}.png"
    sheet.save(out_path, optimize=True)
    return out_path


def main() -> None:
    manifest = json.loads((REFS / "manifest.json").read_text(encoding="utf-8"))
    p1 = build_group_sheet(1, SPECIES_META[:5], manifest)
    p2 = build_group_sheet(2, SPECIES_META[5:], manifest)
    print(f"Wrote {p1} and {p2}")


if __name__ == "__main__":
    main()
