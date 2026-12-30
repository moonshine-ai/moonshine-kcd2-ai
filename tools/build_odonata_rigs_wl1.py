#!/usr/bin/env python3
"""Headless Blender 4.3 builder (runs via BCry + rc.exe on wl1): builds procedural
CryEngine Odonata character skeleton + two anatomically distinct skins:

  - moonshine_odonata.chr     (17-bone skeleton, +Y forward, Z=0 at tarsal tips, 70 mm base wingspan)
  - odonata_demoiselle.skin   (Zygoptera / Calopteryx virgo: wide-set eyes, slender emerald abdomen,
                               broad paddle-shaped wings swept gently toward the tip)
  - odonata_dragonfly.skin    (Anisoptera / Anax & Libellula: large contiguous compound eyes, robust
                               synthothorax, tapered segmented abdomen, narrow forewings + broad-base hindwings)

SubMaterial split (shared 1:1 with tools/odonata_textures.py):
  - SubMtl1 (material_index = 0, Opaque AlphaTest=0.32): Head, compound eyes, synthothorax, 6 spiny legs, 10-seg abdomen
  - SubMtl2 (material_index = 1, Translucent Opacity=0.96): All 4 wings (hyaline veined glass or iridescent cobalt)

1024x1024 UV layout:
  - Forewing strip (L & R mirrored): u in [0.03, 0.97] (root -> tip), v in [0.76, 0.97] (trailing -> leading costa)
  - Hindwing strip (L & R mirrored): u in [0.03, 0.97] (root -> tip), v in [0.51, 0.73] (trailing -> leading costa)
  - Dorsal/lateral body & abdomen:   u in [0.04, 0.46], v in [0.04, 0.46]
  - Compound eyes & raptorial legs:  u in [0.54, 0.96], v in [0.04, 0.46]
"""

import math
import os
import time
import traceback
import bpy
import bmesh
from mathutils import Matrix, Vector

OUTDIR = r"C:\Users\windo\autopilot\odonata_work\export"


def smoothstep01(e0: float, e1: float, x: float) -> float:
    t = max(0.0, min(1.0, (x - e0) / (e1 - e0)))
    return t * t * (3.0 - 2.0 * t)


def clear_scene():
    for obj in list(bpy.data.objects):
        bpy.data.objects.remove(obj, do_unlink=True)
    for col in list(bpy.data.collections):
        bpy.data.collections.remove(col)
    for me in list(bpy.data.meshes):
        bpy.data.meshes.remove(me)
    for arm in list(bpy.data.armatures):
        bpy.data.armatures.remove(arm)
    for mat in list(bpy.data.materials):
        bpy.data.materials.remove(mat)


def build_odonata_armature() -> bpy.types.Object:
    """Create 17-bone Odonata armature (+Y forward, +Z up, +X right; feet rest on Z=0)."""
    arm_data = bpy.data.armatures.new("moonshine_odonata")
    arm_obj = bpy.data.objects.new("moonshine_odonata", arm_data)
    bpy.context.scene.collection.objects.link(arm_obj)
    bpy.context.view_layer.objects.active = arm_obj
    bpy.ops.object.mode_set(mode="EDIT")
    eb = arm_data.edit_bones

    def add_bone(name: str, head: tuple[float, float, float], tail: tuple[float, float, float], parent_name: str | None = None):
        b = eb.new(name)
        b.head = Vector(head)
        b.tail = Vector(tail)
        b.roll = 0.0
        if parent_name:
            b.parent = eb[parent_name]
        return b

    # Root thorax centered at Z = 7.5 mm so perched legs touch Z = 0.0 mm
    add_bone("thorax", (0.0, -0.002, 0.0075), (0.0, 0.006, 0.0075), None)
    add_bone("head", (0.0, 0.006, 0.0080), (0.0, 0.0115, 0.0082), "thorax")
    add_bone("legs", (0.0, 0.002, 0.0055), (0.0, 0.002, 0.0005), "thorax")

    # 5-bone articulated slender abdomen (-Y direction)
    abd_y = [-0.004, -0.011, -0.019, -0.027, -0.035, -0.043]
    prev = "thorax"
    for i in range(5):
        nm = f"abdomen_{i+1}"
        add_bone(nm, (0.0, abd_y[i], 0.0072 - i * 0.0002), (0.0, abd_y[i+1], 0.0070 - i * 0.0002), prev)
        prev = nm

    # 4 independent two-segment wings (base wingspan = 70.0 mm -> 35.0 mm per side)
    # Forewings attach at y = +0.0025, z = 0.0095; Hindwings attach at y = -0.0025, z = 0.0092
    for side, sgn in (("R", +1.0), ("L", -1.0)):
        add_bone(f"wing_fore.{side}",     (sgn * 0.0022,  0.0025, 0.0095), (sgn * 0.0185,  0.0032, 0.0098), "thorax")
        add_bone(f"wing_fore_tip.{side}", (sgn * 0.0185,  0.0032, 0.0098), (sgn * 0.0350,  0.0036, 0.0100), f"wing_fore.{side}")
        add_bone(f"wing_hind.{side}",     (sgn * 0.0022, -0.0025, 0.0092), (sgn * 0.0180, -0.0028, 0.0095), "thorax")
        add_bone(f"wing_hind_tip.{side}", (sgn * 0.0180, -0.0028, 0.0095), (sgn * 0.0345, -0.0032, 0.0097), f"wing_hind.{side}")

    bpy.ops.object.mode_set(mode="OBJECT")
    return arm_obj


