#!/usr/bin/env python3
"""Headless Blender 4.3 + BCry exporter on wl1 for Phases 1B, 2, 3, and 4 wildlife rigs:

  Phase 1B:
    - moonshine_frog.chr + frog_body.skin               (cg-bob Animated Frog)
    - moonshine_salamander.chr + salamander_body.skin   (snowmuffin Salamandra_LOD2)
  Phase 2:
    - moonshine_natrix.chr + natrix_body.skin           (snowmuffin Natrix_helvetica_LOD2)
    - moonshine_vipera.chr + vipera_body.skin           (snowmuffin Vipera_LOD2)
    - moonshine_lizard.chr + lizard_body.skin           (snowmuffin Podarcis_muralis_LOD2)
  Phase 3:
    - moonshine_spider.chr + spider_orb.skin + spider_funnel.skin
    - moonshine_orb_web.cgf
  Phase 4:
    - moonshine_hedgehog.chr + hedgehog_body.skin       (katerynabondarenko Hedgehog)
    - moonshine_squirrel.chr + squirrel_body.skin       (animated3d Squirrel_A3 + ear tufts)
    - moonshine_glowworm.cgf

Also samples world-space rest & animated bone transforms into `<rig>_poses.json` BEFORE
`transform_apply`, so `tools/build_wildlife_anims.py` compiles exact CryEngine `.caf` clips
with < 0.1 mm bind-pose parity.
"""

import json
import math
import os
import time
import traceback
import bpy
import bmesh
from mathutils import Matrix, Vector

SRC = r"C:\Users\windo\autopilot\wildlife_work\src"
OUTDIR = r"C:\Users\windo\autopilot\wildlife_work\export"


def clear_all():
    for col in list(bpy.data.collections):
        bpy.data.collections.remove(col)
    for ob in list(bpy.data.objects):
        bpy.data.objects.remove(ob, do_unlink=True)
    for me in list(bpy.data.meshes):
        bpy.data.meshes.remove(me)
    for ar in list(bpy.data.armatures):
        bpy.data.armatures.remove(ar)
    for ac in list(bpy.data.actions):
        bpy.data.actions.remove(ac)
    for ma in list(bpy.data.materials):
        bpy.data.materials.remove(ma)


def mat3_rows(m4: Matrix) -> list[float]:
    m3 = m4.to_quaternion().to_matrix()
    return [
        float(m3[0][0]), float(m3[0][1]), float(m3[0][2]),
        float(m3[1][0]), float(m3[1][1]), float(m3[1][2]),
        float(m3[2][0]), float(m3[2][1]), float(m3[2][2]),
    ]


def ensure_single_root(arm_obj: bpy.types.Object) -> str:
    bpy.ops.object.select_all(action="DESELECT")
    arm_obj.select_set(True)
    bpy.context.view_layer.objects.active = arm_obj
    bpy.ops.object.mode_set(mode="EDIT")
    eb = arm_obj.data.edit_bones
    roots = [b for b in eb if b.parent is None]
    if len(roots) > 1:
        r = eb.new("root")
        r.head = Vector((0.0, 0.0, 0.0))
        r.tail = Vector((0.0, 0.01, 0.0))
        r.roll = 0.0
        for old_r in roots:
            old_r.parent = r
        root_name = r.name
    else:
        root_name = roots[0].name
    bpy.ops.object.mode_set(mode="OBJECT")
    return root_name


def make_chr_dummy(arm_obj: bpy.types.Object, chr_name: str, root_bone: str) -> bpy.types.Object:
    bm = bmesh.new()
    uv_lay = bm.loops.layers.uv.new("UVMap")
    v1 = bm.verts.new(Vector((0.0, 0.0, 0.005)))
    v2 = bm.verts.new(Vector((0.0004, 0.0, 0.005)))
    v3 = bm.verts.new(Vector((0.0, 0.0004, 0.005)))
    f = bm.faces.new((v1, v2, v3))
    for lp in f.loops:
        lp[uv_lay].uv = (0.1, 0.1)
    me = bpy.data.meshes.new(chr_name)
    bm.to_mesh(me)
    bm.free()
    ob = bpy.data.objects.new(chr_name, me)
    bpy.context.scene.collection.objects.link(ob)
    vg = ob.vertex_groups.new(name=root_bone)
    vg.add([0, 1, 2], 1.0, "REPLACE")
    mname = f"{chr_name}__01__SubMtl1__physNone"
    mat = bpy.data.materials.get(mname) or bpy.data.materials.new(mname)
    ob.data.materials.append(mat)
    ob.parent = arm_obj
    ob.matrix_parent_inverse = arm_obj.matrix_world.inverted()
    mod = ob.modifiers.new(name="Armature", type="ARMATURE")
    mod.object = arm_obj
    return ob


