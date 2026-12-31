#!/usr/bin/env python3
"""Build 1024x1024 diffuse (_diff.tif) + CryEngine DirectX normal/smoothness (_ddna.tif)
textures, .mtl materials (MTL_FLAG_NOSHADOW = 524464), and .cdf character definitions for
Phases 1B, 2, 3, and 4 of Bohemian Ambient Wildlife (mod/WILDLIFE_PLAN.md):

  Phase 1B (Objects/characters/animals/moonshine_amphibian/):
    - moonshine_edible_frog     (Pelophylax kl. esculentus — cg-bob Animated Frog rig)
    - moonshine_marsh_frog      (Pelophylax ridibundus olive-bronze morph — cg-bob rig)
    - moonshine_fire_salamander (Salamandra salamandra — snowmuffin rig)

  Phase 2 (Objects/characters/animals/moonshine_reptile/):
    - moonshine_grass_snake     (Natrix natrix — snowmuffin Natrix rig, unified 1024 atlas)
    - moonshine_slow_worm       (Anguis fragilis — copper-bronze morph on Natrix rig)
    - moonshine_adder           (Vipera berus — snowmuffin Vipera rig, unified 1024 atlas)
    - moonshine_sand_lizard     (Lacerta agilis — emerald-flanked male on Podarcis rig)
    - moonshine_wall_lizard     (Podarcis muralis — mottled stone-brown on Podarcis rig)

  Phase 3 (Objects/characters/animals/moonshine_spider/):
    - moonshine_cross_spider    (Araneus diadematus — CC0 GBIF 6195603252 Scott Shanks)
    - moonshine_house_spider    (Tegenaria domestica — CC0 GBIF 6130363489 Simon Thon)
    - moonshine_orb_web         (Gossamer radial + spiral silk wheel for moonshine_orb_web.cgf)

  Phase 4 (Objects/characters/animals/moonshine_mammal/):
    - moonshine_hedgehog        (Erinaceus roumanicus — katerynabondarenko rig)
    - moonshine_red_squirrel    (Sciurus vulgaris rufous morph — animated3d Squirrel_A3 rig)
    - moonshine_dark_squirrel   (Sciurus vulgaris dark Bohemian morph — Squirrel_A3 rig)
    - moonshine_glowworm        (Lampyris noctiluca — segmented bioluminescent glow-worm)
"""

from __future__ import annotations

import argparse
import math
from pathlib import Path
import numpy as np
from PIL import Image, ImageDraw, ImageFilter

REPO = Path(__file__).resolve().parent.parent
PAK = REPO / "mod/assets/pak"


def save_tif_pair(out_tifs: Path, name: str, diff_rgba: np.ndarray, ddna_rgba: np.ndarray) -> None:
    Image.fromarray(diff_rgba, "RGBA").save(out_tifs / f"{name}_diff.tif", compression="tiff_lzw")
    Image.fromarray(diff_rgba, "RGBA").save(out_tifs / f"{name}_diff.png")
    Image.fromarray(ddna_rgba, "RGBA").save(out_tifs / f"{name}_ddna.tif", compression="tiff_lzw")


def height_to_ddna(h: np.ndarray, strength: float, smoothness: float | np.ndarray) -> np.ndarray:
    dy, dx = np.gradient(h.astype(np.float32) * strength)
    nx = -dx
    ny = -dy
    nz = np.ones_like(dx)
    inv = 1.0 / np.sqrt(nx * nx + ny * ny + nz * nz)
    out = np.zeros((h.shape[0], h.shape[1], 4), dtype=np.uint8)
    out[:, :, 0] = np.clip((nx * inv * 0.5 + 0.5) * 255.0 + 0.5, 0, 255).astype(np.uint8)
    out[:, :, 1] = np.clip((ny * inv * 0.5 + 0.5) * 255.0 + 0.5, 0, 255).astype(np.uint8)
    out[:, :, 2] = 255
    if isinstance(smoothness, np.ndarray):
        out[:, :, 3] = np.clip(smoothness * 255.0 + 0.5, 0, 255).astype(np.uint8)
    else:
        out[:, :, 3] = int(round(float(smoothness) * 255.0))
    return out


def ogl_normal_to_ddna(nrm_im: Image.Image, rough_im: Image.Image | None, size: tuple[int, int], smooth_scale: float = 1.0, smooth_bias: float = 0.0) -> np.ndarray:
    """Convert OpenGL (+Y) tangent normal + linear roughness into CryEngine DirectX (-Y) _ddna RGBA."""
    nrm = np.asarray(nrm_im.convert("RGB").resize(size, Image.Resampling.LANCZOS), dtype=np.float32)
    out = np.zeros((size[1], size[0], 4), dtype=np.uint8)
    out[:, :, 0] = np.clip(nrm[:, :, 0], 0, 255).astype(np.uint8)
    out[:, :, 1] = np.clip(255.0 - nrm[:, :, 1], 0, 255).astype(np.uint8)  # Flip +Y OpenGL -> -Y DirectX!
    out[:, :, 2] = 255
    if rough_im is not None:
        rgh = np.asarray(rough_im.convert("L").resize(size, Image.Resampling.LANCZOS), dtype=np.float32) / 255.0
        sm = np.clip((1.0 - rgh) * smooth_scale + smooth_bias, 0.08, 0.92)
        out[:, :, 3] = np.clip(sm * 255.0 + 0.5, 0, 255).astype(np.uint8)
    else:
        out[:, :, 3] = int(round(np.clip(smooth_bias, 0.1, 0.9) * 255.0))
    return out


def dx_normal_to_ddna(nrm_im: Image.Image, rough_im: Image.Image | None, size: tuple[int, int], smooth_scale: float = 1.0, smooth_bias: float = 0.0) -> np.ndarray:
    """Pack already-DirectX (-Y) tangent normal + roughness into CryEngine _ddna RGBA."""
    nrm = np.asarray(nrm_im.convert("RGB").resize(size, Image.Resampling.LANCZOS), dtype=np.float32)
    out = np.zeros((size[1], size[0], 4), dtype=np.uint8)
    out[:, :, 0] = np.clip(nrm[:, :, 0], 0, 255).astype(np.uint8)
    out[:, :, 1] = np.clip(nrm[:, :, 1], 0, 255).astype(np.uint8)
    out[:, :, 2] = 255
    if rough_im is not None:
        rgh = np.asarray(rough_im.convert("L").resize(size, Image.Resampling.LANCZOS), dtype=np.float32) / 255.0
        sm = np.clip((1.0 - rgh) * smooth_scale + smooth_bias, 0.08, 0.92)
        out[:, :, 3] = np.clip(sm * 255.0 + 0.5, 0, 255).astype(np.uint8)
    else:
        out[:, :, 3] = int(round(np.clip(smooth_bias, 0.1, 0.9) * 255.0))
    return out


def write_single_submtl_and_cdf(
    rel_dir: str,
    mtl_name: str,
    chr_name: str,
    skin_name: str,
    comment: str,
    diffuse: str = "0.46,0.46,0.46",
    specular: str = "0.012,0.012,0.012",
    shininess: int = 24,
    alpha_test: float = 0.0,
    opacity: float = 1.0,
    indirect: str = "0.35,0.35,0.35",
    emissive: str = "",
    second_submtl_spec: tuple[str, str, int] | None = None,
) -> None:
    out_dir = PAK / rel_dir
    out_dir.mkdir(parents=True, exist_ok=True)
    rel_lo = rel_dir.lower()
    atest = f' AlphaTest="{alpha_test:.2f}"' if alpha_test > 0 else ""
    emis = f' Emissive="{emissive}"' if emissive else ""

    sub2 = ""
    if second_submtl_spec is not None:
        d2, sp2, sh2 = second_submtl_spec
        sub2 = (
            '\t\t<Material Name="SubMtl2" MtlFlags="524464" Shader="Illum" GenMask="20000010000000" '
            f'StringGenMask="%NORMAL_MAP%SUBSURFACE_SCATTERING" SurfaceType="" MatTemplate="" '
            f'Diffuse="{d2}" Specular="{sp2}" Opacity="1" Shininess="{sh2}" vertModifType="0" LayerAct="1">\n'
            "\t\t\t<Textures>\n"
            f'\t\t\t\t<Texture Map="Diffuse" File="{rel_lo}/{mtl_name}_diff.tif" />\n'
            f'\t\t\t\t<Texture Map="Bumpmap" File="{rel_lo}/{mtl_name}_ddna.tif" />\n'
            "\t\t\t</Textures>\n"
            f'\t\t\t<PublicParams EmittanceMapGamma="1" IndirectColor="{indirect}" RockDarkeningSoftEdge="0" RockDarkeningStrength="0" RockDarkeningThreshold="0" SSSIndex="0" />\n'
            "\t\t</Material>\n"
        )

    mtl_xml = (
        '<?xml version="1.0" encoding="us-ascii"?>\n'
        f"<!-- {comment} -->\n"
        '<Material MtlFlags="524592" vertModifType="0">\n'
        "\t<SubMaterials>\n"
        '\t\t<Material Name="SubMtl1" MtlFlags="524464" Shader="Illum" GenMask="20000010000000" '
        'StringGenMask="%NORMAL_MAP%SUBSURFACE_SCATTERING" SurfaceType="" MatTemplate="" '
        f'Diffuse="{diffuse}" Specular="{specular}"{emis} Opacity="{opacity:.2f}" Shininess="{shininess}"{atest} '
        'vertModifType="0" LayerAct="1">\n'
        "\t\t\t<Textures>\n"
        f'\t\t\t\t<Texture Map="Diffuse" File="{rel_lo}/{mtl_name}_diff.tif" />\n'
        f'\t\t\t\t<Texture Map="Bumpmap" File="{rel_lo}/{mtl_name}_ddna.tif" />\n'
        "\t\t\t</Textures>\n"
        f'\t\t\t<PublicParams EmittanceMapGamma="1" IndirectColor="{indirect}" RockDarkeningSoftEdge="0" RockDarkeningStrength="0" RockDarkeningThreshold="0" SSSIndex="0" />\n'
        "\t\t</Material>\n"
        f"{sub2}"
        "\t</SubMaterials>\n"
        f'\t<PublicParams EmittanceMapGamma="1" IndirectColor="{indirect}" RockDarkeningSoftEdge="0" RockDarkeningStrength="0" RockDarkeningThreshold="0" SSSIndex="0" />\n'
        "</Material>\n"
    )
    (out_dir / f"{mtl_name}.mtl").write_text(mtl_xml, encoding="utf-8", newline="\n")

    if chr_name and skin_name:
        cdf_xml = (
            '<?xml version="1.0" encoding="us-ascii"?>\n'
            "<CharacterDefinition>\n"
            f'\t<Model File="{rel_lo}/{chr_name}.chr" />\n'
            "\t<AttachmentList>\n"
            f'\t\t<Attachment Type="CA_SKIN" AName="body" '
            f'Binding="{rel_lo}/{skin_name}.skin" '
            f'Material="{rel_lo}/{mtl_name}.mtl" Flags="0" />\n'
            "\t</AttachmentList>\n"
            "</CharacterDefinition>\n"
        )
        (out_dir / f"{mtl_name}.cdf").write_text(cdf_xml, encoding="utf-8", newline="\n")