def add_tube_segment(bm, uv_lay, dlayer, pts_rings, u_range, v_range, ring_weights):
    """Build a closed tubular loft with smooth UVs and vertex weights."""
    n_rings = len(pts_rings)
    n_seg = len(pts_rings[0])
    verts_grid = []
    for ri, ring in enumerate(pts_rings):
        vr = v_range[0] + (v_range[1] - v_range[0]) * (ri / float(max(1, n_rings - 1)))
        wmap = ring_weights[ri]
        vrow = []
        for si, co in enumerate(ring):
            v = bm.verts.new(co)
            for vg_i, wt in wmap.items():
                if wt > 1e-4:
                    v[dlayer][vg_i] = wt
            vrow.append((v, si / float(n_seg), vr))
        verts_grid.append(vrow)

    for ri in range(n_rings - 1):
        for si in range(n_seg):
            si2 = (si + 1) % n_seg
            v00, u0, vr0 = verts_grid[ri][si]
            v01, _, _ = verts_grid[ri][si2]
            v11, _, vr1 = verts_grid[ri + 1][si2]
            v10, _, _ = verts_grid[ri + 1][si]
            u_a = u_range[0] + (u_range[1] - u_range[0]) * (si / float(n_seg))
            u_b = u_range[0] + (u_range[1] - u_range[0]) * ((si + 1) / float(n_seg))
            try:
                f = bm.faces.new((v00, v01, v11, v10))
                f.material_index = 0
                f.loops[0][uv_lay].uv = (u_a, vr0)
                f.loops[1][uv_lay].uv = (u_b, vr0)
                f.loops[2][uv_lay].uv = (u_b, vr1)
                f.loops[3][uv_lay].uv = (u_a, vr1)
            except ValueError:
                pass

    # Cap ends
    for end_ri, rev in ((0, True), (n_rings - 1, False)):
        ring_vs = [x[0] for x in verts_grid[end_ri]]
        if rev:
            ring_vs = list(reversed(ring_vs))
        try:
            fc = bm.faces.new(ring_vs)
            fc.material_index = 0
            vr_c = v_range[0] if end_ri == 0 else v_range[1]
            um = 0.5 * (u_range[0] + u_range[1])
            for lp in fc.loops:
                lp[uv_lay].uv = (um, vr_c)
        except ValueError:
            pass


def add_ellipsoid(bm, uv_lay, dlayer, center: Vector, radii: Vector, vg_idx: int, u_range, v_range, n_lat=6, n_lon=10):
    rings = []
    weights = []
    for i in range(n_lat + 1):
        lat = -0.5 * math.pi + math.pi * (i / float(n_lat))
        clat = max(0.08, math.cos(lat))
        slat = math.sin(lat)
        ring = []
        for j in range(n_lon):
            lon = 2.0 * math.pi * (j / float(n_lon))
            ring.append(Vector((
                center.x + radii.x * clat * math.cos(lon),
                center.y + radii.y * slat,
                center.z + radii.z * clat * math.sin(lon),
            )))
        rings.append(ring)
        weights.append({vg_idx: 1.0})
    add_tube_segment(bm, uv_lay, dlayer, rings, u_range, v_range, weights)