def prep_skin_mesh(mesh_obj: bpy.types.Object, arm_obj: bpy.types.Object, skin_name: str, n_submtls: int = 1):
    me = mesh_obj.data
    me.name = skin_name
    mesh_obj.name = skin_name

    # Keep only active/first UV layer and rename to UVMap
    while len(me.uv_layers) > 1:
        me.uv_layers.remove(me.uv_layers[-1])
    if len(me.uv_layers) == 0:
        me.uv_layers.new(name="UVMap")
    else:
        me.uv_layers[0].name = "UVMap"

    # White vertex color attribute
    while len(me.color_attributes) > 0:
        me.color_attributes.remove(me.color_attributes[0])
    vcol = me.color_attributes.new(name="Col", type="BYTE_COLOR", domain="CORNER")
    for c in vcol.data:
        c.color = (1.0, 1.0, 1.0, 1.0)

    me.materials.clear()
    for idx in range(1, n_submtls + 1):
        mname = f"{skin_name}__0{idx}__SubMtl{idx}__physNone"
        mat = bpy.data.materials.get(mname) or bpy.data.materials.new(mname)
        me.materials.append(mat)

    for poly in me.polygons:
        if poly.material_index >= n_submtls:
            poly.material_index = 0

    # Ensure every vertex has >= 1 bone weight and <= 4 normalized weights
    root_bname = [b.name for b in arm_obj.data.bones if b.parent is None][0]
    if root_bname not in mesh_obj.vertex_groups:
        mesh_obj.vertex_groups.new(name=root_bname)
    root_vgi = mesh_obj.vertex_groups[root_bname].index
    valid_vgis = {mesh_obj.vertex_groups[b.name].index for b in arm_obj.data.bones if b.name in mesh_obj.vertex_groups}
    for v in me.vertices:
        tot = sum(g.weight for g in v.groups if g.group in valid_vgis)
        if tot < 1e-5:
            mesh_obj.vertex_groups[root_vgi].add([v.index], 1.0, "REPLACE")

    bpy.ops.object.select_all(action="DESELECT")
    mesh_obj.select_set(True)
    bpy.context.view_layer.objects.active = mesh_obj
    bpy.ops.object.vertex_group_limit_total(group_select_mode="ALL", limit=4)
    bpy.ops.object.vertex_group_normalize_all(group_select_mode="ALL", lock_active=False)


def sample_and_export_character(
    chr_name: str,
    skin_defs: list[tuple[bpy.types.Object, str, int]],
    arm_obj: bpy.types.Object,
    m_xform: Matrix,
    clip_specs: list[tuple[str, bpy.types.Action, int, int, float, bool, bool]],
):
    """Sample rest + animated poses in CryEngine world space, then apply transform in REST mode and BCry export."""
    scene = bpy.context.scene
    root_name = ensure_single_root(arm_obj)
    bone_names = [b.name for b in arm_obj.data.bones]

    # Compute Z ground offset in REST pose after m_xform so feet/belly sit cleanly on Z=0
    arm_obj.data.pose_position = "REST"
    dg = bpy.context.evaluated_depsgraph_get()
    min_z = 1e9
    for m_obj, _, _ in skin_defs:
        ev = m_obj.evaluated_get(dg)
        tmp_me = ev.to_mesh()
        mw = m_xform @ m_obj.matrix_world
        for v in tmp_me.vertices:
            pz = (mw @ v.co).z
            if pz < min_z:
                min_z = pz
        ev.to_mesh_clear()
    if min_z > 1e8:
        min_z = 0.0
    m_total = Matrix.Translation((0.0, 0.0, -min_z)) @ m_xform

    # 1. Sample REST bone transforms
    rest_bones = {}
    mw_arm_rest = m_total @ arm_obj.matrix_world
    for b in arm_obj.data.bones:
        mb = mw_arm_rest @ b.matrix_local
        t = mb.to_translation()
        rest_bones[b.name] = {
            "rot": mat3_rows(mb),
            "pos": [float(t.x), float(t.y), float(t.z)],
            "parent": b.parent.name if b.parent else None,
        }

    # 2. Sample POSE animation clips BEFORE transform_apply!
    arm_obj.data.pose_position = "POSE"
    if arm_obj.animation_data is None:
        arm_obj.animation_data_create()

    sampled_clips = {}
    for clip_name, action_obj, f0, f1, fps, loop_flag, strip_xy in clip_specs:
        if action_obj is None:
            continue
        arm_obj.animation_data.action = action_obj
        frames_data = []
        for fi in range(f0, f1 + 1):
            scene.frame_set(fi)
            dg = bpy.context.evaluated_depsgraph_get()
            arm_ev = arm_obj.evaluated_get(dg)
            mw_ev = m_total @ arm_ev.matrix_world
            f_bones = {}
            for bname in bone_names:
                pb = arm_ev.pose.bones[bname]
                mb = mw_ev @ pb.matrix
                t = mb.to_translation()
                f_bones[bname] = [mat3_rows(mb), [float(t.x), float(t.y), float(t.z)]]
            frames_data.append(f_bones)

        if strip_xy and len(frames_data) > 1:
            p_start = frames_data[0][root_name][1]
            p_end = frames_data[-1][root_name][1]
            dx_tot = p_end[0] - p_start[0]
            dy_tot = p_end[1] - p_start[1]
            nf = len(frames_data)
            for idx, fb in enumerate(frames_data):
                u = idx / float(nf - 1)
                for bname in bone_names:
                    fb[bname][1][0] -= dx_tot * u
                    fb[bname][1][1] -= dy_tot * u

        sampled_clips[clip_name] = {
            "fps": fps,
            "loop": loop_flag,
            "frames": frames_data,
        }
        print(f"  sampled {clip_name}: {len(frames_data)} frames @ {fps} fps (strip_xy={strip_xy})")

    pose_json = os.path.join(OUTDIR, f"{chr_name}_poses.json")
    with open(pose_json, "w", encoding="utf-8") as fp:
        json.dump({"chr": chr_name, "root": root_name, "rest": rest_bones, "clips": sampled_clips}, fp)

    # 3. Switch to REST, clear animation/constraints, apply m_total cleanly so matrix_world == Identity!
    arm_obj.animation_data_clear()
    arm_obj.data.pose_position = "REST"
    for pb in arm_obj.pose.bones:
        for c in list(pb.constraints):
            pb.constraints.remove(c)

    for m_obj, _, _ in skin_defs:
        m_obj.animation_data_clear()
        mw_keep = m_obj.matrix_world.copy()
        m_obj.parent = None
        m_obj.matrix_world = m_total @ mw_keep
        for mod in list(m_obj.modifiers):
            if mod.type == "ARMATURE":
                m_obj.modifiers.remove(mod)

    arm_obj.parent = None
    arm_obj.matrix_world = m_total @ arm_obj.matrix_world

    bpy.ops.object.select_all(action="DESELECT")
    arm_obj.select_set(True)
    for m_obj, _, _ in skin_defs:
        m_obj.select_set(True)
    bpy.context.view_layer.objects.active = arm_obj
    bpy.ops.object.transform_apply(location=True, rotation=True, scale=True)

    arm_obj.name = chr_name
    arm_obj.data.name = chr_name

    for m_obj, sk_name, n_sub in skin_defs:
        prep_skin_mesh(m_obj, arm_obj, sk_name, n_sub)
        m_obj.parent = arm_obj
        m_obj.matrix_parent_inverse = arm_obj.matrix_world.inverted()
        mod = m_obj.modifiers.new(name="Armature", type="ARMATURE")
        mod.object = arm_obj

    chr_dummy = make_chr_dummy(arm_obj, chr_name, root_name)

    root_col = bpy.data.collections.new("cry_export_nodes")
    scene.collection.children.link(root_col)

    chr_col = bpy.data.collections.new(f"{chr_name}.chr")
    root_col.children.link(chr_col)
    chr_col.objects.link(arm_obj)
    chr_col.objects.link(chr_dummy)

    wanted = [f"{chr_name}.chr"]
    for m_obj, sk_name, _ in skin_defs:
        sc = bpy.data.collections.new(f"{sk_name}.skin")
        root_col.children.link(sc)
        sc.objects.link(m_obj)
        wanted.append(f"{sk_name}.skin")

    dae_path = os.path.join(OUTDIR, f"{chr_name}.dae")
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
    print(f"BCry {chr_name} -> {res}")
    for _ in range(25):
        time.sleep(0.5)
        if all(os.path.exists(os.path.join(OUTDIR, w)) and os.path.getsize(os.path.join(OUTDIR, w)) > 0 for w in wanted):
            break


