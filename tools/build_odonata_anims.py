#!/usr/bin/env python3
"""Generate loose CryEngine .caf animation clips and .chrparams for moonshine_odonata.chr.

Outputs under mod/assets/pak/:
  - Objects/characters/animals/moonshine_odonata/moonshine_odonata.chrparams
  - Animations/animals/moonshine_odonata/odonata_hover.caf       (true Odonata counter-stroking fore/hind hover)
  - Animations/animals/moonshine_odonata/odonata_fly_dart.caf    (fast horizontal skimming flight)
  - Animations/animals/moonshine_odonata/dragonfly_perch.caf     (Anisoptera open-wing horizontal perch + breathing)
  - Animations/animals/moonshine_odonata/demoiselle_perch.caf    (Zygoptera folded-upright wings + slow courtship clap)
"""

from __future__ import annotations

import math
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO / "scripts"))
import kcd2_body_anim as kba  # noqa: E402

CHR_PATH = REPO / "mod/assets/pak/Objects/characters/animals/moonshine_odonata/moonshine_odonata.chr"
CHRPARAMS_PATH = REPO / "mod/assets/pak/Objects/characters/animals/moonshine_odonata/moonshine_odonata.chrparams"
ANIM_DIR = REPO / "mod/assets/pak/Animations/animals/moonshine_odonata"

IDENT9 = (1.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0)


def write_chrparams() -> None:
    xml = (
        '<?xml version="1.0" ?>\n'
        "<Params>\n"
        "\t<AnimationList>\n"
        '\t\t<Animation name="#filepath" path="Animations\\animals\\moonshine_odonata"/>\n'
        '\t\t<Animation name="*" path="\\*.caf"/>\n'
        "\t</AnimationList>\n"
        "</Params>\n"
    )
    CHRPARAMS_PATH.parent.mkdir(parents=True, exist_ok=True)
    CHRPARAMS_PATH.write_text(xml, encoding="utf-8", newline="\n")


def build_clip(bones: list[kba.Bone], out_path: Path, n_frames: int, fps: float, pose_fn, loop: bool = True) -> int:
    bind_w = {b.name: kba.mat3_from_34(b.b2w) for b in bones}
    rot_tracks: dict[int, list[tuple[float, float, float, float]]] = {b.cid: [] for b in bones}
    thorax_b = next(b for b in bones if b.name == "thorax")
    pos_tracks: dict[int, list[tuple[float, float, float]]] = {thorax_b.cid: []}

    for fi in range(n_frames):
        t = fi / float(n_frames - 1) if n_frames > 1 else 0.0
        deltas, thorax_dz, thorax_dy = pose_fn(t)

        cur_w: dict[str, tuple[float, ...]] = {}
        for b in bones:
            pname = bones[b.parent].name if b.parent >= 0 else None
            p_bind = bind_w[pname] if pname else IDENT9
            p_cur = cur_w[pname] if pname else IDENT9

            if b.name in deltas:
                d_w = deltas[b.name]
                p_delta = kba.mat3_mul(p_cur, kba.mat3_T(p_bind))
                r_w = kba.mat3_mul(d_w, kba.mat3_mul(p_delta, bind_w[b.name]))
            else:
                r_bind_loc = kba.mat3_mul(kba.mat3_T(p_bind), bind_w[b.name])
                r_w = kba.mat3_mul(p_cur, r_bind_loc)

            cur_w[b.name] = r_w
            r_loc = kba.mat3_mul(kba.mat3_T(p_cur), r_w)
            rot_tracks[b.cid].append(kba.mat3_to_quat_9(r_loc))

        pos_tracks[thorax_b.cid].append((
            thorax_b.rel_pos[0],
            thorax_b.rel_pos[1] + thorax_dy,
            thorax_b.rel_pos[2] + thorax_dz,
        ))

    frames = list(range(n_frames))
    return kba.write_body_caf(out_path, rot_tracks, pos_tracks, frames, fps=fps, loop=loop)


def odonata_wing_deltas(
    fw_elev_deg: float,
    hw_elev_deg: float,
    fw_lag_deg: float = 0.0,
    hw_lag_deg: float = 0.0,
    fw_sweep_deg: float = 0.0,
    hw_sweep_deg: float = 0.0,
) -> dict[str, tuple[float, ...]]:
    """Independent 4-wing Odonata rotations (+elev lifts wingtips upward around Y; +sweep sweeps backward around Z)."""
    r_fw_r = kba.mat3_rot_y(-fw_elev_deg)
    r_fw_l = kba.mat3_rot_y(+fw_elev_deg)
    if abs(fw_sweep_deg) > 1e-4:
        r_fw_r = kba.mat3_mul(r_fw_r, kba.mat3_rot_z(-fw_sweep_deg))
        r_fw_l = kba.mat3_mul(r_fw_l, kba.mat3_rot_z(+fw_sweep_deg))

    r_hw_r = kba.mat3_rot_y(-hw_elev_deg)
    r_hw_l = kba.mat3_rot_y(+hw_elev_deg)
    if abs(hw_sweep_deg) > 1e-4:
        r_hw_r = kba.mat3_mul(r_hw_r, kba.mat3_rot_z(-hw_sweep_deg))
        r_hw_l = kba.mat3_mul(r_hw_l, kba.mat3_rot_z(+hw_sweep_deg))

    return {
        "wing_fore.R": r_fw_r,
        "wing_fore.L": r_fw_l,
        "wing_fore_tip.R": kba.mat3_rot_y(-fw_lag_deg),
        "wing_fore_tip.L": kba.mat3_rot_y(+fw_lag_deg),
        "wing_hind.R": r_hw_r,
        "wing_hind.L": r_hw_l,
        "wing_hind_tip.R": kba.mat3_rot_y(-hw_lag_deg),
        "wing_hind_tip.L": kba.mat3_rot_y(+hw_lag_deg),
    }


