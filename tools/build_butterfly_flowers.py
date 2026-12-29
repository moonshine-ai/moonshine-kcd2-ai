#!/usr/bin/env python3
"""Build compact wildflower spatial index `moonshine_butterfly_flowers.lua`.

Supports two modes:
  1. `--remote <host>` (preferred): decodes exact 12-byte `SMergedMeshInstanceCompressed`
     records (`<HHHBbbbbB`: uint16 sector XYZ, uint8 `scale / 64.0`, and int8 unit quaternion
     `(qx, qy, qz, qw) / 127.0`) plus per-group `StatInstGroup.fBending` directly from
     `terrain.pak` across `kutnohorsko`, `trosecko`, and `klaster`, transforming each `.cgfm`
     mesh's measured 3D blossom-heart offset `(bx, by, bz)` into exact world-space bloom
     coordinates and cubic spine wind compliance (`bendK`), while avoiding dense grain/reed
     sectors that would hide perched butterflies.
  2. Local fallback (from `../moonshine-voice-characters/data/kcd2/herbs.json`), using measured
     KCD2 `.cgfm` bloom heights.
"""

from __future__ import annotations

import argparse
import json
import math
import subprocess
from collections import defaultdict
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
HERBS_JSON = REPO.parent / "moonshine-voice-characters/data/kcd2/herbs.json"
OUT_LUA = REPO / "mod/assets/pak/Scripts/mods/moonshine_butterfly_flowers.lua"