def export_static_cgf(mesh_obj: bpy.types.Object, cgf_name: str, n_submtls: int = 1):
    me = mesh_obj.data
    me.name = cgf_name
    mesh_obj.name = cgf_name
    if len(me.uv_layers) == 0:
        me.uv_layers.new(name="UVMap")
    else:
        me.uv_layers[0].name = "UVMap"
    vcol = me.color_attributes.new(name="Col", type="BYTE_COLOR", domain="CORNER")
    for c in vcol.data:
        c.color = (1.0, 1.0, 1.0, 1.0)
    me.materials.clear()
    for idx in range(1, n_submtls + 1):
        mname = f"{cgf_name}__0{idx}__SubMtl{idx}__physNone"
        mat = bpy.data.materials.get(mname) or bpy.data.materials.new(mname)
        me.materials.append(mat)

    root_col = bpy.data.collections.new("cry_export_nodes")
    bpy.context.scene.collection.children.link(root_col)
    c_col = bpy.data.collections.new(f"{cgf_name}.cgf")
    root_col.children.link(c_col)
    c_col.objects.link(mesh_obj)

    dae_path = os.path.join(OUTDIR, f"{cgf_name}.dae")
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
    print(f"BCry CGF {cgf_name} -> {res}")
    for _ in range(20):
        time.sleep(0.4)
        if os.path.exists(os.path.join(OUTDIR, f"{cgf_name}.cgf")):
            break


def remap_snake_uvs(mesh_obj: bpy.types.Object):
    """Remap multi-material Natrix/Vipera UVs into unified 1024x1024 single-SubMtl1 atlas!"""
    me = mesh_obj.data
    uv = me.uv_layers[0].data
    for poly in me.polygons:
        mn = me.materials[poly.material_index].name.lower() if poly.material_index < len(me.materials) and me.materials[poly.material_index] else ""
        for li in poly.loop_indices:
            u = max(0.0, min(1.0, float(uv[li].uv[0])))
            v = max(0.0, min(1.0, float(uv[li].uv[1])))
            if "body" in mn:
                uv[li].uv = (u, 0.504 + 0.492 * v)
            elif "head" in mn:
                uv[li].uv = (0.004 + 0.492 * u, 0.004 + 0.492 * v)
            elif "rostral" in mn or "frontal" in mn:
                uv[li].uv = (0.504 + 0.242 * u, 0.004 + 0.492 * v)
            elif "eye" in mn:
                uv[li].uv = (0.754 + 0.178 * u, 0.254 + 0.242 * v)
            elif "pupil" in mn:
                uv[li].uv = (0.968, 0.437)
            elif "mouth" in mn:
                uv[li].uv = (0.968, 0.312)
            else:  # tongue
                uv[li].uv = (0.968, 0.125)
        poly.material_index = 0


def build_frog():
    print("\n=== BUILDING MOONSHINE_FROG ===")
    bpy.ops.wm.open_mainfile(filepath=os.path.join(SRC, "blender", "idle.blend"))
    act_idle = bpy.data.actions["Take 001"]
    act_idle.name = "act_frog_idle"

    with bpy.data.libraries.load(os.path.join(SRC, "blender", "jump.blend"), link=False) as (df, dt):
        dt.actions = list(df.actions)
    act_jump = dt.actions[0]
    act_jump.name = "act_frog_jump"

    with bpy.data.libraries.load(os.path.join(SRC, "blender", "walk.blend"), link=False) as (df, dt):
        dt.actions = list(df.actions)
    act_walk = dt.actions[0]
    act_walk.name = "act_frog_walk"

    arm = bpy.data.objects["Armature"]
    mesh = bpy.data.objects["frog"]
    for ob in list(bpy.data.objects):
        if ob not in (arm, mesh):
            bpy.data.objects.remove(ob, do_unlink=True)

    # Frog faces -Y and has 29 cm span -> rotate 180 deg around Z (+Y forward) and scale 0.31 (9.0 cm pond frog!)
    m_xform = Matrix.Rotation(math.pi, 4, "Z") @ Matrix.Scale(0.31, 4)
    sample_and_export_character(
        "moonshine_frog",
        [(mesh, "frog_body", 1)],
        arm,
        m_xform,
        [
            ("frog_idle", act_idle, 1, 150, 30.0, True, False),
            ("frog_jump", act_jump, 1, 100, 30.0, False, True),
            ("frog_walk", act_walk, 1, 38, 30.0, True, True),
        ],
    )