def build_phase1b_amphibians(unpack: Path, out_tifs: Path) -> None:
    rel = "Objects/characters/animals/moonshine_amphibian"
    # 1. Edible Green Water Frog (Pelophylax kl. esculentus) from cg-bob common_frog_col1.png
    c1 = np.asarray(Image.open(unpack / "frog/blender/textures/common_frog_col1.png").convert("RGB").resize((1024, 1024), Image.Resampling.LANCZOS), dtype=np.float32) / 255.0
    c3 = np.asarray(Image.open(unpack / "frog/blender/textures/common_frog_col3.png").convert("RGB").resize((1024, 1024), Image.Resampling.LANCZOS), dtype=np.float32) / 255.0

    # Enhance grass-emerald dorsal hue on Pelophylax kl. esculentus while keeping cream belly & dark spots
    grn_mask = np.clip((c1[:, :, 1] - c1[:, :, 0]) * 4.5, 0.0, 1.0)
    edible = c1.copy()
    edible[:, :, 0] = np.clip(c1[:, :, 0] * (1.0 - 0.16 * grn_mask), 0.0, 1.0)
    edible[:, :, 1] = np.clip(c1[:, :, 1] * (1.0 + 0.18 * grn_mask), 0.0, 1.0)
    edible[:, :, 2] = np.clip(c1[:, :, 2] * (1.0 - 0.12 * grn_mask), 0.0, 1.0)

    # Subtle moist amphibian skin micro-granulation heightfield
    yy, xx = np.mgrid[0:1024, 0:1024].astype(np.float32)
    lum = 0.299 * edible[:, :, 0] + 0.587 * edible[:, :, 1] + 0.114 * edible[:, :, 2]
    pores = 0.5 + 0.25 * np.sin(xx * 0.45) * np.cos(yy * 0.45) + 0.25 * np.sin(xx * 1.1 + yy * 0.8)
    h_frog = np.clip(lum * 0.65 + pores * 0.18, 0.0, 1.0)
    ddna_frog = height_to_ddna(h_frog, strength=1.8, smoothness=0.76)

    edible_rgba = np.dstack([np.clip(edible * 255.0 + 0.5, 0, 255).astype(np.uint8), np.full((1024, 1024), 255, dtype=np.uint8)])
    save_tif_pair(out_tifs, "moonshine_edible_frog", edible_rgba, ddna_frog)
    write_single_submtl_and_cdf(
        rel, "moonshine_edible_frog", "moonshine_frog", "frog_body",
        "Edible Green Water Frog (Pelophylax kl. esculentus) — cg-bob Animated Frog rig",
        diffuse="0.46,0.48,0.44", specular="0.016,0.017,0.016", shininess=36,
    )

    # 2. Marsh Frog olive-bronze morph
    marsh = np.clip(0.62 * c3 + 0.38 * c1, 0.0, 1.0)
    marsh_rgba = np.dstack([np.clip(marsh * 255.0 + 0.5, 0, 255).astype(np.uint8), np.full((1024, 1024), 255, dtype=np.uint8)])
    save_tif_pair(out_tifs, "moonshine_marsh_frog", marsh_rgba, height_to_ddna(h_frog, strength=1.8, smoothness=0.72))
    write_single_submtl_and_cdf(
        rel, "moonshine_marsh_frog", "moonshine_frog", "frog_body",
        "Marsh Frog (Pelophylax ridibundus) — cg-bob Animated Frog rig",
        diffuse="0.46,0.46,0.44", specular="0.015,0.016,0.015", shininess=34,
    )

    # 3. Fire Salamander (Salamandra salamandra — snowmuffin)
    sal_d = unpack / "salamandra/textures"
    sal_col = np.asarray(Image.open(sal_d / "Salamandra_BaseColor.png").convert("RGB").resize((1024, 1024), Image.Resampling.LANCZOS), dtype=np.uint8)
    # Ensure bottom-right swatch [940:1024, 940:1024] is deep obsidian black for Face_LOD2 UVs!
    sal_col = sal_col.copy()
    sal_col[940:1024, 940:1024] = (10, 10, 12)
    sal_rgba = np.dstack([sal_col, np.full((1024, 1024), 255, dtype=np.uint8)])
    sal_ddna = ogl_normal_to_ddna(
        Image.open(sal_d / "Salamandra_Normal.png"),
        Image.open(sal_d / "Salamandra_Roughness.png"),
        (1024, 1024),
        smooth_scale=0.65,
        smooth_bias=0.32,
    )
    save_tif_pair(out_tifs, "moonshine_fire_salamander", sal_rgba, sal_ddna)
    write_single_submtl_and_cdf(
        rel, "moonshine_fire_salamander", "moonshine_salamander", "salamander_body",
        "European Fire Salamander (Salamandra salamandra) — snowmuffin rig",
        diffuse="0.48,0.48,0.48", specular="0.018,0.018,0.019", shininess=42,
        second_submtl_spec=("0.35,0.35,0.38", "0.028,0.028,0.030", 52),
    )
    print("built Phase 1B amphibians")


def pack_snake_atlas(
    body_col: Image.Image, body_nrm: Image.Image | None, body_rgh: Image.Image | None,
    head_col: Image.Image, head_nrm: Image.Image | None, head_rgh: Image.Image | None,
    rost_col: Image.Image, eye_col: Image.Image,
    smooth_bias: float = 0.22,
) -> tuple[np.ndarray, np.ndarray]:
    """Pack multi-material snake maps into unified 1024x1024 RGBA diffuse + DX _ddna!
    UV convention (matches build_wildlife_rigs_wl1.py):
      - Body:    u in [0.00..1.00], v in [0.50..1.00] -> img y in [0..512], x in [0..1024]
      - Head:    u in [0.01..0.49], v in [0.01..0.49] -> img y in [512..1024], x in [0..512]
      - Rostral: u in [0.51..0.74], v in [0.01..0.49] -> img y in [512..1024], x in [512..768]
      - Eye:     u in [0.76..0.92], v in [0.26..0.49] -> img y in [512..768], x in [768..960]
      - Swatches x in [960..1024]: Pupil y=[512..640], Mouth y=[640..768], Tongue y=[768..1024]
    """
    diff = np.zeros((1024, 1024, 4), dtype=np.uint8)
    diff[:, :, 3] = 255
    ddna = np.zeros((1024, 1024, 4), dtype=np.uint8)
    ddna[:, :, 0] = 128
    ddna[:, :, 1] = 128
    ddna[:, :, 2] = 255
    ddna[:, :, 3] = int(round((0.35 + smooth_bias) * 255))

    diff[0:512, 0:1024, :3] = np.asarray(body_col.convert("RGB").resize((1024, 512), Image.Resampling.LANCZOS), dtype=np.uint8)
    diff[512:1024, 0:512, :3] = np.asarray(head_col.convert("RGB").resize((512, 512), Image.Resampling.LANCZOS), dtype=np.uint8)
    diff[512:1024, 512:768, :3] = np.asarray(rost_col.convert("RGB").resize((256, 512), Image.Resampling.LANCZOS), dtype=np.uint8)
    diff[512:768, 768:960, :3] = np.asarray(eye_col.convert("RGB").resize((192, 256), Image.Resampling.LANCZOS), dtype=np.uint8)
    diff[768:1024, 768:960, :3] = (24, 20, 20)
    diff[512:640, 960:1024, :3] = (10, 10, 12)   # Pupil
    diff[640:768, 960:1024, :3] = (34, 24, 24)   # Mouth seam
    diff[768:1024, 960:1024, :3] = (38, 22, 26)  # Forked tongue

    if body_nrm is not None:
        ddna[0:512, 0:1024] = ogl_normal_to_ddna(body_nrm, body_rgh, (1024, 512), smooth_scale=0.65, smooth_bias=smooth_bias)
    if head_nrm is not None:
        ddna[512:1024, 0:512] = ogl_normal_to_ddna(head_nrm, head_rgh, (512, 512), smooth_scale=0.65, smooth_bias=smooth_bias)
    ddna[512:768, 768:960, 3] = 225  # Glossy eye cornea
    return diff, ddna


