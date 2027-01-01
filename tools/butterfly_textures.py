#!/usr/bin/env python3
"""Generate 2048x2048 photo-derived 4-quadrant RGBA species atlases, per-species vein/feature +
fuzzy-scale normal/smoothness maps (_ddna), and CryEngine .mtl + .cdf definitions for the 10 native
Central Bohemian (Kuttenberg) butterfly and moth species from CC0 / CC BY 4.0 museum specimens.

Unified 2048x2048 2x2 UV atlas layout (shared 1:1 with build_butterfly_rigs_wl1.py):
  - Top-Left Q(0,1) Dorsal Wings:
      * Forewing strip: u in [0.02, 0.48], v in [0.76, 0.98]  (x_abs in [0.50..26.50] mm, y in [-6.50..+21.50] mm, z=+6.24 mm)
      * Hindwing strip: u in [0.02, 0.48], v in [0.52, 0.74]  (x_abs in [0.45..25.80] mm, y in [-25.80..+6.50] mm, z=+5.88 mm)
  - Top-Right Q(1,1) Ventral Underwings:
      * Forewing strip: u in [0.52, 0.98], v in [0.76, 0.98]
      * Hindwing strip: u in [0.52, 0.98], v in [0.52, 0.74]
  - Bottom-Left  Q(0,0): u in [0.02, 0.48], v in [0.02, 0.48] : Body (photo-sampled fur + eyes + antennae)
  - Bottom-Right Q(1,0): u in [0.52, 0.98], v in [0.02, 0.48] : Legs + moth feather / proboscis / tail-fan extras

All specimen photographs are strictly CC0 1.0 or CC BY 4.0 (attributed in README.md).
"""

from __future__ import annotations

import argparse
from collections import deque
import io
import math
import urllib.request
from pathlib import Path
import numpy as np
from PIL import Image, ImageFilter, ImageOps

REPO = Path(__file__).resolve().parent.parent
PAK_BFLY_DIR = REPO / "mod/assets/pak/Objects/characters/animals/moonshine_butterfly"

SIZE = 2048
HALF = SIZE // 2  # 1024

# Exact millimetre bounding boxes shared 1:1 with build_butterfly_rigs_wl1.py!
FW_X0_MM, FW_X1_MM = 0.50, 26.50
FW_Y0_MM, FW_Y1_MM = -6.50, 21.50
HW_X0_MM, HW_X1_MM = 0.45, 25.80
HW_Y0_MM, HW_Y1_MM = -25.80, 6.50

# Thorax FW/HW root junction Y in 3D armature space (between wing_upper.R y=-0.08 mm and wing_lower.R y=-6.09 mm)
Y_HINGE_MM = -2.50
# Calibrated opaque single-wing half-span (2 * 24.80 = 49.6 mm = 0.90 * 55.0 mm base rig span)
TARGET_HALF_SPAN_MM = 24.80

SPECIES_META = [
    {
        "slug": "peacock",
        "common": "Peacock Butterfly",
        "czech": "Babočka paví oko",
        "latin": "Aglais io",
        "archetype": "day",
        "wingspan_mm": 62.0,
        "diurnal": True,
        "institution": "ETHZ",
        "catalog": "AZ12-0940",
        "license": "CC BY 4.0",
        "gbif_id": "5761521900",
        "dorsal_url": "https://nahima.ethz.ch/api/v1/eas/download/847054/5daf67c0a36a85b5e24fdd229227ed9494447e0c539e4f20a536f521b9b7b60e/original.jpg",
        "ventral_url": "https://nahima.ethz.ch/api/v1/eas/download/847056/55c96adfa309090086c57f6585759c39259e96650fb5a56ea327a597d514edf6/original.jpg",
        "dorsal_side": "L",
        "ventral_side": "R",
        "seam": (0.46, -2.5),
    },
    {
        "slug": "red_admiral",
        "common": "Red Admiral",
        "czech": "Babočka admirál",
        "latin": "Vanessa atalanta",
        "archetype": "day",
        "wingspan_mm": 64.0,
        "diurnal": True,
        "institution": "ETHZ",
        "catalog": "AZ12-0944",
        "license": "CC BY 4.0",
        "gbif_id": "5761670181",
        "dorsal_url": "https://nahima.ethz.ch/api/v1/eas/download/835322/75453187de87562eabca0a95a0db30c103d0aefc1abe9539e1ec22fa77497fed/original.jpg",
        "ventral_url": "https://nahima.ethz.ch/api/v1/eas/download/835321/f0cf73aed5796b2e8d8d20c9a0e03f886fdc49706f84c00e013fc9a108a08e1a/original.jpg",
        "dorsal_side": "R",
        "ventral_side": "L",
        "seam": (0.47, -2.0),
    },
    {
        "slug": "small_tortoiseshell",
        "common": "Small Tortoiseshell",
        "czech": "Babočka kopřivová",
        "latin": "Aglais urticae",
        "archetype": "day",
        "wingspan_mm": 53.0,
        "diurnal": True,
        "institution": "ETHZ",
        "catalog": "AZ12-0922",
        "license": "CC BY 4.0",
        "gbif_id": "5761516389",
        "dorsal_url": "https://nahima.ethz.ch/api/v1/eas/download/852509/04235fa4358e63a88efbccbc6ba469a67773b2b68ededa4f37c5cb0c6a7f0392/original.jpg",
        "ventral_url": "https://nahima.ethz.ch/api/v1/eas/download/852502/18f9d98f93bca89cfe0c564725929519bf60141e02d97a6877bc2e583a7a132d/original.jpg",
        "dorsal_side": "R",
        "ventral_side": "L",
        "seam": (0.46, -2.0),
    },
    {
        "slug": "swallowtail",
        "common": "Old World Swallowtail",
        "czech": "Otakárek fenyklový",
        "latin": "Papilio machaon",
        "archetype": "day",
        "wingspan_mm": 82.0,
        "diurnal": True,
        "institution": "ETHZ",
        "catalog": "AZ11-1121",
        "license": "CC BY 4.0",
        "gbif_id": "5761748933",
        "dorsal_url": "https://nahima.ethz.ch/api/v1/eas/download/819735/c17a53298f85a6cbfc550b5728918715d079105bebe9adc016224288afd4552b/original.jpg",
        "ventral_url": "https://nahima.ethz.ch/api/v1/eas/download/819733/41c093f0f72f87c49d46e09e9558b060221404488f43f6a5e64687f10f6dbf8c/original.jpg",
        "dorsal_side": "R",
        "ventral_side": "L",
        "seam": (0.43, -3.5),
    },
    {
        "slug": "brimstone",
        "common": "Common Brimstone",
        "czech": "Žluťásek řešetlákový",
        "latin": "Gonepteryx rhamni",
        "archetype": "day",
        "wingspan_mm": 60.0,
        "diurnal": True,
        "institution": "ETHZ",
        "catalog": "AZ13-0230",
        "license": "CC BY 4.0",
        "gbif_id": "5761551197",
        "dorsal_url": "https://nahima.ethz.ch/api/v1/eas/download/843216/5e46b36b44a77259588dfe95e2d5904f60b10d56a2b3a35dd6214bad1f69eb25/original.jpg",
        "ventral_url": "https://nahima.ethz.ch/api/v1/eas/download/843218/24f441e0a32397d3a759410dfaf80bbd6795de456f7d51a73cb0e6a6fe6f9e41/original.jpg",
        "dorsal_side": "R",
        "ventral_side": "L",
        "seam": (0.46, -3.0),
    },
    {
        "slug": "common_blue",
        "common": "Common Blue",
        "czech": "Modrásek jehlice",
        "latin": "Polyommatus icarus",
        "archetype": "day",
        "wingspan_mm": 35.0,
        "diurnal": True,
        "institution": "ETHZ",
        "catalog": "AZ11-0386",
        "license": "CC BY 4.0",
        "gbif_id": "5761523321",
        "dorsal_url": "https://nahima.ethz.ch/api/v1/eas/download/811986/cd643766903e3754095ef377b8c423732841702fed1f84201ce388c30041b047/original.jpg",
        "ventral_url": "https://nahima.ethz.ch/api/v1/eas/download/811994/f55619dbda04aed71c3bbc77fef55c52338bfcb661bfcf8ed13c998ce6a2524a/original.jpg",
        "dorsal_side": "R",
        "ventral_side": "L",
        "seam": (0.47, -1.5),
    },
    {
        "slug": "large_white",
        "common": "Large White",
        "czech": "Bělásek zelný",
        "latin": "Pieris brassicae",
        "archetype": "day",
        "wingspan_mm": 64.0,
        "diurnal": True,
        "institution": "ETHZ",
        "catalog": "AZ11-1437",
        "license": "CC BY 4.0",
        "gbif_id": "5761478043",
        "dorsal_url": "https://nahima.ethz.ch/api/v1/eas/download/811561/f62aa4ba076d9c3311997bfe8ce259780e02cbd5d9d058f82b6622bf542ef93d/original.jpg",
        "ventral_url": "https://nahima.ethz.ch/api/v1/eas/download/811562/58b2aabc6722a191174fbebb69cf4cb22ff27819a4fcc612b8178e1274308bb0/original.jpg",
        "dorsal_side": "R",
        "ventral_side": "L",
        "seam": (0.46, -2.5),
    },
    {
        "slug": "six_spot_burnet",
        "common": "Six-Spot Burnet",
        "czech": "Vřetenuška obecná",
        "latin": "Zygaena filipendulae",
        "archetype": "moth",
        "wingspan_mm": 39.0,
        "diurnal": True,
        "institution": "ETHZ",
        "catalog": "AZ12-1147",
        "license": "CC BY 4.0",
        "gbif_id": "5761316310",
        "dorsal_url": "https://nahima.ethz.ch/api/v1/eas/download/879719/a0c3e1f5507fe7c3e31b8ad6b020e6ee1a1190e10dce0515c3e420a8b6da1f11/original.jpg",
        "ventral_url": "https://nahima.ethz.ch/api/v1/eas/download/879716/1f138996158dfc75cf885359dd3ff8020c3927d853f1c4c46b22af3a109a33bc/original.jpg",
        "dorsal_side": "R",
        "ventral_side": "L",
        "seam": (0.36, +5.5),
    },
    {
        "slug": "hummingbird_hawkmoth",
        "common": "Hummingbird Hawkmoth",
        "czech": "Dlouhozobka svízelová",
        "latin": "Macroglossum stellatarum",
        "archetype": "hawk",
        "wingspan_mm": 50.0,
        "diurnal": True,
        "institution": "ETHZ",
        "catalog": "ETHZ-ENT0060128",
        "license": "CC BY 4.0",
        "gbif_id": "5761662780",
        "dorsal_url": "https://nahima.ethz.ch/api/v1/eas/download/111756/ec5fc0d3d21bf955c3c99d1eb53e5fef51c5b1cba219e75c1b8b067f410051de/original.jpg",
        "ventral_url": None,
        "dorsal_side": "R",
        "ventral_side": "R",
        "seam": (0.28, +9.5),
    },
    {
        "slug": "garden_tiger",
        "common": "Garden Tiger Moth",
        "czech": "Přástevník medvědí",
        "latin": "Arctia caja",
        "archetype": "moth",
        "wingspan_mm": 69.0,
        "diurnal": False,
        "institution": "CSU",
        "catalog": "CSU_ENT1281894",
        "license": "CC0 1.0",
        "gbif_id": "5833183843",
        "dorsal_url": "https://ecdysis.org/media/CSU_CSUC/CSU_ENT1281/CSU_ENT1281894.jpg",
        "ventral_url": None,
        "dorsal_side": "L",
        "ventral_side": "L",
        "seam": (0.28, -7.5),
    },
]