# Plant stem -> (1-char code, priority weight, [(bx, by, bz), ...], min_sector_count, l_spine).
# Local 3D blossom-heart coordinates `(bx, by, bz)` and `.cgfm` `0x3005` spine lengths `l_spine`
# (in unscaled mesh metres) were extracted via barycentric triangle + UV texel sampling against
# `plants_grass_merged_diff.dds`, `rosa_diff.dds`, `rosa_white_diff.dds`, and
# `plants_vegetables_diff.dds` (`IPL_Objects-part4.pak`), then calibrated against live KCD2
# orthogonal stereo pairs on `wl1`.
# Non-flowering foliage-only or inconspicuous speck meshes (`articum_lappa_*` burdock leaves,
# `urtica_dioica*` stinging nettles, `dispacus_fullonum` dried brown teasel seedheads,
# `vincetoxicum`, `horseradish_veg`, `cucumber_veg_*`, `purslane`, `cnicus_benedictus`,
# `mentha`, `euphrasia_rostkoviana`) are excluded so every indexed perch sits directly on a
# vivid, clearly visible flower bloom.
PLANT_SPECS: dict[str, tuple[str, float, list[tuple[float, float, float]], int, float]] = {
    # --- C: Purple Thistle capitula ---
    "cirsium":                ("C", 2.06, [(-0.012, -0.172, 0.745), (-0.196, -0.022, 0.700)], 1, 0.777),

    # --- P: Scarlet, Lilac & White Poppies (pickable + non-pickable field clumps) ---
    "papaver_rhoeas_a":       ("P", 2.10, [(-0.129,  0.087, 0.725), ( 0.102, -0.035, 0.375)], 1, 0.752),
    "papaver_rhoeas_b":       ("P", 2.04, [( 0.000,  0.061, 0.605), ( 0.139, -0.053, 0.484)], 1, 0.797),
    "papaver_somniferum_a":   ("P", 2.02, [(-0.211,  0.091, 0.600), ( 0.253, -0.008, 0.660)], 1, 0.000),
    "papaver_white_field":    ("P", 2.05, [(-0.595,  0.295, 0.590), ( 0.257,  0.608, 0.590)], 1, 0.626),

    # --- B: Vivid Blue Non-Herb Wildflowers (Cornflower, Chicory, Forget-me-not) ---
    "cichorium_intybus":      ("B", 2.12, [( 0.048,  0.001, 0.448)],                          1, 0.561),
    "centaurea_cyanus":       ("B", 2.10, [( 0.051, -0.011, 0.570)],                          1, 0.590),
    "myosotis":               ("B", 1.92, [(-0.008,  0.014, 0.600), (-0.222,  0.093, 0.415)], 1, 0.633),

    # --- K: Pink/Crimson Campion, Red & White Clovers, Bistort ---
    "lychnis":                ("K", 2.14, [(-0.023,  0.034, 0.452), (-0.194, -0.114, 0.206)], 1, 0.558),
    "trifolium_pratense_b":   ("K", 2.06, [(-0.270, -0.379, 0.400), (-0.261,  0.493, 0.396)], 1, 0.000),
    "trifolium_white_b":      ("K", 1.88, [(-0.129, -0.012, 0.358), (-0.353, -0.029, 0.358)], 1, 0.000),
    "trifolium_pratense_a":   ("K", 1.72, [( 0.599, -0.074, 0.240), (-0.251, -0.401, 0.240)], 1, 0.000),
    "trifolium_white_a":      ("K", 1.62, [(-0.502,  0.132, 0.290)],                          1, 0.000),
    "bistorta":               ("K", 1.75, [( 0.127,  0.045, 0.780)],                          1, 1.037),

    # --- W: Showy Violet Wildflower Bouquets & Purple Heather ---
    "wild_flowers_violet":    ("W", 2.18, [(-0.027,  0.662, 0.885), ( 0.388, -0.362, 0.835)], 1, 0.812),
    "calluna_vulgaris_a":     ("W", 1.48, [(-0.049,  0.011, 0.158), ( 0.134,  0.050, 0.124)], 1, 0.000),
    "calluna_vulgaris_b":     ("W", 1.38, [( 0.074, -0.071, 0.107)],                          1, 0.000),
    "calluna_vulgaris_c":     ("W", 1.38, [(-0.022, -0.054, 0.146)],                          1, 0.000),

    # --- Y: Golden Yellow Non-Herb Flowers (Rapeseed, Mustard, Rue, Buttercup, Cowslip) ---
    "mustard_merged":         ("Y", 2.08, [(-0.341, -0.489, 0.616), (-0.628, -0.058, 0.616)], 1, 0.626),
    "rapeseed_a":             ("Y", 2.02, [(-0.070,  0.066, 0.790), (-0.059,  0.258, 0.695)], 1, 0.656),
    "rapeseed_b":             ("Y", 1.98, [( 0.057,  0.066, 0.690), ( 0.238,  0.068, 0.587)], 1, 0.550),
    "mustard_veg":            ("Y", 1.94, [( 0.017, -0.005, 0.573)],                          1, 0.543),
    "mustard_veg_a":          ("Y", 1.94, [( 0.016, -0.003, 0.576)],                          1, 0.543),
    "ruta_graveolens":        ("Y", 1.86, [( 0.049, -0.137, 0.664), (-0.163, -0.036, 0.728)], 1, 0.641),
    "ranunculus":             ("Y", 1.65, [( 0.125,  0.000, 0.307)],                          1, 0.359),
    "primula":                ("Y", 1.55, [(-0.026, -0.011, 0.269)],                          1, 0.266),

    # --- M: Vivid Orange Marigold ---
    "calendula_officinalis":  ("M", 2.12, [( 0.082,  0.145, 0.658), ( 0.235,  0.077, 0.510)], 1, 0.644),

    # --- S: Violet Sage & Flowering Rosemary ---
    "salvia_officinalis":     ("S", 1.76, [( 0.042,  0.056, 0.344), (-0.019, -0.167, 0.289)], 1, 0.270),
    "rosmarinus":             ("S", 1.48, [(-0.020,  0.013, 0.229)],                          1, 0.313),

    # --- J: Golden St. John's Wort ---
    "hypericum_perforatum":   ("J", 1.92, [( 0.049, -0.012, 0.481)],                          1, 0.488),

    # --- F: Violet Comfrey ---
    "symphytum_officinale":   ("F", 1.78, [(-0.089, -0.005, 0.610), ( 0.166,  0.011, 0.505)], 1, 0.687),

    # --- H: Crisp White/Gold Daisy Heads & Showy White Wildflower Clumps ---
    "wild_flowers_white":     ("H", 2.12, [(-0.130, -0.457, 0.905), (-0.457, -0.606, 0.905)], 1, 0.699),
    "matricaria_chamomilla":  ("H", 1.90, [( 0.029,  0.159, 0.660), ( 0.074, -0.038, 0.472)], 1, 0.562),
    "tanacetum_parthenium":   ("H", 1.90, [( 0.029,  0.159, 0.660), ( 0.074, -0.038, 0.472)], 1, 0.562),

    # --- V: White Umbels & Plumes (Meadowsweet, Cow Parsley/Valerian, Ramsons) ---
    "chaerophyllum":          ("V", 1.92, [( 0.110,  0.065, 0.500), (-0.192,  0.056, 0.440)], 1, 0.457),
    "filipendula_ulmaria_a":  ("V", 1.85, [(-0.160,  0.199, 1.080), ( 0.034,  0.060, 0.980)], 1, 1.102),
    "bear_garlic_veg":        ("V", 1.72, [( 0.046, -0.045, 0.521)],                          1, 0.548),

    # --- G: Courtyard Rosebushes & Pink Flowering Garden Peas ---
    "rosa_a":                 ("G", 2.18, [(-0.242, -0.154, 1.324), (-0.081,  0.010, 1.538)], 1, 0.000),
    "rosa_a_white":           ("G", 2.14, [(-0.172, -0.341, 1.248), (-0.234, -0.155, 1.315)], 1, 0.000),
    "pea_plant_b":            ("G", 1.72, [( 0.143,  0.018, 0.237)],                          1, 0.720),
    "pea_plant_a":            ("G", 1.68, [( 0.083, -0.176, 0.170)],                          1, 0.000),

    # --- D: Golden Dandelion ---
    "taraxacum_officinale":   ("D", 1.48, [(-0.087, -0.040, 0.253)],                          1, 0.304),
}