def build_phase2_reptiles(unpack: Path, out_tifs: Path) -> None:
    rel = "Objects/characters/animals/moonshine_reptile"

    # 1. Bohemian Grass Snake (Natrix natrix) — enhance golden-cream neck collar on Natrix_Head + Body
    nd = unpack / "natrix/textures"
    nb_col = Image.open(nd / "Natrix_Body_BaseColor.png").convert("RGB")
    nh_col = Image.open(nd / "Natrix_Head_BaseColor.png").convert("RGB")
    nr_col = Image.open(nd / "Natrix_Rostral_BaseColor.png").convert("RGB")
    eye_gold = Image.new("RGB", (128, 128), (156, 128, 52))

    # Brighten warm cream-yellow collar band at posterior margin of Natrix_Head (`x > 0.78` in Natrix_Head_BaseColor)
    nh_arr = np.asarray(nh_col, dtype=np.float32) / 255.0
    hh, hw, _ = nh_arr.shape
    yy, xx = np.mgrid[0:hh, 0:hw].astype(np.float32)
    tx = xx / float(hw - 1)
    ty = yy / float(hh - 1)
    # Pale yellow collar crescents on left & right nape (`tx in [0.76..0.93]`, dorsal-lateral `ty in [0.18..0.44] & [0.56..0.82]`)
    lat = np.exp(-((ty - 0.30) * 8.5) ** 2) + np.exp(-((ty - 0.70) * 8.5) ** 2)
    collar = np.exp(-((tx - 0.84) * 16.0) ** 2) * np.clip(lat, 0.0, 1.0) * 0.78
    blk_post = np.exp(-((tx - 0.93) * 20.0) ** 2) * np.clip(lat, 0.0, 1.0) * 0.72
    nh_natrix = nh_arr * (1.0 - collar[:, :, None]) + np.array([0.92, 0.84, 0.36], dtype=np.float32)[None, None, :] * collar[:, :, None]
    nh_natrix = nh_natrix * (1.0 - blk_post[:, :, None]) + np.array([0.05, 0.05, 0.05], dtype=np.float32)[None, None, :] * blk_post[:, :, None]

    gs_diff, gs_ddna = pack_snake_atlas(
        nb_col, Image.open(nd / "Natrix_Body_Normal.png"), Image.open(nd / "Natrix_Body_Roughness.png"),
        Image.fromarray(np.clip(nh_natrix * 255.0 + 0.5, 0, 255).astype(np.uint8)),
        Image.open(nd / "Natrix_Head_Normal.png"), Image.open(nd / "Natrix_Head_Roughness.png"),
        nr_col, eye_gold, smooth_bias=0.20,
    )
    save_tif_pair(out_tifs, "moonshine_grass_snake", gs_diff, gs_ddna)
    write_single_submtl_and_cdf(
        rel, "moonshine_grass_snake", "moonshine_natrix", "natrix_body",
        "Bohemian Grass Snake (Natrix natrix) — snowmuffin Natrix rig",
        diffuse="0.46,0.46,0.45", specular="0.014,0.014,0.014", shininess=30,
    )

    # 2. Slow Worm (Anguis fragilis) — smooth burnished bronze-copper coat on Natrix rig!
    nb_blur = np.asarray(nb_col.resize((1024, 512), Image.Resampling.LANCZOS).filter(ImageFilter.GaussianBlur(6.0)), dtype=np.float32) / 255.0
    lum_b = 0.299 * nb_blur[:, :, 0] + 0.587 * nb_blur[:, :, 1] + 0.114 * nb_blur[:, :, 2]
    yb, xb = np.mgrid[0:512, 0:1024].astype(np.float32)
    vy = yb / 511.0
    # Dorsal bronze-gold midline (`vy ~ 0.50`) with rich dark copper-brown flanks
    dors = np.exp(-((vy - 0.50) * 3.8) ** 2)
    sw_body = np.dstack([
        np.clip((0.32 + 0.34 * dors) * (0.75 + 0.45 * lum_b), 0.0, 1.0),
        np.clip((0.20 + 0.23 * dors) * (0.75 + 0.45 * lum_b), 0.0, 1.0),
        np.clip((0.11 + 0.10 * dors) * (0.75 + 0.45 * lum_b), 0.0, 1.0),
    ])
    nh_blur = np.asarray(nh_col.resize((512, 512), Image.Resampling.LANCZOS).filter(ImageFilter.GaussianBlur(5.0)), dtype=np.float32) / 255.0
    lum_h = 0.299 * nh_blur[:, :, 0] + 0.587 * nh_blur[:, :, 1] + 0.114 * nh_blur[:, :, 2]
    sw_head = np.dstack([np.clip(0.54 * lum_h + 0.12, 0, 1), np.clip(0.37 * lum_h + 0.07, 0, 1), np.clip(0.20 * lum_h + 0.04, 0, 1)])

    sw_diff, sw_ddna = pack_snake_atlas(
        Image.fromarray(np.clip(sw_body * 255, 0, 255).astype(np.uint8)),
        Image.open(nd / "Natrix_Body_Normal.png"), Image.open(nd / "Natrix_Body_Roughness.png"),
        Image.fromarray(np.clip(sw_head * 255, 0, 255).astype(np.uint8)),
        Image.open(nd / "Natrix_Head_Normal.png"), Image.open(nd / "Natrix_Head_Roughness.png"),
        Image.fromarray(np.clip(sw_head[:256, :256] * 255, 0, 255).astype(np.uint8)),
        Image.new("RGB", (128, 128), (110, 72, 36)),
        smooth_bias=0.38,  # Glossy osteoderm scales!
    )
    save_tif_pair(out_tifs, "moonshine_slow_worm", sw_diff, sw_ddna)
    write_single_submtl_and_cdf(
        rel, "moonshine_slow_worm", "moonshine_natrix", "natrix_body",
        "Slow Worm (Anguis fragilis) — snowmuffin Natrix rig",
        diffuse="0.48,0.46,0.44", specular="0.018,0.016,0.014", shininess=38,
    )

    # 3. European Adder (Vipera berus — snowmuffin Vipera rig)
    vd = unpack / "vipera/textures"
    vp_diff, vp_ddna = pack_snake_atlas(
        Image.open(vd / "Vipera_Body_BaseColor_v12.png"),
        Image.open(vd / "Vipera_Neck11_Body_Normal.png"),
        Image.open(vd / "Vipera_Body_Roughness_v12.png"),
        Image.open(vd / "Vipera_Lip07_BaseColor.png"),
        Image.open(vd / "Vipera_Neck11_Head_Normal.png"),
        Image.open(vd / "Vipera_Lip07_Roughness.png"),
        Image.open(vd / "Vipera_Front_BaseColor_v10.png"),
        Image.open(vd / "Vipera_Eye_BaseColor_v9.png"),
        smooth_bias=0.14,  # Matte keeled viper scales
    )
    save_tif_pair(out_tifs, "moonshine_adder", vp_diff, vp_ddna)
    write_single_submtl_and_cdf(
        rel, "moonshine_adder", "moonshine_vipera", "vipera_body",
        "European Adder (Vipera berus) — snowmuffin Vipera rig",
        diffuse="0.46,0.46,0.46", specular="0.011,0.011,0.011", shininess=20,
    )

    # 4 & 5. Wall Lizard (Podarcis muralis) & Breeding-Male Sand Lizard (Lacerta agilis)
    pd = unpack / "podarcis/textures"
    pod_col = np.asarray(Image.open(pd / "Podarcis_BaseColor.png").convert("RGB").resize((1024, 1024), Image.Resampling.LANCZOS), dtype=np.float32) / 255.0
    pod_ddna = ogl_normal_to_ddna(
        Image.open(pd / "Podarcis_Normal.png"),
        Image.open(pd / "Podarcis_Roughness.png"),
        (1024, 1024),
        smooth_scale=0.65,
        smooth_bias=0.18,
    )
    wl_rgba = np.dstack([np.clip(pod_col * 255.0 + 0.5, 0, 255).astype(np.uint8), np.full((1024, 1024), 255, dtype=np.uint8)])
    save_tif_pair(out_tifs, "moonshine_wall_lizard", wl_rgba, pod_ddna)
    write_single_submtl_and_cdf(
        rel, "moonshine_wall_lizard", "moonshine_lizard", "lizard_body",
        "Common Wall Lizard (Podarcis muralis) — snowmuffin Podarcis rig",
        diffuse="0.46,0.46,0.45", specular="0.013,0.013,0.013", shininess=26,
    )

    # Sand Lizard (Lacerta agilis): dorsal pelt island sits in x in [40..440], y in [520..980] of 1024x1024!
    # Measure dorsal island midline per row and tint lateral flanks vivid breeding-male emerald green!
    sand = pod_col.copy()
    lum_p = 0.299 * pod_col[:, :, 0] + 0.587 * pod_col[:, :, 1] + 0.114 * pod_col[:, :, 2]
    for ry in range(480, 995):
        xs = np.where(lum_p[ry, :450] > 0.04)[0]
        if len(xs) >= 14:
            x_mid = 0.5 * (xs[0] + xs[-1])
            half_w = max(6.0, 0.5 * (xs[-1] - xs[0]))
            dx_norm = np.abs(np.arange(450, dtype=np.float32) - x_mid) / half_w
            # Flanks (`0.28 < dx_norm <= 1.0`) become bright emerald-green while preserving dark spots & vertebral band!
            flank = np.clip((dx_norm - 0.24) / 0.28, 0.0, 1.0) * (lum_p[ry, :450] > 0.04).astype(np.float32)
            row_lum = lum_p[ry, :450]
            em_r = row_lum * 0.42
            em_g = np.clip(row_lum * 1.48 + 0.04, 0.0, 0.88)
            em_b = row_lum * 0.36
            sand[ry, :450, 0] = sand[ry, :450, 0] * (1.0 - 0.78 * flank) + em_r * (0.78 * flank)
            sand[ry, :450, 1] = sand[ry, :450, 1] * (1.0 - 0.78 * flank) + em_g * (0.78 * flank)
            sand[ry, :450, 2] = sand[ry, :450, 2] * (1.0 - 0.78 * flank) + em_b * (0.78 * flank)

    sl_rgba = np.dstack([np.clip(sand * 255.0 + 0.5, 0, 255).astype(np.uint8), np.full((1024, 1024), 255, dtype=np.uint8)])
    save_tif_pair(out_tifs, "moonshine_sand_lizard", sl_rgba, pod_ddna)
    write_single_submtl_and_cdf(
        rel, "moonshine_sand_lizard", "moonshine_lizard", "lizard_body",
        "Bohemian Sand Lizard (Lacerta agilis) — snowmuffin Podarcis rig",
        diffuse="0.46,0.48,0.45", specular="0.013,0.014,0.013", shininess=26,
    )
    print("built Phase 2 reptiles")


