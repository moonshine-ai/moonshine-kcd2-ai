#!/usr/bin/env python3
"""Generate 1024x1024 RGBA diffuse (_diff.tif) and corrugated vein normal/smoothness (_ddna.tif)
atlases, plus CryEngine .mtl + .cdf definitions for the 3 Central Bohemian Odonata species
(Phase 1A of mod/WILDLIFE_PLAN.md), derived from CC BY 4.0 museum specimens (University of Tartu
Natural History Museum via GBIF):

  1. demoiselle          — Beautiful Demoiselle (Calopteryx virgo, TUZ111326, GBIF 3017509941, CC BY 4.0)
  2. emperor_dragonfly   — Emperor Dragonfly (Anax imperator, TUZ116000, GBIF 3017513894, CC BY 4.0)
  3. broad_bodied_chaser — Broad-Bodied Chaser (Libellula depressa, TUZ077455, GBIF 3017679867, CC BY 4.0)

1024x1024 UV layout (matches tools/build_odonata_rigs_wl1.py — note V=1 top of UV is y=0 in image):
  - Forewing strip: u in [0.03, 0.97] (root -> tip), v in [0.76, 0.97] -> img y in [31..246]
  - Hindwing strip: u in [0.03, 0.97] (root -> tip), v in [0.51, 0.73] -> img y in [276..502]
  - Body & abdomen: u in [0.04, 0.46], v in [0.04, 0.46]               -> img x in [41..471], y in [553..983]
  - Eyes & legs:    u in [0.54, 0.96], v in [0.04, 0.46]               -> img x in [553..983], y in [553..983]
"""

from __future__ import annotations

import argparse
import math
import urllib.request
from pathlib import Path
import numpy as np
from PIL import Image, ImageFilter

REPO = Path(__file__).resolve().parent.parent
PAK_ODO_DIR = REPO / "mod/assets/pak/Objects/characters/animals/moonshine_odonata"
SIZE = 1024

ODONATA_META = [
    {
        "slug": "demoiselle",
        "common": "Beautiful Demoiselle",
        "czech": "Motýlice obecná",
        "latin": "Calopteryx virgo",
        "skin": "odonata_demoiselle",
        "wingspan_mm": 62.0,
        "institution": "University of Tartu Natural History Museum (TU)",
        "catalog": "TUZ111326",
        "gbif_id": "3017509941",
        "license": "CC BY 4.0",
        "specimen_url": "https://s3.hpc.ut.ee/plutof-public/large/f529c29f-aeb8-4698-bd45-c0f7f1bc6ca2.jpg",
        "hyaline": False,
    },
    {
        "slug": "emperor_dragonfly",
        "common": "Emperor Dragonfly",
        "czech": "Šídlo královské",
        "latin": "Anax imperator",
        "skin": "odonata_dragonfly",
        "wingspan_mm": 102.0,
        "institution": "University of Tartu Natural History Museum (TU)",
        "catalog": "TUZ116000",
        "gbif_id": "3017513894",
        "license": "CC BY 4.0",
        "specimen_url": "https://s3.hpc.ut.ee/plutof-public/large/df70a66e-adfb-46db-94e8-be3ed2374009.jpg",
        "hyaline": True,
    },
    {
        "slug": "broad_bodied_chaser",
        "common": "Broad-Bodied Chaser",
        "czech": "Vážka ploská",
        "latin": "Libellula depressa",
        "skin": "odonata_dragonfly",
        "wingspan_mm": 74.0,
        "institution": "University of Tartu Natural History Museum (TU)",
        "catalog": "TUZ077455",
        "gbif_id": "3017679867",
        "license": "CC BY 4.0",
        "specimen_url": "https://s3.hpc.ut.ee/plutof-public/large/c9218f7f-c1b2-4a4e-b300-db392e0640b0.jpg",
        "hyaline": True,
    },
]


def ensure_specimen(sp: dict, cache_dir: Path) -> Image.Image:
    cache_dir.mkdir(parents=True, exist_ok=True)
    p = cache_dir / f"{sp['slug']}_specimen.jpg"
    if not p.exists():
        req = urllib.request.Request(sp["specimen_url"], headers={"User-Agent": "Mozilla/5.0 (MoonshineWildlife/1.0)"})
        with urllib.request.urlopen(req, timeout=25) as r:
            p.write_bytes(r.read())
    return Image.open(p).convert("RGB")