BUCKET_M = 24.0
MAX_PER_BUCKET = 3
MIN_APART_M = 3.8


REMOTE_EXTRACT_PY = r'''
import json, math, re, struct, sys, zipfile, zlib
from collections import defaultdict
from pathlib import Path

GAME = Path(sys.argv[1])
PLANT_SPECS = json.loads(sys.argv[2])
BUCKET_M = float(sys.argv[3])
MAX_PER_BUCKET = int(sys.argv[4])
MIN_APART_M = float(sys.argv[5])

SECTOR_RE = re.compile(r"terrain/merged_meshes_sectors/sector_(\d+)_(\d+)_(\d+)_(\d+)\.dat$")
TALL_GRASS_OCCLUDERS = (
    "tall_grass", "phragmites", "typha", "urtica_dioica_tall",
    "calamagrostis", "bromus", "arrhenatherum",
)
CEREAL_CROP_OCCLUDERS = (
    "field_wheat", "field_hordeum", "field_secale", "field_avena",
    "farmland_straw", "cannabis",
)

def read_member(pak, info):
    with open(pak, "rb") as f:
        f.seek(info.header_offset)
        _, _, _, method, _, _, _, comp, _, nlen, elen = struct.unpack("<IHHHHHIIIHH", f.read(30))
        f.read(nlen + elen)
        d = f.read(comp)
    return zlib.decompress(d, -15) if method == 8 else d

def sub_end(terrain, o):
    mask = struct.unpack_from("<h", terrain, o + 2)[0]
    blk = struct.unpack_from("<i", terrain, o + 28)[0]
    p = o + 32 + blk
    for b in range(8):
        if mask & (1 << b):
            p = sub_end(terrain, p)
    return p

def quat_rot(qx, qy, qz, qw, vx, vy, vz):
    # CryEngine Quat_tpl::operator*(Vec3) (`Cry_Quat.h`)
    r2x = (qy * vz - qz * vy) + qw * vx
    r2y = (qz * vx - qx * vz) + qw * vy
    r2z = (qx * vy - qy * vx) + qw * vz
    ox = (r2z * qy - r2y * qz) * 2.0 + vx
    oy = (r2x * qz - r2z * qx) * 2.0 + vy
    oz = (r2y * qx - r2x * qy) * 2.0 + vz
    return ox, oy, oz

out = {}
for level in ("kutnohorsko", "trosecko", "klaster"):
    lv = GAME / "Data/Levels" / level
    lpak, tpak = lv / "level.pak", lv / "terrain.pak"
    if not lpak.is_file() or not tpak.is_file():
        out[level] = []
        continue
    lmem = {i.filename.replace("\\", "/"): i for i in zipfile.ZipFile(lpak).infolist()}
    tmem = {i.filename.replace("\\", "/"): i for i in zipfile.ZipFile(tpak).infolist()}

    terrain = read_member(tpak, tmem["terrain/terrain.dat"])
    hdr = struct.unpack_from("<iiifii", terrain, 0)
    map_m = hdr[2] * hdr[3]
    cnt = struct.unpack_from("<i", terrain, 32)[0]
    table = []
    for i in range(cnt):
        o = 36 + i * 360
        path = terrain[o:o+256].split(b"\0", 1)[0].decode("utf-8", "replace")
        fl = struct.unpack_from("<4f", terrain, o + 256)
        f_bend = max(0.0, float(fl[0]))
        f_align = max(0.0, min(1.0, float(fl[2])))
        table.append((path, f_bend, f_align))

    aabb = struct.pack("<6f", 0, 0, 0, map_m, map_m, map_m)
    root = next(m.start() - 4 for m in re.finditer(re.escape(aabb), terrain) if terrain[m.start()-4:m.start()-2] == b"\x08\x00")

    h2spec = {}
    h2tall = set()
    h2crop = set()
    stk = [root]
    while stk:
        o = stk.pop()
        ver, mask = struct.unpack_from("<hh", terrain, o)
        blk = struct.unpack_from("<i", terrain, o + 28)[0]
        p, end = o + 32, o + 32 + blk
        while p + 4 <= end:
            t = struct.unpack_from("<i", terrain, p)[0]
            if t == 7:
                p += 120
            elif t == 23:
                q = p + 72
                while q + 12 <= end:
                    gi, n, h = struct.unpack_from("<iiI", terrain, q)
                    if not (0 <= gi < len(table) and 0 < n <= 100000):
                        break
                    path, f_bend, f_align = table[gi]
                    stem = Path(path).stem.lower()
                    if stem in PLANT_SPECS:
                        h2spec[h] = (PLANT_SPECS[stem], f_bend, f_align)
                    elif any(stem.startswith(occ) for occ in CEREAL_CROP_OCCLUDERS):
                        h2crop.add(h)
                    elif any(stem.startswith(occ) for occ in TALL_GRASS_OCCLUDERS):
                        h2tall.add(h)
                    q += 12
                p = q
            else:
                break
        ch = end
        for b in range(8):
            if mask & (1 << b):
                stk.append(ch)
                ch = sub_end(terrain, ch)
    del terrain

    buckets = defaultdict(list)
    for name, info in tmem.items():
        m = SECTOR_RE.search(name)
        if not m:
            continue
        si, sj, sk = int(m.group(1)), int(m.group(2)), int(m.group(3))
        d = read_member(tpak, info)
        tall_total = 0
        crop_total = 0
        has_flower = False
        p = 0
        while p + 24 <= len(d):
            _magic, _i, _j, _k, h, n = struct.unpack_from("<IiiiIi", d, p)
            if h in h2crop:
                crop_total += n
            elif h in h2tall:
                tall_total += n
            elif h in h2spec:
                has_flower = True
            p += 24 + 12 * n
        if not has_flower:
            continue
        occ_total = tall_total + crop_total * 6
        crop_mul = 0.02 if occ_total >= 6 else (0.25 if occ_total >= 2 else 1.0)

        ox, oy, oz = si * 16.0, sj * 16.0, sk * 16.0
        p = 0
        while p + 24 <= len(d):
            magic, i, j, k, h, n = struct.unpack_from("<IiiiIi", d, p)
            p += 24
            entry = h2spec.get(h)
            if entry is not None:
                (code, prio, blooms, min_n, l_spine), f_bend, _f_align = entry
                if n >= min_n:
                    step = max(1, n // 3) if n >= 3 else 1
                    for idx in range(0, n, step):
                        px_u, py_u, pz_u, sb, rx_i, ry_i, rz_i, rw_i, _pad = struct.unpack_from("<HHHBbbbbB", d, p + idx * 12)
                        # Proven via WHGame.dll `0x180CFACC1` (`[0x185665294] == 0` -> `0x18409A464 = 1/64.0f`)
                        # and live orthogonal stereo calibration on `wl1`: exact world scale is `sb / 64.0`.
                        scale = sb / 64.0
                        if scale < 0.52 or scale > 1.85:
                            continue
                        ix = ox + px_u / 65535.0 * 16.0
                        iy = oy + py_u / 65535.0 * 16.0
                        iz = oz + pz_u / 65535.0 * 16.0
                        qn = math.sqrt(rx_i * rx_i + ry_i * ry_i + rz_i * rz_i + rw_i * rw_i)
                        if qn > 1e-3:
                            qx, qy, qz, qw = rx_i / qn, ry_i / qn, rz_i / qn, rw_i / qn
                        else:
                            qx, qy, qz, qw = 0.0, 0.0, 0.0, 1.0
                        bend_k = 0.0
                        if l_spine > 0.05:
                            # Calibrated via 90-deg orthogonal stereo pairs (`pos1`/`pos2`) across
                            # `cichorium_intybus`, `calendula_officinalis`, `papaver_rhoeas_a`, and `lychnis`:
                            # every `.cgfm` with a `0x3005` `SMergedMeshSpine` chunk bends in `PVRNUpdateSpines`
                            # (~5.5-7.2 cm at 1.1 m/s wind, even when `StatInstGroup.fBending == 0`), while
                            # zero-spine meshes (`trifolium_*`, `calluna_*`, `rosa_*`) have `bend_k = 0`.
                            bend_k = min(0.095, 0.076 * (((l_spine * scale) / 0.60) ** 1.35))
                        for b_idx, (lx, ly, lz) in enumerate(blooms):
                            # Merged-mesh vegetation sinks ~11.5% (`0.885 * lz`) into terrain surface
                            dx, dy, dz = quat_rot(qx, qy, qz, qw, lx * scale, ly * scale, lz * 0.885 * scale)
                            if dz < 0.14 or (occ_total >= 10 and dz < 0.95):
                                continue
                            wx = ix + dx
                            wy = iy + dy
                            wz = iz + dz
                            bx_cell, by_cell = int(wx // BUCKET_M), int(wy // BUCKET_M)
                            h_boost = min(1.75, max(0.16, (dz / 0.42) ** 1.25))
                            scale_boost = min(1.28, max(0.75, scale ** 0.85))
                            occ_adj = 1.0 if dz >= 0.95 else crop_mul
                            steady_adj = 1.0 / (1.0 + bend_k * 4.5)
                            head_decay = 1.0 if b_idx == 0 else 0.92
                            score = prio * h_boost * scale_boost * occ_adj * steady_adj * head_decay * (0.80 + 0.20 * min(3.0, math.log1p(n)))
                            buckets[(bx_cell, by_cell)].append((score, code, wx, wy, wz, bend_k))
            p += 12 * n

    # Also harvest static placed garden flower beds & courtyard rosebushes from level.pak XMLs
    # (skipping `cin_*` cutscene-only layers), applying Rotate="qw,qx,qy,qz" or Scale when present!
    ROT_RE = re.compile(r'Rotate="([0-9eE.+,-]+)"')
    SCALE_RE = re.compile(r'Scale="([0-9eE.+,-]+)"')
    for nm, info in lmem.items():
        lnm = nm.lower()
        if lnm != "objects_mission0.xml" and not (lnm.startswith("layers/") and not lnm.startswith("layers/cin_")):
            continue
        raw = read_member(lpak, info)
        if not any(k in raw.lower() for k in (b"rosa_", b"flowergarden", b"wild_flowers", b"papaver", b"calendula", b"trifolium")):
            continue
        txt = raw.decode("utf-8", "ignore")
        for m in re.finditer(r'<(?:Entity|Object) [^>]*Pos="([0-9eE.+,-]+)"[^>]*>.{0,550}', txt, re.S):
            snip = m.group(0)
            open_tag = snip.split(">", 1)[0]
            low_tag = snip.lower()
            if "herbs_pouch" in low_tag or "no_blossoms" in low_tag:
                continue
            parts = [float(v) for v in m.group(1).split(",") if v]
            if len(parts) < 3:
                continue
            px, py, pz = parts[0], parts[1], parts[2]
            sc = 1.0
            sm = SCALE_RE.search(open_tag)
            if sm:
                sp = [float(v) for v in sm.group(1).split(",") if v]
                if sp:
                    sc = max(0.45, min(1.75, sp[0]))
            # CryEngine XML `Rotate="w,x,y,z"` (note w first in Sandbox XML!)
            qx, qy, qz, qw = 0.0, 0.0, 0.0, 1.0
            rm = ROT_RE.search(open_tag)
            if rm:
                rp = [float(v) for v in rm.group(1).split(",") if v]
                if len(rp) == 4:
                    qw, qx, qy, qz = rp[0], rp[1], rp[2], rp[3]
                    qn = math.sqrt(qx*qx + qy*qy + qz*qz + qw*qw)
                    if qn > 1e-4:
                        qx, qy, qz, qw = qx/qn, qy/qn, qz/qn, qw/qn
            if "flowergarden" in low_tag:
                bx_cell, by_cell = int(px // BUCKET_M), int(py // BUCKET_M)
                buckets[(bx_cell, by_cell)].append((5.20, "G", px, py, pz + 0.55, 0.0))
            else:
                for st, (code, prio, blooms, _mn, _lsp) in PLANT_SPECS.items():
                    if f"/{st}.cgf" in low_tag or f'name="{st}' in low_tag:
                        lx, ly, lz = blooms[0]
                        dx, dy, dz = quat_rot(qx, qy, qz, qw, lx * sc, ly * sc, lz * sc)
                        wx, wy, wz = px + dx, py + dy, pz + max(0.15, dz)
                        bx_cell, by_cell = int(wx // BUCKET_M), int(wy // BUCKET_M)
                        buckets[(bx_cell, by_cell)].append((5.20, code, wx, wy, wz, 0.0))
                        break

    rows = []
    for bkey in sorted(buckets):
        raw_cands = buckets[bkey]
        # Reject stray subterranean brush strokes >20 m below the surface elevation of this 24 m cell
        top_z_ref = max(r[4] for r in raw_cands)
        cands = sorted([r for r in raw_cands if r[4] >= top_z_ref - 20.0], key=lambda r: -r[0])
        chosen = []
        used_codes = set()
        for allow_dup in (False, True):
            for _sc, code, x, y, tz, bk in cands:
                if len(chosen) >= MAX_PER_BUCKET:
                    break
                if not allow_dup and code in used_codes:
                    continue
                if any((x - ox) ** 2 + (y - oy) ** 2 < MIN_APART_M ** 2 for (_oc, ox, oy, _otz, _obk) in chosen):
                    continue
                chosen.append((code, x, y, tz, bk))
                used_codes.add(code)
            if len(chosen) >= MAX_PER_BUCKET:
                break
        for code, x, y, tz, bk in chosen:
            if bk >= 0.002:
                rows.append(f"{code} {x:.2f} {y:.2f} {tz:.2f} {bk:.3f}")
            else:
                rows.append(f"{code} {x:.2f} {y:.2f} {tz:.2f}")
    out[level] = rows

print("BFLY_JSON_BEGIN")
print(json.dumps(out))
print("BFLY_JSON_END")
'''