def build_odonata_skin(arm: bpy.types.Object, archetype: str, skin_name: str) -> bpy.types.Object:
    """Build complete Odonata mesh (`demoiselle` or `dragonfly`) with SubMtl1 body + SubMtl2 wings."""
    is_dem = (archetype == "demoiselle")
    bm = bmesh.new()
    uv_lay = bm.loops.layers.uv.new("UVMap")
    dlayer = bm.verts.layers.deform.verify()

    vg_names = [
        "thorax", "head", "legs",
        "abdomen_1", "abdomen_2", "abdomen_3", "abdomen_4", "abdomen_5",
        "wing_fore.R", "wing_fore_tip.R", "wing_fore.L", "wing_fore_tip.L",
        "wing_hind.R", "wing_hind_tip.R", "wing_hind.L", "wing_hind_tip.L",
    ]
    vgi = {nm: idx for idx, nm in enumerate(vg_names)}

    # 1. Synthothorax + Abdomen loft (u in [0.06, 0.44], v in [0.05, 0.45], tail -> thorax front!)
    # v=0.05 is abdomen tip, v=0.33 is waist, v=0.45 is front synthothorax
    if is_dem:
        # Slender cylindrical metallic damselfly thorax & long needle abdomen
        profile = [
            # (y_m, z_m, rx_m, rz_m, bone_weights)
            (-0.0430, 0.0063, 0.00045, 0.00045, {vgi["abdomen_5"]: 1.0}),
            (-0.0360, 0.0065, 0.00065, 0.00065, {vgi["abdomen_5"]: 0.8, vgi["abdomen_4"]: 0.2}),
            (-0.0280, 0.0067, 0.00068, 0.00068, {vgi["abdomen_4"]: 1.0}),
            (-0.0200, 0.0069, 0.00070, 0.00070, {vgi["abdomen_3"]: 1.0}),
            (-0.0120, 0.0071, 0.00072, 0.00072, {vgi["abdomen_2"]: 1.0}),
            (-0.0045, 0.0073, 0.00085, 0.00085, {vgi["abdomen_1"]: 0.8, vgi["thorax"]: 0.2}),
            (-0.0015, 0.0076, 0.00165, 0.00195, {vgi["thorax"]: 1.0}),
            ( 0.0025, 0.0079, 0.00190, 0.00225, {vgi["thorax"]: 1.0}),
            ( 0.0058, 0.0078, 0.00135, 0.00160, {vgi["thorax"]: 0.7, vgi["head"]: 0.3}),
        ]
    else:
        # Muscular Anisopteran dragonfly synthothorax + broader segmented abdomen
        profile = [
            (-0.0435, 0.0062, 0.00065, 0.00055, {vgi["abdomen_5"]: 1.0}),
            (-0.0355, 0.0065, 0.00135, 0.00105, {vgi["abdomen_5"]: 0.85, vgi["abdomen_4"]: 0.15}),
            (-0.0275, 0.0067, 0.00165, 0.00120, {vgi["abdomen_4"]: 1.0}),
            (-0.0195, 0.0069, 0.00175, 0.00128, {vgi["abdomen_3"]: 1.0}),
            (-0.0115, 0.0071, 0.00170, 0.00132, {vgi["abdomen_2"]: 1.0}),
            (-0.0045, 0.0074, 0.00155, 0.00145, {vgi["abdomen_1"]: 0.8, vgi["thorax"]: 0.2}),
            (-0.0015, 0.0078, 0.00280, 0.00295, {vgi["thorax"]: 1.0}),
            ( 0.0028, 0.0081, 0.00315, 0.00330, {vgi["thorax"]: 1.0}),
            ( 0.0062, 0.0080, 0.00210, 0.00220, {vgi["thorax"]: 0.7, vgi["head"]: 0.3}),
        ]

    n_seg = 10
    rings, rweights = [], []
    for ym, zm, rx, rz, wts in profile:
        ring = []
        for j in range(n_seg):
            ang = 2.0 * math.pi * (j / float(n_seg))
            # Top of cylinder (sin(ang) > 0) maps around middle of u_range so dorsal abdomen stripe centers cleanly!
            ring.append(Vector((rx * math.sin(ang), ym, zm + rz * math.cos(ang))))
        rings.append(ring)
        rweights.append(wts)
    add_tube_segment(bm, uv_lay, dlayer, rings, (0.06, 0.44), (0.05, 0.45), rweights)

    # 2. Head & Compound Eyes (u in [0.56, 0.94], v in [0.26, 0.45])
    if is_dem:
        # Wide dumbbell head + stalked hemispherical compound eyes
        add_ellipsoid(bm, uv_lay, dlayer, Vector((0.0, 0.0076, 0.0080)), Vector((0.0022, 0.0013, 0.0013)), vgi["head"], (0.58, 0.92), (0.26, 0.36))
        for sgn in (-1.0, +1.0):
            add_ellipsoid(bm, uv_lay, dlayer, Vector((sgn * 0.0027, 0.0079, 0.0083)), Vector((0.00115, 0.00115, 0.00115)), vgi["head"], (0.60, 0.90), (0.35, 0.45))
    else:
        # Large globular contiguous dragonfly compound eyes meeting dorsally
        add_ellipsoid(bm, uv_lay, dlayer, Vector((0.0, 0.0084, 0.0083)), Vector((0.0026, 0.0021, 0.0021)), vgi["head"], (0.58, 0.92), (0.28, 0.45))
        for sgn in (-1.0, +1.0):
            add_ellipsoid(bm, uv_lay, dlayer, Vector((sgn * 0.0016, 0.0086, 0.0085)), Vector((0.00185, 0.00195, 0.00185)), vgi["head"], (0.60, 0.90), (0.32, 0.45))

    # 3. Six Raptorial Legs (touching Z = 0.0002 when perched; u in [0.58, 0.92], v in [0.05, 0.22])
    leg_pairs = [
        ( 0.0045, 0.0032, 0.0052),  # Forelegs (reaching forward)
        ( 0.0012, 0.0044, 0.0015),  # Midlegs
        (-0.0022, 0.0050, -0.0035), # Hindlegs
    ]
    for y_hip, x_foot, y_foot in leg_pairs:
        for sgn in (-1.0, +1.0):
            p_hip = Vector((sgn * 0.0014, y_hip, 0.0064))
            p_knee = Vector((sgn * (x_foot * 0.72), 0.5 * (y_hip + y_foot), 0.0042))
            p_foot = Vector((sgn * x_foot, y_foot, 0.0002))
            l_rings = []
            l_wts = []
            for pt, rad, wt_leg in ((p_hip, 0.00032, 0.4), (p_knee, 0.00026, 0.9), (p_foot, 0.00018, 1.0)):
                rg = [Vector((pt.x + rad * math.cos(a), pt.y + rad * math.sin(a), pt.z + 0.3 * rad)) for a in (0.0, 1.57, 3.14, 4.71)]
                l_rings.append(rg)
                l_wts.append({vgi["legs"]: wt_leg, vgi["thorax"]: 1.0 - wt_leg})
            add_tube_segment(bm, uv_lay, dlayer, l_rings, (0.60, 0.90), (0.06, 0.20), l_wts)

    # 4. Four Independent Double-Sided Cambered Wings (SubMtl2 -> material_index = 1!)
    # Forewing UV: u in [0.03, 0.97], v in [0.76, 0.97]
    # Hindwing UV: u in [0.03, 0.97], v in [0.51, 0.73]
    NX, NY = 12, 7
    if is_dem:
        # Broad paddle-shaped Calopteryx wings with narrow petiole base & rounded tip
        wing_defs = [
            (True,  "R", +1.0, 0.0018, 0.0345,  0.0025, 0.0112, 0.0095, 0.76, 0.97, "wing_fore.R", "wing_fore_tip.R"),
            (True,  "L", -1.0, 0.0018, 0.0345,  0.0025, 0.0112, 0.0095, 0.76, 0.97, "wing_fore.L", "wing_fore_tip.L"),
            (False, "R", +1.0, 0.0018, 0.0338, -0.0028, 0.0114, 0.0092, 0.51, 0.73, "wing_hind.R", "wing_hind_tip.R"),
            (False, "L", -1.0, 0.0018, 0.0338, -0.0028, 0.0114, 0.0092, 0.51, 0.73, "wing_hind.L", "wing_hind_tip.L"),
        ]
    else:
        # Sleek narrow Anisoptera forewing + broader anal-triangle hindwing
        wing_defs = [
            (True,  "R", +1.0, 0.0020, 0.0350,  0.0028, 0.0076, 0.0095, 0.76, 0.97, "wing_fore.R", "wing_fore_tip.R"),
            (True,  "L", -1.0, 0.0020, 0.0350,  0.0028, 0.0076, 0.0095, 0.76, 0.97, "wing_fore.L", "wing_fore_tip.L"),
            (False, "R", +1.0, 0.0020, 0.0342, -0.0028, 0.0102, 0.0092, 0.51, 0.73, "wing_hind.R", "wing_hind_tip.R"),
            (False, "L", -1.0, 0.0020, 0.0342, -0.0028, 0.0102, 0.0092, 0.51, 0.73, "wing_hind.L", "wing_hind_tip.L"),
        ]

    for is_fore, _side, sgn, x0, x1, y_hinge, max_chord, z0, v0_uv, v1_uv, b_root, b_tip in wing_defs:
        ir, it = vgi[b_root], vgi[b_tip]
        for is_bottom in (False, True):
            z_off = -0.00008 if is_bottom else 0.0
            grid = []
            for iy in range(NY):
                ty = iy / float(NY - 1)  # 0 = trailing edge, 1 = leading costa
                row = []
                for ix in range(NX):
                    tx = ix / float(NX - 1)  # 0 = root, 1 = tip
                    x_m = sgn * (x0 + (x1 - x0) * tx)
                    # Realistic Odonata planform envelope (petiole root -> broad mid-blade -> rounded tip)
                    if is_dem:
                        chord_env = 0.22 + 0.78 * (math.sin(math.pi * (tx ** 0.78)) ** 0.72)
                        lead_sweep = 0.0018 * math.sin(math.pi * tx)
                    else:
                        if is_fore:
                            chord_env = 0.48 + 0.52 * math.sin(math.pi * (tx ** 0.85))
                            lead_sweep = 0.0012 * tx
                        else:
                            # Broad anal lobe near base of hindwing!
                            chord_env = (0.88 * ((1.0 - tx) ** 0.55) + 0.55 * math.sin(math.pi * tx)) * 0.82
                            lead_sweep = -0.0006 * tx
                    chord = max_chord * max(0.18, chord_env)
                    y_lead = y_hinge + 0.32 * max_chord + lead_sweep
                    y_trail = y_lead - chord
                    y_m = y_trail + (y_lead - y_trail) * ty
                    # Subtle pleated corrugated camber
                    camber = 0.00055 * math.sin(math.pi * tx) + 0.00022 * math.sin(math.pi * ty)
                    z_m = z0 + camber + z_off

                    v = bm.verts.new(Vector((x_m, y_m, z_m)))
                    w_tip = smoothstep01(0.32, 0.72, tx)
                    if w_tip <= 1e-4:
                        v[dlayer][ir] = 1.0
                    elif w_tip >= 1.0 - 1e-4:
                        v[dlayer][it] = 1.0
                    else:
                        v[dlayer][ir] = 1.0 - w_tip
                        v[dlayer][it] = w_tip
                    u_uv = 0.03 + 0.94 * tx
                    v_uv = v0_uv + (v1_uv - v0_uv) * ty
                    row.append((v, u_uv, v_uv))
                grid.append(row)

            for iy in range(NY - 1):
                for ix in range(NX - 1):
                    p00 = grid[iy][ix]
                    p10 = grid[iy][ix + 1]
                    p11 = grid[iy + 1][ix + 1]
                    p01 = grid[iy + 1][ix]
                    # Ensure outward face winding (+Z on top sheet, -Z on bottom sheet)
                    flip = (sgn < 0.0) ^ is_bottom
                    quad = (p00, p01, p11, p10) if flip else (p00, p10, p11, p01)
                    try:
                        f = bm.faces.new([q[0] for q in quad])
                        f.material_index = 1  # SubMtl2 (wings)
                        for lp, q in zip(f.loops, quad):
                            lp[uv_lay].uv = (q[1], q[2])
                    except ValueError:
                        pass

    me = bpy.data.meshes.new(skin_name)
    bm.to_mesh(me)
    bm.free()

    ob = bpy.data.objects.new(skin_name, me)
    bpy.context.scene.collection.objects.link(ob)
    for nm in vg_names:
        ob.vertex_groups.new(name=nm)

    # Pure white vertex color attribute
    vcol = ob.data.color_attributes.new(name="Col", type="BYTE_COLOR", domain="CORNER")
    for c in vcol.data:
        c.color = (1.0, 1.0, 1.0, 1.0)

    # Two CryEngine submaterials (`physNone`)
    for idx, sub in enumerate(("SubMtl1", "SubMtl2"), start=1):
        mname = f"{skin_name}__0{idx}__{sub}__physNone"
        mat = bpy.data.materials.get(mname) or bpy.data.materials.new(mname)
        ob.data.materials.append(mat)

    ob.parent = arm
    ob.matrix_parent_inverse = arm.matrix_world.inverted()
    mod = ob.modifiers.new(name="Armature", type="ARMATURE")
    mod.object = arm

    bpy.ops.object.select_all(action="DESELECT")
    ob.select_set(True)
    bpy.context.view_layer.objects.active = ob
    bpy.ops.object.vertex_group_limit_total(group_select_mode="ALL", limit=4)
    bpy.ops.object.vertex_group_normalize_all(group_select_mode="ALL", lock_active=False)
    print(f"BUILT {skin_name}: verts={len(ob.data.vertices)} polys={len(ob.data.polygons)}")
    return ob