def extract_wing_strip_from_specimen(
    spec_im: Image.Image,
    box_frac: tuple[float, float, float, float],
    flip_x: bool,
    out_w: int,
    out_h: int,
    warp_columns: bool = False,
) -> np.ndarray:
    """Crop a real museum wing box `(x0, y0, x1, y1)` and optionally warp each column's
    non-white wing span `[y_top(x)..y_bot(x)]` to `[0..out_h]` so angled wings fill 100% of the strip."""
    w, h = spec_im.size
    crop = spec_im.crop((
        int(round(w * box_frac[0])),
        int(round(h * box_frac[1])),
        int(round(w * box_frac[2])),
        int(round(h * box_frac[3])),
    ))
    if flip_x:
        crop = crop.transpose(Image.Transpose.FLIP_LEFT_RIGHT)
    if not warp_columns:
        crop = crop.resize((out_w, out_h), Image.Resampling.LANCZOS)
        return np.asarray(crop, dtype=np.float32) / 255.0

    arr = np.asarray(crop.resize((out_w, crop.height), Image.Resampling.LANCZOS), dtype=np.float32) / 255.0
    lum = 0.299 * arr[:, :, 0] + 0.587 * arr[:, :, 1] + 0.114 * arr[:, :, 2]
    # Measure actual studio background luminance from full specimen corners (~0.84..0.95)
    full_np = np.asarray(spec_im.crop((0, 0, 80, 80)), dtype=np.float32) / 255.0
    bg_lum = float(np.median(0.299 * full_np[:, :, 0] + 0.587 * full_np[:, :, 1] + 0.114 * full_np[:, :, 2]))
    thresh = bg_lum - 0.032
    ch = arr.shape[0]
    y_top = np.zeros(out_w, dtype=np.float32)
    y_bot = np.full(out_w, ch - 1.0, dtype=np.float32)
    for ix in range(out_w):
        ys = np.where(lum[:, ix] < thresh)[0]
        if len(ys) >= 4:
            y_top[ix] = float(ys[0])
            y_bot[ix] = float(ys[-1])
        elif ix > 0:
            y_top[ix] = y_top[ix - 1]
            y_bot[ix] = y_bot[ix - 1]
    # Backfill leading columns if extreme wing root/tip was faint
    valid = np.where((y_bot - y_top) < ch * 0.96)[0]
    if len(valid) > 0 and valid[0] > 0:
        y_top[:valid[0]] = y_top[valid[0]]
        y_bot[:valid[0]] = y_bot[valid[0]]
    # Smooth envelope with 25-px moving average
    k = np.ones(25, dtype=np.float32) / 25.0
    y_top = np.convolve(np.pad(y_top, 12, mode="edge"), k, mode="valid")
    y_bot = np.convolve(np.pad(y_bot, 12, mode="edge"), k, mode="valid")
    y_bot = np.maximum(y_top + 6.0, y_bot)

    warped = np.zeros((out_h, out_w, 3), dtype=np.float32)
    t_col = np.linspace(0.0, 1.0, out_h, dtype=np.float32)
    for ix in range(out_w):
        src_y = y_top[ix] + (y_bot[ix] - y_top[ix]) * t_col
        y0 = np.clip(np.floor(src_y).astype(np.int32), 0, ch - 1)
        y1 = np.clip(y0 + 1, 0, ch - 1)
        f = (src_y - y0)[:, None]
        warped[:, ix, :] = arr[y0, ix, :] * (1.0 - f) + arr[y1, ix, :] * f
    return warped


