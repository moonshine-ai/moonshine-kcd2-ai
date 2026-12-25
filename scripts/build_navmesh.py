#!/usr/bin/env python3
"""Build the level's Recast/Detour navmesh override for St. Barbara's walled cathedral yard.

Vanilla Data/Levels/kutnohorsko/recast.pak omits 46 16m x 16m Detour tiles inside the
walled construction enclosure around St. Barbara's Cathedral (tx = 164..171, ty = 41..49),
preventing NPCs and Mutt from pathing inside the yard even when Henry climbs over the SE
wall. Retail WHGame.dll compiles out wh_ai_RebuildNavmesh (c2 00 00), but level paks under
Mods/<modid>/Data/Levels/<level>/*.pak mount at data\\levels\\<level>\\ after recast.pak and
override recast/rdnavmesh_1.{hdr,nav} cleanly.

Like build_scheduler.py and build_mouthpak.py, the base recast.pak belongs to the target
game install and must never be committed to git. Instead, this script reads the compact
1.0m physics-raycast scan stored in mod/assets/navmesh/kutnohorsko_st_barbara.txt,
synthesizes Detour v14 ('DNAV', 0x444E4156) ground tiles for the 46 missing tiles plus
non-overlapping border stitching layers on adjacent perimeter tiles, rebuilds contiguous
(ty, tx)-sorted rdnavmesh_1.{hdr,nav} streams, and writes a ZIP_STORED pak with no extra
fields.

    scripts/build_navmesh.py --game '/path/to/KingdomComeDeliverance2' \\
        --out out/Data/Levels/kutnohorsko/moonshine_navmesh.pak
    scripts/build_navmesh.py --recast /tmp/recast.pak --scan mod/assets/navmesh/kutnohorsko_st_barbara.txt \\
        --out /tmp/moonshine_navmesh.pak
"""
from __future__ import annotations

import argparse
import re
import struct
import sys
import zipfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_LEVEL = "kutnohorsko"
DEFAULT_SCAN = ROOT / "mod/assets/navmesh/kutnohorsko_st_barbara.txt"
HDR_IN_PAK = "recast/rdnavmesh_1.hdr"
NAV_IN_PAK = "recast/rdnavmesh_1.nav"
DNAV_MAGIC = 0x444E4156
DNAV_VERSION = 14