def make_chr_dummy(arm: bpy.types.Object, chr_name: str) -> bpy.types.Object:
    bm = bmesh.new()
    uv_lay = bm.loops.layers.uv.new("UVMap")
    v1 = bm.verts.new(Vector((0.0, 0.0, 0.007)))
    v2 = bm.verts.new(Vector((0.0004, 0.0, 0.007)))
    v3 = bm.verts.new(Vector((0.0, 0.0004, 0.007)))
    f = bm.faces.new((v1, v2, v3))
    for lp in f.loops:
        lp[uv_lay].uv = (0.2, 0.2)
    me = bpy.data.meshes.new(chr_name)
    bm.to_mesh(me)
    bm.free()
    ob = bpy.data.objects.new(chr_name, me)
    bpy.context.scene.collection.objects.link(ob)
    vg = ob.vertex_groups.new(name="thorax")
    vg.add([0, 1, 2], 1.0, "REPLACE")
    mname = f"{chr_name}__01__SubMtl1__physNone"
    mat = bpy.data.materials.get(mname) or bpy.data.materials.new(mname)
    ob.data.materials.append(mat)
    ob.parent = arm
    ob.matrix_parent_inverse = arm.matrix_world.inverted()
    mod = ob.modifiers.new(name="Armature", type="ARMATURE")
    mod.object = arm
    return ob