def build_wing_rgba_and_height(sp: dict, spec_im: Image.Image, is_fore: bool, out_w: int, out_h: int) -> tuple[np.ndarray, np.ndarray]:
    """Build `(out_h, out_w, 4)` RGBA wing strip + `[0..1]` vein/corrugation heightfield from museum specimen."""
    slug = sp["slug"]
    yy, xx = np.mgrid[0:out_h, 0:out_w].astype(np.float32)
    tx = xx / float(max(1, out_w - 1))            # 0 = wing root, 1 = wing tip
    ty = 1.0 - (yy / float(max(1, out_h - 1)))    # 1 = leading costa (top of strip), 0 = trailing margin

    # Clean rounded wing-tip & trailing silhouette mask inside the UV strip
    tip_round = np.sqrt(np.clip(1.0 - ((tx - 0.50) / 0.495) ** 6, 0.0, 1.0))
    y_lo = 0.02 + 0.10 * (1.0 - tip_round)
    y_hi = 0.98 - 0.06 * (1.0 - tip_round)
    inside = (ty >= y_lo) & (ty <= y_hi) & (tx >= 0.005) & (tx <= 0.992)
    # Soft 2px anti-aliased edge
    edge_d = np.minimum(np.minimum(ty - y_lo, y_hi - ty) * out_h, np.minimum(tx - 0.005, 0.992 - tx) * out_w)
    sil_mask = np.clip(edge_d / 2.0, 0.0, 1.0) * inside.astype(np.float32)

    full_np = np.asarray(spec_im.crop((0, 0, 80, 80)), dtype=np.float32) / 255.0
    bg_lum = float(np.median(0.299 * full_np[:, :, 0] + 0.587 * full_np[:, :, 1] + 0.114 * full_np[:, :, 2]))

    if slug == "demoiselle":
        # Sample pure dorsal wing above the horizontal abdomen line from TUZ111326 (`y in [0.290..0.386]`)
        raw = extract_wing_strip_from_specimen(spec_im, (0.432, 0.290, 0.688, 0.386), False, out_w, out_h, warp_columns=True)
        lum = 0.299 * raw[:, :, 0] + 0.587 * raw[:, :, 1] + 0.114 * raw[:, :, 2]
        # Extract fine longitudinal & cross-vein relief from museum wing luminance variations
        blur = np.asarray(Image.fromarray(np.clip(lum * 255, 0, 255).astype(np.uint8)).filter(ImageFilter.GaussianBlur(3.0)), dtype=np.float32) / 255.0
        vein_sig = np.clip((lum - blur) * 7.5 + 0.5, 0.0, 1.0)
        # Living male Calopteryx virgo: deep metallic cobalt-prussian blue membrane with turquoise-emerald vein shimmer
        # and subtle smoky-bronze extreme wingtip (`tx > 0.86`)
        irid = 0.5 + 0.5 * np.sin(tx * 4.5 + ty * 2.2)
        base_r = 0.025 + 0.035 * vein_sig
        base_g = 0.085 + 0.155 * vein_sig + 0.045 * irid
        base_b = 0.285 + 0.270 * vein_sig + 0.085 * irid
        tip_bronze = np.clip((tx - 0.85) / 0.14, 0.0, 1.0) * 0.42
        rgb = np.dstack([
            base_r * (1.0 - tip_bronze) + 0.14 * tip_bronze,
            base_g * (1.0 - tip_bronze) + 0.11 * tip_bronze,
            base_b * (1.0 - tip_bronze) + 0.09 * tip_bronze,
        ])
        # Leading costa thickened dark metallic blue-black
        costa = np.exp(-((ty - y_hi) * 42.0) ** 2)
        rgb = rgb * (1.0 - 0.55 * costa[:, :, None])
        alpha = sil_mask * 0.96
        height = np.clip(0.35 + 0.45 * vein_sig + 0.20 * costa, 0.0, 1.0) * sil_mask

    elif slug == "emperor_dragonfly":
        raw = extract_wing_strip_from_specimen(spec_im, (0.562, 0.135, 0.905, 0.318), False, out_w, out_h, warp_columns=True)
        lum = 0.299 * raw[:, :, 0] + 0.587 * raw[:, :, 1] + 0.114 * raw[:, :, 2]
        vein_dark = np.clip(((bg_lum - 0.020) - lum) / 0.22, 0.0, 1.0)
        vein_max = np.asarray(Image.fromarray(np.clip(vein_dark * 255, 0, 255).astype(np.uint8)).filter(ImageFilter.MaxFilter(3)), dtype=np.float32) / 255.0
        vein_strength = np.clip(0.65 * vein_dark + 0.55 * vein_max, 0.0, 1.0)
        ptero = ((tx >= 0.76) & (tx <= 0.87) & (ty >= 0.86) & (ty <= y_hi)).astype(np.float32)
        costa = np.exp(-((ty - y_hi) * 34.0) ** 2)
        trail_rim = np.exp(-((ty - y_lo) * 44.0) ** 2) * 0.75
        solid_w = np.clip(np.maximum(vein_strength, np.maximum(ptero, np.maximum(0.92 * costa, trail_rim))), 0.0, 1.0)
        mem_rgb = np.array([0.66, 0.70, 0.67], dtype=np.float32)
        vein_rgb = np.clip(raw * 0.32, 0.06, 0.22)
        ptero_rgb = np.array([0.36, 0.22, 0.09], dtype=np.float32)
        rgb = mem_rgb[None, None, :] * (1.0 - solid_w[:, :, None]) + vein_rgb * solid_w[:, :, None]
        rgb = rgb * (1.0 - ptero[:, :, None]) + ptero_rgb[None, None, :] * ptero[:, :, None]
        # Calibrated sweet spot: 0.14 membrane alpha (~26% gossamer sheen across 2 sheets) + mip-safe 3px veins!
        alpha = sil_mask * (0.14 + 0.82 * solid_w)
        height = np.clip(0.25 + 0.68 * solid_w, 0.0, 1.0) * sil_mask

    else:  # broad_bodied_chaser (Libellula depressa — TUZ077455!)
        # Crop cleanly past the right foreleg (`x >= 0.586`) and above the hindwing (`y <= 0.352`)
        raw_fw = extract_wing_strip_from_specimen(spec_im, (0.586, 0.138, 0.942, 0.352), False, out_w, out_h, warp_columns=True)
        lum = 0.299 * raw_fw[:, :, 0] + 0.587 * raw_fw[:, :, 1] + 0.114 * raw_fw[:, :, 2]
        vein_dark = np.clip(((bg_lum - 0.020) - lum) / 0.23, 0.0, 1.0)
        vein_max = np.asarray(Image.fromarray(np.clip(vein_dark * 255, 0, 255).astype(np.uint8)).filter(ImageFilter.MaxFilter(3)), dtype=np.float32) / 255.0
        vein_strength = np.clip(0.65 * vein_dark + 0.55 * vein_max, 0.0, 1.0)

        # Signature Libellula depressa dark chocolate-mahogany basal patch (`tx < 0.23` on FW, broader triangular `tx < 0.31` on HW!)
        patch_lim = 0.23 * (0.65 + 0.55 * ty) if is_fore else (0.31 * (1.15 - 0.35 * ty))
        basal_patch = np.clip((patch_lim - tx) * 28.0, 0.0, 1.0)
        ptero = ((tx >= 0.78) & (tx <= 0.88) & (ty >= 0.86) & (ty <= y_hi)).astype(np.float32)
        costa = np.exp(-((ty - y_hi) * 34.0) ** 2)
        trail_rim = np.exp(-((ty - y_lo) * 44.0) ** 2) * 0.75

        solid_w = np.clip(np.maximum(vein_strength, np.maximum(basal_patch, np.maximum(ptero, np.maximum(0.92 * costa, trail_rim)))), 0.0, 1.0)
        mem_rgb = np.array([0.68, 0.71, 0.72], dtype=np.float32)
        vein_rgb = np.clip(raw_fw * 0.32, 0.06, 0.22)
        patch_rgb = np.array([0.16, 0.08, 0.03], dtype=np.float32) + 0.24 * vein_strength[:, :, None] * np.array([0.46, 0.25, 0.06], dtype=np.float32)
        ptero_rgb = np.array([0.08, 0.07, 0.06], dtype=np.float32)

        rgb = mem_rgb[None, None, :] * (1.0 - solid_w[:, :, None]) + vein_rgb * solid_w[:, :, None]
        rgb = rgb * (1.0 - basal_patch[:, :, None]) + patch_rgb * basal_patch[:, :, None]
        rgb = rgb * (1.0 - ptero[:, :, None]) + ptero_rgb[None, None, :] * ptero[:, :, None]
        alpha = sil_mask * (0.14 + 0.84 * solid_w)
        height = np.clip(0.25 + 0.68 * solid_w, 0.0, 1.0) * sil_mask

    # Bleed edge RGB outward into transparent gutter so mipmaps never halo!
    rgba = np.zeros((out_h, out_w, 4), dtype=np.uint8)
    rgba[:, :, :3] = np.clip(rgb * 255.0 + 0.5, 0.0, 255.0).astype(np.uint8)
    rgba[:, :, 3] = np.clip(alpha * 255.0 + 0.5, 0.0, 255.0).astype(np.uint8)
    rgb_bleed = rgba[:, :, :3].copy()
    mask_on = rgba[:, :, 3] > 24
    for _ in range(18):
        if mask_on.all():
            break
        for dy, dx in ((-1, 0), (1, 0), (0, -1), (0, 1)):
            rolled_m = np.roll(np.roll(mask_on, dy, axis=0), dx, axis=1)
            rolled_c = np.roll(np.roll(rgb_bleed, dy, axis=0), dx, axis=1)
            fill = (~mask_on) & rolled_m
            rgb_bleed[fill] = rolled_c[fill]
            mask_on = mask_on | fill
    rgba[:, :, :3] = rgb_bleed
    return rgba, height