def write_lua(rows_by_level: dict[str, list[str]], exact_tops: bool) -> None:
    lua_lines = [
        "-- Auto-generated by tools/build_butterfly_flowers.py from KCD2 merged-mesh wildflower blooms.",
        f"-- exactTops={str(exact_tops).lower()}: each row is `<plantCode> <bloomX> <bloomY> <{'bloomZ' if exact_tops else 'groundZ'}> [bendK]`.",
        "MoonshineButterflyFlowers = {",
        f"\texactTops = {'true' if exact_tops else 'false'},",
        "\tlifts = {",
    ]
    seen_codes: dict[str, float] = {}
    for _stem, (code, _prio, blooms, _min_n, _lsp) in PLANT_SPECS.items():
        if code not in seen_codes:
            seen_codes[code] = round(blooms[0][2] * 0.85, 2)
    for code in sorted(seen_codes):
        lua_lines.append(f'\t\t["{code}"] = {seen_codes[code]:.2f},')
    lua_lines.append("\t},")

    total = 0
    for lv in ("kutnohorsko", "trosecko", "klaster"):
        rows = rows_by_level.get(lv, [])
        total += len(rows)
        print(f"{lv:12s}: {len(rows):5d} exact bloom perches")
        lua_lines.append(f"\t{lv} = [[")
        lua_lines.extend(rows)
        lua_lines.append("]],")
    lua_lines.append("}")
    OUT_LUA.parent.mkdir(parents=True, exist_ok=True)
    text = "\n".join(lua_lines) + "\n"
    OUT_LUA.write_text(text, encoding="utf-8", newline="\n")
    print(f"wrote {OUT_LUA.relative_to(REPO)} ({len(text)} bytes, {total} total perches)")


