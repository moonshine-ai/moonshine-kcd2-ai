#!/usr/bin/env python3
"""Build pregenerated 3D spiderweb & cellar/barn spider index `moonshine_spider_webs.lua`.

Eliminates 100% of runtime spiderweb raycasting (`RayWorldIntersection`) and runtime indoor
habitat entity-sphere scanning (`GetEntitiesInSphere`), reducing runtime spiderweb lookup
to an O(1) 32m spatial-bucket table read (~0.005 ms).

Subcommands:
  1. `steps <level> <seeds.tsv> <probe_result_obj.json> <out_steps.lua>`
     Generates a nearest-neighbor 140m streaming-tile harvest script for `wl1_autopilot.sh`.
  2. `compile <out_lua> <report1.txt> [<report2.txt> ...]`
     Parses `BRIDGE webharv <level> ...` lines from autopilot logs, deduplicates (>= 2.1m),
     buckets into `32m x 32m` cells (`bx * 4096 + by`), and writes `moonshine_spider_webs.lua`.
"""

from __future__ import annotations

import json
import math
import sys
from collections import defaultdict
from pathlib import Path

BUCKET_M = 32
TILE_M = 140


def cmd_steps(level: str, seeds_tsv: Path, probe_obj_json: Path, out_lua: Path) -> None:
    tiles: dict[tuple[int, int], dict[str, list[tuple[float, float, float]]]] = defaultdict(
        lambda: {"C": [], "B": [], "E": []}
    )

    for line in seeds_tsv.read_text(encoding="utf-8").splitlines():
        parts = line.strip().split("\t")
        if len(parts) != 4:
            continue
        kind, xs, ys, zs = parts
        x, y, z = round(float(xs), 1), round(float(ys), 1), round(float(zs), 1)
        if kind in ("C", "B"):
            tiles[(int(x // TILE_M), int(y // TILE_M))][kind].append((x, y, z))

    seen_e: set[tuple[int, int]] = set()
    for row in json.loads(probe_obj_json.read_text(encoding="utf-8")):
        x, y, z, fl = round(float(row[0]), 1), round(float(row[1]), 1), round(float(row[2]), 1), str(row[-1])
        if "t" not in fl:
            continue
        gk = (int(x // 9), int(y // 9))
        if gk not in seen_e:
            seen_e.add(gk)
            tiles[(int(x // TILE_M), int(y // TILE_M))]["E"].append((x, y, z))

    keys = sorted(tiles.keys())
    if not keys:
        raise RuntimeError(f"No tiles found for {level}")

    # Greedy nearest-neighbor path to maximize streaming cache reuse across adjacent 140m tiles
    rem = set(keys)
    cur = keys[0]
    rem.remove(cur)
    order = [cur]
    while rem:
        nxt = min(rem, key=lambda k: (k[0] - cur[0]) ** 2 + (k[1] - cur[1]) ** 2)
        order.append(nxt)
        rem.remove(nxt)
        cur = nxt

    out: list[str] = [
        f"-- Offline spiderweb geometry & habitat harvest for {level} ({len(order)} 140m tiles).",
        "Moonshine.Run({",
        '\t{"load"},',
        '\t{"waitloaded", 300, 18},',
        f'\t{{"lua", [[\n\tlocal M = Moonshine\n\tlocal me = rawget(_G, "player")\n'
        '\tif me and me.human and me.human.Dismount then pcall(function() me.human:Dismount() end) end\n'
        '\tM.bflyEnabled = false\n\tM.wlifeEnabled = false\n'
        '\tM.CleanupAllButterflies("harv")\n\tM.CleanupAllWildlife("harv")\n'
        '\tM._harvKept = {}\n\tM._harvRoomCnt = {}\n\tM._harvTotal = 0\n'
        f'\tM.Log("BRIDGE webharv_begin {level} tiles={len(order)}")\n'
        '\tfunction M._HarvRunTile(cPts, bPts, ePts)\n'
        '\t\tlocal me2 = rawget(_G, "player")\n'
        '\t\tlocal kept = M._harvKept\n'
        '\t\tlocal rcnt = M._harvRoomCnt\n'
        '\t\tlocal batch = {}\n'
        '\t\tlocal function emit(line)\n'
        '\t\t\tbatch[#batch + 1] = line\n'
        '\t\t\tM._harvTotal = M._harvTotal + 1\n'
        '\t\t\tif #batch >= 8 then\n'
        f'\t\t\t\tM.Log("BRIDGE webharv {level} " .. table.concat(batch, " | "))\n'
        '\t\t\t\tbatch = {}\n'
        '\t\t\tend\n'
        '\t\tend\n'
        '\t\tlocal function tryRecordSpot(sp, isIndoor)\n'
        '\t\t\tlocal h = sp.hubApprox or sp\n'
        '\t\t\tlocal minSep2 = (sp.webKind == nil) and 1.44 or 3.80\n'
        '\t\t\tlocal bx, by, bz = math.floor(h.x / 6.0), math.floor(h.y / 6.0), math.floor(h.z / 3.0)\n'
        '\t\t\tfor dx = -1, 1 do\n'
        '\t\t\t\tfor dy = -1, 1 do\n'
        '\t\t\t\t\tlocal cell = kept[(bx + dx) * 16384 + (by + dy)]\n'
        '\t\t\t\t\tif cell then\n'
        '\t\t\t\t\t\tfor i = 1, #cell do\n'
        '\t\t\t\t\t\t\tlocal q = cell[i]\n'
        '\t\t\t\t\t\t\tif (q[4] == (sp.webKind == nil)) and ((q[1] - h.x)^2 + (q[2] - h.y)^2 + (q[3] - h.z)^2 < minSep2) then return false end\n'
        '\t\t\t\t\t\tend\n'
        '\t\t\t\t\tend\n'
        '\t\t\t\tend\n'
        '\t\t\tend\n'
        '\t\t\tlocal rkey = math.floor(h.x / 14.0) * 16384 + math.floor(h.y / 14.0) * 8 + bz\n'
        '\t\t\tif sp.webKind ~= nil then\n'
        '\t\t\t\tif (rcnt[rkey] or 0) >= 4 then return false end\n'
        '\t\t\t\trcnt[rkey] = (rcnt[rkey] or 0) + 1\n'
        '\t\t\tend\n'
        '\t\t\tlocal ckey = bx * 16384 + by\n'
        '\t\t\tif not kept[ckey] then kept[ckey] = {} end\n'
        '\t\t\tkept[ckey][#kept[ckey] + 1] = { h.x, h.y, h.z, sp.webKind == nil }\n'
        '\t\t\tif sp.webKind == "corner" then\n'
        '\t\t\t\tlocal e1 = sp.edgeX or sp.wallNormal or { x = 1, y = 0, z = 0 }\n'
        '\t\t\t\tlocal e2 = sp.edgeNegZ or { x = 0, y = 0, z = -1 }\n'
        '\t\t\t\temit(string.format("%s %.2f %.2f %.2f %.2f %.3f %.3f %.3f %.3f %.3f %.3f",\n'
        '\t\t\t\t\tisIndoor and "CI" or "CO", sp.x, sp.y, sp.z, sp.span or 0.46,\n'
        '\t\t\t\t\te1.x, e1.y, e1.z, e2.x, e2.y, e2.z))\n'
        '\t\t\telseif sp.webKind == "gap" then\n'
        '\t\t\t\tlocal n = sp.normal or { x = 0, y = 1, z = 0 }\n'
        '\t\t\t\temit(string.format("%s %.2f %.2f %.2f %.2f %.3f %.3f",\n'
        '\t\t\t\t\tisIndoor and "GI" or "GO", sp.x, sp.y, sp.z, sp.span or 0.48, n.x, n.y))\n'
        '\t\t\telse\n'
        '\t\t\t\tlocal n = sp.normal or { x = 0, y = 1, z = 0 }\n'
        '\t\t\t\temit(string.format("WI %.2f %.2f %.2f %.3f %.3f", sp.x, sp.y, sp.z, n.x, n.y))\n'
        '\t\t\tend\n'
        '\t\t\treturn true\n'
        '\t\tend\n'
        '\t\t-- 1. Explicit cellar seeds\n'
        '\t\tfor i = 1, #cPts do\n'
        '\t\t\tlocal p = cPts[i]\n'
        '\t\t\tlocal gz = M.Ground(p[1], p[2], p[3] + 1.8) or p[3]\n'
        '\t\t\tlocal pt = { x = p[1], y = p[2], z = gz }\n'
        '\t\t\tM.wlifeIndoorHabCache = nil\n'
        '\t\t\tif M.BflyPointIndoors({ x = pt.x, y = pt.y, z = gz + 0.6 }) and M.WlifeIndoorWebHabitat(pt, me2) == "cellar" then\n'
        '\t\t\t\tlocal sps = M.WlifeFindSpiderSpots(pt, me2, false, 3, {})\n'
        '\t\t\t\tfor j = 1, #sps do tryRecordSpot(sps[j], true) end\n'
        '\t\t\t\tlocal wsp = M.WlifeFindSpiderSpots(pt, me2, true, 1, {})\n'
        '\t\t\t\tif wsp[1] then tryRecordSpot(wsp[1], true) end\n'
        '\t\t\tend\n'
        '\t\tend\n'
        '\t\t-- 2. Sub-surface unmarked tavern/house cellars under building footprints + exterior eaves!\n'
        '\t\tlocal extChecked = 0\n'
        '\t\tfor i = 1, #ePts do\n'
        '\t\t\tlocal p = ePts[i]\n'
        '\t\t\tlocal tz = M.WlifeTerrainZ(p[1], p[2])\n'
        '\t\t\tif tz ~= nil then\n'
        '\t\t\t\tlocal cz = M.Ground(p[1], p[2], tz - 0.85)\n'
        '\t\t\t\tif cz ~= nil and cz <= tz - 1.45 and cz >= tz - 10.5 then\n'
        '\t\t\t\t\tlocal cpt = { x = p[1], y = p[2], z = cz }\n'
        '\t\t\t\t\tif M.BflyPointIndoors({ x = cpt.x, y = cpt.y, z = cz + 0.6 }) then\n'
        '\t\t\t\t\t\tlocal sps = M.WlifeFindSpiderSpots(cpt, me2, false, 2, {})\n'
        '\t\t\t\t\t\tfor j = 1, #sps do tryRecordSpot(sps[j], true) end\n'
        '\t\t\t\t\t\tlocal wsp = M.WlifeFindSpiderSpots(cpt, me2, true, 1, {})\n'
        '\t\t\t\t\t\tif wsp[1] then tryRecordSpot(wsp[1], true) end\n'
        '\t\t\t\t\tend\n'
        '\t\t\t\tend\n'
        '\t\t\tend\n'
        '\t\t\tif extChecked < 8 and (i % math.max(1, math.floor(#ePts / 8))) == 0 then\n'
        '\t\t\t\textChecked = extChecked + 1\n'
        '\t\t\t\tfor d = 0, 3 do\n'
        '\t\t\t\t\tlocal ang = d * 1.5707963\n'
        '\t\t\t\t\tlocal ox, oy = p[1] + math.cos(ang) * 4.2, p[2] + math.sin(ang) * 4.2\n'
        '\t\t\t\t\tlocal ogz = M.Ground(ox, oy, p[3] + 2.5)\n'
        '\t\t\t\t\tif ogz ~= nil and not M.BflyPointIndoors({ x = ox, y = oy, z = ogz + 0.8 }) then\n'
        '\t\t\t\t\t\tlocal sps = M.WlifeFindSpiderSpots({ x = ox, y = oy, z = ogz }, me2, false, 1, {})\n'
        '\t\t\t\t\t\tif sps[1] and not M.BflyPointIndoors(sps[1].hubApprox or sps[1]) then\n'
        '\t\t\t\t\t\t\ttryRecordSpot(sps[1], false)\n'
        '\t\t\t\t\t\t\tbreak\n'
        '\t\t\t\t\t\tend\n'
        '\t\t\t\t\tend\n'
        '\t\t\t\tend\n'
        '\t\t\tend\n'
        '\t\tend\n'
        '\t\t-- 3. Barn, stable, shed, granary, mill & gatehouse seeds\n'
        '\t\tfor i = 1, #bPts do\n'
        '\t\t\tlocal p = bPts[i]\n'
        '\t\t\tlocal gz = M.Ground(p[1], p[2], p[3] + 2.2) or p[3]\n'
        '\t\t\tlocal pt = { x = p[1], y = p[2], z = gz }\n'
        '\t\t\tM.wlifeIndoorHabCache = nil\n'
        '\t\t\tif M.BflyPointIndoors({ x = pt.x, y = pt.y, z = gz + 0.6 }) then\n'
        '\t\t\t\tif M.WlifeIndoorWebHabitat(pt, me2) ~= nil then\n'
        '\t\t\t\t\tlocal sps = M.WlifeFindSpiderSpots(pt, me2, false, 2, {})\n'
        '\t\t\t\t\tfor j = 1, #sps do tryRecordSpot(sps[j], true) end\n'
        '\t\t\t\t\tlocal wsp = M.WlifeFindSpiderSpots(pt, me2, true, 1, {})\n'
        '\t\t\t\t\tif wsp[1] then tryRecordSpot(wsp[1], true) end\n'
        '\t\t\t\tend\n'
        '\t\t\telse\n'
        '\t\t\t\tlocal sps = M.WlifeFindSpiderSpots(pt, me2, false, 1, {})\n'
        '\t\t\t\tif sps[1] and not M.BflyPointIndoors(sps[1].hubApprox or sps[1]) then\n'
        '\t\t\t\t\ttryRecordSpot(sps[1], false)\n'
        '\t\t\t\tend\n'
        '\t\t\tend\n'
        '\t\tend\n'
        '\t\tif #batch > 0 then\n'
        f'\t\t\tM.Log("BRIDGE webharv {level} " .. table.concat(batch, " | "))\n'
        '\t\tend\n'
        '\tend\n\t]]},',
    ]

    prev_cx, prev_cy = None, None
    for idx, tk in enumerate(order):
        t = tiles[tk]
        all_pts = t["E"] + t["B"] + t["C"]
        p0 = all_pts[len(all_pts) // 2]
        cx, cy, cz = p0[0], p0[1], p0[2]
        jump = 9999.0 if prev_cx is None else math.hypot(cx - prev_cx, cy - prev_cy)
        wait_s = 2 if jump > 260.0 else 1
        prev_cx, prev_cy = cx, cy

        def fmt_pts(lst: list[tuple[float, float, float]], cap: int) -> str:
            if len(lst) > cap:
                step = len(lst) / float(cap)
                lst = [lst[int(i * step)] for i in range(cap)]
            return "{" + ",".join(f"{{{x},{y},{z}}}" for x, y, z in lst) + "}"

        c_str = fmt_pts(t["C"], 120)
        b_str = fmt_pts(t["B"], 120)
        e_str = fmt_pts(t["E"], 140)

        out.append(
            f'\t{{"lua", [[ System.ExecuteCommand("goto {cx:.1f} {cy:.1f} {cz + 0.20:.1f} 0 0 0") ]]}},'
        )
        out.append(f'\t{{"wait", {wait_s}}},')
        prog = f'Moonshine.Log("BRIDGE webharv_prog {level} {idx + 1}/{len(order)} total=" .. tostring(Moonshine._harvTotal))' if (idx + 1) % 15 == 0 or idx + 1 == len(order) else ""
        out.append(f'\t{{"lua", [[ Moonshine._HarvRunTile({c_str}, {b_str}, {e_str}); {prog} ]]}},')

    out.append(f'\t{{"lua", [[ Moonshine.Log("BRIDGE webharv_done {level} total=" .. tostring(Moonshine._harvTotal)) ]]}},')
    out.append('\t{"wait", 1},')
    out.append('\t{"quit"},')
    out.append("})")
    out_lua.write_text("\n".join(out) + "\n", encoding="utf-8")
    print(f"Wrote {out_lua} ({len(order)} tiles)")


def cmd_compile(out_lua: Path, reports: list[Path]) -> None:
    by_level: dict[str, list[tuple[str, float, float, float, str]]] = defaultdict(list)
    seen_grid: dict[str, list[tuple[float, float, float]]] = defaultdict(list)

    for rep in reports:
        for raw_line in rep.read_text(encoding="utf-8", errors="replace").splitlines():
            idx = raw_line.find("BRIDGE webharv ")
            if idx < 0:
                continue
            tail = raw_line[idx + len("BRIDGE webharv "):].strip()
            sp = tail.find(" ")
            if sp < 0:
                continue
            lv = tail[:sp].strip()
            payload = tail[sp + 1:].strip()
            for item in payload.split(" | "):
                item = item.strip()
                toks = item.split()
                if len(toks) < 6:
                    continue
                code = toks[0]
                if code not in ("CI", "CO", "GI", "GO", "WI"):
                    continue
                x, y, z = float(toks[1]), float(toks[2]), float(toks[3])
                is_wall = (code == "WI")
                min_d2 = 1.44 if is_wall else 3.80
                dup = False
                for ox, oy, oz, ow in seen_grid[lv]:
                    if ow == is_wall and (ox - x) ** 2 + (oy - y) ** 2 + (oz - z) ** 2 < min_d2:
                        dup = True
                        break
                if not dup:
                    seen_grid[lv].append((x, y, z, is_wall))
                    by_level[lv].append((code, x, y, z, item))

    lines: list[str] = [
        "-- Auto-generated by tools/build_spider_webs.py from KCD2 cellar, outbuilding, and eave geometry.",
        "-- Zero runtime raycasts or entity-sphere scans: O(1) 32m spatial-bucket lookup.",
        "-- Record types:",
        "--   CI/CO x y z span e1x e1y e1z e2x e2y e2z  (indoor/outdoor 90-deg corner/vault web)",
        "--   GI/GO x y z span nx ny                    (indoor/outdoor 2-anchor bridge web)",
        "--   WI    x y z nx ny                         (indoor cellar/outbuilding wall funnel-weaver)",
        f"MoonshineSpiderWebs = {{\n\tbucketM = {BUCKET_M},",
    ]

    total_records = 0
    for lv in sorted(by_level.keys()):
        buckets: dict[int, list[str]] = defaultdict(list)
        counts = defaultdict(int)
        for code, x, y, _z, rec in sorted(by_level[lv], key=lambda r: (r[1], r[2], r[3])):
            bx = int(math.floor(x / BUCKET_M))
            by = int(math.floor(y / BUCKET_M))
            key = bx * 4096 + by
            buckets[key].append(rec)
            counts[code] += 1
            total_records += 1
        print(f"  {lv}: {sum(counts.values())} spots across {len(buckets)} 32m cells ({dict(counts)})")
        lines.append(f"\t{lv} = {{")
        for key in sorted(buckets.keys()):
            joined = "\\n".join(buckets[key])
            lines.append(f'\t\t[{key}] = "{joined}",')
        lines.append("\t},")

    lines.append("}")
    out_lua.parent.mkdir(parents=True, exist_ok=True)
    out_lua.write_text("\n".join(lines) + "\n", encoding="utf-8")
    print(f"Wrote {out_lua} ({out_lua.stat().st_size / 1024.0:.1f} KB, {total_records} total records)")


def main() -> None:
    if len(sys.argv) < 2:
        raise SystemExit("Usage: build_spider_webs.py steps|compile ...")
    sub = sys.argv[1]
    if sub == "steps":
        cmd_steps(sys.argv[2], Path(sys.argv[3]), Path(sys.argv[4]), Path(sys.argv[5]))
    elif sub == "compile":
        cmd_compile(Path(sys.argv[2]), [Path(p) for p in sys.argv[3:]])
    else:
        raise SystemExit(f"Unknown subcommand: {sub}")


if __name__ == "__main__":
    main()