def build_salamander():
    print("\n=== BUILDING MOONSHINE_SALAMANDER ===")
    clear_all()
    bpy.ops.import_scene.gltf(filepath=os.path.join(SRC, "Salamandra_LOD2.glb"))
    arm = bpy.data.objects["Salamandra_Rig"]
    sk_mesh = bpy.data.objects["Skin_LOD2"]
    fc_mesh = bpy.data.objects["Face_LOD2"]
    for ob in list(bpy.data.objects):
        if ob not in (arm, sk_mesh, fc_mesh):
            bpy.data.objects.remove(ob, do_unlink=True)

    # Remap Face_LOD2 UVs to obsidian black corner (0.96, 0.04) & join into Skin_LOD2 as SubMtl2!
    for lp in fc_mesh.data.uv_layers[0].data:
        lp.uv = (0.96, 0.04)
    for p in sk_mesh.data.polygons:
        p.material_index = 0
    # Ensure Skin_LOD2 has 2 material slots before join so Face_LOD2 keeps index 1
    while len(sk_mesh.data.materials) < 2:
        sk_mesh.data.materials.append(bpy.data.materials.new("tmp"))
    fc_mesh.data.materials.clear()
    fc_mesh.data.materials.append(sk_mesh.data.materials[1])
    for p in fc_mesh.data.polygons:
        p.material_index = 0

    bpy.ops.object.select_all(action="DESELECT")
    sk_mesh.select_set(True)
    fc_mesh.select_set(True)
    bpy.context.view_layer.objects.active = sk_mesh
    bpy.ops.object.join()

    act_idle = next(a for a in bpy.data.actions if "Idle" in a.name)
    act_walk = next(a for a in bpy.data.actions if "Walk" in a.name)
    # Faces -X -> rotate -90 deg around Z so Head points +Y!
    m_xform = Matrix.Rotation(-0.5 * math.pi, 4, "Z")
    sample_and_export_character(
        "moonshine_salamander",
        [(sk_mesh, "salamander_body", 2)],
        arm,
        m_xform,
        [
            ("salamander_idle", act_idle, 1, 90, 30.0, True, False),
            ("salamander_walk", act_walk, 1, 48, 30.0, True, False),
        ],
    )


def build_snake(glb_file: str, rig_obj_name: str, mesh_sub: str, chr_name: str, skin_name: str, prefix: str):
    print(f"\n=== BUILDING {chr_name.upper()} ===")
    clear_all()
    bpy.ops.import_scene.gltf(filepath=os.path.join(SRC, glb_file))
    arm = bpy.data.objects[rig_obj_name]
    mesh = [o for o in bpy.data.objects if o.type == "MESH" and mesh_sub in o.name][0]
    for ob in list(bpy.data.objects):
        if ob not in (arm, mesh):
            bpy.data.objects.remove(ob, do_unlink=True)

    remap_snake_uvs(mesh)
    act_idle = next(a for a in bpy.data.actions if "AlertIdle" in a.name)
    act_slit = next(a for a in bpy.data.actions if "Slither" in a.name)
    m_xform = Matrix.Rotation(-0.5 * math.pi, 4, "Z")
    sample_and_export_character(
        chr_name,
        [(mesh, skin_name, 1)],
        arm,
        m_xform,
        [
            (f"{prefix}_idle", act_idle, 1, 120, 30.0, True, False),
            (f"{prefix}_slither", act_slit, 1, 90, 30.0, True, False),
        ],
    )


def build_lizard():
    print("\n=== BUILDING MOONSHINE_LIZARD ===")
    clear_all()
    bpy.ops.import_scene.gltf(filepath=os.path.join(SRC, "Podarcis_muralis_LOD2.glb"))
    arm = bpy.data.objects["Podarcis_Rig"]
    mesh = bpy.data.objects["Podarcis_LOD2"]
    for ob in list(bpy.data.objects):
        if ob not in (arm, mesh):
            bpy.data.objects.remove(ob, do_unlink=True)

    act_idle = next(a for a in bpy.data.actions if "Idle" in a.name)
    act_walk = next(a for a in bpy.data.actions if "Walk" in a.name)
    m_xform = Matrix.Rotation(-0.5 * math.pi, 4, "Z")
    sample_and_export_character(
        "moonshine_lizard",
        [(mesh, "lizard_body", 1)],
        arm,
        m_xform,
        [
            ("lizard_idle", act_idle, 1, 96, 24.0, True, False),
            ("lizard_walk", act_walk, 1, 48, 24.0, True, False),
        ],
    )