def build_body_and_eyes_tiles(slug: str, tile_sz: int) -> tuple[np.ndarray, np.ndarray, np.ndarray]:
    """Build `(tile_sz, tile_sz, 4)` Body/Abdomen tile + Eyes/Legs tile + body heightfield."""
    yy, xx = np.mgrid[0:tile_sz, 0:tile_sz].astype(np.float32)
    u = xx / float(max(1, tile_sz - 1))
    v = 1.0 - (yy / float(max(1, tile_sz - 1)))  # v=0 tail tip, v=0.72 waist, v=1.0 front synthothorax

    # 10 abdominal segment rings (`v in [0.0, 0.72]`)
    seg_phase = (v / 0.72) * 9.0
    seg_ring = np.exp(-((seg_phase - np.round(seg_phase)) * 5.5) ** 2) * (v <= 0.74).astype(np.float32)
    # Dorsal midline sits around u = 0.25 and u = 0.75 on our cylinder mapping (`sin(ang)` = +/-1, `cos(ang) = +1` at ang=0/1.0!)
    # Wait: in build_odonata_rigs_wl1.py, z = zm + rz * cos(ang), so top (+Z dorsal midline) is at ang=0 (`u=0` & `u=1`),
    # sides are `u=0.25` & `u=0.75`, and ventral underside (-Z) is `u=0.50`!
    dorsal_dist = np.minimum(u, 1.0 - u) * 2.0  # 0 at exact dorsal midline, 1 at ventral underside

    if slug == "demoiselle":
        # Iridescent metallic emerald-turquoise body (`Calopteryx virgo` male)
        shimmer = 0.5 + 0.5 * np.cos(dorsal_dist * math.pi)
        r = 0.03 + 0.05 * shimmer
        g = 0.28 + 0.26 * shimmer - 0.14 * seg_ring
        b = 0.34 + 0.28 * shimmer - 0.12 * seg_ring
        eye_rgb = np.array([0.06, 0.16, 0.24], dtype=np.float32)
    elif slug == "emperor_dragonfly":
        # Living Anax imperator male: vivid azure sky-blue abdomen (`v <= 0.72`) with bold black jagged dorsal stripe (`dorsal_dist < 0.20`),
        # and bright apple-green synthothorax (`v > 0.72`)!
        is_thorax = smoothstep_arr(0.70, 0.76, v)
        dorsal_black = np.clip((0.21 + 0.05 * seg_ring - dorsal_dist) * 18.0, 0.0, 1.0)
        abd_r = (0.08 * (1.0 - dorsal_black) + 0.04 * dorsal_black) * (1.0 - 0.35 * seg_ring)
        abd_g = (0.48 * (1.0 - dorsal_black) + 0.05 * dorsal_black) * (1.0 - 0.30 * seg_ring)
        abd_b = (0.82 * (1.0 - dorsal_black) + 0.06 * dorsal_black) * (1.0 - 0.25 * seg_ring)
        thx_r, thx_g, thx_b = 0.22, 0.52, 0.16
        r = abd_r * (1.0 - is_thorax) + thx_r * is_thorax
        g = abd_g * (1.0 - is_thorax) + thx_g * is_thorax
        b = abd_b * (1.0 - is_thorax) + thx_b * is_thorax
        eye_rgb = np.array([0.14, 0.44, 0.48], dtype=np.float32)
    else:  # broad_bodied_chaser (Libellula depressa male)
        # Powder-blue pruinose broad abdomen with golden-amber lateral edge spots (`dorsal_dist in [0.38, 0.58]`)
        # and rich golden-olive furry synthothorax (`v > 0.72`)!
        is_thorax = smoothstep_arr(0.70, 0.76, v)
        lat_gold = np.exp(-((dorsal_dist - 0.46) * 9.0) ** 2) * (1.0 - seg_ring) * (v <= 0.70).astype(np.float32)
        abd_r = (0.46 * (1.0 - lat_gold) + 0.74 * lat_gold) * (1.0 - 0.28 * seg_ring)
        abd_g = (0.58 * (1.0 - lat_gold) + 0.52 * lat_gold) * (1.0 - 0.25 * seg_ring)
        abd_b = (0.76 * (1.0 - lat_gold) + 0.16 * lat_gold) * (1.0 - 0.22 * seg_ring)
        thx_r, thx_g, thx_b = 0.34, 0.28, 0.12
        r = abd_r * (1.0 - is_thorax) + thx_r * is_thorax
        g = abd_g * (1.0 - is_thorax) + thx_g * is_thorax
        b = abd_b * (1.0 - is_thorax) + thx_b * is_thorax
        eye_rgb = np.array([0.26, 0.16, 0.09], dtype=np.float32)

    body = np.zeros((tile_sz, tile_sz, 4), dtype=np.uint8)
    body[:, :, 0] = np.clip(r * 255.0 + 0.5, 0, 255).astype(np.uint8)
    body[:, :, 1] = np.clip(g * 255.0 + 0.5, 0, 255).astype(np.uint8)
    body[:, :, 2] = np.clip(b * 255.0 + 0.5, 0, 255).astype(np.uint8)
    body[:, :, 3] = 255

    # Eyes (top half of tile, `v > 0.5`) & black spiny legs (bottom half, `v <= 0.5`)
    eyes_legs = np.zeros((tile_sz, tile_sz, 4), dtype=np.uint8)
    is_eye = (v >= 0.48).astype(np.float32)
    ommatidia = 0.92 + 0.08 * np.sin(xx * 0.9) * np.cos(yy * 0.9)
    for c, ec, lc in ((0, eye_rgb[0], 0.07), (1, eye_rgb[1], 0.06), (2, eye_rgb[2], 0.06)):
        val = (ec * ommatidia) * is_eye + lc * (1.0 - is_eye)
        eyes_legs[:, :, c] = np.clip(val * 255.0 + 0.5, 0, 255).astype(np.uint8)
    eyes_legs[:, :, 3] = 255

    b_height = np.clip(0.55 - 0.35 * seg_ring, 0.0, 1.0)
    return body, eyes_legs, b_height