def build_phase3_spiders(spider_refs: Path | None, out_tifs: Path, webs_only: bool = False) -> None:
    rel = "Objects/characters/animals/moonshine_spider"
    out_dir = PAK / rel
    out_dir.mkdir(parents=True, exist_ok=True)

    if not webs_only and spider_refs is not None:
        # 1. Cross Orb-Weaver (Araneus diadematus — CC0 1.0 GBIF 6195603252 Scott Shanks)
        ar_im = Image.open(spider_refs / "araneus_4.jpg").convert("RGB")
        aw, ah = ar_im.size
        abd_crop = np.asarray(ar_im.crop((int(aw * 0.40), int(ah * 0.25), int(aw * 0.56), int(ah * 0.45))).resize((491, 491), Image.Resampling.LANCZOS), dtype=np.float32) / 255.0
        ya, xa = np.mgrid[0:491, 0:491].astype(np.float32) / 490.0
        rad_a = np.sqrt((xa - 0.5) ** 2 + (ya - 0.5) ** 2)
        vig = np.clip((rad_a - 0.36) / 0.18, 0.0, 1.0)
        abd_crop = abd_crop * (1.0 - vig[:, :, None]) + np.array([0.34, 0.16, 0.07], dtype=np.float32)[None, None, :] * vig[:, :, None]

        cs_diff = np.zeros((1024, 1024, 4), dtype=np.uint8)
        cs_diff[:, :, :3] = (92, 48, 22)
        cs_diff[:, :, 3] = 255
        cs_diff[41:532, 41:532, :3] = np.clip(abd_crop * 255.0 + 0.5, 0, 255).astype(np.uint8)
        yy, xx = np.mgrid[0:410, 0:410].astype(np.float32)
        u_c = xx / 409.0
        v_c = 1.0 - yy / 409.0
        stripe = np.exp(-((u_c - 0.5) * 7.0) ** 2)
        ceph = np.dstack([0.44 - 0.22 * stripe, 0.24 - 0.14 * stripe, 0.11 - 0.06 * stripe])
        eyes = (v_c > 0.84) & (np.abs(u_c - 0.5) < 0.24)
        ceph[eyes] = (0.04, 0.04, 0.05)
        cs_diff[41:451, 573:983, :3] = np.clip(ceph * 255.0 + 0.5, 0, 255).astype(np.uint8)

        yl, xl = np.mgrid[0:410, 0:942].astype(np.float32)
        band = 0.5 + 0.5 * np.cos((yl / 410.0) * 2.0 * math.pi * 6.0)
        legs = np.dstack([0.14 + 0.42 * band, 0.07 + 0.24 * band, 0.03 + 0.10 * band])
        cs_diff[573:983, 41:983, :3] = np.clip(legs * 255.0 + 0.5, 0, 255).astype(np.uint8)

        cs_lum = cs_diff[:, :, :3].mean(axis=2) / 255.0
        save_tif_pair(out_tifs, "moonshine_cross_spider", cs_diff, height_to_ddna(cs_lum, strength=2.2, smoothness=0.38))
        write_single_submtl_and_cdf(
            rel, "moonshine_cross_spider", "moonshine_spider", "spider_orb",
            "European Cross Orb-Weaver (Araneus diadematus) — CC0 1.0 GBIF 6195603252 (Scott Shanks)",
            diffuse="0.46,0.46,0.45", specular="0.012,0.012,0.012", shininess=24,
        )

        # 2. Barn Funnel-Weaver (Tegenaria domestica — CC0 1.0 GBIF 6185215906 / 6130363489)
        tg_im = Image.open(spider_refs / "tegenaria_3.jpg").convert("RGB")
        tw, th = tg_im.size
        tg_crop = np.asarray(tg_im.crop((int(tw * 0.45), int(th * 0.43), int(tw * 0.55), int(th * 0.53))).resize((491, 491), Image.Resampling.LANCZOS), dtype=np.float32) / 255.0
        hs_diff = np.zeros((1024, 1024, 4), dtype=np.uint8)
        hs_diff[:, :, :3] = (68, 52, 38)
        hs_diff[:, :, 3] = 255
        yy_a, xx_a = np.mgrid[0:491, 0:491].astype(np.float32) / 490.0
        chev = (0.5 + 0.5 * np.cos((yy_a * 7.0 - np.abs(xx_a - 0.5) * 4.5) * 2.0 * math.pi)) * np.exp(-((xx_a - 0.5) * 3.2) ** 2)
        grain = np.clip(tg_crop.mean(axis=2, keepdims=True) * 0.9, 0.12, 0.42)
        tg_abd = np.clip(grain * np.array([1.15, 0.88, 0.62])[None, None, :] + chev[:, :, None] * np.array([0.16, 0.12, 0.07])[None, None, :], 0.08, 0.48)
        hs_diff[41:532, 41:532, :3] = np.clip(tg_abd * 255.0 + 0.5, 0, 255).astype(np.uint8)
        paired = np.exp(-((np.abs(u_c - 0.5) - 0.18) * 14.0) ** 2)
        tg_ceph = np.dstack([0.36 - 0.20 * paired, 0.28 - 0.16 * paired, 0.19 - 0.11 * paired])
        tg_ceph[eyes] = (0.04, 0.04, 0.05)
        hs_diff[41:451, 573:983, :3] = np.clip(tg_ceph * 255.0 + 0.5, 0, 255).astype(np.uint8)
        jnt = 0.75 + 0.25 * np.sin((yl / 410.0) * 2.0 * math.pi * 4.0)
        tg_legs = np.dstack([0.30 * jnt, 0.22 * jnt, 0.15 * jnt])
        hs_diff[573:983, 41:983, :3] = np.clip(tg_legs * 255.0 + 0.5, 0, 255).astype(np.uint8)
        save_tif_pair(out_tifs, "moonshine_house_spider", hs_diff, height_to_ddna(hs_diff[:, :, :3].mean(axis=2) / 255.0, strength=2.0, smoothness=0.28))
        write_single_submtl_and_cdf(
            rel, "moonshine_house_spider", "moonshine_spider", "spider_funnel",
            "Barn Funnel-Weaver (Tegenaria domestica) — CC0 1.0 GBIF 6130363489 (Simon Thon)",
            diffuse="0.46,0.46,0.45", specular="0.010,0.010,0.010", shininess=18,
        )

    # 3. Photo-traced, physically spring-relaxed, 4x supersampled vectorized gossamer orb-webs!
    #    Radial spoke angles & hub/free-zone proportions traced from Public Domain perpendicular orb-web
    #    photography (NPS Russell Cave photo, Wikimedia Commons), relaxed via Hooke's-law spring tension
    #    onto both 2-anchor bridge geometry (`moonshine_orb_web`) and 90-deg corner geometry (`moonshine_orb_web_corner`).
    import random

    traced_spoke_degs = [
        -170.8, -152.2, -139.8, -125.4, -111.8, -100.7, -89.2, -78.6, -68.8, -50.3,
        -36.1, -22.7, -10.5, 0.8, 16.8, 25.3, 43.3, 62.2, 79.8, 96.7,
        107.2, 126.2, 135.2, 150.3, 157.8, 166.8,
    ]

    def ray_seg_hit(ox: float, oy: float, dx: float, dy: float, ax: float, ay: float, bx: float, by: float):
        rx, ry = bx - ax, by - ay
        den = dx * ry - dy * rx
        if abs(den) < 1e-8:
            return None
        qx, qy = ax - ox, ay - oy
        t = (qx * ry - qy * rx) / den
        u = (qx * dy - qy * dx) / den
        if t > 1e-4 and -1e-4 <= u <= 1.0001:
            return t, max(0.0, min(1.0, u))
        return None

    def render_vectorized_orb_web(
        seed: int,
        hub_uv: tuple[float, float],
        frame_poly: list[tuple[float, float]],
        mooring_specs: list[tuple[int, list[tuple[float, float]]]],
        extra_wall_ties: list[tuple[int, float, tuple[float, float]]],
        n_spiral_turns: int = 25,
        wear_prob: float = 0.065,
        radial_conform: float = 0.30,
        free_edges: set[int] | None = None,
        n_custom_spokes: int | None = None,
        torn_sectors: list[tuple[float, float, float]] | None = None,
    ) -> tuple[np.ndarray, np.ndarray, np.ndarray]:
        rng = random.Random(seed)
        hx, hy = hub_uv
        if n_custom_spokes is not None:
            base_step = 360.0 / float(n_custom_spokes)
            rot0 = rng.uniform(-180.0, 180.0)
            raw_degs = [((rot0 + idx * base_step + rng.uniform(-base_step * 0.24, base_step * 0.24) + 180.0) % 360.0) - 180.0 for idx in range(n_custom_spokes)]
            spokes = sorted(math.radians(d) for d in raw_degs)
        else:
            spokes = sorted(math.radians(d + rng.uniform(-1.1, 1.1)) for d in traced_spoke_degs)
        n_spokes = len(spokes)
        free_set = free_edges or set()

        nf = len(frame_poly)
        edge_atts: list[list[tuple[float, int]]] = [[] for _ in range(nf)]
        spoke_frame_r = [0.40] * n_spokes
        for si, ang in enumerate(spokes):
            dx, dy = math.cos(ang), math.sin(ang)
            best_t, best_ei, best_u = 1e9, 0, 0.5
            for ei in range(nf):
                ax, ay = frame_poly[ei]
                bx, by = frame_poly[(ei + 1) % nf]
                hit = ray_seg_hit(hx, hy, dx, dy, ax, ay, bx, by)
                if hit is not None and hit[0] < best_t:
                    best_t, best_ei, best_u = hit[0], ei, hit[1]
            spoke_frame_r[si] = best_t
            edge_atts[best_ei].append((best_u, si))

        nodes_xy: list[list[float]] = []
        pinned: list[bool] = []
        springs: list[tuple[int, int, float, float]] = []

        def add_node(px: float, py: float, is_pin: bool = False) -> int:
            nodes_xy.append([px, py])
            pinned.append(is_pin)
            return len(nodes_xy) - 1

        hub_ni = add_node(hx, hy, True)
        f_corner_nis = [add_node(px, py, False) for px, py in frame_poly]
        mooring_edges: list[tuple[int, int]] = []
        for f_idx, anc_list in mooring_specs:
            fc_ni = f_corner_nis[f_idx]
            for ax, ay in anc_list:
                anc_ni = add_node(ax, ay, True)
                dist = math.hypot(ax - nodes_xy[fc_ni][0], ay - nodes_xy[fc_ni][1])
                springs.append((fc_ni, anc_ni, dist * 0.94, 4.8))
                mooring_edges.append((fc_ni, anc_ni))

        spoke_end_ni = [0] * n_spokes
        frame_chain_edges: list[tuple[int, int]] = []
        for ei in range(nf):
            c_start = f_corner_nis[ei]
            c_end = f_corner_nis[(ei + 1) % nf]
            ax, ay = frame_poly[ei]
            bx, by = frame_poly[(ei + 1) % nf]
            is_free = ei in free_set
            atts = sorted(edge_atts[ei], key=lambda t: t[0])
            prev_ni, prev_u = c_start, 0.0
            for u_pos, si in atts:
                px, py = ax + (bx - ax) * u_pos, ay + (by - ay) * u_pos
                s_ni = add_node(px, py, False)
                spoke_end_ni[si] = s_ni
                seg_l = math.hypot(bx - ax, by - ay) * max(0.01, u_pos - prev_u)
                springs.append((prev_ni, s_ni, seg_l * (0.95 if is_free else 0.93), 4.4 if is_free else 3.8))
                frame_chain_edges.append((prev_ni, s_ni))
                # Stronger inward radial spoke tension on unsupported free suspension cables pulls them concave!
                springs.append((hub_ni, s_ni, spoke_frame_r[si] * (0.80 if is_free else 0.88), 0.72 if is_free else 0.42))
                prev_ni, prev_u = s_ni, u_pos
            seg_l = math.hypot(bx - ax, by - ay) * max(0.01, 1.0 - prev_u)
            springs.append((prev_ni, c_end, seg_l * (0.95 if is_free else 0.93), 4.4 if is_free else 3.8))
            frame_chain_edges.append((prev_ni, c_end))

        for ei, u_tie, (wx, wy) in extra_wall_ties:
            if edge_atts[ei]:
                closest_si = min(edge_atts[ei], key=lambda t: abs(t[0] - u_tie))[1]
                f_ni = spoke_end_ni[closest_si]
                w_ni = add_node(wx, wy, True)
                d_w = math.hypot(wx - nodes_xy[f_ni][0], wy - nodes_xy[f_ni][1])
                springs.append((f_ni, w_ni, d_w * 0.90, 4.2))
                mooring_edges.append((f_ni, w_ni))

        pts = np.array(nodes_xy, dtype=np.float64)
        pin_arr = np.array(pinned, dtype=bool)
        for _ in range(180):
            forces = np.zeros_like(pts)
            for i, j, r0, k in springs:
                dx_s, dy_s = pts[j, 0] - pts[i, 0], pts[j, 1] - pts[i, 1]
                d = math.hypot(dx_s, dy_s)
                if d > 1e-6:
                    f = k * (d - r0) / d
                    forces[i, 0] += f * dx_s
                    forces[i, 1] += f * dy_s
                    forces[j, 0] -= f * dx_s
                    forces[j, 1] -= f * dy_s
            pts[~pin_arr] += 0.082 * forces[~pin_arr]
            pts[:, 0] = np.clip(pts[:, 0], 0.0, 1.0)
            pts[:, 1] = np.clip(pts[:, 1], 0.0, 1.0)

        spoke_end_xy = [tuple(pts[spoke_end_ni[si]]) for si in range(n_spokes)]
        spoke_len = [math.hypot(ex - hx, ey - hy) for ex, ey in spoke_end_xy]
        spoke_unit = [((ex - hx) / max(1e-5, L), (ey - hy) / max(1e-5, L)) for (ex, ey), L in zip(spoke_end_xy, spoke_len)]
        median_R = float(np.median(spoke_len))

        raw_lim = [L * 0.945 for L in spoke_len]
        smooth_lim = [
            min(raw_lim[si], 0.25 * raw_lim[(si - 1) % n_spokes] + 0.50 * raw_lim[si] + 0.25 * raw_lim[(si + 1) % n_spokes])
            for si in range(n_spokes)
        ]

        r_free_outer = median_R * 0.185
        dr_nom = (median_R * 0.92 - r_free_outer) / float(n_spiral_turns)
        n_max_rings = int((max(smooth_lim) - r_free_outer) / dr_nom) + 3

        ring_radii = []
        cur_r = r_free_outer
        for k in range(n_max_rings):
            step = dr_nom * (0.86 + 0.28 * min(1.0, k / max(1.0, n_spiral_turns * 0.8))) * rng.uniform(0.86, 1.15)
            cur_r += step
            ring_radii.append(cur_r)

        spoke_ring_xy: dict[tuple[int, int], list[float]] = {}
        for si in range(n_spokes):
            ux, uy = spoke_unit[si]
            lim_r = smooth_lim[si]
            ratio_si = lim_r / max(1e-4, median_R * 0.92)
            for k, r_base in enumerate(ring_radii):
                u_k = min(1.0, k / max(1.0, float(n_spiral_turns)))
                # Blend circular inner rings into concave tension-conforming outer rings along long corner wings!
                w_conf = radial_conform * (0.35 + 0.65 * u_k)
                r_scale = (1.0 - w_conf) + w_conf * min(1.85, max(0.42, ratio_si))
                r_spir = (r_base + (si / float(n_spokes)) * dr_nom * 0.85 + rng.uniform(-0.0014, 0.0014)) * r_scale
                if r_spir <= lim_r:
                    spoke_ring_xy[(si, k)] = [hx + ux * r_spir, hy + uy * r_spir]

        missing_chords: set[tuple[int, int]] = set()
        for _ in range(int(n_spokes * n_spiral_turns * wear_prob / 1.8)):
            s0 = rng.randrange(n_spokes)
            k0 = rng.randrange(max(1, n_max_rings - 2))
            for ds in range(rng.choices([1, 2, 3], weights=[0.55, 0.32, 0.13])[0]):
                missing_chords.add(((s0 + ds) % n_spokes, k0))
        if torn_sectors:
            for ang_lo_deg, ang_hi_deg, min_frac in torn_sectors:
                k_min = int(n_spiral_turns * min_frac)
                for si, ang_r in enumerate(spokes):
                    deg = math.degrees(ang_r)
                    in_arc = (ang_lo_deg <= deg <= ang_hi_deg) if ang_lo_deg <= ang_hi_deg else (deg >= ang_lo_deg or deg <= ang_hi_deg)
                    if in_arc:
                        for k in range(max(1, k_min + rng.randint(-1, 2)), n_max_rings):
                            missing_chords.add((si, k))

        raw_valid = set()
        for k in range(n_max_rings):
            for si in range(n_spokes):
                sj = (si + 1) % n_spokes
                if (si, k) in spoke_ring_xy and (sj, k + (1 if sj == 0 else 0)) in spoke_ring_xy:
                    raw_valid.add((si, k))

        spiral_chords: list[tuple[tuple[int, int], tuple[int, int], bool]] = []
        for k in range(n_max_rings):
            for si in range(n_spokes):
                sj = (si + 1) % n_spokes
                ka = (si, k)
                kb = (sj, k + (1 if sj == 0 else 0))
                if (si, k) in raw_valid:
                    if k > n_spiral_turns // 2 and ((si - 1) % n_spokes, k) not in raw_valid and (sj, k) not in raw_valid:
                        continue
                    if (si, k) not in missing_chords:
                        adhere = (k > 2 and rng.random() < 0.026 and (si, k - 1) in spoke_ring_xy and (sj, k - 1) in spoke_ring_xy)
                        spiral_chords.append((ka, kb, adhere))
                elif ka in spoke_ring_xy and ((si - 1) % n_spokes, k) in raw_valid and k >= 1:
                    k_prev = (si, k - 1)
                    if k_prev in spoke_ring_xy:
                        spiral_chords.append((ka, k_prev, False))

        pull_vec: dict[tuple[int, int], list[float]] = {key: [0.0, 0.0] for key in spoke_ring_xy}
        for ka, kb, _ in spiral_chords:
            pa, pb = spoke_ring_xy[ka], spoke_ring_xy[kb]
            dx_c, dy_c = pb[0] - pa[0], pb[1] - pa[1]
            pull_vec[ka][0] += dx_c * 0.085
            pull_vec[ka][1] += dy_c * 0.085
            pull_vec[kb][0] -= dx_c * 0.085
            pull_vec[kb][1] -= dy_c * 0.085
        for key, pv in pull_vec.items():
            mag = math.hypot(pv[0], pv[1])
            if mag > 0.0052:
                pv[0] *= 0.0052 / mag
                pv[1] *= 0.0052 / mag
            spoke_ring_xy[key][0] += pv[0]
            spoke_ring_xy[key][1] += pv[1]

        # Render at 2048x2048 (4x supersampled into 512x512 diff + 256x256 ddna/dir/spec -> 82.5% VRAM savings!)
        S = 2048
        canvas = Image.new("L", (S, S), 0)
        drw = ImageDraw.Draw(canvas)
        ridge_canvas = Image.new("L", (S, S), 0)
        drw_ridge = ImageDraw.Draw(ridge_canvas)
        spec_canvas = Image.new("L", (S, S), 0)
        drw_spec = ImageDraw.Draw(spec_canvas)
        # 512x512 zero-centered `(128, 128, 0)` 2D fiber tangent field `(tx, ty)` (`ty >= 0`) for `%DIRECTION_MAP`
        S_dir = 512
        dir_canvas = Image.new("RGB", (S_dir, S_dir), (128, 128, 0))
        drw_dir = ImageDraw.Draw(dir_canvas)

        def to_px(pt: tuple[float, float] | list[float]) -> tuple[float, float]:
            return (pt[0] * (S - 1.0), pt[1] * (S - 1.0))

        def to_dir_px(pt: tuple[float, float] | list[float]) -> tuple[float, float]:
            return (pt[0] * (S_dir - 1.0), pt[1] * (S_dir - 1.0))

        def draw_silk_curve(
            pts_uv: list[tuple[float, float]],
            base_val: int,
            width_px: int,
            bead_amp: float = 0.22,
            viscid_beads: bool = False,
        ):
            if len(pts_uv) < 2:
                return
            dense: list[tuple[float, float]] = [pts_uv[0]]
            for i in range(len(pts_uv) - 1):
                ax, ay = pts_uv[i]
                bx, by = pts_uv[i + 1]
                sub = max(2, int(math.hypot(bx - ax, by - ay) * 34))
                for s in range(1, sub + 1):
                    u_s = s / float(sub)
                    dense.append((ax + (bx - ax) * u_s, ay + (by - ay) * u_s))
            phase = rng.uniform(0.0, 6.28)
            freq = rng.uniform(8.0, 16.0)
            drop_freq = rng.uniform(24.0, 42.0)
            drop_phase = rng.uniform(0.0, 6.28)
            core_w = max(1, width_px - 2)
            for i in range(len(dense) - 1):
                pA, pB = dense[i], dense[i + 1]
                u_s = i / max(1.0, len(dense) - 1)
                tdx, tdy = pB[0] - pA[0], pB[1] - pA[1]
                tl = max(1e-6, math.hypot(tdx, tdy))
                ux_t, uy_t = tdx / tl, -tdy / tl  # UV +y down -> CryEngine tangent +Z/+V flip canonicalized in upper half-plane
                if uy_t < 0.0 or (abs(uy_t) < 1e-6 and ux_t < 0.0):
                    ux_t, uy_t = -ux_t, -uy_t
                dir_rgb = (
                    int(max(0, min(255, round(128.0 + ux_t * 127.0)))),
                    int(max(0, min(255, round(128.0 + uy_t * 127.0)))),
                    255,
                )
                drw_dir.line([to_dir_px(pA), to_dir_px(pB)], fill=dir_rgb, width=3)

                mod = 1.0 + bead_amp * math.sin(u_s * freq + phase) * math.cos(u_s * 4.3 - phase * 0.7)
                if viscid_beads:
                    # Plateau-Rayleigh microscopic glue droplets along sticky capture spiral chords:
                    # ghostly translucent silk baseline (`0.68x`) punctuated by refractive glue micro-beads (`1.48x`)!
                    bead = max(0.0, math.sin(u_s * drop_freq + drop_phase)) ** 4
                    mod = mod * (0.68 + 0.80 * bead)
                    spec_v = int(max(35, min(255, base_val * (0.52 + 1.05 * bead))))
                else:
                    spec_v = int(max(40, min(230, base_val * 0.72)))
                v = int(max(20, min(255, base_val * mod)))
                pa_px, pb_px = to_px(pA), to_px(pB)
                drw.line([pa_px, pb_px], fill=int(v * 0.62), width=width_px)
                drw.line([pa_px, pb_px], fill=v, width=core_w)
                drw_ridge.line([pa_px, pb_px], fill=int(min(255, v * 0.52)), width=width_px + 1)
                drw_ridge.line([pa_px, pb_px], fill=min(255, int(v * 1.12)), width=core_w)
                drw_spec.line([pa_px, pb_px], fill=int(spec_v * 0.55), width=width_px)
                drw_spec.line([pa_px, pb_px], fill=spec_v, width=core_w)

        for i_ni, j_ni in mooring_edges:
            pA, pB = tuple(pts[i_ni]), tuple(pts[j_ni])
            draw_silk_curve([pA, pB], base_val=215, width_px=3, bead_amp=0.12)
            mx, my = pA[0] * 0.76 + pB[0] * 0.24, pA[1] * 0.76 + pB[1] * 0.24
            nbrs = [b if a == i_ni else a for a, b in frame_chain_edges if a == i_ni or b == i_ni]
            for nb in nbrs[:2]:
                pn = pts[nb]
                draw_silk_curve([(pA[0] * 0.62 + pn[0] * 0.38, pA[1] * 0.62 + pn[1] * 0.38), (mx, my)], base_val=172, width_px=2, bead_amp=0.16)

        for i_ni, j_ni in frame_chain_edges:
            draw_silk_curve([tuple(pts[i_ni]), tuple(pts[j_ni])], base_val=204, width_px=3, bead_amp=0.14)

        hub_start_r = median_R * 0.022
        for si in range(n_spokes):
            ux, uy = spoke_unit[si]
            chain = [(hx + ux * hub_start_r, hy + uy * hub_start_r)]
            for k in range(n_max_rings):
                if (si, k) in spoke_ring_xy:
                    p = spoke_ring_xy[(si, k)]
                    chain.append((p[0], p[1]))
            chain.append(spoke_end_xy[si])
            draw_silk_curve(chain, base_val=182, width_px=2, bead_amp=0.16)

        hub_rings = [median_R * f for f in (0.022, 0.044, 0.068, 0.094, 0.118)]
        prev_hr = None
        for ri_idx, hr in enumerate(hub_rings):
            cur_pts = [(hx + spoke_unit[si][0] * hr * rng.uniform(0.86, 1.15), hy + spoke_unit[si][1] * hr * rng.uniform(0.86, 1.15)) for si in range(n_spokes)]
            for si in range(n_spokes):
                if rng.random() < 0.90:
                    draw_silk_curve([cur_pts[si], cur_pts[(si + 1) % n_spokes]], base_val=152 - ri_idx * 8, width_px=1, bead_amp=0.20)
                if ri_idx <= 2 and prev_hr is not None and rng.random() < 0.45:
                    draw_silk_curve([cur_pts[si], prev_hr[(si + 1) % n_spokes]], base_val=138, width_px=1, bead_amp=0.22)
            prev_hr = cur_pts
        for c_i in range(7):
            s_a = (c_i * 3) % n_spokes
            s_b = (s_a + n_spokes // 2 + (c_i % 2)) % n_spokes
            p_a = (hx + spoke_unit[s_a][0] * hub_rings[0], hy + spoke_unit[s_a][1] * hub_rings[0])
            p_b = (hx + spoke_unit[s_b][0] * hub_rings[0], hy + spoke_unit[s_b][1] * hub_rings[0])
            draw_silk_curve([p_a, (hx + rng.uniform(-0.004, 0.004), hy + rng.uniform(-0.004, 0.004)), p_b], base_val=142, width_px=1, bead_amp=0.18)

        for ka, kb, adhere in spiral_chords:
            pa, pb = spoke_ring_xy[ka], spoke_ring_xy[kb]
            clen = math.hypot(pb[0] - pa[0], pb[1] - pa[1])
            # Tensile inward pull toward the hub (`(ix, iy)`) rather than outward convex sag!
            cx_m, cy_m = 0.5 * (pa[0] + pb[0]), 0.5 * (pa[1] + pb[1])
            ix, iy = hx - cx_m, hy - cy_m
            il = max(1e-5, math.hypot(ix, iy))
            inward_pull = clen * rng.uniform(0.018, 0.045)
            mx, my = cx_m + (ix / il) * inward_pull, cy_m + (iy / il) * inward_pull
            if adhere and (ka[0], ka[1] - 1) in spoke_ring_xy and (kb[0], kb[1] - 1) in spoke_ring_xy:
                pa_in, pb_in = spoke_ring_xy[(ka[0], ka[1] - 1)], spoke_ring_xy[(kb[0], kb[1] - 1)]
                draw_silk_curve([(pa[0], pa[1]), (0.5 * (mx + 0.5 * (pa_in[0] + pb_in[0])), 0.5 * (my + 0.5 * (pa_in[1] + pb_in[1]))), (pb[0], pb[1])], base_val=178, width_px=2, bead_amp=0.22, viscid_beads=True)
            else:
                curve = [((1 - t) ** 2 * pa[0] + 2 * (1 - t) * t * mx + t ** 2 * pb[0], (1 - t) ** 2 * pa[1] + 2 * (1 - t) * t * my + t ** 2 * pb[1]) for t in (0.0, 0.25, 0.5, 0.75, 1.0)]
                draw_silk_curve(curve, base_val=170, width_px=2, bead_amp=0.24, viscid_beads=True)

        im512 = canvas.resize((512, 512), Image.Resampling.BOX)
        a = np.asarray(im512, dtype=np.float32) / 255.0
        # Gossamer translucent alpha (`0.0 .. 0.56` with Opacity="0.92" -> ~16-46% screen opacity):
        # wall stone, mortar cracks, and timber grain remain clearly visible right through every silk strand!
        alpha = np.clip((np.maximum(a, 0.0) ** 0.74) * 0.56, 0.0, 0.56)
        alpha[alpha < 0.010] = 0.0
        alpha[-2:, :] = 0.0
        alpha[:, -2:] = 0.0

        # 512x512 monotonic BOX-integrated cylindrical-filament + spherical glue-bead height profile
        # (BOX avoids Lanczos negative ringing sidelobes so `np.gradient` produces pure smooth 76-deg cylinder flanks!)
        ridge512 = np.asarray(ridge_canvas.resize((512, 512), Image.Resampling.BOX), dtype=np.float32) / 255.0
        spec512 = np.asarray(spec_canvas.resize((512, 512), Image.Resampling.BOX), dtype=np.float32) / 255.0
        ridge512 = np.clip(0.65 * ridge512 + 0.55 * spec512, 0.0, 1.0)
        return alpha, ridge512, spec512

    def pack_bc4_blocks(ch_u8: np.ndarray) -> bytes:
        """Encode 2D uint8 array `(H, W)` into 8-byte DXGI_FORMAT_BC4_UNORM / BC3-alpha blocks."""
        h, w = ch_u8.shape
        blocks = ch_u8.reshape(h // 4, 4, w // 4, 4).transpose(0, 2, 1, 3).reshape(-1, 16)
        a0 = blocks.max(axis=1)
        a1 = blocks.min(axis=1)
        n_blk = blocks.shape[0]
        out_blk = np.zeros((n_blk, 8), dtype=np.uint8)
        out_blk[:, 0] = a0
        out_blk[:, 1] = a1
        var = a0 > a1
        if np.any(var):
            bv = blocks[var].astype(np.int32)
            a0v = a0[var].astype(np.int32)[:, None]
            a1v = a1[var].astype(np.int32)[:, None]
            pal = np.concatenate([
                a0v,
                a1v,
                ((6 * a0v + 1 * a1v + 3) // 7),
                ((5 * a0v + 2 * a1v + 3) // 7),
                ((4 * a0v + 3 * a1v + 3) // 7),
                ((3 * a0v + 4 * a1v + 3) // 7),
                ((2 * a0v + 5 * a1v + 3) // 7),
                ((1 * a0v + 6 * a1v + 3) // 7),
            ], axis=1)
            idx = np.argmin(np.abs(bv[:, :, None] - pal[:, None, :]), axis=2).astype(np.uint64)
            shifts = (np.arange(16, dtype=np.uint64) * 3)[None, :]
            packed48 = np.sum(idx << shifts, axis=1, dtype=np.uint64)
            for byte_i in range(6):
                out_blk[var, 2 + byte_i] = ((packed48 >> np.uint64(8 * byte_i)) & np.uint64(0xFF)).astype(np.uint8)
        return out_blk.tobytes()

    def make_dx10_dds_header(width: int, height: int, mips: int, dxgi_fmt: int, kind: str) -> bytes:
        import struct as _st
        # Exact CryEngine rc.exe DDS_HEADER + CRYF signature (`0x43525946`) + cMaxColor/FT_HAS_ATTACHED_ALPHA
        flags = 0x21007
        if kind == "diff":
            res44 = bytes.fromhex("0000000000080000b78a333f" + "00" * 32 + "0000803f" * 4)
        elif kind == "ddna_outer":
            res44 = bytes.fromhex("000000000004000053ef2a3f" + "00" * 32 + "0000803f" * 3 + "00000000")
        else:  # ddna_inner (BC4 attached alpha/smoothness)
            res44 = bytes.fromhex("00" * 56 + "0000803f" + "00" * 24)
        pf = _st.pack("<II4sIIIII", 32, 0x4, b"DX10", 0, 0, 0, 0, 0)
        hdr = _st.pack("<4sIIIIIII44s32sIIIII", b"DDS ", 124, flags, height, width, 0, 0, mips, res44, pf, 0x401008, 0, 0, 0, 0x43525946)
        dx10 = _st.pack("<IIIII", dxgi_fmt, 3, 0, 1, 0)
        return hdr + dx10

    def encode_bc3_coverage_dds(alpha_01: np.ndarray, dds_path: Path) -> None:
        """Encode 512x512..4x4 (8 mips, 341 KB) BC3_UNORM_SRGB DDS with translucent filament coverage preservation."""
        header = make_dx10_dds_header(512, 512, 8, 78, "diff")  # DXGI_FORMAT_BC3_UNORM_SRGB = 78
        footer = b"\x00\x00\x00\x00CExtCEnd"
        # Uniform warm pearlescent silk RGB565 `0xEF5D` (~238, 235, 228) prevents bilinear dark halos at block borders
        bc1_silk = np.frombuffer(b"\x5d\xef\x5d\xef\x00\x00\x00\x00", dtype=np.uint8)

        chunks = [header]
        cur = np.clip(alpha_01, 0.0, 1.0).astype(np.float32)
        for mip in range(8):
            if mip > 0:
                b00 = cur[0::2, 0::2]
                b01 = cur[0::2, 1::2]
                b10 = cur[1::2, 0::2]
                b11 = cur[1::2, 1::2]
                mx = np.maximum(np.maximum(b00, b01), np.maximum(b10, b11))
                mn = 0.25 * (b00 + b01 + b10 + b11)
                taper = 0.91 if mip >= 4 else 0.98
                cur = np.clip((0.80 * mx + 0.20 * mn) * taper, 0.0, 0.56)

            a8 = np.clip(cur * 255.0 + 0.5, 0, 255).astype(np.uint8)
            a_bytes = np.frombuffer(pack_bc4_blocks(a8), dtype=np.uint8).reshape(-1, 8)
            n_blk = a_bytes.shape[0]
            out_blk = np.zeros((n_blk, 16), dtype=np.uint8)
            out_blk[:, 0:8] = a_bytes
            out_blk[:, 8:16] = bc1_silk
            chunks.append(out_blk.tobytes())

        chunks.append(footer)
        dds_path.write_bytes(b"".join(chunks))

    def encode_ddna_512_dds(ddna_rgba: np.ndarray, dds_path: Path) -> None:
        """Encode 512x512..4x4 (8 mips, 512 KB) CryEngine BC5_UNORM cylindrical normal + CExt AttC BC4_UNORM gloss DDS.
        Uses max-tilt normal selection (`argmax(nx^2 + ny^2)`) across 2x2 mip quads so opposite cylindrical flanks
        never cancel to flat `(0, 0, 1)` at medium/far viewing distances!
        """
        import struct as _st
        h_outer = make_dx10_dds_header(512, 512, 8, 84, "ddna_outer")
        h_inner = make_dx10_dds_header(512, 512, 8, 80, "ddna_inner")
        cur = ddna_rgba.astype(np.float32)
        bc5_mips: list[bytes] = []
        bc4_mips: list[bytes] = []
        for mip in range(8):
            if mip > 0:
                q = np.stack([cur[0::2, 0::2], cur[0::2, 1::2], cur[1::2, 0::2], cur[1::2, 1::2]], axis=0)
                tilt2 = (q[:, :, :, 0] - 128.0) ** 2 + (q[:, :, :, 1] - 128.0) ** 2
                best = np.argmax(tilt2, axis=0)
                hh, ww = best.shape
                yy, xx = np.ogrid[:hh, :ww]
                nxt = np.zeros((hh, ww, 4), dtype=np.float32)
                nxt[:, :, 0] = q[best, yy, xx, 0]
                nxt[:, :, 1] = q[best, yy, xx, 1]
                nxt[:, :, 2] = 255.0
                nxt[:, :, 3] = 0.72 * q[:, :, :, 3].max(axis=0) + 0.28 * q[:, :, :, 3].mean(axis=0)
                cur = nxt
            u8 = np.clip(cur + 0.5, 0, 255).astype(np.uint8)
            r_blk = np.frombuffer(pack_bc4_blocks(u8[:, :, 0]), dtype=np.uint8).reshape(-1, 8)
            g_blk = np.frombuffer(pack_bc4_blocks(u8[:, :, 1]), dtype=np.uint8).reshape(-1, 8)
            a_blk = pack_bc4_blocks(u8[:, :, 3])
            bc5_mips.append(np.hstack([r_blk, g_blk]).tobytes())
            bc4_mips.append(a_blk)

        bc4_body = b"".join(bc4_mips)
        inner_chunk = h_inner + bc4_body + b"CExtCEnd"
        att_hdr = b"CExtAttC" + _st.pack("<I", len(inner_chunk))
        dds_path.write_bytes(h_outer + b"".join(bc5_mips) + att_hdr + inner_chunk + b"CEnd")

    def write_gossamer_web(
        stem: str,
        web_triple: tuple[np.ndarray, np.ndarray, np.ndarray],
        comment: str,
    ) -> None:
        alpha_01, ridge_512, spec_512 = web_triple
        rgba = np.zeros((512, 512, 4), dtype=np.uint8)
        rgba[:, :, 0] = 238
        rgba[:, :, 1] = 235
        rgba[:, :, 2] = 228
        rgba[:, :, 3] = np.clip(alpha_01 * 255.0 + 0.5, 0, 255).astype(np.uint8)
        # High dielectric silk smoothness (`0.76` on dry fibroin spokes up to `0.94` on liquid viscid glue micro-beads),
        # paired with 78-deg cylindrical filament flanks (`strength = 22.0`) so grazing, side-lit, AND backlit rays catch
        # curved spiral sectors perpendicular to the half-vector `H` on both sides of the web!
        smooth_map = np.clip(0.76 + 0.18 * np.clip(spec_512 * 1.4, 0.0, 1.0), 0.76, 0.94)
        ddna = height_to_ddna(ridge_512, strength=20.0, smoothness=smooth_map)
        save_tif_pair(out_tifs, stem, rgba, ddna)
        encode_bc3_coverage_dds(alpha_01, PAK / rel / f"{stem}_diff.dds")
        encode_ddna_512_dds(ddna, PAK / rel / f"{stem}_ddna.dds")
        for extra_ext in ("_dir.dds", "_spec.dds"):
            p_ex = PAK / rel / f"{stem}{extra_ext}"
            if p_ex.exists():
                p_ex.unlink()
        # Translucent Cylindrical-Fiber Silk Material (`Shader="Illum"`, `Opacity="0.90"`, NO `AlphaTest`, `MtlFlags="524464"`):
        # - `moonshine_orb_web*.cgf` contains two back-to-back opposite-winding quads (`y = 0` & `y = 0.0002`), so single-sided
        #   `MtlFlags="524464"` (`NOSHADOW | LIGHTING`) renders a single clean translucent layer from EITHER side!
        # - True hardware `SrcAlpha, InvSrcAlpha` blending (`12-38%` baseline filament opacity -> stone & wood clearly visible
        #   right through every thread, zero dark-corner self-glow!).
        # - `78-deg` cylindrical cross-section normals + `0.76..0.94` glue-droplet smoothness create genuine directional silk
        #   sector glints (`H perp thread`) and catch grazing & backlit light up to 78 deg behind the web plane!
        rel_lo = rel.lower()
        mtl_xml = (
            '<?xml version="1.0" encoding="us-ascii"?>\n'
            f"<!-- {comment} -->\n"
            '<Material MtlFlags="524544" vertModifType="0">\n'
            "\t<SubMaterials>\n"
            '\t\t<Material Name="SubMtl1" MtlFlags="524464" Shader="Illum" GenMask="20000010000000" '
            'StringGenMask="%NORMAL_MAP%SUBSURFACE_SCATTERING" SurfaceType="" MatTemplate="" '
            'Diffuse="0.96,0.94,0.90" Specular="0.82,0.86,0.92" Emittance="0,0,0,0" Opacity="0.92" '
            'Shininess="255" LayerAct="1" vertModifType="0">\n'
            "\t\t\t<Textures>\n"
            f'\t\t\t\t<Texture Map="Diffuse" File="{rel_lo}/{stem}_diff.tif" />\n'
            f'\t\t\t\t<Texture Map="Bumpmap" File="{rel_lo}/{stem}_ddna.tif" />\n'
            "\t\t\t</Textures>\n"
            '\t\t\t<PublicParams IndirectColor="0.25,0.25,0.25" SSSIndex="0" />\n'
            "\t\t</Material>\n"
            "\t</SubMaterials>\n"
            '\t<PublicParams IndirectColor="0.25,0.25,0.25" SSSIndex="0" />\n'
            "</Material>\n"
        )
        (PAK / rel / f"{stem}.mtl").write_text(mtl_xml, encoding="utf-8", newline="\n")

    # 3A. Side-attached bridge orb-web variations (`moonshine_orb_web`, `_v2`, `_v3`, `_v4` — 853 KB each):
    #     Variation 1: Classic symmetric Emerton 1902 bridge (`hub_uv = (0.50, 0.46)`)
    write_gossamer_web(
        "moonshine_orb_web",
        render_vectorized_orb_web(
            seed=1403,
            hub_uv=(0.50, 0.46),
            frame_poly=[
                (0.07, 0.07), (0.30, 0.16), (0.50, 0.19), (0.70, 0.16), (0.93, 0.08),
                (0.90, 0.48),
                (0.92, 0.91), (0.70, 0.81), (0.50, 0.78), (0.30, 0.81), (0.08, 0.90),
                (0.10, 0.47),
            ],
            mooring_specs=[
                (0, [(0.0, 0.02), (0.0, 0.12)]),
                (4, [(1.0, 0.03), (1.0, 0.13)]),
                (5, [(1.0, 0.48)]),
                (6, [(1.0, 0.86), (1.0, 0.96)]),
                (10, [(0.0, 0.85), (0.0, 0.95)]),
                (11, [(0.0, 0.47)]),
            ],
            extra_wall_ties=[
                (11, 0.32, (0.0, 0.27)),
                (10, 0.68, (0.0, 0.68)),
                (4, 0.68, (1.0, 0.28)),
                (5, 0.68, (1.0, 0.69)),
            ],
            n_spiral_turns=25,
            wear_prob=0.065,
            radial_conform=0.36,
            free_edges={0, 1, 2, 3, 6, 7, 8, 9},
        ),
        "Variation 1: Symmetric tension-relaxed concave side-bridged orb-web (Emerton 1902 Fig. 381 PD)",
    )

    #     Variation 2: Asymmetric left-slung weathered bridge (`hub_uv = (0.39, 0.41)`) with prey-torn lower-right sector
    write_gossamer_web(
        "moonshine_orb_web_v2",
        render_vectorized_orb_web(
            seed=1419,
            hub_uv=(0.39, 0.41),
            frame_poly=[
                (0.06, 0.05), (0.25, 0.14), (0.44, 0.17), (0.68, 0.15), (0.93, 0.10),
                (0.89, 0.52),
                (0.93, 0.93), (0.68, 0.82), (0.44, 0.75), (0.24, 0.77), (0.07, 0.84),
                (0.09, 0.43),
            ],
            mooring_specs=[
                (0, [(0.0, 0.02), (0.0, 0.10)]),
                (4, [(1.0, 0.06), (1.0, 0.17)]),
                (5, [(1.0, 0.53)]),
                (6, [(1.0, 0.88), (1.0, 0.97)]),
                (10, [(0.0, 0.79), (0.0, 0.90)]),
                (11, [(0.0, 0.42)]),
            ],
            extra_wall_ties=[
                (11, 0.40, (0.0, 0.25)),
                (10, 0.60, (0.0, 0.62)),
                (4, 0.62, (1.0, 0.34)),
                (5, 0.65, (1.0, 0.73)),
            ],
            n_spiral_turns=21,
            wear_prob=0.125,
            radial_conform=0.42,
            free_edges={0, 1, 2, 3, 6, 7, 8, 9},
            n_custom_spokes=22,
            torn_sectors=[(22.0, 62.0, 0.42)],
        ),
        "Variation 2: Asymmetric left-slung weathered side-bridged orb-web with prey-torn sector",
    )

    #     Variation 3: High lintel / shallow arch hammock bridge (`hub_uv = (0.56, 0.37)`) with fine dense spiral
    write_gossamer_web(
        "moonshine_orb_web_v3",
        render_vectorized_orb_web(
            seed=1427,
            hub_uv=(0.56, 0.37),
            frame_poly=[
                (0.07, 0.06), (0.31, 0.13), (0.55, 0.15), (0.76, 0.12), (0.93, 0.05),
                (0.91, 0.39),
                (0.92, 0.76), (0.73, 0.66), (0.55, 0.63), (0.32, 0.67), (0.08, 0.78),
                (0.09, 0.41),
            ],
            mooring_specs=[
                (0, [(0.0, 0.02), (0.0, 0.11)]),
                (4, [(1.0, 0.02), (1.0, 0.11)]),
                (5, [(1.0, 0.39)]),
                (6, [(1.0, 0.72), (1.0, 0.84)]),
                (10, [(0.0, 0.74), (0.0, 0.86)]),
                (11, [(0.0, 0.41)]),
            ],
            extra_wall_ties=[
                (11, 0.35, (0.0, 0.24)),
                (10, 0.65, (0.0, 0.59)),
                (4, 0.65, (1.0, 0.23)),
                (5, 0.65, (1.0, 0.57)),
            ],
            n_spiral_turns=28,
            wear_prob=0.042,
            radial_conform=0.38,
            free_edges={0, 1, 2, 3, 6, 7, 8, 9},
            n_custom_spokes=29,
        ),
        "Variation 3: High-slung shallow arch side-bridged orb-web with dense fine capture spiral",
    )

    #     Variation 4: Diagonal cross-guyed span bridge (`hub_uv = (0.45, 0.51)`)
    write_gossamer_web(
        "moonshine_orb_web_v4",
        render_vectorized_orb_web(
            seed=1433,
            hub_uv=(0.45, 0.51),
            frame_poly=[
                (0.06, 0.04), (0.28, 0.16), (0.47, 0.22), (0.70, 0.21), (0.93, 0.15),
                (0.90, 0.56),
                (0.93, 0.95), (0.69, 0.85), (0.46, 0.81), (0.26, 0.82), (0.07, 0.86),
                (0.09, 0.45),
            ],
            mooring_specs=[
                (0, [(0.0, 0.01), (0.0, 0.09)]),
                (4, [(1.0, 0.10), (1.0, 0.21)]),
                (5, [(1.0, 0.56)]),
                (6, [(1.0, 0.90), (1.0, 0.98)]),
                (10, [(0.0, 0.81), (0.0, 0.92)]),
                (11, [(0.0, 0.45)]),
            ],
            extra_wall_ties=[
                (11, 0.35, (0.0, 0.24)),
                (10, 0.65, (0.0, 0.66)),
                (4, 0.62, (1.0, 0.37)),
                (5, 0.65, (1.0, 0.75)),
            ],
            n_spiral_turns=23,
            wear_prob=0.095,
            radial_conform=0.35,
            free_edges={0, 1, 2, 3, 6, 7, 8, 9},
            n_custom_spokes=24,
            torn_sectors=[(-142.0, -112.0, 0.55)],
        ),
        "Variation 4: Diagonal cross-guyed side-bridged orb-web",
    )

    # 3B. 90-degree wall + ceiling/eave corner orb-web variations (`moonshine_orb_web_corner`, `_v2`, `_v3`, `_v4` — 853 KB each):
    #     Variation 1: Balanced 45-deg corner triangle (`hub_uv = (0.24, 0.24)`)
    write_gossamer_web(
        "moonshine_orb_web_corner",
        render_vectorized_orb_web(
            seed=1407,
            hub_uv=(0.24, 0.24),
            frame_poly=[
                (0.022, 0.022), (0.44, 0.016), (0.95, 0.018),
                (0.672, 0.076), (0.495, 0.215), (0.342, 0.342), (0.215, 0.495), (0.076, 0.672),
                (0.018, 0.95), (0.016, 0.44),
            ],
            mooring_specs=[
                (0, [(0.0, 0.0), (0.08, 0.0), (0.0, 0.08)]),
                (1, [(0.42, 0.0), (0.52, 0.0)]),
                (2, [(0.98, 0.0), (0.89, 0.0)]),
                (8, [(0.0, 0.98), (0.0, 0.89)]),
                (9, [(0.0, 0.42), (0.0, 0.52)]),
            ],
            extra_wall_ties=[
                (0, 0.34, (0.19, 0.0)),
                (0, 0.70, (0.32, 0.0)),
                (1, 0.34, (0.64, 0.0)),
                (1, 0.70, (0.78, 0.0)),
                (8, 0.34, (0.0, 0.78)),
                (8, 0.70, (0.0, 0.64)),
                (9, 0.34, (0.0, 0.32)),
                (9, 0.70, (0.0, 0.19)),
            ],
            n_spiral_turns=25,
            wear_prob=0.065,
            radial_conform=0.72,
            free_edges={2, 3, 4, 5, 6, 7},
        ),
        "Variation 1: Balanced 45-deg concave corner orb-web (Wikimedia CC0 & Rabich Wachturm CC BY-SA 4.0)",
    )

    #     Variation 2: Long ceiling-hugging pennant corner web (`hub_uv = (0.30, 0.18)`)
    write_gossamer_web(
        "moonshine_orb_web_corner_v2",
        render_vectorized_orb_web(
            seed=1447,
            hub_uv=(0.30, 0.18),
            frame_poly=[
                (0.020, 0.020), (0.48, 0.015), (0.96, 0.017),
                (0.71, 0.065), (0.52, 0.165), (0.35, 0.265), (0.20, 0.385), (0.068, 0.515),
                (0.017, 0.68), (0.015, 0.34),
            ],
            mooring_specs=[
                (0, [(0.0, 0.0), (0.09, 0.0), (0.0, 0.07)]),
                (1, [(0.45, 0.0), (0.56, 0.0)]),
                (2, [(0.99, 0.0), (0.90, 0.0)]),
                (8, [(0.0, 0.71), (0.0, 0.63)]),
                (9, [(0.0, 0.31), (0.0, 0.40)]),
            ],
            extra_wall_ties=[
                (0, 0.35, (0.21, 0.0)),
                (0, 0.72, (0.36, 0.0)),
                (1, 0.35, (0.68, 0.0)),
                (1, 0.72, (0.82, 0.0)),
                (8, 0.45, (0.0, 0.52)),
                (9, 0.50, (0.0, 0.18)),
            ],
            n_spiral_turns=23,
            wear_prob=0.080,
            radial_conform=0.76,
            free_edges={2, 3, 4, 5, 6, 7},
            n_custom_spokes=24,
        ),
        "Variation 2: Long ceiling-hugging pennant corner orb-web",
    )

    #     Variation 3: Deep wall-draped weathered cellar corner web (`hub_uv = (0.18, 0.31)`) with torn outer sector
    write_gossamer_web(
        "moonshine_orb_web_corner_v3",
        render_vectorized_orb_web(
            seed=1453,
            hub_uv=(0.18, 0.31),
            frame_poly=[
                (0.020, 0.020), (0.34, 0.015), (0.68, 0.017),
                (0.515, 0.068), (0.385, 0.20), (0.265, 0.35), (0.165, 0.52), (0.065, 0.71),
                (0.017, 0.96), (0.015, 0.48),
            ],
            mooring_specs=[
                (0, [(0.0, 0.0), (0.07, 0.0), (0.0, 0.09)]),
                (1, [(0.31, 0.0), (0.40, 0.0)]),
                (2, [(0.71, 0.0), (0.63, 0.0)]),
                (8, [(0.0, 0.99), (0.0, 0.90)]),
                (9, [(0.0, 0.45), (0.0, 0.56)]),
            ],
            extra_wall_ties=[
                (0, 0.50, (0.18, 0.0)),
                (1, 0.45, (0.52, 0.0)),
                (8, 0.35, (0.0, 0.82)),
                (8, 0.72, (0.0, 0.68)),
                (9, 0.35, (0.0, 0.36)),
                (9, 0.72, (0.0, 0.21)),
            ],
            n_spiral_turns=20,
            wear_prob=0.155,
            radial_conform=0.74,
            free_edges={2, 3, 4, 5, 6, 7},
            n_custom_spokes=22,
            torn_sectors=[(28.0, 66.0, 0.44)],
        ),
        "Variation 3: Deep wall-draped weathered cellar corner orb-web with torn outer sector",
    )

    #     Variation 4: Fine dense scalloped double-guyed corner web (`hub_uv = (0.22, 0.22)`)
    write_gossamer_web(
        "moonshine_orb_web_corner_v4",
        render_vectorized_orb_web(
            seed=1459,
            hub_uv=(0.22, 0.22),
            frame_poly=[
                (0.020, 0.020), (0.42, 0.015), (0.91, 0.018),
                (0.64, 0.068), (0.44, 0.185), (0.305, 0.305), (0.185, 0.44), (0.068, 0.64),
                (0.018, 0.91), (0.015, 0.42),
            ],
            mooring_specs=[
                (0, [(0.0, 0.0), (0.08, 0.0), (0.0, 0.08)]),
                (1, [(0.40, 0.0), (0.50, 0.0)]),
                (2, [(0.95, 0.0), (0.86, 0.0)]),
                (8, [(0.0, 0.95), (0.0, 0.86)]),
                (9, [(0.0, 0.40), (0.0, 0.50)]),
            ],
            extra_wall_ties=[
                (0, 0.34, (0.18, 0.0)),
                (0, 0.70, (0.30, 0.0)),
                (1, 0.35, (0.61, 0.0)),
                (1, 0.70, (0.75, 0.0)),
                (8, 0.35, (0.0, 0.75)),
                (8, 0.70, (0.0, 0.61)),
                (9, 0.34, (0.0, 0.30)),
                (9, 0.70, (0.0, 0.18)),
            ],
            n_spiral_turns=29,
            wear_prob=0.045,
            radial_conform=0.70,
            free_edges={2, 3, 4, 5, 6, 7},
            n_custom_spokes=30,
        ),
        "Variation 4: Fine dense scalloped double-guyed 90-deg corner orb-web",
    )
    print("built Phase 3 spiders & photo-traced vectorized orb-webs")


def build_phase4_mammals_and_glowworm(unpack: Path, out_tifs: Path) -> None:
    rel = "Objects/characters/animals/moonshine_mammal"
    out_dir = PAK / rel
    out_dir.mkdir(parents=True, exist_ok=True)

    # 1. Northern White-Breasted Hedgehog (Erinaceus roumanicus — katerynabondarenko)
    hd = unpack / "hedgehog/Textures/Textures"
    hh_col = np.asarray(Image.open(hd / "Hedgehog_Base_color.png").convert("RGB").resize((1024, 1024), Image.Resampling.LANCZOS), dtype=np.float32) / 255.0
    # Slightly warm & lighten pale chest/ventral fur patches for Bohemian Erinaceus roumanicus
    lum_hh = hh_col.mean(axis=2)
    pale = np.clip((lum_hh - 0.42) * 2.2, 0.0, 1.0)
    hh_col = np.clip(hh_col * (1.0 + 0.12 * pale[:, :, None]), 0.0, 1.0)
    hh_rgba = np.dstack([np.clip(hh_col * 255.0 + 0.5, 0, 255).astype(np.uint8), np.full((1024, 1024), 255, dtype=np.uint8)])
    hh_ddna = dx_normal_to_ddna(
        Image.open(hd / "Hedgehog_Normal_DirectX.png"),
        Image.open(hd / "Hedgehog_Roughness.png"),
        (1024, 1024),
        smooth_scale=0.45,
        smooth_bias=0.10,
    )
    save_tif_pair(out_tifs, "moonshine_hedgehog", hh_rgba, hh_ddna)
    write_single_submtl_and_cdf(
        rel, "moonshine_hedgehog", "moonshine_hedgehog", "hedgehog_body",
        "Northern White-Breasted Hedgehog (Erinaceus roumanicus) — katerynabondarenko rig",
        diffuse="0.46,0.45,0.44", specular="0.008,0.008,0.008", shininess=14,
    )

    # 2 & 3. Eurasian Red Squirrel (Sciurus vulgaris — rufous & dark Bohemian morphs on Squirrel_A3)
    sd = unpack / "squirrel/Textures_A3/Textures_A3"
    sq_col = np.asarray(Image.open(sd / "Squirrel_A3_diffuseOriginal.png").convert("RGB").resize((1024, 1024), Image.Resampling.LANCZOS), dtype=np.float32) / 255.0
    sq_opa = np.asarray(Image.open(sd / "Opacity.png").convert("L").resize((1024, 1024), Image.Resampling.LANCZOS), dtype=np.uint8)
    sq_ddna = dx_normal_to_ddna(
        Image.open(sd / "Squirrel_A3_normal.png"),
        None,
        (1024, 1024),
        smooth_bias=0.18,
    )

    # Identify cream-white chest/belly vs coat/tail fur (`white_mask`: low saturation & high luminance)
    mx_c = sq_col.max(axis=2)
    mn_c = sq_col.min(axis=2)
    sat = (mx_c - mn_c) / np.maximum(mx_c, 1e-4)
    lum_sq = 0.299 * sq_col[:, :, 0] + 0.587 * sq_col[:, :, 1] + 0.114 * sq_col[:, :, 2]
    white_belly = np.clip((lum_sq - 0.52) * 4.0, 0.0, 1.0) * np.clip((0.26 - sat) * 5.0, 0.0, 1.0)
    coat_mask = np.clip(1.0 - white_belly, 0.0, 1.0) * (lum_sq > 0.08).astype(np.float32)

    # Rufous Bohemian Sciurus vulgaris: rich warm chestnut-russet coat + crisp cream belly!
    ruf = sq_col.copy()
    ruf[:, :, 0] = np.clip(sq_col[:, :, 0] * (1.0 + 0.26 * coat_mask), 0.0, 1.0)
    ruf[:, :, 1] = np.clip(sq_col[:, :, 1] * (1.0 - 0.06 * coat_mask), 0.0, 1.0)
    ruf[:, :, 2] = np.clip(sq_col[:, :, 2] * (1.0 - 0.24 * coat_mask), 0.0, 1.0)
    ruf_rgba = np.dstack([np.clip(ruf * 255.0 + 0.5, 0, 255).astype(np.uint8), sq_opa])
    save_tif_pair(out_tifs, "moonshine_red_squirrel", ruf_rgba, sq_ddna)
    write_single_submtl_and_cdf(
        rel, "moonshine_red_squirrel", "moonshine_squirrel", "squirrel_body",
        "Eurasian Red Squirrel rufous morph (Sciurus vulgaris) — animated3d Squirrel_A3 rig",
        diffuse="0.46,0.45,0.44", specular="0.007,0.007,0.007", shininess=12, alpha_test=0.32,
    )

    # Dark Bohemian woodland morph: deep chocolate-charcoal coat & tail + contrasting white belly!
    drk_target = np.dstack([lum_sq * 0.34 + 0.02, lum_sq * 0.25 + 0.015, lum_sq * 0.20 + 0.012])
    drk = sq_col * (1.0 - 0.88 * coat_mask[:, :, None]) + drk_target * (0.88 * coat_mask[:, :, None])
    drk_rgba = np.dstack([np.clip(drk * 255.0 + 0.5, 0, 255).astype(np.uint8), sq_opa])
    save_tif_pair(out_tifs, "moonshine_dark_squirrel", drk_rgba, sq_ddna)
    write_single_submtl_and_cdf(
        rel, "moonshine_dark_squirrel", "moonshine_squirrel", "squirrel_body",
        "Eurasian Red Squirrel dark Bohemian morph (Sciurus vulgaris) — animated3d Squirrel_A3 rig",
        diffuse="0.46,0.45,0.44", specular="0.007,0.007,0.007", shininess=12, alpha_test=0.32,
    )

    # 4. Midsummer Glow-Worm (Lampyris noctiluca — 512x512 segmented tergites + glowing chartreuse lantern!)
    gw_diff = np.zeros((512, 512, 4), dtype=np.uint8)
    gw_diff[:, :, 3] = 255
    yg, xg = np.mgrid[0:512, 0:512].astype(np.float32) / 511.0
    # Top half (`v in [0.5..1.0]`): velvety dark brown-sepia larval segments with pale rose-ochre lateral margins
    seg = 0.78 + 0.22 * np.cos(yg * 2.0 * math.pi * 10.0)
    edge_m = np.exp(-((np.abs(xg - 0.5) - 0.42) * 14.0) ** 2)
    gw_top = np.dstack([
        (0.16 + 0.26 * edge_m) * seg,
        (0.11 + 0.16 * edge_m) * seg,
        (0.08 + 0.09 * edge_m) * seg,
    ])
    gw_diff[0:256, :, :3] = np.clip(gw_top[:256] * 255.0 + 0.5, 0, 255).astype(np.uint8)
    # Bottom half (`v in [0.0..0.5]`): bioluminescent chartreuse-lime abdominal lantern (`560 nm`)!
    gw_diff[256:512, :, :3] = (162, 255, 68)
    gw_ddna = height_to_ddna(seg, strength=1.6, smoothness=0.35)
    save_tif_pair(out_tifs, "moonshine_glowworm", gw_diff, gw_ddna)

    # Glow-worm .mtl: SubMtl1 = dark segmented body, SubMtl2 = glowing bioluminescent lantern (high Emittance/GlowAmount!)
    rel_lo = rel.lower()
    gw_mtl = (
        '<?xml version="1.0" encoding="us-ascii"?>\n'
        "<!-- Midsummer Glow-Worm (Lampyris noctiluca) -->\n"
        '<Material MtlFlags="524592" vertModifType="0">\n'
        "\t<SubMaterials>\n"
        '\t\t<Material Name="SubMtl1" MtlFlags="524464" Shader="Illum" GenMask="20000010000000" '
        'StringGenMask="%NORMAL_MAP%SUBSURFACE_SCATTERING" SurfaceType="" MatTemplate="" '
        'Diffuse="0.44,0.42,0.40" Specular="0.010,0.010,0.010" Opacity="1" Shininess="18" vertModifType="0" LayerAct="1">\n'
        "\t\t\t<Textures>\n"
        f'\t\t\t\t<Texture Map="Diffuse" File="{rel_lo}/moonshine_glowworm_diff.tif" />\n'
        f'\t\t\t\t<Texture Map="Bumpmap" File="{rel_lo}/moonshine_glowworm_ddna.tif" />\n'
        "\t\t\t</Textures>\n"
        '\t\t\t<PublicParams EmittanceMapGamma="1" IndirectColor="0.35,0.35,0.35" RockDarkeningSoftEdge="0" RockDarkeningStrength="0" RockDarkeningThreshold="0" SSSIndex="0" />\n'
        "\t\t</Material>\n"
        '\t\t<Material Name="SubMtl2" MtlFlags="524464" Shader="Illum" GenMask="20000000000000" '
        'StringGenMask="" SurfaceType="" MatTemplate="" '
        'Diffuse="0.95,1.00,0.55" Specular="0.010,0.020,0.005" Emissive="0.58,1.00,0.18" GlowAmount="2.8" Opacity="1" Shininess="12" vertModifType="0" LayerAct="1">\n'
        "\t\t\t<Textures>\n"
        f'\t\t\t\t<Texture Map="Diffuse" File="{rel_lo}/moonshine_glowworm_diff.tif" />\n'
        "\t\t\t</Textures>\n"
        '\t\t\t<PublicParams EmittanceMapGamma="1" IndirectColor="1.0,1.0,1.0" />\n'
        "\t\t</Material>\n"
        "\t</SubMaterials>\n"
        "</Material>\n"
    )
    (out_dir / "moonshine_glowworm.mtl").write_text(gw_mtl, encoding="utf-8", newline="\n")
    print("built Phase 4 mammals & glow-worm")


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--unpack-dir", type=Path, default=None)
    ap.add_argument("--spider-refs", type=Path, default=None)
    ap.add_argument("--out-tifs", type=Path, required=True)
    ap.add_argument("--webs-only", action="store_true")
    args = ap.parse_args()

    args.out_tifs.mkdir(parents=True, exist_ok=True)
    if args.webs_only:
        build_phase3_spiders(args.spider_refs, args.out_tifs, webs_only=True)
        return
    build_phase1b_amphibians(args.unpack_dir, args.out_tifs)
    build_phase2_reptiles(args.unpack_dir, args.out_tifs)
    build_phase3_spiders(args.spider_refs, args.out_tifs)
    build_phase4_mammals_and_glowworm(args.unpack_dir, args.out_tifs)


if __name__ == "__main__":
    main()