def smoothstep(e0: float, e1: float, x: np.ndarray) -> np.ndarray:
    t = np.clip((x - e0) / (e1 - e0 + 1e-8), 0.0, 1.0)
    return t * t * (3.0 - 2.0 * t)


def fbm_noise(h: int, w: int, seed: int, freqs=(8, 20, 48, 110)) -> np.ndarray:
    rng = np.random.default_rng(seed)
    acc = np.zeros((h, w), dtype=np.float32)
    wsum = 0.0
    amp = 1.0
    for f in freqs:
        small = rng.uniform(-1.0, 1.0, (max(2, f), max(2, f))).astype(np.float32)
        im = Image.fromarray(((small * 0.5 + 0.5) * 255).astype(np.uint8)).resize((w, h), Image.BICUBIC)
        acc += ((np.asarray(im, dtype=np.float32) / 255.0) * 2.0 - 1.0) * amp
        wsum += amp
        amp *= 0.52
    return acc / max(wsum, 1e-6)


def ensure_specimen_image(sp: dict, view: str, spec_dir: Path) -> Image.Image:
    """Load cached curated specimen JPEG or fetch reproducibly from its CC0/CC-BY museum URL."""
    slug = sp["slug"]
    cached = spec_dir / f"{slug}_{view}.jpg"
    if cached.is_file():
        return Image.open(cached).convert("RGB")

    url = sp["dorsal_url"] if (view == "dorsal" or not sp["ventral_url"]) else sp["ventral_url"]
    req = urllib.request.Request(url, headers={"User-Agent": "MoonshineKCD2Mod/1.0"})
    raw = urllib.request.urlopen(req, timeout=30).read()
    im = Image.open(io.BytesIO(raw)).convert("RGB")
    if slug == "hummingbird_hawkmoth" and im.size == (4000, 6000):
        w, h = im.size
        im = im.crop((int(w * 0.25), int(h * 0.58), int(w * 0.75), int(h * 0.85)))
    elif slug == "garden_tiger":
        arr = np.asarray(im).copy()
        bg_med = np.median(arr[:40, :200].reshape(-1, 3), axis=0).astype(np.uint8)
        arr[-45:, :220] = bg_med
        arr[-55:, -220:] = bg_med
        im = Image.fromarray(arr)
    spec_dir.mkdir(parents=True, exist_ok=True)
    im.save(cached, quality=96)
    return im


def largest_cc(mask: np.ndarray) -> np.ndarray:
    H, W = mask.shape
    visited = np.zeros((H, W), dtype=np.uint8)
    best_coords = None
    best_len = 0
    ys, xs = np.where(mask)
    total_fg = len(xs)
    if total_fg == 0:
        return mask
    order = np.argsort((xs - xs.mean()) ** 2 + (ys - ys.mean()) ** 2)
    for idx in order[:400]:
        sy, sx = int(ys[idx]), int(xs[idx])
        if visited[sy, sx]:
            continue
        q = deque([(sy, sx)])
        visited[sy, sx] = 1
        comp_y = [sy]
        comp_x = [sx]
        while q:
            cy, cx = q.popleft()
            for ny, nx in ((cy - 1, cx), (cy + 1, cx), (cy, cx - 1), (cy, cx + 1)):
                if 0 <= ny < H and 0 <= nx < W and mask[ny, nx] and not visited[ny, nx]:
                    visited[ny, nx] = 1
                    q.append((ny, nx))
                    comp_y.append(ny)
                    comp_x.append(nx)
        if len(comp_y) > best_len:
            best_len = len(comp_y)
            best_coords = (np.array(comp_y), np.array(comp_x))
            if best_len > total_fg * 0.55:
                break
    out = np.zeros_like(mask)
    if best_coords is not None:
        out[best_coords[0], best_coords[1]] = True
    return out