def smoothstep_arr(e0: float, e1: float, x: np.ndarray) -> np.ndarray:
    t = np.clip((x - e0) / (e1 - e0), 0.0, 1.0)
    return t * t * (3.0 - 2.0 * t)


def height_to_ddna(h: np.ndarray, strength: float, smoothness: float) -> np.ndarray:
    """Convert `[0..1]` heightfield into CryEngine `_ddna` RGBA (R=nx, G=ny, B=255, A=smoothness)."""
    dy, dx = np.gradient(h * strength)
    nx = -dx
    ny = -dy
    nz = np.ones_like(h)
    inv = 1.0 / np.sqrt(nx * nx + ny * ny + nz * nz)
    ddna = np.zeros((h.shape[0], h.shape[1], 4), dtype=np.uint8)
    ddna[:, :, 0] = np.clip((nx * inv * 0.5 + 0.5) * 255.0 + 0.5, 0, 255).astype(np.uint8)
    ddna[:, :, 1] = np.clip((ny * inv * 0.5 + 0.5) * 255.0 + 0.5, 0, 255).astype(np.uint8)
    ddna[:, :, 2] = 255
    ddna[:, :, 3] = int(round(smoothness * 255.0))
    return ddna


def write_mtl_and_cdf(sp: dict) -> None:
    slug = sp["slug"]
    mtl_name = f"moonshine_{slug}"
    skin = sp["skin"]
    is_hyaline = sp["hyaline"]

    # SubMtl1 = solid body, eyes, legs, abdomen (Opaque AlphaTest=0.32, writes depth cleanly)
    # SubMtl2 = 4 wings:
    #   - Calopteryx virgo (`demoiselle`): Opaque iridescent cobalt-blue (`Opacity="1" AlphaTest="0.32"`, subtle metallic sheen)
    #   - Anax & Libellula (`hyaline=True`): Translucent veined gossamer membrane (`Opacity="0.96"`, smooth per-pixel alpha!)
    if is_hyaline:
        wing_opacity = 'Opacity="0.96"'
        wing_spec = 'Specular="0.008,0.009,0.010" Shininess="18"'
        wing_diff = 'Diffuse="0.48,0.48,0.48"'
    else:
        wing_opacity = 'Opacity="1" AlphaTest="0.32"'
        wing_spec = 'Specular="0.005,0.009,0.018" Shininess="16"'
        wing_diff = 'Diffuse="0.46,0.46,0.50"'

    mtl_xml = (
        '<?xml version="1.0" encoding="us-ascii"?>\n'
        f"<!-- {sp['common']} ({sp['latin']}) — {sp['czech']} | Specimen: {sp['institution']} {sp['catalog']} ({sp['license']}) -->\n"
        '<Material MtlFlags="524592" vertModifType="0">\n'
        "\t<SubMaterials>\n"
        '\t\t<Material Name="SubMtl1" MtlFlags="524464" Shader="Illum" GenMask="20000010000000" '
        'StringGenMask="%NORMAL_MAP%SUBSURFACE_SCATTERING" SurfaceType="" MatTemplate="" '
        'Diffuse="0.46,0.46,0.46" Specular="0.006,0.008,0.008" Opacity="1" Shininess="14" '
        'AlphaTest="0.32" vertModifType="0" LayerAct="1">\n'
        "\t\t\t<Textures>\n"
        f'\t\t\t\t<Texture Map="Diffuse" File="objects/characters/animals/moonshine_odonata/{mtl_name}_diff.tif" />\n'
        f'\t\t\t\t<Texture Map="Bumpmap" File="objects/characters/animals/moonshine_odonata/{mtl_name}_ddna.tif" />\n'
        "\t\t\t</Textures>\n"
        '\t\t\t<PublicParams EmittanceMapGamma="1" IndirectColor="0.34,0.34,0.34" RockDarkeningSoftEdge="0" RockDarkeningStrength="0" RockDarkeningThreshold="0" SSSIndex="0" />\n'
        "\t\t</Material>\n"
        '\t\t<Material Name="SubMtl2" MtlFlags="524464" Shader="Illum" GenMask="20000010000000" '
        'StringGenMask="%NORMAL_MAP%SUBSURFACE_SCATTERING" SurfaceType="" MatTemplate="" '
        f'{wing_diff} {wing_spec} {wing_opacity} vertModifType="0" LayerAct="1">\n'
        "\t\t\t<Textures>\n"
        f'\t\t\t\t<Texture Map="Diffuse" File="objects/characters/animals/moonshine_odonata/{mtl_name}_diff.tif" />\n'
        f'\t\t\t\t<Texture Map="Bumpmap" File="objects/characters/animals/moonshine_odonata/{mtl_name}_ddna.tif" />\n'
        "\t\t\t</Textures>\n"
        '\t\t\t<PublicParams EmittanceMapGamma="1" IndirectColor="0.52,0.52,0.54" RockDarkeningSoftEdge="0" RockDarkeningStrength="0" RockDarkeningThreshold="0" SSSIndex="0" />\n'
        "\t\t</Material>\n"
        "\t</SubMaterials>\n"
        '\t<PublicParams EmittanceMapGamma="1" IndirectColor="0.34,0.34,0.34" RockDarkeningSoftEdge="0" RockDarkeningStrength="0" RockDarkeningThreshold="0" SSSIndex="0" />\n'
        "</Material>\n"
    )
    (PAK_ODO_DIR / f"{mtl_name}.mtl").write_text(mtl_xml, encoding="utf-8", newline="\n")

    cdf_xml = (
        '<?xml version="1.0" encoding="us-ascii"?>\n'
        "<CharacterDefinition>\n"
        '\t<Model File="objects/characters/animals/moonshine_odonata/moonshine_odonata.chr" />\n'
        "\t<AttachmentList>\n"
        f'\t\t<Attachment Type="CA_SKIN" AName="body" '
        f'Binding="objects/characters/animals/moonshine_odonata/{skin}.skin" '
        f'Material="objects/characters/animals/moonshine_odonata/{mtl_name}.mtl" Flags="0" />\n'
        "\t</AttachmentList>\n"
        "</CharacterDefinition>\n"
    )
    (PAK_ODO_DIR / f"{mtl_name}.cdf").write_text(cdf_xml, encoding="utf-8", newline="\n")


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--specimens-dir", type=Path, required=True)
    ap.add_argument("--out-tifs", type=Path, required=True)
    args = ap.parse_args()

    PAK_ODO_DIR.mkdir(parents=True, exist_ok=True)
    args.out_tifs.mkdir(parents=True, exist_ok=True)

    # Exact UV box pixel bounds on 1024x1024 (`V=1` is top `y=0`):
    # Forewing: u in [0.03, 0.97] -> x in [31..993] (w=962), v in [0.76, 0.97] -> y in [31..246] (h=215)
    # Hindwing: u in [0.03, 0.97] -> x in [31..993] (w=962), v in [0.51, 0.73] -> y in [276..502] (h=226)
    # Body:     x in [41..471] (430), y in [553..983] (430)
    # Eyes/leg: x in [553..983] (430), y in [553..983] (430)
    for sp in ODONATA_META:
        slug = sp["slug"]
        spec_im = ensure_specimen(sp, args.specimens_dir)
        fw_rgba, fw_h = build_wing_rgba_and_height(sp, spec_im, True, 962, 215)
        hw_rgba, hw_h = build_wing_rgba_and_height(sp, spec_im, False, 962, 226)
        body_rgba, eyes_rgba, body_h = build_body_and_eyes_tiles(slug, 430)

        atlas = np.zeros((SIZE, SIZE, 4), dtype=np.uint8)
        hfield = np.zeros((SIZE, SIZE), dtype=np.float32)

        atlas[31:31+215, 31:31+962] = fw_rgba
        atlas[276:276+226, 31:31+962] = hw_rgba
        atlas[553:553+430, 41:41+430] = body_rgba
        atlas[553:553+430, 553:553+430] = eyes_rgba

        hfield[31:31+215, 31:31+962] = fw_h
        hfield[276:276+226, 31:31+962] = hw_h
        hfield[553:553+430, 41:41+430] = body_h
        hfield[553:553+430, 553:553+430] = 0.5

        ddna = height_to_ddna(hfield, strength=3.4, smoothness=0.45 if sp["hyaline"] else 0.38)

        mtl_name = f"moonshine_{slug}"
        Image.fromarray(atlas, "RGBA").save(args.out_tifs / f"{mtl_name}_diff.tif", compression="tiff_lzw")
        Image.fromarray(atlas, "RGBA").save(args.out_tifs / f"{mtl_name}_diff.png")
        Image.fromarray(ddna, "RGBA").save(args.out_tifs / f"{mtl_name}_ddna.tif", compression="tiff_lzw")

        write_mtl_and_cdf(sp)
        print(f"wrote 1024x1024 {mtl_name} ({sp['common']} — {sp['catalog']} {sp['license']})")


if __name__ == "__main__":
    main()