def extract_from_remote(host: str, game_dir: str) -> dict[str, list[str]]:
    py_body = (
        "import math\n"
        f"_GAME_DIR = {game_dir!r}\n"
        f"_SPECS_JSON = {json.dumps(PLANT_SPECS)!r}\n"
        f"_BUCKET_M = {str(BUCKET_M)!r}\n"
        f"_MAX_PER = {str(MAX_PER_BUCKET)!r}\n"
        f"_MIN_APART = {str(MIN_APART_M)!r}\n"
        "import sys; sys.argv = ['extract', _GAME_DIR, _SPECS_JSON, _BUCKET_M, _MAX_PER, _MIN_APART]\n"
        + REMOTE_EXTRACT_PY
    )
    ps = (
        "$py = (Get-ChildItem 'C:\\Blender*\\*\\*\\python\\bin\\python.exe','C:\\Users\\*\\AppData\\Local\\Programs\\Python\\Python*\\python.exe' -ErrorAction SilentlyContinue | Select-Object -First 1).FullName\n"
        "if (-not $py) { $py = (Get-Command python -ErrorAction SilentlyContinue).Source }\n"
        "$script = @'\n"
        + py_body
        + "\n'@\n"
        "$script | & $py -\n"
    )
    proc = subprocess.run(
        [str(REPO / "scripts/ps_stdin.sh"), host],
        input=ps,
        text=True,
        capture_output=True,
        check=True,
    )
    out = proc.stdout
    if "BFLY_JSON_BEGIN" not in out:
        raise RuntimeError(f"Remote extraction failed:\nSTDOUT:\n{out[:1200]}\nSTDERR:\n{proc.stderr[:1200]}")
    s = out.index("BFLY_JSON_BEGIN") + len("BFLY_JSON_BEGIN")
    e = out.index("BFLY_JSON_END")
    return json.loads(out[s:e].strip())


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--remote", default=None, help="SSH host (e.g. wl1/wl2) to decode exact flower blooms from terrain.pak")
    ap.add_argument("--game-dir", default=r"C:\KCD2", help="Game root on --remote")
    args = ap.parse_args()

    if args.remote:
        rows_by_level = extract_from_remote(args.remote, args.game_dir)
        write_lua(rows_by_level, exact_tops=True)
        return

    if not HERBS_JSON.is_file():
        raise SystemExit(f"missing {HERBS_JSON}")
    data = json.loads(HERBS_JSON.read_text(encoding="utf-8"))
    by_level_bucket: dict[str, dict[tuple[int, int], list[tuple[float, str, float, float, float]]]] = {
        "kutnohorsko": defaultdict(list),
        "trosecko": defaultdict(list),
        "klaster": defaultdict(list),
    }
    for g in data.get("groups", []):
        lv = g.get("level")
        stem = g.get("stem")
        if lv not in by_level_bucket or stem not in PLANT_SPECS:
            continue
        code, prio, _blooms, _min_n, _lsp = PLANT_SPECS[stem]
        for cx, cy, cz, cnt in g.get("cells", []):
            if cnt < 6:
                continue
            bx, by = int(cx // BUCKET_M), int(cy // BUCKET_M)
            score = prio * math.log1p(cnt)
            by_level_bucket[lv][(bx, by)].append((score, code, cx + 2.0, cy + 2.0, cz))

    rows_by_level = {}
    for lv in ("kutnohorsko", "trosecko", "klaster"):
        rows = []
        for bkey in sorted(by_level_bucket[lv]):
            cands = sorted(by_level_bucket[lv][bkey], key=lambda r: -r[0])[:MAX_PER_BUCKET]
            for _sc, code, x, y, z in cands:
                rows.append(f"{code} {x:.1f} {y:.1f} {z:.2f}")
        rows_by_level[lv] = rows
    write_lua(rows_by_level, exact_tops=False)


if __name__ == "__main__":
    main()