def main() -> None:
    write_chrparams()
    bones = kba.read_skeleton(CHR_PATH.read_bytes())
    ANIM_DIR.mkdir(parents=True, exist_ok=True)

    # 1. odonata_hover.caf: 21 frames @ 60 fps — authentic counter-stroking hover (forewings & hindwings ~165 deg out of phase!)
    def pose_hover(t: float):
        ph = 2.0 * math.pi * 2.0 * t
        fw_elev = 6.0 + 34.0 * math.sin(ph)
        hw_elev = 4.0 + 32.0 * math.sin(ph - 2.88)
        fw_lag = -10.0 * math.cos(ph)
        hw_lag = -10.0 * math.cos(ph - 2.88)
        d = odonata_wing_deltas(fw_elev, hw_elev, fw_lag, hw_lag, fw_sweep_deg=-4.0, hw_sweep_deg=3.0)
        d["legs"] = kba.mat3_rot_x(-36.0)
        d["abdomen_1"] = kba.mat3_rot_x(1.5 * math.sin(ph * 0.5))
        d["head"] = kba.mat3_rot_z(3.0 * math.sin(ph * 0.5))
        return d, 0.0008 * math.sin(ph * 0.5), 0.0

    # 2. odonata_fly_dart.caf: 19 frames @ 60 fps — fast pond-skimming dart (90 deg fore-hind phase lead)
    def pose_dart(t: float):
        ph = 2.0 * math.pi * 2.0 * t
        fw_elev = 4.0 + 38.0 * math.sin(ph)
        hw_elev = 2.0 + 36.0 * math.sin(ph - 1.57)
        d = odonata_wing_deltas(fw_elev, hw_elev, -12.0 * math.cos(ph), -12.0 * math.cos(ph - 1.57), fw_sweep_deg=-3.0, hw_sweep_deg=4.0)
        d["legs"] = kba.mat3_rot_x(-42.0)
        d["abdomen_1"] = kba.mat3_rot_x(-2.0)
        return d, 0.0010 * math.cos(ph), 0.0

    # 3. dragonfly_perch.caf: 91 frames @ 30 fps (3.0 s Anisopteran open horizontal perch + subtle head scan & abdomen breathing)
    def pose_dragonfly_perch(t: float):
        ph = 2.0 * math.pi * t
        breath = 1.2 * math.sin(ph * 2.0)
        d = odonata_wing_deltas(2.5 + 0.8 * math.sin(ph), -2.0 + 0.8 * math.sin(ph), 0.0, 0.0, fw_sweep_deg=-6.5, hw_sweep_deg=2.5)
        d["head"] = kba.mat3_rot_z(7.5 * math.sin(ph))
        d["abdomen_1"] = kba.mat3_rot_x(breath)
        d["abdomen_3"] = kba.mat3_rot_x(0.8 * breath)
        return d, 0.0, 0.0

    # 4. demoiselle_perch.caf: 106 frames @ 30 fps (3.5 s Zygopteran folded-back cobalt wings + one graceful territorial wing-clap!)
    def pose_demoiselle_perch(t: float):
        ph = 2.0 * math.pi * t
        # Smooth courtship wing-clap opening from folded 82 deg down to 26 deg around t=0.5, then closing neatly back up!
        clap = math.sin(math.pi * t) ** 8
        elev_fw = 82.0 - 54.0 * clap
        elev_hw = 80.0 - 58.0 * clap
        sweep_fw = 56.0 - 34.0 * clap
        sweep_hw = 62.0 - 36.0 * clap
        d = odonata_wing_deltas(elev_fw, elev_hw, 0.0, 0.0, fw_sweep_deg=sweep_fw, hw_sweep_deg=sweep_hw)
        d["abdomen_1"] = kba.mat3_rot_x(5.0 * clap + 1.0 * math.sin(ph))
        d["abdomen_2"] = kba.mat3_rot_x(3.0 * clap)
        d["head"] = kba.mat3_rot_z(4.0 * math.sin(ph))
        return d, 0.0, 0.0

    specs = [
        ("odonata_hover.caf", 21, 60.0, pose_hover),
        ("odonata_fly_dart.caf", 19, 60.0, pose_dart),
        ("dragonfly_perch.caf", 91, 30.0, pose_dragonfly_perch),
        ("demoiselle_perch.caf", 106, 30.0, pose_demoiselle_perch),
    ]
    for fname, nf, fps, fn in specs:
        out_p = ANIM_DIR / fname
        nb = build_clip(bones, out_p, nf, fps, fn, loop=True)
        print(f"wrote {out_p.relative_to(REPO)} ({nb} bytes, {nf} frames @ {fps:.0f} fps)")


if __name__ == "__main__":
    main()