def parse_scan_file(scan_path: Path) -> tuple[dict[tuple[int, int], float], set[tuple[int, int]], set[tuple[int, int]]]:
    """Parse lattice heights Z[(gx, gy)], walkability mask WALK[(gx, gy)], and missing tile coords."""
    z_lat: dict[tuple[int, int], float] = {}
    cell_ok: set[tuple[int, int]] = set()
    missing_tiles: set[tuple[int, int]] = set()

    pat_tile = re.compile(r"(?:BRIDGE catscan )?TILE (\d+) (\d+) (\d+) (\d+)")
    pat_vert = re.compile(r"(?:BRIDGE catscan )?VROW (\d+) (\d+) ([0-9a-fA-F]+)")
    pat_cell = re.compile(r"(?:BRIDGE catscan )?CROW (\d+) (\d+) ([0-9a-fA-F]+)")

    for raw in scan_path.read_text(encoding="utf-8", errors="replace").splitlines():
        line = raw.strip()
        if not line or line.startswith("#"):
            continue
        m = pat_tile.search(line)
        if m:
            tx, ty, is_missing, _ = map(int, m.groups())
            if is_missing == 1:
                missing_tiles.add((tx, ty))
            continue
        m = pat_vert.search(line)
        if m:
            gx0, gy, hex_str = int(m.group(1)), int(m.group(2)), m.group(3)
            for i in range(0, len(hex_str), 4):
                code = int(hex_str[i : i + 4], 16)
                if code > 0:
                    z_lat[(gx0 + i // 4, gy)] = 25.0 + code / 200.0
            continue
        m = pat_cell.search(line)
        if m:
            gx0, gy, hex_str = int(m.group(1)), int(m.group(2)), m.group(3)
            for i, ch in enumerate(hex_str):
                bits = int(ch, 16)
                for b in range(4):
                    if bits & (1 << b):
                        cell_ok.add((gx0 + i * 4 + b, gy))

    if not z_lat or not cell_ok or not missing_tiles:
        raise SystemExit(
            f"invalid or empty navmesh scan {scan_path} "
            f"(verts={len(z_lat)}, cells={len(cell_ok)}, missing_tiles={len(missing_tiles)})"
        )
    return z_lat, cell_ok, missing_tiles


def quantize(val: float, vmin: float, vmax: float, max_q: int) -> int:
    span = vmax - vmin
    if span <= 1e-6:
        return 0
    t = (val - vmin) / span
    return max(0, min(max_q, int(round(t * max_q))))


def pack_vertex(
    x: float,
    y: float,
    z: float,
    bmin: tuple[float, float, float],
    bmax: tuple[float, float, float],
) -> int:
    """Pack a CryEngine Z-up vertex into KCD2's 11/11/10-bit uint32 format."""
    qx = quantize(x, bmin[0], bmax[0], 2047)
    qy = quantize(y, bmin[1], bmax[1], 2047)
    qz = quantize(z, bmin[2], bmax[2], 1023)
    return (qx << 21) | (qy << 10) | qz


def decode_existing_tile_polys_2d(layer_blobs: list[bytes]) -> list[list[tuple[float, float, float]]]:
    """Decode ground polygons from existing border tile layers to avoid overlapping street navmesh."""
    polys_out: list[list[tuple[float, float, float]]] = []
    for b in layer_blobs:
        if len(b) < 112:
            continue
        h = struct.unpack_from("<17i11f", b, 0)
        pc, packed_vc, offcon = h[6], h[8], h[15]
        bmin, bmax = h[21:24], h[24:27]
        verts: list[tuple[float, float, float]] = []
        for vi in range(packed_vc):
            u = struct.unpack_from("<I", b, 112 + vi * 4)[0]
            vx = bmin[0] + ((u >> 21) & 0x7FF) / 2047.0 * (bmax[0] - bmin[0])
            vy = bmin[1] + ((u >> 10) & 0x7FF) / 2047.0 * (bmax[1] - bmin[1])
            vz = bmin[2] + (u & 0x3FF) / 1023.0 * (bmax[2] - bmin[2])
            verts.append((vx, vy, vz))
        poff = 112 + 4 * packed_vc
        ground_pc = pc - offcon
        for pi in range(ground_pc):
            if poff + (pi + 1) * 28 > len(b):
                break
            pv = struct.unpack_from("<6H", b, poff + pi * 28)
            pvc = b[poff + pi * 28 + 25]
            if 3 <= pvc <= 6 and all(idx < len(verts) for idx in pv[:pvc]):
                polys_out.append([verts[idx] for idx in pv[:pvc]])
    return polys_out


def point_in_cw_poly_xy(px: float, py: float, poly: list[tuple[float, float, float]], margin: float = 0.25) -> bool:
    xs = [p[0] for p in poly]
    ys = [p[1] for p in poly]
    if px < min(xs) - margin or px > max(xs) + margin or py < min(ys) - margin or py > max(ys) + margin:
        return False
    n = len(poly)
    for i in range(n):
        x0, y0, _ = poly[i]
        x1, y1, _ = poly[(i + 1) % n]
        dx, dy = x1 - x0, y1 - y0
        ln = (dx * dx + dy * dy) ** 0.5
        if ln < 1e-6:
            continue
        out_dist = (-(px - x0) * dy + (py - y0) * dx) / ln
        if out_dist > margin:
            return False
    return True


def build_tile_blob(
    tx: int,
    ty: int,
    layer: int,
    z_lat: dict[tuple[int, int], float],
    cell_ok: set[tuple[int, int]],
    existing_polys: list[list[tuple[float, float, float]]] | None = None,
) -> bytes | None:
    """Build one Detour v14 ('DNAV') tile layer covering [tx*16..(tx+1)*16] x [ty*16..(ty+1)*16]."""
    gx0, gy0 = tx * 16, ty * 16

    valid_cells: list[tuple[int, int]] = []
    for iy in range(16):
        for ix in range(16):
            gx, gy = gx0 + ix, gy0 + iy
            if (gx, gy) not in cell_ok:
                continue
            corners = [(gx, gy), (gx, gy + 1), (gx + 1, gy + 1), (gx + 1, gy)]
            if not all(c in z_lat for c in corners):
                continue
            zs = [z_lat[c] for c in corners]
            if max(zs) - min(zs) > 0.85:
                continue
            if existing_polys:
                cx, cy, cz = gx + 0.5, gy + 0.5, sum(zs) * 0.25
                if any(
                    abs(cz - sum(p[2] for p in ep) / len(ep)) < 2.0
                    and point_in_cw_poly_xy(cx, cy, ep, margin=0.20)
                    for ep in existing_polys
                ):
                    continue
            valid_cells.append((ix, iy))

    if not valid_cells:
        return None

    vert_index: dict[tuple[int, int], int] = {}
    verts_xyz: list[tuple[float, float, float]] = []

    def get_vi(gx: int, gy: int) -> int:
        idx = vert_index.get((gx, gy))
        if idx is None:
            idx = len(verts_xyz)
            vert_index[(gx, gy)] = idx
            verts_xyz.append((float(gx), float(gy), z_lat[(gx, gy)]))
        return idx

    # Clockwise in XY: SW -> NW -> NE -> SE; split non-planar quads into 2 CW triangles.
    polys: list[list[int]] = []
    for ix, iy in valid_cells:
        gx, gy = gx0 + ix, gy0 + iy
        v_sw = get_vi(gx, gy)
        v_nw = get_vi(gx, gy + 1)
        v_ne = get_vi(gx + 1, gy + 1)
        v_se = get_vi(gx + 1, gy)

        z_sw, z_nw = z_lat[(gx, gy)], z_lat[(gx, gy + 1)]
        z_ne, z_se = z_lat[(gx + 1, gy + 1)], z_lat[(gx + 1, gy)]
        if abs((z_sw + z_ne) - (z_nw + z_se)) > 0.06:
            polys.append([v_sw, v_nw, v_ne])
            polys.append([v_sw, v_ne, v_se])
        else:
            polys.append([v_sw, v_nw, v_ne, v_se])

    edge_owner: dict[tuple[int, int], tuple[int, int]] = {}
    for pi, pv in enumerate(polys):
        n = len(pv)
        for ei in range(n):
            a, b = pv[ei], pv[(ei + 1) % n]
            edge_owner[(a, b)] = (pi, ei)

    poly_neis: list[list[int]] = [[0] * 6 for _ in range(len(polys))]
    int_edges = 0
    ext_edges = 0
    bx0, by0 = float(gx0), float(gy0)
    bx1, by1 = float(gx0 + 16), float(gy0 + 16)

    for pi, pv in enumerate(polys):
        n = len(pv)
        for ei in range(n):
            a, b = pv[ei], pv[(ei + 1) % n]
            opp = edge_owner.get((b, a))
            if opp is not None:
                poly_neis[pi][ei] = opp[0] + 1
                int_edges += 1
            else:
                xa, ya, _ = verts_xyz[a]
                xb, yb, _ = verts_xyz[b]
                if abs(xa - bx1) < 1e-4 and abs(xb - bx1) < 1e-4:
                    poly_neis[pi][ei] = 0x8000  # +X
                    ext_edges += 1
                elif abs(ya - by1) < 1e-4 and abs(yb - by1) < 1e-4:
                    poly_neis[pi][ei] = 0x8002  # +Y
                    ext_edges += 1
                elif abs(xa - bx0) < 1e-4 and abs(xb - bx0) < 1e-4:
                    poly_neis[pi][ei] = 0x8004  # -X
                    ext_edges += 1
                elif abs(ya - by0) < 1e-4 and abs(yb - by0) < 1e-4:
                    poly_neis[pi][ei] = 0x8006  # -Y
                    ext_edges += 1

    zs_all = [v[2] for v in verts_xyz]
    z_min = min(zs_all)
    z_max = max(max(zs_all), z_min + 0.08)
    bmin = (bx0, by0, z_min)
    bmax = (bx1, by1, z_max)

    pc = len(polys)
    vc = len(verts_xyz)
    hdr = struct.pack(
        "<17i11f",
        DNAV_MAGIC,
        DNAV_VERSION,
        tx,
        ty,
        layer,
        0,
        pc,
        vc,
        vc,
        int_edges + 2,
        max(4, ext_edges * 2 + 4),
        0,
        0,
        0,
        0,
        0,
        pc,
        1.76,
        0.32,
        0.32,
        0.8,
        bmin[0],
        bmin[1],
        bmin[2],
        bmax[0],
        bmax[1],
        bmax[2],
        12.5,
    )

    v_buf = bytearray()
    for vx, vy, vz in verts_xyz:
        v_buf += struct.pack("<I", pack_vertex(vx, vy, vz, bmin, bmax))

    p_buf = bytearray()
    for pi, pv in enumerate(polys):
        padded_v = pv + [0] * (6 - len(pv))
        p_buf += struct.pack(
            "<6H6HBBBB",
            *padded_v,
            *poly_neis[pi],
            1,
            len(pv),
            0,
            1,
        )

    return bytes(hdr) + bytes(v_buf) + bytes(p_buf)


def verify_streams(hdr_bytes: bytes, nav_bytes: bytes) -> tuple[int, int]:
    """Validate sorted (ty, tx) indexing, contiguous zero-gap offsets, and DNAV headers."""
    if len(hdr_bytes) % 4 != 0 or len(nav_bytes) < 60:
        raise SystemExit("corrupt navmesh output buffer")
    arr = struct.unpack("<" + "I" * (len(hdr_bytes) // 4), hdr_bytes)
    idx = 0
    expected_off = 60
    prev_key: tuple[int, int] | None = None
    tiles = 0
    layers = 0
    while idx < len(arr):
        tx, ty, off, nl = arr[idx], arr[idx + 1], arr[idx + 2], arr[idx + 3]
        idx += 4
        sizes = arr[idx : idx + nl]
        idx += nl
        key = (ty, tx)
        if prev_key is not None and key <= prev_key:
            raise SystemExit(f"rdnavmesh_1.hdr out of (ty, tx) order at {key} after {prev_key}")
        prev_key = key
        if off != expected_off:
            raise SystemExit(f"non-contiguous tile offset {off} != {expected_off} at tile ({tx}, {ty})")
        for sz in sizes:
            magic, ver = struct.unpack_from("<2I", nav_bytes, expected_off)
            if magic != DNAV_MAGIC or ver != DNAV_VERSION:
                raise SystemExit(f"bad DNAV header magic={magic:#x} ver={ver} at tile ({tx}, {ty})")
            expected_off += sz
            layers += 1
        tiles += 1
    if expected_off != len(nav_bytes):
        raise SystemExit(f"trailing bytes in rdnavmesh_1.nav ({expected_off} != {len(nav_bytes)})")
    header_layers = struct.unpack_from("<I", nav_bytes, 56)[0]
    if header_layers != layers:
        raise SystemExit(f"totalLayerCount mismatch ({header_layers} != {layers})")
    return tiles, layers


def write_pak(path: Path, members: dict[str, bytes]) -> None:
    """Write a CryEngine-compliant ZIP_STORED pak with DOS epoch and zero extra fields."""
    path.parent.mkdir(parents=True, exist_ok=True)
    with zipfile.ZipFile(path, "w") as z:
        for name in sorted(members):
            info = zipfile.ZipInfo(name, (1980, 1, 1, 0, 0, 0))
            info.compress_type = zipfile.ZIP_STORED
            info.create_system = 0
            info.extra = b""
            z.writestr(info, members[name], compress_type=zipfile.ZIP_STORED)


def build(recast_pak: Path, scan_path: Path, out_pak: Path) -> None:
    if not recast_pak.is_file():
        raise SystemExit(f"missing base recast.pak: {recast_pak}")
    if not scan_path.is_file():
        raise SystemExit(f"missing navmesh scan file: {scan_path}")

    z_lat, cell_ok, missing_tiles = parse_scan_file(scan_path)

    with zipfile.ZipFile(recast_pak, "r") as rz:
        hb = rz.read(HDR_IN_PAK)
        nb = rz.read(NAV_IN_PAK)

    arr = struct.unpack("<" + "I" * (len(hb) // 4), hb)
    idx = 0
    tile_blobs: dict[tuple[int, int], list[bytes]] = {}
    while idx < len(arr):
        tx, ty, off, nl = arr[idx], arr[idx + 1], arr[idx + 2], arr[idx + 3]
        idx += 4
        ls = arr[idx : idx + nl]
        idx += nl
        blobs = []
        cur = off
        for sz in ls:
            blobs.append(nb[cur : cur + sz])
            cur += sz
        tile_blobs[(tx, ty)] = blobs

    border_tiles: set[tuple[int, int]] = set()
    for mtx, mty in missing_tiles:
        for dx in (-1, 0, 1):
            for dy in (-1, 0, 1):
                nb_t = (mtx + dx, mty + dy)
                if nb_t not in missing_tiles:
                    border_tiles.add(nb_t)

    added_missing = 0
    added_border = 0

    for tx, ty in sorted(missing_tiles):
        if (tx, ty) in tile_blobs:
            # If a future game patch populates a previously missing tile, treat it as a border merge instead.
            border_tiles.add((tx, ty))
            continue
        blob = build_tile_blob(tx, ty, 0, z_lat, cell_ok, existing_polys=None)
        if blob is not None:
            tile_blobs[(tx, ty)] = [blob]
            added_missing += 1

    for tx, ty in sorted(border_tiles):
        if (tx, ty) not in tile_blobs:
            continue
        existing_layers = tile_blobs[(tx, ty)]
        existing_polys = decode_existing_tile_polys_2d(existing_layers)
        blob = build_tile_blob(tx, ty, len(existing_layers), z_lat, cell_ok, existing_polys=existing_polys)
        if blob is not None:
            tile_blobs[(tx, ty)] = existing_layers + [blob]
            added_border += 1

    if added_missing + added_border == 0:
        raise SystemExit("build_navmesh produced 0 added tiles/layers")

    new_nav = bytearray(nb[:60])
    hdr_u32: list[int] = []
    total_layers = 0

    for tx, ty in sorted(tile_blobs.keys(), key=lambda t: (t[1], t[0])):
        blobs = tile_blobs[(tx, ty)]
        off = len(new_nav)
        sizes = [len(bl) for bl in blobs]
        for bl in blobs:
            new_nav += bl
        hdr_u32.extend([tx, ty, off, len(sizes), *sizes])
        total_layers += len(sizes)

    struct.pack_into("<I", new_nav, 56, total_layers)
    new_hb = struct.pack("<" + "I" * len(hdr_u32), *hdr_u32)
    new_nav_bytes = bytes(new_nav)

    tiles, layers = verify_streams(new_hb, new_nav_bytes)
    write_pak(out_pak, {HDR_IN_PAK: new_hb, NAV_IN_PAK: new_nav_bytes})
    print(
        f"  {out_pak}: +{added_missing} tiles, +{added_border} border layers "
        f"({tiles} tiles, {layers} layers, {out_pak.stat().st_size / 1e6:.1f} MB)",
        file=sys.stderr,
    )


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--level", default=DEFAULT_LEVEL, help="level directory name (default: kutnohorsko)")
    ap.add_argument("--scan", type=Path, default=DEFAULT_SCAN, help="compact physics scan file")
    ap.add_argument("--recast", type=Path, help="base recast.pak path")
    ap.add_argument("--game", help="KCD2 install root (reads Data/Levels/<level>/recast.pak)")
    ap.add_argument("--out", type=Path, required=True, help="output pak path")
    args = ap.parse_args()

    if args.recast:
        recast_pak = args.recast
    elif args.game:
        recast_pak = Path(args.game).expanduser() / "Data" / "Levels" / args.level / "recast.pak"
    else:
        raise SystemExit("--game or --recast is required")

    build(recast_pak, args.scan, args.out)


if __name__ == "__main__":
    main()