def add_hedgehog_quills(mesh_obj: bpy.types.Object):
    """Add ~520 rigged 3-sided dorsal spine needles inheriting exact armature weights from host faces."""
    bm = bmesh.new()
    bm.from_mesh(mesh_obj.data)
    bm.faces.ensure_lookup_table()
    bm.verts.ensure_lookup_table()
    uv_lay = bm.loops.layers.uv[0]
    dlayer = bm.verts.layers.deform.verify()

    zs = [v.co.z for v in bm.verts]
    ys = [v.co.y for v in bm.verts]
    z_min, z_max = min(zs), max(zs)
    y_min, y_max = min(ys), max(ys)
    z_cut = z_min + 0.42 * (z_max - z_min)
    # In Hedgehog.blend snout is at -Y, rump at +Y; quills start behind forehead (`y > y_min + 0.22 * len_y`)
    y_front = y_min + 0.22 * (y_max - y_min)
    y_back = y_max - 0.04 * (y_max - y_min)

    cands = []
    for f in bm.faces:
        c = f.calc_center_median()
        if c.z > z_cut and f.normal.z > 0.12 and y_front < c.y < y_back:
            cands.append((c.copy(), f.normal.copy(), dict(f.verts[0][dlayer])))

    step = max(1, len(cands) // 540)
    picked = cands[::step][:540]
    r_base = 0.0032
    length = 0.026
    for idx, (c, n, wdict) in enumerate(picked):
        # Tilt spines smoothly backward (+Y) and slightly outward with organic jitter
        j_x = 0.14 * math.sin(idx * 12.9898)
        j_y = 0.12 * math.cos(idx * 78.233)
        axis = (n * 0.68 + Vector((j_x, 0.72 + j_y, 0.15))).normalized()
        ref = Vector((1.0, 0.0, 0.0)) if abs(axis.x) < 0.8 else Vector((0.0, 1.0, 0.0))
        u_vec = axis.cross(ref).normalized()
        v_vec = axis.cross(u_vec).normalized()
        base_vs = []
        for k in range(3):
            ang = 2.0 * math.pi * (k / 3.0) + (idx * 0.7)
            p = c + (u_vec * math.cos(ang) + v_vec * math.sin(ang)) * r_base - n * 0.0015
            bv = bm.verts.new(p)
            for gi, gw in wdict.items():
                bv[dlayer][gi] = gw
            base_vs.append(bv)
        tip = bm.verts.new(c + axis * (length * (0.85 + 0.30 * ((idx % 7) / 6.0))))
        for gi, gw in wdict.items():
            tip[dlayer][gi] = gw
        # Map spine base to dark cuticle & tip to pale cream-white fur region for banded quills
        uv_base = (0.12, 0.12)
        uv_tip = (0.82, 0.18)
        for k in range(3):
            try:
                nf = bm.faces.new((base_vs[k], base_vs[(k + 1) % 3], tip))
                nf.material_index = 0
                for lp, uvc in zip(nf.loops, (uv_base, uv_base, uv_tip)):
                    lp[uv_lay].uv = uvc
            except ValueError:
                pass

    bm.to_mesh(mesh_obj.data)
    bm.free()
    print(f"  added {len(picked)} rigged dorsal quills to Hedgehog mesh")


def build_hedgehog():
    print("\n=== BUILDING MOONSHINE_HEDGEHOG ===")
    bpy.ops.wm.open_mainfile(filepath=os.path.join(SRC, "Hedgehog.blend"))
    arm = bpy.data.objects["Root"]
    mesh = bpy.data.objects["Hedgehog"]
    for ob in list(bpy.data.objects):
        if ob not in (arm, mesh):
            bpy.data.objects.remove(ob, do_unlink=True)

    add_hedgehog_quills(mesh)

    act_walk = bpy.data.actions["Walk"]
    act_roll = bpy.data.actions["Hedgehog Roll"]

    # Find exact peak-curl ball frame in `Hedgehog Roll` (minimum snout-to-rump distance!)
    arm.data.pose_position = "POSE"
    if arm.animation_data is None:
        arm.animation_data_create()
    arm.animation_data.action = act_roll
    b_head = next((b.name for b in arm.pose.bones if "head" in b.name.lower()), None)
    b_tail = next((b.name for b in arm.pose.bones if "tail" in b.name.lower()), None)
    f_ball = 45
    best_d = 1e9
    if b_head and b_tail:
        for fi in range(1, 91):
            bpy.context.scene.frame_set(fi)
            dg = bpy.context.evaluated_depsgraph_get()
            ae = arm.evaluated_get(dg)
            d = (ae.pose.bones[b_head].head - ae.pose.bones[b_tail].head).length
            if d < best_d:
                best_d = d
                f_ball = fi
    print(f"  detected Hedgehog Roll peak-curl ball frame: {f_ball} (head-tail dist={best_d:.4f})")

    # Faces -Y, 30 cm -> rotate 180 deg around Z (+Y forward) & scale 0.80 (24 cm Bohemian hedgehog!)
    m_xform = Matrix.Rotation(math.pi, 4, "Z") @ Matrix.Scale(0.80, 4)
    sample_and_export_character(
        "moonshine_hedgehog",
        [(mesh, "hedgehog_body", 1)],
        arm,
        m_xform,
        [
            ("hedgehog_walk", act_walk, 1, 39, 30.0, True, False),
            ("hedgehog_curl", act_roll, 1, f_ball, 30.0, False, False),
            ("hedgehog_ball_idle", act_roll, max(1, f_ball - 1), min(90, f_ball + 2), 12.0, True, False),
        ],
    )


def add_squirrel_ear_tufts(mesh_obj: bpy.types.Object, arm_obj: bpy.types.Object):
    """Add delicate Sciurus vulgaris ear-tuft fur cards weighted to bip001_head!"""
    if "bip001_head" not in arm_obj.data.bones or "bip001_head" not in mesh_obj.vertex_groups:
        return
    head_w = arm_obj.matrix_world @ arm_obj.data.bones["bip001_head"].head_local
    mw_inv = mesh_obj.matrix_world.inverted()
    vgi = mesh_obj.vertex_groups["bip001_head"].index

    bm = bmesh.new()
    bm.from_mesh(mesh_obj.data)
    uv_lay = bm.loops.layers.uv[0]
    dlayer = bm.verts.layers.deform.verify()

    # Head in Squirrel_A3 is around world (x=+/-0.024, y=+0.035, z=+0.225); add crossed tuft cards at ear tips!
    for sgn in (-1.0, +1.0):
        base_w = Vector((sgn * 0.022, head_w.y + 0.008, head_w.z + 0.042))
        tip_w = Vector((sgn * 0.028, head_w.y + 0.018, head_w.z + 0.078))
        for dx, dy in ((0.007, 0.0), (0.0, 0.007)):
            pts_w = [
                base_w + Vector((-dx, -dy, 0.0)),
                base_w + Vector((+dx, +dy, 0.0)),
                tip_w + Vector((+dx * 0.4, +dy * 0.4, 0.0)),
                tip_w + Vector((-dx * 0.4, -dy * 0.4, 0.0)),
            ]
            vs = []
            for pw in pts_w:
                v = bm.verts.new(mw_inv @ pw)
                v[dlayer][vgi] = 1.0
                vs.append(v)
            for quad in ((vs[0], vs[1], vs[2], vs[3]), (vs[0], vs[3], vs[2], vs[1])):
                try:
                    f = bm.faces.new(quad)
                    f.material_index = 0
                    # Sample fur-fringe alpha region of Squirrel_A3 tail/tuft UV (`u in [0.06..0.22], v in [0.82..0.96]`)
                    for lp, uvc in zip(f.loops, ((0.08, 0.84), (0.20, 0.84), (0.18, 0.95), (0.10, 0.95))):
                        lp[uv_lay].uv = uvc
                except ValueError:
                    pass

    bm.to_mesh(mesh_obj.data)
    bm.free()


def build_squirrel():
    print("\n=== BUILDING MOONSHINE_SQUIRREL ===")
    clear_all()
    bpy.ops.import_scene.fbx(filepath=os.path.join(SRC, "Squirrel_A3.Fbx"))
    arm = [o for o in bpy.data.objects if o.type == "ARMATURE"][0]
    mesh = [o for o in bpy.data.objects if o.type == "MESH"][0]
    for ob in list(bpy.data.objects):
        if ob not in (arm, mesh):
            bpy.data.objects.remove(ob, do_unlink=True)

    # Remove empty Channel1 UV map BEFORE adding ear tufts so Channel0 stays UV0!
    while len(mesh.data.uv_layers) > 1:
        mesh.data.uv_layers.remove(mesh.data.uv_layers[-1])
    add_squirrel_ear_tufts(mesh, arm)

    def find_act(sub):
        return next((a for a in bpy.data.actions if sub in a.name), None)

    # Faces -Y, 59 cm -> rotate 180 deg around Z (+Y forward) & scale 0.72 (42.5 cm nose-to-tail!)
    m_xform = Matrix.Rotation(math.pi, 4, "Z") @ Matrix.Scale(0.72, 4)
    sample_and_export_character(
        "moonshine_squirrel",
        [(mesh, "squirrel_body", 1)],
        arm,
        m_xform,
        [
            ("squirrel_idle", find_act("Idle"), 1, 120, 30.0, True, False),
            ("squirrel_eat",  find_act("Eat"),  1, 150, 30.0, True, False),
            ("squirrel_run",  find_act("Run"),  1, 35,  30.0, True, True),
            ("squirrel_walk", find_act("Walk"), 1, 60,  30.0, True, True),
        ],
    )


def build_spider_and_orb_web():
    print("\n=== BUILDING MOONSHINE_SPIDER & MOONSHINE_ORB_WEB ===")
    clear_all()
    # 1. 25-bone spider armature (+Y forward, +Z up, Z=0 tarsi, 42 mm base legspan)
    arm_data = bpy.data.armatures.new("moonshine_spider")
    arm = bpy.data.objects.new("moonshine_spider", arm_data)
    bpy.context.scene.collection.objects.link(arm)
    bpy.context.view_layer.objects.active = arm
    bpy.ops.object.mode_set(mode="EDIT")
    eb = arm_data.edit_bones

    def add_b(nm, hd, tl, par=None):
        b = eb.new(nm)
        b.head = Vector(hd)
        b.tail = Vector(tl)
        b.roll = 0.0
        if par:
            b.parent = eb[par]
        return b

    add_b("root", (0.0, 0.0, 0.0), (0.0, 0.004, 0.0), None)
    add_b("cephalothorax", (0.0, -0.001, 0.0055), (0.0, 0.0045, 0.0058), "root")
    add_b("abdomen", (0.0, -0.0015, 0.0062), (0.0, -0.0115, 0.0075), "cephalothorax")

    # 4 pairs of 2-segment arachnid legs (`femur` rising to high arch knee, `tibia` descending to Z=0 tarsus!)
    leg_angles_deg = [52.0, 18.0, -20.0, -56.0]
    for li, ang_d in enumerate(leg_angles_deg, start=1):
        ang = math.radians(ang_d)
        for side, sgn in (("R", +1.0), ("L", -1.0)):
            hx, hy = sgn * 0.0024, 0.0012 + (2.5 - li) * 0.0011
            kx = sgn * (0.0115 * math.cos(ang * 0.45))
            ky = hy + 0.0115 * math.sin(ang)
            fx = sgn * (0.0205 * math.cos(ang * 0.35))
            fy = hy + 0.0205 * math.sin(ang)
            fnm = f"leg_{li}_femur.{side}"
            tnm = f"leg_{li}_tibia.{side}"
            add_b(fnm, (hx, hy, 0.0058), (kx, ky, 0.0125), "cephalothorax")
            add_b(tnm, (kx, ky, 0.0125), (fx, fy, 0.0002), fnm)

    bpy.ops.object.mode_set(mode="OBJECT")
    vg_names = [b.name for b in arm.data.bones]
    vgi = {nm: i for i, nm in enumerate(vg_names)}

    def make_spider_skin(skin_name: str, is_orb: bool) -> bpy.types.Object:
        bm = bmesh.new()
        uv_lay = bm.loops.layers.uv.new("UVMap")
        dl = bm.verts.layers.deform.verify()

        def add_ellip(center: Vector, radii: Vector, b_idx: int, u0, u1, v0, v1, n_lat=8, n_lon=12):
            rings = []
            for i in range(n_lat + 1):
                lat = -0.5 * math.pi + math.pi * (i / float(n_lat))
                cl = max(0.06, math.cos(lat))
                sl = math.sin(lat)
                v_uv = v0 + (v1 - v0) * (i / float(n_lat))
                row = []
                for j in range(n_lon):
                    lon = 2.0 * math.pi * (j / float(n_lon))
                    co = Vector((center.x + radii.x * cl * math.cos(lon), center.y + radii.y * sl, center.z + radii.z * cl * math.sin(lon)))
                    v = bm.verts.new(co)
                    v[dl][b_idx] = 1.0
                    # Top (+Z, sin(lon)=+1 -> lon=pi/2) centers at mid-U so dorsal cross faces straight +Z!
                    u_frac = ((lon - 0.5 * math.pi) % (2.0 * math.pi)) / (2.0 * math.pi)
                    u_p = 1.0 - abs(2.0 * u_frac - 1.0)
                    row.append((v, u0 + (u1 - u0) * u_p, v_uv))
                rings.append(row)
            for i in range(n_lat):
                for j in range(n_lon):
                    j2 = (j + 1) % n_lon
                    p00, p01, p11, p10 = rings[i][j], rings[i][j2], rings[i + 1][j2], rings[i + 1][j]
                    try:
                        f = bm.faces.new((p00[0], p01[0], p11[0], p10[0]))
                        f.material_index = 0
                        for lp, p in zip(f.loops, (p00, p01, p11, p10)):
                            lp[uv_lay].uv = (p[1], p[2])
                    except ValueError:
                        pass

        # Cephalothorax (`u in [0.58..0.94], v in [0.58..0.94]`)
        add_ellip(Vector((0.0, 0.0018, 0.0058)), Vector((0.0026, 0.0034, 0.0020)), vgi["cephalothorax"], 0.58, 0.94, 0.58, 0.94)
        # Abdomen (`u in [0.06..0.50], v in [0.50..0.94]`) — plump spherical on Araneus, sleeker oval on Tegenaria!
        if is_orb:
            add_ellip(Vector((0.0, -0.0068, 0.0080)), Vector((0.0054, 0.0062, 0.0052)), vgi["abdomen"], 0.06, 0.50, 0.50, 0.94, 10, 14)
        else:
            add_ellip(Vector((0.0, -0.0066, 0.0068)), Vector((0.0033, 0.0058, 0.0031)), vgi["abdomen"], 0.06, 0.50, 0.50, 0.94, 10, 14)

        # 8 Jointed Tapered Legs + 2 Pedipalps (`u in [0.06..0.94], v in [0.06..0.42]`)
        leg_scale = 1.0 if is_orb else 1.28
        for li, ang_d in enumerate(leg_angles_deg, start=1):
            ang = math.radians(ang_d)
            for side, sgn in (("R", +1.0), ("L", -1.0)):
                hx, hy = sgn * 0.0023, 0.0012 + (2.5 - li) * 0.0011
                kx = sgn * (0.0115 * leg_scale * math.cos(ang * 0.45))
                ky = hy + 0.0115 * leg_scale * math.sin(ang)
                fx = sgn * (0.0205 * leg_scale * math.cos(ang * 0.35))
                fy = hy + 0.0205 * leg_scale * math.sin(ang)
                if_fem = vgi[f"leg_{li}_femur.{side}"]
                if_tib = vgi[f"leg_{li}_tibia.{side}"]
                pts = [
                    (Vector((hx, hy, 0.0058)), 0.00058, {if_fem: 1.0}, 0.06),
                    (Vector((0.5 * (hx + kx), 0.5 * (hy + ky), 0.0094)), 0.00052, {if_fem: 1.0}, 0.18),
                    (Vector((kx, ky, 0.0125)), 0.00046, {if_fem: 0.5, if_tib: 0.5}, 0.26),
                    (Vector((0.5 * (kx + fx), 0.5 * (ky + fy), 0.0062)), 0.00034, {if_tib: 1.0}, 0.34),
                    (Vector((fx, fy, 0.0002)), 0.00020, {if_tib: 1.0}, 0.42),
                ]
                l_rings = []
                for pt, rad, wmap, v_uv in pts:
                    rg = []
                    for k in range(5):
                        a_k = 2.0 * math.pi * (k / 5.0)
                        v = bm.verts.new(Vector((pt.x + rad * math.cos(a_k), pt.y + rad * math.sin(a_k), pt.z + rad * 0.8 * math.sin(a_k))))
                        for bi, wt in wmap.items():
                            v[dl][bi] = wt
                        rg.append((v, 0.10 + 0.80 * (k / 5.0), v_uv))
                    l_rings.append(rg)
                for ri in range(len(l_rings) - 1):
                    for k in range(5):
                        k2 = (k + 1) % 5
                        q00, q01, q11, q10 = l_rings[ri][k], l_rings[ri][k2], l_rings[ri + 1][k2], l_rings[ri + 1][k]
                        try:
                            f = bm.faces.new((q00[0], q01[0], q11[0], q10[0]))
                            f.material_index = 0
                            for lp, q in zip(f.loops, (q00, q01, q11, q10)):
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
        return ob

    sk_orb = make_spider_skin("spider_orb", True)
    sk_fun = make_spider_skin("spider_funnel", False)
    sample_and_export_character("moonshine_spider", [(sk_orb, "spider_orb", 1), (sk_fun, "spider_funnel", 1)], arm, Matrix.Identity(4), [])

    # 2A. Unit 1.0 m Gap/Branch Bridge Orb-Web CGF (`x in [-0.5..+0.5], z in [-0.5..+0.5]`, scaled to exact measured gap!)
    def export_web_quad(name: str, x0: float, x1: float, z0: float, z1: float):
        clear_all()
        bm = bmesh.new()
        uv_lay = bm.loops.layers.uv.new("UVMap")
        for y_off, flip in ((0.0, False), (0.0002, True)):
            v0 = bm.verts.new(Vector((x0, y_off, z0)))
            v1 = bm.verts.new(Vector((x1, y_off, z0)))
            v2 = bm.verts.new(Vector((x1, y_off, z1)))
            v3 = bm.verts.new(Vector((x0, y_off, z1)))
            quad = (v0, v3, v2, v1) if flip else (v0, v1, v2, v3)
            # In CryEngine/OpenGL UV, v=1 is top of image (`z1`), v=0 is bottom (`z0`)
            uvs = ((0.0, 0.0), (0.0, 1.0), (1.0, 1.0), (1.0, 0.0)) if flip else ((0.0, 0.0), (1.0, 0.0), (1.0, 1.0), (0.0, 1.0))
            f = bm.faces.new(quad)
            f.material_index = 0
            for lp, uvc in zip(f.loops, uvs):
                lp[uv_lay].uv = uvc
        me_w = bpy.data.meshes.new(name)
        bm.to_mesh(me_w)
        bm.free()
        ob_w = bpy.data.objects.new(name, me_w)
        bpy.context.scene.collection.objects.link(ob_w)
        export_static_cgf(ob_w, name, 1)

    export_web_quad("moonshine_orb_web", -0.5, 0.5, -0.5, 0.5)
    # 2B. Unit 1.0 m 90-Degree Corner/Eave Orb-Web CGF (`origin = (0,0,0)` at exact wall-ceiling corner,
    #     extends `+X` along ceiling/eave/branch `[0..+1.0]` and `-Z` down wall/post `[-1.0..0]`)!
    export_web_quad("moonshine_orb_web_corner", 0.0, 1.0, -1.0, 0.0)


def build_glowworm_cgf():
    print("\n=== BUILDING MOONSHINE_GLOWWORM CGF ===")
    clear_all()
    bm = bmesh.new()
    uv_lay = bm.loops.layers.uv.new("UVMap")
    # 18 mm segmented larviform female Lampyris noctiluca (+Y head, -Y bioluminescent tail lantern!)
    profile = [
        # (y_m, rx_m, rz_m, is_lantern)
        (-0.0090, 0.0011, 0.0008, True),
        (-0.0072, 0.0019, 0.0013, True),
        (-0.0050, 0.0023, 0.0015, True),
        (-0.0025, 0.0025, 0.0016, False),
        ( 0.0005, 0.0026, 0.0017, False),
        ( 0.0035, 0.0025, 0.0016, False),
        ( 0.0065, 0.0021, 0.0014, False),
        ( 0.0090, 0.0012, 0.0009, False),
    ]
    rings = []
    for ym, rx, rz, is_lant in profile:
        row = []
        for j in range(10):
            ang = 2.0 * math.pi * (j / 10.0)
            z = max(0.0001, 0.0012 + rz * math.sin(ang))
            v = bm.verts.new(Vector((rx * math.cos(ang), ym, z)))
            row.append((v, j / 10.0, is_lant))
        rings.append(row)
    for ri in range(len(rings) - 1):
        is_lant = rings[ri][0][2] and rings[ri + 1][0][2]
        v0_uv, v1_uv = (0.10, 0.40) if is_lant else (0.58, 0.92)
        for j in range(10):
            j2 = (j + 1) % 10
            p00, p01, p11, p10 = rings[ri][j], rings[ri][j2], rings[ri + 1][j2], rings[ri + 1][j]
            try:
                f = bm.faces.new((p00[0], p01[0], p11[0], p10[0]))
                f.material_index = 1 if is_lant else 0
                for lp, uvc in zip(f.loops, ((p00[1], v0_uv), (p01[1], v0_uv), (p11[1], v1_uv), (p10[1], v1_uv))):
                    lp[uv_lay].uv = uvc
            except ValueError:
                pass
    me_g = bpy.data.meshes.new("moonshine_glowworm")
    bm.to_mesh(me_g)
    bm.free()
    ob_g = bpy.data.objects.new("moonshine_glowworm", me_g)
    bpy.context.scene.collection.objects.link(ob_g)
    export_static_cgf(ob_g, "moonshine_glowworm", 2)


def main():
    os.makedirs(OUTDIR, exist_ok=True)
    for fn in os.listdir(OUTDIR):
        try:
            os.remove(os.path.join(OUTDIR, fn))
        except OSError:
            pass

    build_frog()
    build_salamander()
    build_snake("Natrix_helvetica_LOD2.glb", "Natrix_Rig", "Natrix_LOD2", "moonshine_natrix", "natrix_body", "natrix")
    build_snake("Vipera_LOD2.glb", "Vipera_Rig", "Vipera_LOD2", "moonshine_vipera", "vipera_body", "vipera")
    build_lizard()
    build_spider_and_orb_web()
    build_hedgehog()
    build_squirrel()
    build_glowworm_cgf()

    print("\n=== ALL EXPORTED WILDLIFE FILES ===")
    for fn in sorted(os.listdir(OUTDIR)):
        if not fn.endswith(".dae"):
            print(f"  {fn:38s} {os.path.getsize(os.path.join(OUTDIR, fn)):10d} bytes")


if __name__ == "__main__":
    main()