def main():
    os.makedirs(OUTDIR, exist_ok=True)
    for fn in os.listdir(OUTDIR):
        try:
            os.remove(os.path.join(OUTDIR, fn))
        except OSError:
            pass

    clear_scene()
    arm = build_odonata_armature()
    chr_dummy = make_chr_dummy(arm, "moonshine_odonata")
    sk_dem = build_odonata_skin(arm, "demoiselle", "odonata_demoiselle")
    sk_drg = build_odonata_skin(arm, "dragonfly", "odonata_dragonfly")

    root_col = bpy.data.collections.new("cry_export_nodes")
    bpy.context.scene.collection.children.link(root_col)

    chr_col = bpy.data.collections.new("moonshine_odonata.chr")
    root_col.children.link(chr_col)
    chr_col.objects.link(arm)
    chr_col.objects.link(chr_dummy)

    for sk_obj, col_nm in ((sk_dem, "odonata_demoiselle.skin"), (sk_drg, "odonata_dragonfly.skin")):
        sc = bpy.data.collections.new(col_nm)
        root_col.children.link(sc)
        sc.objects.link(sk_obj)

    import io_KCD2_Blender_Toolkit.bcry_exporter.utils as bcry_utils
    orig_get_normal_array = bcry_utils.get_normal_array

    def wrapped_get_normal_array(bmesh_, use_edge_angle, use_edge_sharp, split_angle):
        base = orig_get_normal_array(bmesh_, use_edge_angle, use_edge_sharp, split_angle)
        idx = 0
        for face in bmesh_.faces:
            n_verts = len(face.verts)
            if face.material_index == 1 and face.normal.z < 0.0:
                for v in face.verts:
                    sgn = 1.0 if v.co.x >= 0.0 else -1.0
                    vn = Vector((sgn * 0.84, 0.46, -0.26)).normalized()
                    base[idx] = vn.x
                    base[idx + 1] = vn.y
                    base[idx + 2] = vn.z
                    idx += 3
            else:
                idx += 3 * n_verts
        return base

    bcry_utils.get_normal_array = wrapped_get_normal_array
    dae_path = os.path.join(OUTDIR, "moonshine_odonata.dae")
    try:
        res = bpy.ops.bcry.export_to_game(
            filepath=dae_path,
            save_dae=True,
            generate_materials=False,
            convert_textures=False,
            make_chrparams=False,
            make_cdf=False,
            fix_weights=False,
            apply_modifiers=False,
            custom_normals=False,
            export_selected_nodes=False,
            merge_all_nodes=False,
        )
        print("EXPORT_RESULT:", res)
    except Exception:
        traceback.print_exc()
    finally:
        bcry_utils.get_normal_array = orig_get_normal_array

    wanted = ["moonshine_odonata.chr", "odonata_demoiselle.skin", "odonata_dragonfly.skin"]
    for _ in range(30):
        time.sleep(1.0)
        if all(os.path.exists(os.path.join(OUTDIR, w)) and os.path.getsize(os.path.join(OUTDIR, w)) > 0 for w in wanted):
            time.sleep(0.5)
            break

    print("EXPORTED ODONATA FILES:")
    for fn in sorted(os.listdir(OUTDIR)):
        print(f"  {fn:34s} {os.path.getsize(os.path.join(OUTDIR, fn)):8d} bytes")

    # Also compile all Odonata .tif textures via BCry's configured rc.exe!
    try:
        from io_KCD2_Blender_Toolkit.bcry_exporter.configuration import Configuration
        import subprocess
        rc_candidates = []
        for attr in dir(Configuration):
            if "rc" in attr.lower():
                try:
                    val = getattr(Configuration, attr)
                    res_v = val() if callable(val) else val
                    if isinstance(res_v, str) and os.path.exists(res_v):
                        rc_candidates.append(res_v)
                except Exception:
                    pass
        print("BCry RC candidates:", rc_candidates)
        rc_exe = rc_candidates[0] if rc_candidates else None
        tif_dir = r"C:\Users\windo\autopilot\odonata_work\tifs"
        if rc_exe and os.path.isdir(tif_dir):
            for fn in sorted(os.listdir(tif_dir)):
                if fn.lower().endswith(".tif"):
                    preset = "NormalmapWithSmoothness" if fn.lower().endswith("_ddna.tif") else "AlbedoWithGenericAlpha"
                    full_tif = os.path.join(tif_dir, fn)
                    cmd = [rc_exe, full_tif, f"/preset={preset}"]
                    print("RUN RC:", cmd)
                    subprocess.run(cmd, check=False)
            for fn in sorted(os.listdir(tif_dir)):
                if ".dds" in fn.lower():
                    print(f"  DDS {fn:38s} {os.path.getsize(os.path.join(tif_dir, fn)):8d} bytes")
    except Exception:
        traceback.print_exc()


if __name__ == "__main__":
    main()