def matte_specimen(slug: str, im: Image.Image) -> tuple[np.ndarray, np.ndarray]:
    """Clean background matting with color decontamination along anti-aliased fringe cilia."""
    arr = np.asarray(im.convert("RGB"), dtype=np.float32)
    H, W, _ = arr.shape
    if slug == "hummingbird_hawkmoth":
        small = np.asarray(im.convert("RGB").resize((16, 16), Image.BILINEAR), dtype=np.float32)
        ty = np.linspace(0.0, 1.0, 16)[:, None, None]
        bg_v = small[0:1, :] * (1.0 - ty) + small[-1:, :] * ty
        tx = np.linspace(0.0, 1.0, 16)[None, :, None]
        bg_h = small[:, 0:1] * (1.0 - tx) + small[:, -1:] * tx
        bg_grid = 0.5 * (bg_v + bg_h)
        bg = np.asarray(Image.fromarray(bg_grid.astype(np.uint8)).resize((W, H), Image.BICUBIC), dtype=np.float32)
        dist = np.linalg.norm(arr - bg, axis=2)
        lo, hi = 38.0, 62.0
    else:
        b = max(16, min(H, W) // 32)
        border = np.concatenate([
            arr[:b, :].reshape(-1, 3),
            arr[-b:, :].reshape(-1, 3),
            arr[:, :b].reshape(-1, 3),
            arr[:, -b:].reshape(-1, 3),
        ], axis=0)
        bg_c = np.median(border, axis=0)
        bg_mad = float(np.median(np.linalg.norm(border - bg_c, axis=1)))
        bg = bg_c[None, None, :]
        dist = np.linalg.norm(arr - bg, axis=2)
        lo = max(7.5, bg_mad * 3.6)
        hi = max(18.0, bg_mad * 7.2)

    alpha = np.clip((dist - lo) / (hi - lo), 0.0, 1.0)
    a_safe = np.maximum(alpha[:, :, None], 0.30)
    rgb_clean = np.clip((arr - (1.0 - alpha[:, :, None]) * bg) / a_safe, 0.0, 255.0)
    rgb_out = np.where(alpha[:, :, None] > 0.02, rgb_clean, arr)
    return rgb_out, alpha


def find_symmetry_cx(fg: np.ndarray) -> int:
    ds = 4
    small = fg[::ds, ::ds]
    _, sw = small.shape
    _, xs = np.where(small)
    mid_est = int(0.5 * (xs.min() + xs.max()))
    best_c, best_score = mid_est, -1
    for c in range(max(10, mid_est - sw // 8), min(sw - 10, mid_est + sw // 8)):
        span = min(c, sw - c)
        left_flip = small[:, c - span : c][:, ::-1]
        right_part = small[:, c : c + span]
        score = int(np.count_nonzero(left_flip & right_part))
        if score > best_score:
            best_score = score
            best_c = c
    return best_c * ds + ds // 2


def bilinear_sample(img: np.ndarray, sx: np.ndarray, sy: np.ndarray) -> np.ndarray:
    """Vectorized bilinear sampler for 2D/3D float32 arrays."""
    H, W = img.shape[:2]
    x = np.clip(sx, 0.0, W - 1.001)
    y = np.clip(sy, 0.0, H - 1.001)
    x0 = np.floor(x).astype(np.int32)
    y0 = np.floor(y).astype(np.int32)
    x1 = np.minimum(x0 + 1, W - 1)
    y1 = np.minimum(y0 + 1, H - 1)
    wx = (x - x0).astype(np.float32)
    wy = (y - y0).astype(np.float32)
    if img.ndim == 3:
        wx = wx[:, :, None]
        wy = wy[:, :, None]
    v00 = img[y0, x0]
    v10 = img[y0, x1]
    v01 = img[y1, x0]
    v11 = img[y1, x1]
    return (v00 * (1.0 - wx) + v10 * wx) * (1.0 - wy) + (v01 * (1.0 - wx) + v11 * wx) * wy


def dilate_rgb_into_transparent(rgba: np.ndarray, iters: int = 24) -> np.ndarray:
    """Fill all semi-transparent fringe (alpha < 96) and 100% of transparent (alpha == 0) pixels
    strictly from clean interior wing scales (alpha >= 220 eroded inward by 2 px), using iterative
    dilation + multi-scale pull-push so ALL mipmap levels (Mip 0..10) have zero studio-gray/white bleed."""
    out = rgba.copy()
    H, W, _ = out.shape
    rgb = out[:, :, :3].astype(np.float32)
    alpha = out[:, :, 3]

    # Seed strictly from clean interior wing texels (avoiding studio-contaminated alpha=20..90 fringes!)
    eroded = np.asarray(Image.fromarray(((alpha >= 220).astype(np.uint8) * 255)).filter(ImageFilter.MinFilter(5))) > 0
    if np.count_nonzero(eroded) < 32:
        eroded = alpha >= 160
    if np.count_nonzero(eroded) == 0:
        eroded = alpha > 32
    if np.count_nonzero(eroded) == 0:
        return out

    # Preserve pixels >= AlphaTest (alpha >= 96) from original RGBA, but seed outward propagation from `eroded`
    seed_mask = eroded.copy()
    fill_rgb = rgb.copy()
    for _ in range(iters):
        if seed_mask.all():
            break
        acc = np.zeros_like(fill_rgb)
        cnt = np.zeros(seed_mask.shape, dtype=np.float32)
        for dy, dx in ((-1, 0), (1, 0), (0, -1), (0, 1), (-1, -1), (-1, 1), (1, -1), (1, 1)):
            v_s = np.roll(np.roll(seed_mask, dy, axis=0), dx, axis=1)
            c_s = np.roll(np.roll(fill_rgb, dy, axis=0), dx, axis=1)
            acc += np.where(v_s[:, :, None], c_s, 0.0)
            cnt += v_s.astype(np.float32)
        fill = (~seed_mask) & (cnt > 0)
        fill_rgb = np.where(fill[:, :, None], acc / np.maximum(cnt[:, :, None], 1.0), fill_rgb)
        seed_mask = seed_mask | fill

    # Multi-scale pull-push fallback for all remaining distant alpha==0 corners across the strip
    if not seed_mask.all():
        w_f = seed_mask.astype(np.float32)[:, :, None]
        premul = fill_rgb * w_f
        pyr_c = [premul]
        pyr_w = [w_f]
        ch, cw = H, W
        while ch > 2 or cw > 2:
            ch = max(1, ch // 2)
            cw = max(1, cw // 2)
            # Box downsample premultiplied RGB and weight
            c_im = [np.asarray(Image.fromarray(pyr_c[-1][:, :, k]).resize((cw, ch), Image.BOX), dtype=np.float32) for k in range(3)]
            w_im = np.asarray(Image.fromarray(pyr_w[-1][:, :, 0]).resize((cw, ch), Image.BOX), dtype=np.float32)[:, :, None]
            pyr_c.append(np.dstack(c_im))
            pyr_w.append(w_im)
        mean_core = rgb[eroded].mean(axis=0)
        top = np.where(pyr_w[-1] > 1e-5, pyr_c[-1] / np.maximum(pyr_w[-1], 1e-5), mean_core[None, None, :])
        cur = top
        for lvl in range(len(pyr_c) - 2, -1, -1):
            th, tw, _ = pyr_c[lvl].shape
            up = np.dstack([np.asarray(Image.fromarray(cur[:, :, k]).resize((tw, th), Image.BILINEAR), dtype=np.float32) for k in range(3)])
            cur = np.where(pyr_w[lvl] > 1e-4, pyr_c[lvl] / np.maximum(pyr_w[lvl], 1e-4), up)
        fill_rgb = np.where(seed_mask[:, :, None], fill_rgb, cur)

    keep_orig = alpha >= 96
    final_rgb = np.where(keep_orig[:, :, None], rgb, fill_rgb)
    out[:, :, :3] = np.clip(final_rgb + 0.5, 0.0, 255.0).astype(np.uint8)
    return out


def restore_living_pigment(strip: np.ndarray, slug: str, view: str) -> np.ndarray:
    """Counteract dried museum-specimen pigment fade and studio ring-flash black-point haze while
    preserving 100% of photographic veins, scales, spots, and bark marbling."""
    out = strip.copy()
    rgb = out[:, :, :3].astype(np.float32) / 255.0

    # Per-species calibration (black_toe deepens washed-out melanin blacks; gamma shapes midtones;
    # sat restores living Lepidoptera pigment chroma; tint corrects museum yellowing/bleaching)
    cfg_map = {
        ("peacock", "dorsal"):              dict(toe=0.10, gamma=1.10, sat=1.38, tint=(1.04, 0.72, 0.62)),
        ("peacock", "ventral"):             dict(toe=0.06, gamma=1.12, sat=1.18, tint=(0.98, 0.94, 0.90)),
        ("red_admiral", "dorsal"):          dict(toe=0.14, gamma=1.12, sat=1.36, tint=(1.03, 0.90, 0.82)),
        ("red_admiral", "ventral"):         dict(toe=0.08, gamma=1.08, sat=1.22, tint=(0.98, 0.95, 0.90)),
        ("small_tortoiseshell", "dorsal"):  dict(toe=0.11, gamma=1.08, sat=1.34, tint=(1.03, 0.88, 0.76)),
        ("small_tortoiseshell", "ventral"): dict(toe=0.07, gamma=1.08, sat=1.20, tint=(0.98, 0.94, 0.88)),
        ("swallowtail", "dorsal"):          dict(toe=0.11, gamma=1.06, sat=1.38, tint=(1.02, 0.94, 0.64)),
        ("swallowtail", "ventral"):         dict(toe=0.08, gamma=1.06, sat=1.32, tint=(1.01, 0.94, 0.68)),
        ("brimstone", "dorsal"):            dict(toe=0.03, gamma=1.04, sat=1.42, tint=(1.01, 0.99, 0.44)),
        ("brimstone", "ventral"):           dict(toe=0.03, gamma=1.04, sat=1.34, tint=(0.92, 1.01, 0.56)),
        ("common_blue", "dorsal"):          dict(toe=0.05, gamma=1.08, sat=1.52, tint=(0.70, 0.90, 1.18)),
        ("common_blue", "ventral"):         dict(toe=0.04, gamma=1.06, sat=1.24, tint=(0.96, 0.95, 0.92)),
        ("large_white", "dorsal"):          dict(toe=0.08, gamma=1.06, sat=1.18, tint=(0.95, 0.94, 0.85)),
        ("large_white", "ventral"):         dict(toe=0.05, gamma=1.06, sat=1.28, tint=(0.95, 0.95, 0.72)),
        ("six_spot_burnet", "dorsal"):      dict(toe=0.10, gamma=1.08, sat=1.32, tint=(1.02, 0.96, 0.96)),
        ("six_spot_burnet", "ventral"):     dict(toe=0.08, gamma=1.06, sat=1.24, tint=(1.00, 0.96, 0.96)),
        ("hummingbird_hawkmoth", "dorsal"): dict(toe=0.07, gamma=1.05, sat=1.26, tint=(1.00, 0.96, 0.90)),
        ("hummingbird_hawkmoth", "ventral"):dict(toe=0.06, gamma=1.05, sat=1.24, tint=(1.00, 0.96, 0.88)),
        ("garden_tiger", "dorsal"):         dict(toe=0.06, gamma=1.02, sat=1.22, tint=(1.00, 0.98, 0.94)),
        ("garden_tiger", "ventral"):        dict(toe=0.05, gamma=1.02, sat=1.20, tint=(1.00, 0.98, 0.94)),
    }
    cfg = cfg_map.get((slug, view))
    if cfg is None:
        return out

    toe = cfg["toe"]
    rgb = np.clip((rgb - toe) / max(1e-4, 1.0 - toe), 0.0, 1.0)
    rgb = rgb ** cfg["gamma"]
    tint = np.array(cfg["tint"], dtype=np.float32)[None, None, :]
    rgb = np.clip(rgb * tint, 0.0, 1.0)
    lum = (0.299 * rgb[:, :, 0] + 0.587 * rgb[:, :, 1] + 0.114 * rgb[:, :, 2])[:, :, None]
    rgb = np.clip(lum + (rgb - lum) * cfg["sat"], 0.0, 1.0)
    out[:, :, :3] = np.clip(rgb * 255.0 + 0.5, 0.0, 255.0).astype(np.uint8)
    return dilate_rgb_into_transparent(out, iters=24)


def extract_specimen_wings(sp: dict, view: str, spec_dir: Path) -> tuple[np.ndarray, np.ndarray, np.ndarray]:
    """Extract orthographic (forewing_rgba, hindwing_rgba, body_fur_patch) from curated museum specimen."""
    slug = sp["slug"]
    im = ensure_specimen_image(sp, view, spec_dir)
    side = sp["dorsal_side"] if view == "dorsal" else sp["ventral_side"]
    if side == "L":
        im = ImageOps.mirror(im)

    rgb, alpha = matte_specimen(slug, im)
    H, W, _ = rgb.shape
    fg_raw = largest_cc(alpha > 0.35)
    yy, xx = np.mgrid[0:H, 0:W]

    # Special exact anatomical calibration for ETHZ-ENT0060128 (Macroglossum stellatarum):
    # Its wings were pinned slightly asymmetrically (shifting naive bbox midpoint by 34 px) and its
    # compact triangular orange hindwings attach flush against a stout Sphingid torpedo body.
    if slug == "hummingbird_hawkmoth":
        x_anchor = 1036.0  # Anchors hx_fw=1054 at x_mm=0.78 mm & hx_hw=1094 at x_mm=2.50 mm inside the 2.85 mm 3D torpedo body!
        hx_fw = 1054
        hx_hw = 1094
        hy = 625           # Exact FW/HW root junction on thorax (maps to y_mm = -1.80 mm on bfly_hawk.skin)
        # Exclude central body, anterior front leg/antenna (strictly xx < 1096!), and posterior hind leg cleanly:
        not_body = xx >= np.where(yy < 625, hx_fw, hx_hw)
        not_front_leg = ~((xx < 1096) & (yy < 492))
        not_hind_leg = ~((xx < 1196) & (yy > 732.0 + (xx - 1095.0) * 0.48))
        wing_cc = largest_cc(fg_raw & not_body & not_front_leg & not_hind_leg & (yy <= 790))
        _, wx = np.where(wing_cc)
        mm_per_px = TARGET_HALF_SPAN_MM / float(max(1, int(wx.max()) - x_anchor))

        wing_halo = np.asarray(Image.fromarray((wing_cc.astype(np.uint8) * 255)).filter(ImageFilter.MaxFilter(5))) > 0
        wing_alpha = np.where(wing_halo & not_body & not_front_leg & not_hind_leg, alpha, 0.0).astype(np.float32)
        rgb_u8 = np.clip(rgb + 0.5, 0, 255).astype(np.uint8)
        src_rgba_clean = dilate_rgb_into_transparent(
            np.dstack([rgb_u8, np.clip(wing_alpha * 255.0, 0, 255).astype(np.uint8)]),
            iters=10,
        )
        src_rgb_f = src_rgba_clean[:, :, :3].astype(np.float32)

        W_S = round(0.48 * (SIZE - 1)) - round(0.02 * (SIZE - 1)) + 1
        H_FW = round(0.24 * (SIZE - 1)) - round(0.02 * (SIZE - 1)) + 1
        H_HW = round(0.48 * (SIZE - 1)) - round(0.26 * (SIZE - 1)) + 1
        Y_HAWK_JUNC_MM = -1.80

        def build_hawk_strip(is_fore: bool) -> np.ndarray:
            h_s = H_FW if is_fore else H_HW
            x0_mm, x1_mm = (FW_X0_MM, FW_X1_MM) if is_fore else (HW_X0_MM, HW_X1_MM)
            y0_mm, y1_mm = (FW_Y0_MM, FW_Y1_MM) if is_fore else (HW_Y0_MM, HW_Y1_MM)
            tx = np.linspace(0.0, 1.0, W_S, dtype=np.float32)[None, :]
            ty = np.linspace(1.0, 0.0, h_s, dtype=np.float32)[:, None]
            x_mm = x0_mm + (x1_mm - x0_mm) * tx
            y_mm = y0_mm + (y1_mm - y0_mm) * ty

            sx = x_anchor + x_mm / mm_per_px
            sy = hy - (y_mm - Y_HAWK_JUNC_MM) / mm_per_px
            sy_seam = np.maximum(513.0, 625.0 - np.maximum(0.0, sx - 1075.0) * (110.0 / 310.0))

            if is_fore:
                sx_rgb = np.maximum(sx, hx_fw + 8.0)
                samp_rgb = bilinear_sample(src_rgb_f, sx_rgb, sy)
                samp_a_ext = bilinear_sample(wing_alpha, sx, sy)
                in_thorax_bridge = (sx <= hx_fw + 4.0) & (sy >= 502.0) & (sy <= 625.0)
                samp_a = np.where(in_thorax_bridge, 1.0, samp_a_ext)
                seam_mask = 1.0 - smoothstep(-1.2, +1.2, sy - sy_seam)
                final_a = samp_a * seam_mask
            else:
                t_seam = np.clip((sx - 1075.0) / (1385.0 - 1075.0), 0.0, 1.2)
                tuck_mm = 0.35 if view == "ventral" else 1.8
                tuck_px = (tuck_mm / mm_per_px) * (1.0 - smoothstep(0.55, 0.85, t_seam))
                sx_rgb = np.maximum(sx, hx_hw + 14.0)
                # Mirror smoothly across sy_seam + 4 instead of clamping a single row so there are zero vertical stripes!
                sy_rgb = np.where(sy < sy_seam + 4.0, (sy_seam + 4.0) + ((sy_seam + 4.0) - sy) * 0.65, sy)
                samp_rgb = bilinear_sample(src_rgb_f, sx_rgb, sy_rgb)
                samp_a_ext = bilinear_sample(wing_alpha, np.maximum(sx, hx_hw + 6.0), np.maximum(sy, sy_seam + 3.0))
                samp_a_true = bilinear_sample(wing_alpha, sx, sy)
                in_abdomen_bridge = (sx <= hx_hw + 6.0) & (sy >= 612.0) & (sy <= 734.0)
                in_costal_tuck = (sx > hx_hw) & (sy >= sy_seam - tuck_px) & (sy <= sy_seam + 3.0) & (t_seam < 0.86)
                samp_a = np.where(in_abdomen_bridge, 1.0, np.where(in_costal_tuck, samp_a_ext, samp_a_true))
                seam_mask = smoothstep(-1.2, +1.2, sy - (sy_seam - tuck_px))
                final_a = samp_a * seam_mask

            if view == "ventral":
                warm = np.array([176.0, 114.0, 56.0], dtype=np.float32)[None, None, :]
                w_in = (1.0 - smoothstep(8.0, 20.0, x_mm)) * (0.52 if is_fore else 0.25)
                samp_rgb = samp_rgb * (1.0 - w_in[:, :, None]) + warm * w_in[:, :, None]

            out = np.zeros((h_s, W_S, 4), dtype=np.uint8)
            out[:, :, :3] = np.clip(samp_rgb + 0.5, 0.0, 255.0).astype(np.uint8)
            out[:, :, 3] = np.clip(final_a * 255.0 + 0.5, 0.0, 255.0).astype(np.uint8)
            return dilate_rgb_into_transparent(out, iters=16)

        fur_crop = rgb[415:1160, 912:1008].copy()
        # Inpaint central metallic pinhead around (960, 590) -> local y in [155..205], x in [30..66]
        med_thorax = np.median(fur_crop[60:140, :].reshape(-1, 3), axis=0)
        fur_crop[150:208, 26:70] = med_thorax
        return build_hawk_strip(True), build_hawk_strip(False), np.clip(fur_crop, 0, 255).astype(np.uint8)

    cx = find_symmetry_cx(fg_raw)
    _, xs_all = np.where(fg_raw)
    span_px = max(1, int(xs_all.max() - xs_all.min()))

    if slug == "hummingbird_hawkmoth":
        body_hw = int(0.098 * span_px)
    elif slug == "garden_tiger":
        body_hw = int(0.062 * span_px)
    elif slug == "six_spot_burnet":
        body_hw = int(0.042 * span_px)
    else:
        body_hw = int(0.029 * span_px)

    probe_x = min(W - 1, cx + int(body_hw * 1.6))
    wing_root_col = np.where(fg_raw[:, max(cx + body_hw, probe_x - 6) : min(W, probe_x + 6)])[0]
    hy_top = int(wing_root_col.min())

    # Exclude central body + anterior V-cone (eliminating pinned 2D antennae) + broad posterior abdomen tufts on hawkmoth
    yy, xx = np.mgrid[0:H, 0:W]
    ant_slope = 0.65 if slug in ("large_white", "six_spot_burnet", "hummingbird_hawkmoth", "garden_tiger") else 0.48
    v_wedge_hw = body_hw + ant_slope * np.maximum(0, hy_top - yy)
    if slug == "hummingbird_hawkmoth":
        # Exclude hind legs & lateral abdominal hair-tufts below the orange hindwing
        orange_mask = (rgb[:, :, 0] - 1.32 * rgb[:, :, 2]) > 68.0
        oy_all = np.where(orange_mask & (xx > cx + body_hw))[0]
        ab_taper = body_hw + 0.42 * np.maximum(0, yy - (hy_top + int(0.18 * span_px)))
        v_wedge_hw = np.maximum(v_wedge_hw, ab_taper)
        if len(oy_all):
            hw_y_max = int(oy_all.max()) + 18
            wing_cand = fg_raw & (xx >= cx + v_wedge_hw) & (yy <= hw_y_max)
        else:
            wing_cand = fg_raw & (xx >= cx + v_wedge_hw)
    else:
        wing_cand = fg_raw & (xx >= cx + v_wedge_hw)

    wing_cc = largest_cc(wing_cand)
    _, wx = np.where(wing_cc)
    hx = cx + body_hw
    if slug == "hummingbird_hawkmoth":
        x_root_mm = 1.25
        mm_per_px = (TARGET_HALF_SPAN_MM - x_root_mm) / float(max(1, int(wx.max()) - hx))
    else:
        x_root_mm = hx - cx  # unused directly; standard cx=0mm mapping
        wing_w = max(1, int(wx.max()) - cx)
        mm_per_px = TARGET_HALF_SPAN_MM / float(wing_w)
    wing_w = max(1, int(wx.max()) - cx)
    root_pts = np.where(wing_cc[:, hx : hx + max(8, int(0.045 * wing_w))])[0]
    r_top, r_bot = int(root_pts.min()), int(root_pts.max())
    h_frac, seam_deg_nom = sp["seam"]
    hy = int(r_top + h_frac * (r_bot - r_top))

    # Lock onto exact local inter-wing notch radius & angle (on hawkmoth, keep exact color-boundary angle)
    jitter = 0.2 if slug == "hummingbird_hawkmoth" else 2.5
    seam_y0_override = None
    if slug == "hummingbird_hawkmoth":
        # Fit exact biological boundary along the anterior edge of the orange hindwing without shifting hy!
        orange = (rgb[:, :, 0] - 1.32 * rgb[:, :, 2]) > 72.0
        oy, ox = np.where(orange & (xx > hx + 8))
        xs_u = np.unique(ox)
        top_y = np.array([oy[ox == x].min() for x in xs_u], dtype=np.float32)
        slope, intercept = np.polyfit(xs_u.astype(np.float32), top_y, 1)
        seam_y0_override = float(intercept + slope * hx)
        seam_deg = float(-np.degrees(np.arctan(slope)))
        notch_r = float(xs_u.max() - hx) / max(math.cos(math.radians(seam_deg)), 0.3)
    else:
        angles = np.linspace(seam_deg_nom - jitter, seam_deg_nom + jitter, 21)
        radii = []
        for deg in angles:
            rad = np.radians(deg)
            rs = np.linspace(0.28 * wing_w, 1.12 * wing_w, 220)
            rx = np.clip((hx + rs * np.cos(rad)).astype(np.int32), 0, W - 1)
            ry = np.clip((hy - rs * np.sin(rad)).astype(np.int32), 0, H - 1)
            ins = wing_cc[ry, rx]
            radii.append(float(rs[np.where(ins)[0].max()]) if ins.any() else 0.0)
        best_i = int(np.argmin(radii))
        seam_deg = float(angles[best_i])
        notch_r = max(float(radii[best_i]), 0.35 * wing_w)
    seam_rad = math.radians(seam_deg)
    tan_seam = math.tan(seam_rad)
    cos_seam = max(math.cos(seam_rad), 0.25)

    # Clean wing alpha field (zero outside wing_cc, smooth anti-aliased specimen alpha on margin)
    # Dilate wing_cc by 2 px so the anti-aliased fringe hairs along the outer edge of wing_cc are preserved!
    wing_halo = np.asarray(Image.fromarray((wing_cc.astype(np.uint8) * 255)).filter(ImageFilter.MaxFilter(5))) > 0
    wing_alpha = np.where(wing_halo & (xx >= hx - 2), alpha, 0.0).astype(np.float32)

    # Pre-dilate RGB slightly into background around the specimen so bilinear sampling at edges is 100% pure
    rgb_u8 = np.clip(rgb + 0.5, 0, 255).astype(np.uint8)
    src_rgba_clean = dilate_rgb_into_transparent(
        np.dstack([rgb_u8, np.clip(wing_alpha * 255.0, 0, 255).astype(np.uint8)]),
        iters=8,
    )
    src_rgb_f = src_rgba_clean[:, :, :3].astype(np.float32)

    # Strip dimensions in 2048x2048: u in [0.02..0.48] => 943 px; v in [0.76..0.98] / [0.52..0.74] => 451 px
    W_S = round(0.48 * (SIZE - 1)) - round(0.02 * (SIZE - 1)) + 1  # 943
    H_FW = round(0.24 * (SIZE - 1)) - round(0.02 * (SIZE - 1)) + 1  # 451
    H_HW = round(0.48 * (SIZE - 1)) - round(0.26 * (SIZE - 1)) + 1  # 451

    def build_strip(is_fore: bool) -> np.ndarray:
        h_s = H_FW if is_fore else H_HW
        x0_mm, x1_mm = (FW_X0_MM, FW_X1_MM) if is_fore else (HW_X0_MM, HW_X1_MM)
        y0_mm, y1_mm = (FW_Y0_MM, FW_Y1_MM) if is_fore else (HW_Y0_MM, HW_Y1_MM)

        tx = np.linspace(0.0, 1.0, W_S, dtype=np.float32)[None, :]
        # Top row (py=0) is v_max -> y1_mm; Bottom row (py=h_s-1) is v_min -> y0_mm!
        ty = np.linspace(1.0, 0.0, h_s, dtype=np.float32)[:, None]

        x_mm = x0_mm + (x1_mm - x0_mm) * tx
        y_mm = y0_mm + (y1_mm - y0_mm) * ty

        if slug == "hummingbird_hawkmoth":
            sx = hx + (x_mm - 1.25) / mm_per_px
        else:
            sx = cx + x_mm / mm_per_px
        sy = hy - (y_mm - Y_HINGE_MM) / mm_per_px
        seam_y_root = seam_y0_override if seam_y0_override is not None else float(hy)
        sy_seam = seam_y_root - (sx - hx) * tan_seam

        sx_rgb = np.maximum(sx, hx + 4.0)
        sx_a = np.where(sx < hx + 3.0, hx + 4.0, sx)
        tuck_in = smoothstep(0.45, 1.15, x_mm)

        if is_fore:
            samp_rgb = bilinear_sample(src_rgb_f, sx_rgb, sy)
            samp_a = bilinear_sample(wing_alpha, sx_a, sy) * tuck_in
            seam_mask = 1.0 - smoothstep(-1.2, +1.2, sy - sy_seam)
            final_a = samp_a * seam_mask
        else:
            r_along = np.maximum(0.0, (sx - hx) / cos_seam)
            t_seam = r_along / max(notch_r, 1.0)
            tuck_px = (2.1 / mm_per_px) * (1.0 - smoothstep(0.55, 0.82, t_seam))
            # Smoothly mirror across sy_seam + 3.0 in the narrow costal tuck so there are zero row-clamp stripes!
            sy_rgb = np.where(sy < sy_seam + 3.0, (sy_seam + 3.0) + ((sy_seam + 3.0) - sy) * 0.65, sy)
            samp_rgb = bilinear_sample(src_rgb_f, sx_rgb, sy_rgb)
            samp_a_raw = bilinear_sample(wing_alpha, sx_a, np.maximum(sy, sy_seam + 2.0))
            samp_a_true = bilinear_sample(wing_alpha, sx_a, sy)
            in_tuck = (sy >= sy_seam - tuck_px) & (sy <= sy_seam + 2.0) & (t_seam < 0.84)
            samp_a = np.where(in_tuck, samp_a_raw, samp_a_true) * tuck_in
            seam_mask = smoothstep(-1.2, +1.2, sy - (sy_seam - tuck_px))
            final_a = samp_a * seam_mask

        # Natural ventral coloration for the 2 single-shot moths whose ventral photo is derived from dorsal
        if view == "ventral" and sp["ventral_url"] is None:
            if slug == "hummingbird_hawkmoth":
                # Biological M. stellatarum underside: warm rust-ochre inner flush on forewing & soft buff-orange hindwing
                warm = np.array([176.0, 114.0, 56.0], dtype=np.float32)[None, None, :]
                w_in = (1.0 - smoothstep(8.0, 20.0, x_mm)) * (0.52 if is_fore else 0.25)
                samp_rgb = samp_rgb * (1.0 - w_in[:, :, None]) + warm * w_in[:, :, None]
            elif slug == "garden_tiger":
                # Biological A. caja underside: slightly softer, warmer cream/pale-yellow reflection of dorsal pattern
                mean_c = np.array([155.0, 132.0, 92.0], dtype=np.float32)[None, None, :]
                samp_rgb = mean_c + (samp_rgb - mean_c) * 0.86

        out = np.zeros((h_s, W_S, 4), dtype=np.uint8)
        out[:, :, :3] = np.clip(samp_rgb + 0.5, 0.0, 255.0).astype(np.uint8)
        out[:, :, 3] = np.clip(final_a * 255.0 + 0.5, 0.0, 255.0).astype(np.uint8)
        return dilate_rgb_into_transparent(out, iters=16)

    # Also extract real dorsal thorax/abdomen fur patch (inpainting any bright central pinhead!)
    by_pts = np.where(fg_raw[:, max(0, cx - body_hw // 3) : min(W, cx + body_hw // 3 + 1)])[0]
    b_top = (int(by_pts.min()) + max(18, int(0.06 * span_px))) if len(by_pts) else r_top
    b_bot = (int(by_pts.max()) - max(14, int(0.05 * span_px))) if len(by_pts) else r_bot
    bx0 = max(0, cx - max(4, int(body_hw * 0.65)))
    bx1 = min(W, cx + max(5, int(body_hw * 0.65)))
    fur_crop = rgb[b_top:max(b_top + 8, b_bot), bx0:bx1].copy()
    # Replace metallic pin-head highlights (bright/neutral spots near thorax center) with median fur color
    fh, fw, _ = fur_crop.shape
    fur_med = np.median(fur_crop.reshape(-1, 3), axis=0)
    pin_zone = np.zeros((fh, fw), dtype=bool)
    pin_zone[int(fh * 0.12):int(fh * 0.58), int(fw * 0.20):int(fw * 0.80)] = True
    lum = fur_crop.mean(axis=2)
    med_lum = float(fur_med.mean())
    is_pin = pin_zone & (np.abs(lum - med_lum) > 48.0)
    if is_pin.any():
        fur_crop[is_pin] = fur_med

    return build_strip(True), build_strip(False), np.clip(fur_crop, 0, 255).astype(np.uint8)


def build_body_and_legs_tiles(slug: str, fur_patch: np.ndarray) -> tuple[np.ndarray, np.ndarray]:
    """Build 943x943 Q(0,0) Body tile (using real specimen fur + anatomical eye/antenna UV regions)
    and 943x943 Q(1,0) Legs/Extras tile."""
    T = round(0.48 * (SIZE - 1)) - round(0.02 * (SIZE - 1)) + 1  # 943
    xs = np.linspace(0.0, 1.0, T, dtype=np.float32)[None, :]
    ys = np.linspace(1.0, 0.0, T, dtype=np.float32)[:, None]
    u = np.broadcast_to(xs, (T, T))
    v = np.broadcast_to(ys, (T, T))

    # Resize real specimen fur patch across the body column and tile horizontally with mirror symmetry
    fur_half = np.asarray(Image.fromarray(fur_patch).resize((T // 2 + 1, T), Image.BICUBIC), dtype=np.float32) / 255.0
    fur_sym = np.concatenate([fur_half[:, :T // 2], fur_half[:, ::-1][:, :T - T // 2]], axis=1)
    micro = fbm_noise(T, T, 777 + sum(ord(c) for c in slug), (16, 44, 110))

    palettes = {
        "peacock":             dict(eye=(26, 20, 18), ant=(40, 32, 28), ant_tip=(218, 198, 152), leg=(46, 36, 30)),
        "red_admiral":         dict(eye=(24, 18, 16), ant=(30, 26, 24), ant_tip=(226, 208, 162), leg=(44, 36, 32)),
        "small_tortoiseshell": dict(eye=(26, 20, 18), ant=(38, 30, 24), ant_tip=(222, 196, 138), leg=(52, 40, 30)),
        "swallowtail":         dict(eye=(24, 22, 20), ant=(28, 26, 24), ant_tip=(32, 30, 28),   leg=(38, 36, 30)),
        "brimstone":           dict(eye=(68, 76, 42), ant=(168, 92, 68), ant_tip=(186, 102, 72), leg=(162, 168, 116)),
        "common_blue":         dict(eye=(28, 32, 38), ant=(42, 44, 48), ant_tip=(225, 222, 212), leg=(158, 156, 150)),
        "large_white":         dict(eye=(34, 38, 34), ant=(40, 40, 38), ant_tip=(232, 228, 204), leg=(128, 126, 118)),
        "six_spot_burnet":     dict(eye=(16, 18, 22), ant=(18, 24, 30), ant_tip=(18, 24, 30),    leg=(24, 30, 34)),
        "hummingbird_hawkmoth":dict(eye=(28, 26, 24), ant=(58, 52, 44), ant_tip=(58, 52, 44),    leg=(88, 78, 64)),
        "garden_tiger":        dict(eye=(20, 16, 16), ant=(228, 220, 198), ant_tip=(228, 220, 198), leg=(58, 32, 22)),
    }[slug]

    rgb = np.clip(fur_sym + micro[:, :, None] * 0.035, 0.0, 1.0)

    # Compound eyes (u < 0.32, v > 0.78)
    eye_m = ((u < 0.32) & (v > 0.78)).astype(np.float32)
    rgb = rgb * (1.0 - eye_m[:, :, None]) + (np.array(palettes["eye"]) / 255.0)[None, None, :] * eye_m[:, :, None]

    # Antennae strip (u > 0.82)
    ant_m = (u > 0.82).astype(np.float32)
    tip_m = np.maximum(smoothstep(0.84, 0.93, v), smoothstep(0.16, 0.07, v))
    ant_rgb = (
        (np.array(palettes["ant"]) / 255.0)[None, None, :] * (1.0 - tip_m[:, :, None])
        + (np.array(palettes["ant_tip"]) / 255.0)[None, None, :] * tip_m[:, :, None]
    )
    if slug == "common_blue":
        rings = 0.5 + 0.5 * np.sin(v * 180.0)
        ant_rgb = ant_rgb * (0.35 + 0.65 * rings[:, :, None])
    rgb = rgb * (1.0 - ant_m[:, :, None]) + ant_rgb * ant_m[:, :, None]

    body = np.zeros((T, T, 4), dtype=np.uint8)
    body[:, :, :3] = np.clip(rgb * 255.0 + 0.5, 0.0, 255.0).astype(np.uint8)
    body[:, :, 3] = 255

    legs = np.zeros((T, T, 4), dtype=np.uint8)
    leg_c = (np.array(palettes["leg"], dtype=np.float32) / 255.0)[None, None, :] + micro[:, :, None] * 0.04
    legs[:, :, :3] = np.clip(leg_c * 255.0 + 0.5, 0.0, 255.0).astype(np.uint8)
    legs[:, :, 3] = 255

    if slug in ("six_spot_burnet", "garden_tiger"):
        in_feather = (u >= 0.80) & (u <= 0.98) & (v >= 0.78) & (v <= 0.98)
        if slug == "six_spot_burnet":
            # Zygaena filipendulae has sleek fusiform (spindle-clubbed) black antennae rather than wide combs
            vt = np.clip((v - 0.78) / 0.20, 0.0, 1.0)
            half_w = 0.012 + 0.022 * np.sin(np.pi * (vt ** 0.75))
            f_alpha = np.where(np.abs(u - 0.89) <= half_w, 255, 0).astype(np.uint8)
        else:
            spine = np.abs(u - 0.89) < 0.016
            teeth = (np.sin(v * 340.0) > -0.15) & (np.abs(u - 0.89) < 0.068)
            f_alpha = np.where(spine | teeth, 255, 0).astype(np.uint8)
        fc = np.array(palettes["ant"], dtype=np.uint8)
        for ch in range(3):
            legs[:, :, ch] = np.where(in_feather, fc[ch], legs[:, :, ch])
        legs[:, :, 3] = np.where(in_feather, f_alpha, legs[:, :, 3])
        legs = dilate_rgb_into_transparent(legs, iters=8)

    if slug == "hummingbird_hawkmoth":
        in_fan = (u >= 0.60) & (u <= 0.80) & (v >= 0.80) & (v <= 0.98)
        uc = (u - 0.70) / 0.09
        vc = (v - 0.80) / 0.16
        fan_mask = (np.abs(uc) <= 0.55 + 0.45 * vc) & (vc <= 0.95 + 0.04 * np.sin(uc * 36.0))
        white_edge = (np.abs(uc) > 0.58) & (vc < 0.55)
        legs[:, :, 0] = np.where(in_fan, np.where(white_edge, 235, 28), legs[:, :, 0])
        legs[:, :, 1] = np.where(in_fan, np.where(white_edge, 232, 25), legs[:, :, 1])
        legs[:, :, 2] = np.where(in_fan, np.where(white_edge, 222, 24), legs[:, :, 2])
        legs[:, :, 3] = np.where(in_fan, np.where(fan_mask, 255, 0), legs[:, :, 3])
        legs = dilate_rgb_into_transparent(legs, iters=8)

    return body, legs


def paste_with_gutter_bleed(atlas: np.ndarray, patch: np.ndarray, px0: int, py0: int, bleed_x: int, bleed_y_top: int, bleed_y_bot: int) -> None:
    """Paste patch at (px0, py0) and replicate edge rows/columns into surrounding mipmap gutters."""
    h, w = patch.shape[:2]
    atlas[py0:py0 + h, px0:px0 + w] = patch
    if bleed_y_top > 0:
        atlas[py0 - bleed_y_top:py0, px0:px0 + w] = patch[0:1, :]
    if bleed_y_bot > 0:
        atlas[py0 + h:py0 + h + bleed_y_bot, px0:px0 + w] = patch[-1:, :]
    y_lo = py0 - bleed_y_top
    y_hi = py0 + h + bleed_y_bot
    if bleed_x > 0:
        atlas[y_lo:y_hi, px0 - bleed_x:px0] = atlas[y_lo:y_hi, px0:px0 + 1]
        atlas[y_lo:y_hi, px0 + w:px0 + w + bleed_x] = atlas[y_lo:y_hi, px0 + w - 1:px0 + w]


def gauss1d_axis(arr: np.ndarray, sigma: float, axis: int) -> np.ndarray:
    """Pure float32 separable 1D Gaussian filter (zero uint8 quantization banding)."""
    if sigma <= 0.05:
        return arr.astype(np.float32, copy=True)
    r = max(1, int(np.ceil(3.0 * sigma)))
    x = np.arange(-r, r + 1, dtype=np.float32)
    k = np.exp(-0.5 * (x / sigma) ** 2)
    k /= k.sum()
    pad_w = [(0, 0)] * arr.ndim
    pad_w[axis] = (r, r)
    padded = np.pad(arr.astype(np.float32, copy=False), pad_w, mode="edge")
    out = np.zeros_like(arr, dtype=np.float32)
    for i, w in enumerate(k):
        sl = [slice(None)] * arr.ndim
        sl[axis] = slice(i, i + arr.shape[axis])
        out += w * padded[tuple(sl)]
    return out


def gauss2d(arr: np.ndarray, sigma_y: float, sigma_x: float | None = None) -> np.ndarray:
    if sigma_x is None:
        sigma_x = sigma_y
    return gauss1d_axis(gauss1d_axis(arr, sigma_y, 0), sigma_x, 1)


def extract_tubular_veins(
    lum: np.ndarray,
    alpha: np.ndarray,
    slug: str,
    is_fore: bool,
    rad: np.ndarray,
    ang: np.ndarray,
    rad_dx: np.ndarray,
    rad_dy: np.ndarray,
) -> np.ndarray:
    """Multi-scale Hessian + symmetric-flank tubular vein extractor with polar radial continuation.
    Mathematically zero on pigment step edges (tiger stripes, spots, borders) while extracting
    both bold dark veins and subtle warm/pale veins inside velvet-black or yellow wing blades.
    """
    H, W = lum.shape
    yy, xx = np.mgrid[0:H, 0:W].astype(np.float32)
    lum_clean = gauss2d(lum, 0.75)
    l_broad = gauss2d(lum_clean, 14.0)
    t_bright = np.clip((l_broad - 0.14) / 0.14, 0.0, 1.0)

    interior = gauss2d((alpha > 0.55).astype(np.float32), 3.2)
    interior = np.clip((interior - 0.74) / 0.24, 0.0, 1.0)
    if not is_fore:
        # Gently taper costal under-forewing overlap rim (top 16 px) so seam tuck stays smooth
        interior *= smoothstep(2.0, 18.0, yy)

    vein_acc = np.zeros((H, W), dtype=np.float32)
    for sigma, weight in ((1.35, 0.45), (2.40, 0.90), (3.80, 0.75)):
        ls = gauss2d(lum_clean, sigma)
        ly, lx = np.gradient(ls)
        lyy, lyx = np.gradient(ly)
        lxy, lxx = np.gradient(lx)
        lxy = 0.5 * (lxy + lyx)

        tr = lxx + lyy
        disc = np.sqrt((lxx - lyy) ** 2 + 4.0 * lxy * lxy + 1e-12)
        lam_p = 0.5 * (tr + disc)
        lam_m = 0.5 * (tr - disc)

        vx_p = lxx - lyy + disc
        vy_p = 2.0 * lxy
        vn_p = np.hypot(vx_p, vy_p) + 1e-8
        nx_p, ny_p = vx_p / vn_p, vy_p / vn_p
        lin_dark = np.clip(1.0 - 1.65 * np.abs(lam_m) / (np.maximum(lam_p, 0.0) + 1e-6), 0.0, 1.0) ** 1.7

        d = 2.30 * sigma
        lp1 = bilinear_sample(ls, xx + d * nx_p, yy + d * ny_p)
        lp2 = bilinear_sample(ls, xx - d * nx_p, yy - d * ny_p)
        prom_dark = np.maximum(0.0, np.minimum(lp1, lp2) - ls) * lin_dark

        vx_m = lxx - lyy - disc
        vy_m = 2.0 * lxy
        vn_m = np.hypot(vx_m, vy_m) + 1e-8
        nx_m, ny_m = vx_m / vn_m, vy_m / vn_m
        lin_bright = np.clip(1.0 - 1.85 * np.abs(lam_p) / (np.maximum(-lam_m, 0.0) + 1e-6), 0.0, 1.0) ** 2.0
        lm1 = bilinear_sample(ls, xx + d * nx_m, yy + d * ny_m)
        lm2 = bilinear_sample(ls, xx - d * nx_m, yy - d * ny_m)
        prom_bright = np.maximum(0.0, ls - np.maximum(lm1, lm2)) * lin_bright

        align_dark = 0.30 + 0.70 * (np.abs(-ny_p * rad_dx + nx_p * rad_dy) ** 1.6)
        align_bright = 0.20 + 0.80 * (np.abs(-ny_m * rad_dx + nx_m * rad_dy) ** 2.2)

        if slug == "brimstone":
            raw_s = prom_bright * align_bright + 0.25 * prom_dark * align_dark
            floor = 0.0022
        else:
            raw_s = prom_bright * align_bright * (1.0 - t_bright * 0.78) + prom_dark * align_dark * (0.22 + 0.78 * t_bright)
            floor = 0.0018 + 0.0042 * t_bright

        raw_gated = np.maximum(0.0, raw_s - floor)
        loc_rms = np.sqrt(gauss2d(raw_gated * raw_gated, 24.0) + 0.00016)
        norm_s = np.tanh(0.95 * (raw_gated / loc_rms))
        vein_acc += weight * norm_s

    vein_core = vein_acc * interior

    # Polar radial continuation: propagate specimen's real radial vein angles smoothly into sensor-clipped black patches
    NR, NT = 240, 560
    r_coord = np.clip((rad / 1.18) * (NR - 1), 0.0, NR - 1.001)
    t_coord = np.clip(((ang + 1.45) / 2.90) * (NT - 1), 0.0, NT - 1.001)
    ri_i = np.round(r_coord).astype(np.int32)
    ti_i = np.round(t_coord).astype(np.int32)
    flat_idx = ri_i.ravel() * NT + ti_i.ravel()
    p_sum = np.bincount(flat_idx, weights=vein_core.ravel(), minlength=NR * NT).reshape(NR, NT).astype(np.float32)
    p_cnt = np.bincount(flat_idx, minlength=NR * NT).reshape(NR, NT).astype(np.float32)
    p_grid = p_sum / np.maximum(p_cnt, 1.0)
    p_cont = gauss2d(p_grid, 32.0, 1.15) * 1.65
    radial_cont = bilinear_sample(p_cont, t_coord, r_coord) * interior

    vein_full = np.maximum(vein_core, radial_cont * (0.42 + 0.40 * (1.0 - t_bright)))
    veins = 0.54 * gauss2d(vein_full, 1.35) + 0.46 * gauss2d(vein_full, 3.30)
    p99 = float(np.percentile(veins[alpha > 0.5], 99.0)) if (alpha > 0.5).any() else 1.0
    return np.clip(veins / max(p99, 0.22), 0.0, 1.30)


def wing_strip_ddna(strip_rgba: np.ndarray, slug: str, is_fore: bool, seed_salt: int = 0) -> np.ndarray:
    """Compute (H_s, W_s, 4) RGBA _ddna for one wing strip (veins + feature cushions + velvety fuzz)."""
    H, W, _ = strip_rgba.shape
    rgb = strip_rgba[:, :, :3].astype(np.float32) / 255.0
    alpha = strip_rgba[:, :, 3].astype(np.float32) / 255.0

    lum = 0.299 * rgb[:, :, 0] + 0.587 * rgb[:, :, 1] + 0.114 * rgb[:, :, 2]
    chroma = np.max(rgb, axis=2) - np.min(rgb, axis=2)

    tx = np.linspace(0.0, 1.0, W, dtype=np.float32)[None, :]
    ty = np.linspace(1.0, 0.0, H, dtype=np.float32)[:, None]
    root_y = 0.36 if is_fore else 0.70
    dx = tx + 0.05
    dy = (ty - root_y) * (float(H) / float(W))
    rad = np.hypot(dx, dy) + 1e-6
    rad_dx = dx / rad
    rad_dy = -dy / rad
    ang = np.arctan2(dy, dx)

    # 1. Clean sculpted chitin veins + corrugated inter-venular membrane fluting
    vein_tube = extract_tubular_veins(lum, alpha, slug, is_fore, rad, ang, rad_dx, rad_dy)
    cell_billow = (vein_tube - gauss2d(vein_tube, 10.0)) + 0.85 * (vein_tube - gauss2d(vein_tube, 24.0))

    # 2. Cohesive velvet scale-pad relief correlated with markings (spots, eyespots, bands, tiger stripes)
    pile_signal = 0.50 * gauss2d(lum, 2.0) + 0.50 * gauss2d(chroma, 2.0)
    feature_pile = gauss2d(pile_signal - gauss2d(pile_signal, 24.0), 1.8)

    # 3. Delicate velvety-soft fuzziness (silky basal hair fibers + fine powdery scale nap)
    rng = np.random.default_rng(1337 + sum(ord(c) for c in slug) * 19 + (7 if is_fore else 31) + seed_salt)
    NR, NT = 360, 1440
    p_hairs = gauss2d(rng.normal(0.0, 1.0, (NR, NT)).astype(np.float32), 9.5, 0.78)
    p_hairs /= np.std(p_hairs) + 1e-6
    p_nap = gauss2d(rng.normal(0.0, 1.0, (NR, NT)).astype(np.float32), 1.45, 0.85)
    p_nap /= np.std(p_nap) + 1e-6

    r_coord = np.clip((rad / 1.18) * (NR - 1), 0.0, NR - 1.001)
    t_coord = np.clip(((ang + 1.45) / 2.90) * (NT - 1), 0.0, NT - 1.001)
    silky_hairs = bilinear_sample(p_hairs, t_coord, r_coord)
    radial_nap = bilinear_sample(p_nap, t_coord, r_coord)

    powder = gauss2d(rng.normal(0.0, 1.0, (H, W)).astype(np.float32), 0.78)
    powder /= np.std(powder) + 1e-6

    is_moth = slug in ("six_spot_burnet", "hummingbird_hawkmoth", "garden_tiger")
    basal_coat = np.clip(1.0 - tx / (0.58 if is_moth else 0.38), 0.0, 1.0) ** 1.45
    if not is_fore:
        anal_basin = np.clip(1.0 - ty / 0.40, 0.0, 1.0) * np.clip(1.0 - tx / 0.60, 0.0, 1.0)
        basal_coat = np.maximum(basal_coat, 0.72 * anal_basin)

    alpha_ero = gauss2d((alpha > 0.5).astype(np.float32), 4.0)
    fringe_rim = np.clip((alpha - alpha_ero) * 2.5, 0.0, 1.0)

    vein_calm = 1.0 - 0.55 * np.clip(vein_tube, 0.0, 1.0)
    fuzz_height = (
        (0.135 if is_moth else 0.095) * silky_hairs * (basal_coat + 0.50 * fringe_rim)
        + (0.058 if is_moth else 0.044) * radial_nap * vein_calm
        + (0.050 if is_moth else 0.038) * powder * vein_calm
    )

    # Gentle spanwise + chordwise macro-camber so flat overhead sunlight still sweeps across the normal map
    macro_arch = 0.22 * np.sin(np.pi * tx) + 0.14 * np.cos(np.pi * ty)

    height = (
        1.30 * vein_tube
        + 0.58 * cell_billow
        + 0.68 * feature_pile
        + fuzz_height
        + macro_arch
    )
    mask_soft = gauss2d((alpha > 0.06).astype(np.float32), 2.0)
    height = height * mask_soft

    gy, gx = np.gradient(height)
    STRENGTH = 18.0
    sx = -gx * STRENGTH
    sy = +gy * STRENGTH
    inv_len = 1.0 / np.sqrt(sx * sx + sy * sy + 1.0)
    nx = np.clip((sx * inv_len * 0.5 + 0.5) * 255.0 + 0.5, 0, 255).astype(np.uint8)
    ny = np.clip((sy * inv_len * 0.5 + 0.5) * 255.0 + 0.5, 0, 255).astype(np.uint8)
    nz = np.clip((inv_len * 0.5 + 0.5) * 255.0 + 0.5, 128, 255).astype(np.uint8)

    # Powdery Lepidoptera wing scales are non-glossy velvet: keep `_ddna.a` (`Smoothness`) near zero
    # so CryEngine PBR never adds a white Schlick-Fresnel sky-cubemap reflection across horizontal or
    # middle-distance flapping wings!
    if slug == "six_spot_burnet":
        smooth = np.clip(4.0 + 10.0 * np.clip(vein_tube, 0.0, 1.0), 2.0, 14.0).astype(np.uint8)
    else:
        smooth = np.zeros((H, W), dtype=np.uint8)
    return np.dstack([nx, ny, nz, smooth])


def body_and_legs_ddna(
    slug: str,
    body_rgba: np.ndarray,
    legs_rgba: np.ndarray,
    src_tex_dir: Path | None,
) -> tuple[np.ndarray, np.ndarray]:
    """Build furry thorax/abdomen + faceted compound-eye + ringed antenna & leg _ddna tiles."""
    T = body_rgba.shape[0]
    xs = np.linspace(0.0, 1.0, T, dtype=np.float32)[None, :]
    ys = np.linspace(1.0, 0.0, T, dtype=np.float32)[:, None]
    u = np.broadcast_to(xs, (T, T))
    v = np.broadcast_to(ys, (T, T))

    rng = np.random.default_rng(2026 + sum(ord(c) for c in slug) * 13)
    # Longitudinal furry setae fibers on body + specimen fur luminance correlation
    b_lum = (
        0.299 * body_rgba[:, :, 0].astype(np.float32)
        + 0.587 * body_rgba[:, :, 1].astype(np.float32)
        + 0.114 * body_rgba[:, :, 2].astype(np.float32)
    ) / 255.0
    fur_fibers = gauss2d(rng.normal(0.0, 1.0, (T, T)).astype(np.float32), 7.5, 0.95)
    fur_fibers /= np.std(fur_fibers) + 1e-6
    fur_tufts = gauss2d(b_lum, 1.8) - gauss2d(b_lum, 18.0)

    is_eye = (u < 0.32) & (v > 0.78)
    is_ant = u > 0.82
    eye_facets = 0.04 * (np.sin(u * 620.0) * np.sin(v * 620.0))
    ant_rings = 0.12 * np.sin(v * 240.0)

    is_moth = slug in ("six_spot_burnet", "hummingbird_hawkmoth", "garden_tiger")
    b_height = np.where(
        is_eye,
        eye_facets,
        np.where(is_ant, ant_rings, (0.22 if is_moth else 0.16) * fur_fibers + 0.45 * fur_tufts),
    )
    bgy, bgx = np.gradient(b_height)
    bsx = -bgx * 7.5
    bsy = +bgy * 7.5
    binv = 1.0 / np.sqrt(bsx * bsx + bsy * bsy + 1.0)
    bnx = np.clip((bsx * binv * 0.5 + 0.5) * 255.0 + 0.5, 0, 255).astype(np.uint8)
    bny = np.clip((bsy * binv * 0.5 + 0.5) * 255.0 + 0.5, 0, 255).astype(np.uint8)
    bnz = np.clip((binv * 0.5 + 0.5) * 255.0 + 0.5, 128, 255).astype(np.uint8)

    if src_tex_dir and (src_tex_dir / "body_normalmap.jpg").is_file():
        bn_ref = np.asarray(Image.open(src_tex_dir / "body_normalmap.jpg").convert("RGB").resize((T, T), Image.LANCZOS), dtype=np.float32)
        bnx = np.clip(0.55 * bnx + 0.45 * bn_ref[:, :, 0], 0, 255).astype(np.uint8)
        bny = np.clip(0.55 * bny + 0.45 * bn_ref[:, :, 1], 0, 255).astype(np.uint8)
        bnz = np.clip(0.55 * bnz + 0.45 * bn_ref[:, :, 2], 128, 255).astype(np.uint8)

    bsm = np.where(is_eye, 28, np.where(is_ant, 6, 0)).astype(np.uint8)
    btile = np.dstack([bnx, bny, bnz, bsm])

    # Legs + feather antennae / hawkmoth tail fan _ddna
    l_alpha = legs_rgba[:, :, 3].astype(np.float32) / 255.0
    l_lum = legs_rgba[:, :, :3].astype(np.float32).mean(axis=2) / 255.0
    l_fibers = gauss2d(rng.normal(0.0, 1.0, (T, T)).astype(np.float32), 5.0, 0.90)
    l_fibers /= np.std(l_fibers) + 1e-6
    l_height = (0.14 * l_fibers + 0.35 * (gauss2d(l_lum, 1.4) - gauss2d(l_lum, 10.0))) * gauss2d((l_alpha > 0.1).astype(np.float32), 1.5)
    lgy, lgx = np.gradient(l_height)
    lsx = -lgx * 7.0
    lsy = +lgy * 7.0
    linv = 1.0 / np.sqrt(lsx * lsx + lsy * lsy + 1.0)
    lnx = np.clip((lsx * linv * 0.5 + 0.5) * 255.0 + 0.5, 0, 255).astype(np.uint8)
    lny = np.clip((lsy * linv * 0.5 + 0.5) * 255.0 + 0.5, 0, 255).astype(np.uint8)
    lnz = np.clip((linv * 0.5 + 0.5) * 255.0 + 0.5, 128, 255).astype(np.uint8)
    lsm = np.zeros((T, T), dtype=np.uint8)
    ltile = np.dstack([lnx, lny, lnz, lsm])
    return btile, ltile


def build_species_ddna(
    slug: str,
    dfw: np.ndarray,
    dhw: np.ndarray,
    vfw: np.ndarray,
    vhw: np.ndarray,
    body: np.ndarray,
    legs: np.ndarray,
    src_tex_dir: Path | None,
) -> np.ndarray:
    """Assemble 2048x2048 per-species RGBA _ddna (RGB = tangent normal, A = smoothness)."""
    atlas = np.zeros((SIZE, SIZE, 4), dtype=np.uint8)
    atlas[:, :, 0] = 128
    atlas[:, :, 1] = 128
    atlas[:, :, 2] = 255
    atlas[:, :, 3] = 0

    n_dfw = wing_strip_ddna(dfw, slug, True, seed_salt=0)
    n_dhw = wing_strip_ddna(dhw, slug, False, seed_salt=0)
    n_vfw = wing_strip_ddna(vfw, slug, True, seed_salt=101)
    n_vhw = wing_strip_ddna(vhw, slug, False, seed_salt=101)
    n_body, n_legs = body_and_legs_ddna(slug, body, legs, src_tex_dir)

    px_l = round(0.02 * (SIZE - 1))   # 41
    px_r = round(0.52 * (SIZE - 1))   # 1064
    py_fw = round(0.02 * (SIZE - 1))  # 41
    py_hw = round(0.26 * (SIZE - 1))  # 532
    py_b = round(0.52 * (SIZE - 1))   # 1064

    paste_with_gutter_bleed(atlas, n_dfw, px_l, py_fw, 41, 41, 20)
    paste_with_gutter_bleed(atlas, n_dhw, px_l, py_hw, 41, 20, 41)
    paste_with_gutter_bleed(atlas, n_vfw, px_r, py_fw, 41, 41, 20)
    paste_with_gutter_bleed(atlas, n_vhw, px_r, py_hw, 41, 20, 41)
    paste_with_gutter_bleed(atlas, n_body, px_l, py_b, 41, 40, 41)
    paste_with_gutter_bleed(atlas, n_legs, px_r, py_b, 41, 40, 41)
    return atlas


def lift_ventral_translucency(v_strip: np.ndarray, d_strip: np.ndarray, slug: str) -> np.ndarray:
    """Keep full ventral contrast (gamma=1.0) with only a faint (~5%) warm dorsal membrane bleed,
    since SubMtl2's outward horizon normals + IndirectColor provide clean ambient sky fill."""
    out = v_strip.copy()
    vf = v_strip[:, :, :3].astype(np.float32) / 255.0
    df = d_strip[:, :, :3].astype(np.float32) / 255.0
    va = v_strip[:, :, 3]
    d_blur = np.dstack([gauss2d(df[:, :, c], 5.0) for c in range(3)])
    bleed = 0.05
    mixed = np.clip(vf * (1.0 - bleed) + d_blur * bleed, 0.0, 1.0)
    out[:, :, :3] = np.clip(mixed * 255.0 + 0.5, 0.0, 255.0).astype(np.uint8)
    out[:, :, 3] = va
    return dilate_rgb_into_transparent(out, iters=24)


def write_mtl_and_cdf(sp: dict) -> None:
    slug = sp["slug"]
    arch = sp["archetype"]
    mtl_name = f"moonshine_{slug}"
    # CRITICAL: In CryEngine PBS (`ShadeLib.cfi`), `f90 = saturate(50.0 * Specular.g)`, so even
    # `Specular="0.010,0.010,0.010"` produces 50% pure-white grazing sky-cubemap Fresnel reflection
    # across flat horizontal/flapping butterfly wings at middle distance (2..10 m)! Setting
    # `Specular="0,0,0"` and `Shininess="0"` (`0,0,0` on SubMtl2 as well) eliminates 100% of white
    # grazing sky reflection while keeping full normal-map diffuse vein & cell shading!
    spec_rgb = "0.004,0.005,0.007" if slug == "six_spot_burnet" else "0,0,0"
    shininess = "10" if slug == "six_spot_burnet" else "0"
    if slug == "garden_tiger":
        dorsal_diff = "0.52,0.50,0.48"
    elif slug == "large_white":
        dorsal_diff = "0.28,0.28,0.28"
    elif slug == "brimstone":
        dorsal_diff = "0.30,0.30,0.30"
    elif slug in ("swallowtail", "common_blue"):
        dorsal_diff = "0.34,0.34,0.34"
    else:
        dorsal_diff = "0.42,0.42,0.42"

    if slug == "garden_tiger":
        ventral_diff = "0.56,0.54,0.51"
        ventral_indirect = "0.60,0.60,0.60"
    elif slug == "large_white":
        ventral_diff = "0.32,0.32,0.32"
        ventral_indirect = "0.56,0.56,0.56"
    elif slug in ("brimstone", "swallowtail", "common_blue"):
        ventral_diff = "0.38,0.38,0.38"
        ventral_indirect = "0.58,0.58,0.58"
    else:
        ventral_diff = "0.46,0.46,0.46"
        ventral_indirect = "0.60,0.60,0.60"

    # MtlFlags: 0x80000 (MTL_64BIT_SHADERGENMASK=524288) | 0x20 (MTL_FLAG_NOSHADOW=32) | 0x10 (MTL_FLAG_LIGHTING=16)
    # Parent adds 0x100 (MTL_FLAG_MULTI_SUBMTL=256) -> 524592; children add 0x80 (MTL_FLAG_PURE_CHILD=128) -> 524464.
    mtl_xml = (
        '<?xml version="1.0" encoding="us-ascii"?>\n'
        f"<!-- {sp['common']} ({sp['latin']}) — {sp['czech']} | Specimen: {sp['institution']} {sp['catalog']} ({sp['license']}) -->\n"
        '<Material MtlFlags="524592" vertModifType="0">\n'
        "\t<SubMaterials>\n"
        '\t\t<Material Name="SubMtl1" MtlFlags="524464" Shader="Illum" GenMask="20000010000000" '
        'StringGenMask="%NORMAL_MAP%SUBSURFACE_SCATTERING" SurfaceType="" MatTemplate="" '
        f'Diffuse="{dorsal_diff}" Specular="{spec_rgb}" Opacity="1" Shininess="{shininess}" '
        'AlphaTest="0.32" vertModifType="0" LayerAct="1">\n'
        "\t\t\t<Textures>\n"
        f'\t\t\t\t<Texture Map="Diffuse" File="objects/characters/animals/moonshine_butterfly/{mtl_name}_diff.tif" />\n'
        f'\t\t\t\t<Texture Map="Bumpmap" File="objects/characters/animals/moonshine_butterfly/{mtl_name}_ddna.tif" />\n'
        "\t\t\t</Textures>\n"
        '\t\t\t<PublicParams EmittanceMapGamma="1" IndirectColor="0.25,0.25,0.25" RockDarkeningSoftEdge="0" RockDarkeningStrength="0" RockDarkeningThreshold="0" SSSIndex="0" />\n'
        "\t\t</Material>\n"
        '\t\t<Material Name="SubMtl2" MtlFlags="524464" Shader="Illum" GenMask="20000010000000" '
        'StringGenMask="%NORMAL_MAP%SUBSURFACE_SCATTERING" SurfaceType="" MatTemplate="" '
        f'Diffuse="{ventral_diff}" Specular="0,0,0" Opacity="1" Shininess="0" '
        'AlphaTest="0.32" vertModifType="0" LayerAct="1">\n'
        "\t\t\t<Textures>\n"
        f'\t\t\t\t<Texture Map="Diffuse" File="objects/characters/animals/moonshine_butterfly/{mtl_name}_diff.tif" />\n'
        f'\t\t\t\t<Texture Map="Bumpmap" File="objects/characters/animals/moonshine_butterfly/{mtl_name}_ddna.tif" />\n'
        "\t\t\t</Textures>\n"
        f'\t\t\t<PublicParams EmittanceMapGamma="1" IndirectColor="{ventral_indirect}" RockDarkeningSoftEdge="0" RockDarkeningStrength="0" RockDarkeningThreshold="0" SSSIndex="0" />\n'
        "\t\t</Material>\n"
        "\t</SubMaterials>\n"
        '\t<PublicParams EmittanceMapGamma="1" IndirectColor="0.25,0.25,0.25" RockDarkeningSoftEdge="0" RockDarkeningStrength="0" RockDarkeningThreshold="0" SSSIndex="0" />\n'
        "</Material>\n"
    )
    (PAK_BFLY_DIR / f"{mtl_name}.mtl").write_text(mtl_xml, encoding="utf-8", newline="\n")

    cdf_xml = (
        '<?xml version="1.0" encoding="us-ascii"?>\n'
        "<CharacterDefinition>\n"
        '\t<Model File="objects/characters/animals/moonshine_butterfly/moonshine_butterfly.chr" />\n'
        "\t<AttachmentList>\n"
        f'\t\t<Attachment Type="CA_SKIN" AName="body" '
        f'Binding="objects/characters/animals/moonshine_butterfly/bfly_{arch}.skin" '
        f'Material="objects/characters/animals/moonshine_butterfly/{mtl_name}.mtl" Flags="0" />\n'
        "\t</AttachmentList>\n"
        "</CharacterDefinition>\n"
    )
    (PAK_BFLY_DIR / f"{mtl_name}.cdf").write_text(cdf_xml, encoding="utf-8", newline="\n")


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--specimens-dir", type=Path, required=True, help="directory with cached CC0/CC-BY specimen JPEGs")
    ap.add_argument("--src-textures", type=Path, default=None, help="optional folder with licensed Monarch body normal/gloss")
    ap.add_argument("--out-tifs", type=Path, required=True, help="output folder for 2048x2048 RGBA .tif + .png atlases")
    ap.add_argument("--skip-ddna", action="store_true", help="only regenerate _diff.tif + .mtl + .cdf when _ddna is unchanged")
    ap.add_argument("--mtl-only", action="store_true", help="only regenerate .mtl + .cdf files without re-extracting .tif atlases")
    args = ap.parse_args()

    PAK_BFLY_DIR.mkdir(parents=True, exist_ok=True)
    if args.mtl_only:
        for sp in SPECIES_META:
            write_mtl_and_cdf(sp)
            print(f"wrote .mtl + .cdf for moonshine_{sp['slug']}")
        return

    args.out_tifs.mkdir(parents=True, exist_ok=True)

    px_l = round(0.02 * (SIZE - 1))   # 41
    px_r = round(0.52 * (SIZE - 1))   # 1064
    py_fw = round(0.02 * (SIZE - 1))  # 41
    py_hw = round(0.26 * (SIZE - 1))  # 532
    py_b = round(0.52 * (SIZE - 1))   # 1064

    for sp in SPECIES_META:
        slug = sp["slug"]
        dfw, dhw, dfur = extract_specimen_wings(sp, "dorsal", args.specimens_dir)
        vfw, vhw, _ = extract_specimen_wings(sp, "ventral", args.specimens_dir)
        dfw = restore_living_pigment(dfw, slug, "dorsal")
        dhw = restore_living_pigment(dhw, slug, "dorsal")
        vfw = restore_living_pigment(vfw, slug, "ventral")
        vhw = restore_living_pigment(vhw, slug, "ventral")
        vfw = lift_ventral_translucency(vfw, dfw, slug)
        vhw = lift_ventral_translucency(vhw, dhw, slug)
        body, legs = build_body_and_legs_tiles(slug, dfur)
        legs = dilate_rgb_into_transparent(legs, iters=24)

        atlas = np.zeros((SIZE, SIZE, 4), dtype=np.uint8)
        paste_with_gutter_bleed(atlas, dfw, px_l, py_fw, 41, 41, 20)
        paste_with_gutter_bleed(atlas, dhw, px_l, py_hw, 41, 20, 41)
        paste_with_gutter_bleed(atlas, vfw, px_r, py_fw, 41, 41, 20)
        paste_with_gutter_bleed(atlas, vhw, px_r, py_hw, 41, 20, 41)
        paste_with_gutter_bleed(atlas, body, px_l, py_b, 41, 40, 41)
        paste_with_gutter_bleed(atlas, legs, px_r, py_b, 41, 40, 41)

        tif_p = args.out_tifs / f"moonshine_{slug}_diff.tif"
        png_p = args.out_tifs / f"moonshine_{slug}_diff.png"

        im = Image.fromarray(atlas, "RGBA")
        im.save(tif_p, compression="tiff_lzw")
        im.save(png_p)

        if not args.skip_ddna:
            ddna_atlas = build_species_ddna(slug, dfw, dhw, vfw, vhw, body, legs, args.src_textures)
            ddna_tif_p = args.out_tifs / f"moonshine_{slug}_ddna.tif"
            ddna_png_p = args.out_tifs / f"moonshine_{slug}_ddna.png"
            ddna_im = Image.fromarray(ddna_atlas, "RGBA")
            ddna_im.save(ddna_tif_p, compression="tiff_lzw")
            ddna_im.save(ddna_png_p)

        write_mtl_and_cdf(sp)
        print(f"wrote 2048x2048 moonshine_{slug} ({sp['common']} — {sp['institution']} {sp['catalog']} {sp['license']})")


if __name__ == "__main__":
    main()
