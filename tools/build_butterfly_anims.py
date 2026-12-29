#!/usr/bin/env python3
"""Generate loose CryEngine .caf animation clips and .chrparams for moonshine_butterfly.chr.

Outputs under mod/assets/pak/:
  - Objects/characters/animals/moonshine_butterfly/moonshine_butterfly.chrparams
  - Animations/animals/moonshine_butterfly/bfly_flap_fast.caf
  - Animations/animals/moonshine_butterfly/bfly_glide.caf
  - Animations/animals/moonshine_butterfly/bfly_perch_bask.caf
  - Animations/animals/moonshine_butterfly/bfly_perch_closed.caf
  - Animations/animals/moonshine_butterfly/moth_rest.caf
  - Animations/animals/moonshine_butterfly/hawk_hover.caf
"""

from __future__ import annotations

import math
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO / "scripts"))
import kcd2_body_anim as kba  # noqa: E402

CHR_PATH = REPO / "mod/assets/pak/Objects/characters/animals/moonshine_butterfly/moonshine_butterfly.chr"
CHRPARAMS_PATH = REPO / "mod/assets/pak/Objects/characters/animals/moonshine_butterfly/moonshine_butterfly.chrparams"
ANIM_DIR = REPO / "mod/assets/pak/Animations/animals/moonshine_butterfly"

IDENT9 = (1.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0)


def write_chrparams() -> None:
    xml = (
        '<?xml version="1.0" ?>\n'
        "<Params>\n"
        "\t<AnimationList>\n"
        '\t\t<Animation name="#filepath" path="Animations\\animals\\moonshine_butterfly"/>\n'
        '\t\t<Animation name="*" path="\\*.caf"/>\n'
        "\t</AnimationList>\n"
        "</Params>\n"
    )
    CHRPARAMS_PATH.parent.mkdir(parents=True, exist_ok=True)
    CHRPARAMS_PATH.write_text(xml, encoding="utf-8", newline="\n")


def build_clip(
    bones: list[kba.Bone],
    out_path: Path,
    n_frames: int,
    fps: float,
    pose_fn,
    loop: bool = True,
) -> int:
    """Evaluate character-world delta rotations `pose_fn(t_norm) -> (world_deltas, thorax_dz)`
    in topological bone order and write a loose CryEngine .caf."""
    bind_w = {b.name: kba.mat3_from_34(b.b2w) for b in bones}
    rot_tracks: dict[int, list[tuple[float, float, float, float]]] = {b.cid: [] for b in bones}
    thorax_b = next(b for b in bones if b.name == "thorax")
    pos_tracks: dict[int, list[tuple[float, float, float]]] = {thorax_b.cid: []}

    for fi in range(n_frames):
        # Periodic t in [0, 1] where frame n_frames-1 == frame 0 for seamless loops
        t = fi / float(n_frames - 1) if n_frames > 1 else 0.0
        deltas, thorax_dz, thorax_dy = pose_fn(t)

        cur_w: dict[str, tuple[float, ...]] = {}
        for b in bones:
            pname = bones[b.parent].name if b.parent >= 0 else None
            p_bind = bind_w[pname] if pname else IDENT9
            p_cur = cur_w[pname] if pname else IDENT9

            if b.name in deltas:
                # Apply delta in character world space around the parent's current pose
                d_w = deltas[b.name]
                # Propagate parent's world delta first, then apply this bone's world delta
                p_delta = kba.mat3_mul(p_cur, kba.mat3_T(p_bind))
                r_w = kba.mat3_mul(d_w, kba.mat3_mul(p_delta, bind_w[b.name]))
            else:
                # Keep rigid bind-pose offset relative to parent
                r_bind_loc = kba.mat3_mul(kba.mat3_T(p_bind), bind_w[b.name])
                r_w = kba.mat3_mul(p_cur, r_bind_loc)

            cur_w[b.name] = r_w
            r_loc = kba.mat3_mul(kba.mat3_T(p_cur), r_w)
            rot_tracks[b.cid].append(kba.mat3_to_quat_9(r_loc))

        pos_tracks[thorax_b.cid].append(
            (
                thorax_b.rel_pos[0],
                thorax_b.rel_pos[1] + thorax_dy,
                thorax_b.rel_pos[2] + thorax_dz,
            )
        )

    frames = list(range(n_frames))
    return kba.write_body_caf(out_path, rot_tracks, pos_tracks, frames, fps=fps, loop=loop)


def wing_world_deltas(
    elev_deg_l: float,
    elev_deg_r: float,
    tip_lag_deg_l: float = 0.0,
    tip_lag_deg_r: float = 0.0,
    sweep_back_deg: float = 0.0,
    hw_elev_offset_deg: float = 0.0,
    hw_sweep_extra_deg: float = 0.0,
) -> dict[str, tuple[float, ...]]:
    """Build independent character-world rotation deltas for separated Forewings and Hindwings."""
    r_fw_r = kba.mat3_rot_y(-elev_deg_r)
    r_fw_l = kba.mat3_rot_y(+elev_deg_l)
    if abs(sweep_back_deg) > 1e-4:
        r_fw_r = kba.mat3_mul(r_fw_r, kba.mat3_rot_z(-sweep_back_deg))
        r_fw_l = kba.mat3_mul(r_fw_l, kba.mat3_rot_z(+sweep_back_deg))

    hw_sw = sweep_back_deg + hw_sweep_extra_deg
    r_hw_r = kba.mat3_rot_y(-(elev_deg_r + hw_elev_offset_deg))
    r_hw_l = kba.mat3_rot_y(+(elev_deg_l + hw_elev_offset_deg))
    if abs(hw_sw) > 1e-4:
        r_hw_r = kba.mat3_mul(r_hw_r, kba.mat3_rot_z(-hw_sw))
        r_hw_l = kba.mat3_mul(r_hw_l, kba.mat3_rot_z(+hw_sw))

    r_tip_r = kba.mat3_rot_y(-tip_lag_deg_r)
    r_tip_l = kba.mat3_rot_y(+tip_lag_deg_l)

    return {
        "wing_upper.R": r_fw_r,
        "wing_lower.R": r_hw_r,
        "wing_upper.L": r_fw_l,
        "wing_lower.L": r_hw_l,
        "wing_upper2.R": r_tip_r,
        "wing_lower2.R": r_tip_r,
        "wing_upper2.L": r_tip_l,
        "wing_lower2.L": r_tip_l,
    }


def antenna_world_deltas(lift_deg: float, splay_deg: float, twitch_l: float = 0.0, twitch_r: float = 0.0) -> dict[str, tuple[float, ...]]:
    """Curve 9-link antennae gently upward (+X world pitch lifts +Y toward +Z) and outward."""
    out: dict[str, tuple[float, ...]] = {}
    # Base joint takes half the lift & splay, remaining 8 links distribute subtle upward arc
    per_link_lift = (lift_deg * 0.45) / 8.0
    per_link_splay = (splay_deg * 0.35) / 8.0

    # Around world +X: +Y -> +Z requires -angle around +X (right-hand rule: Y x Z = +X, so rot_x(+a) maps Y -> +Z!)
    # Wait: let's check mat3_rot_x(+90): [1,0,0; 0,0,-1; 0,1,0] * [0,1,0]^T = [0, 0, +1]^T!
    # Yes! Positive rot_x(+deg) pitches +Y upward toward +Z!
    # And for Z splay: rot_z(-splay) maps +Y -> (+sin, +cos, 0) = +X (Right); rot_z(+splay) maps +Y -> (-sin, +cos, 0) = -X (Left)!
    out["antenna_link.R"] = kba.mat3_mul(kba.mat3_rot_z(-splay_deg * 0.65), kba.mat3_rot_x(lift_deg * 0.55 + twitch_r))
    out["antenna_link.L"] = kba.mat3_mul(kba.mat3_rot_z(+splay_deg * 0.65), kba.mat3_rot_x(lift_deg * 0.55 + twitch_l))
    for k in range(1, 9):
        out[f"antenna_link0{k}.R"] = kba.mat3_mul(kba.mat3_rot_z(-per_link_splay), kba.mat3_rot_x(per_link_lift))
        out[f"antenna_link0{k}.L"] = kba.mat3_mul(kba.mat3_rot_z(+per_link_splay), kba.mat3_rot_x(per_link_lift))
    return out


def tucked_legs_deltas(tuck_deg: float) -> dict[str, tuple[float, ...]]:
    """Tuck legs gently backward/upward under thorax during flight; 0 deg keeps feet planted on Z=0."""
    if abs(tuck_deg) < 1e-4:
        return {}
    # Pitch legs backward toward -Y (-rot_x)
    r = kba.mat3_rot_x(-tuck_deg)
    return {
        "legfront_top.L": r, "legfront_top.R": r,
        "legcenter_top.L": r, "legcenter_top.R": r,
        "legback_top.L": r, "legback_top.R": r,
    }


def main() -> None:
    write_chrparams()
    bones = kba.read_skeleton(CHR_PATH.read_bytes())
    ANIM_DIR.mkdir(parents=True, exist_ok=True)

    # 1. bfly_flap_fast.caf: 25 frames @ 30 fps (0.80 s = 3 lively asymmetric butterfly wingbeats, ~3.75x at speed=2.4 -> 9 Hz)
    def pose_flap(t: float):
        ph = 2.0 * math.pi * 2.0 * t
        wave = math.sin(ph) + 0.16 * math.sin(2.0 * ph)
        wave_hw = math.sin(ph - 0.34) + 0.16 * math.sin(2.0 * (ph - 0.34))
        elev = 15.0 + 58.0 * wave
        hw_off = (13.0 + 54.0 * wave_hw) - elev
        lag = -14.0 * math.cos(ph)
        d = wing_world_deltas(elev, elev, lag, lag, hw_elev_offset_deg=hw_off, hw_sweep_extra_deg=3.5)
        d.update(antenna_world_deltas(26.0, 22.0, 2.0 * math.sin(ph), 2.0 * math.sin(ph)))
        d.update(tucked_legs_deltas(28.0))
        # Subtle counter-bob of thorax & abdomen pitch
        d["abdomen_start"] = kba.mat3_rot_x(-6.0 * math.sin(ph))
        dz = -0.0022 * math.sin(ph) + 0.0015
        return d, dz, 0.0

    # 2. bfly_glide.caf: 31 frames @ 30 fps (1.0 s soaring V-dihedral glide)
    def pose_glide(t: float):
        ph = 2.0 * math.pi * t
        elev_l = 16.0 + 3.5 * math.sin(ph)
        elev_r = 16.0 + 3.5 * math.sin(ph + 0.4)
        lag_l = 2.5 * math.sin(2.0 * ph)
        lag_r = 2.5 * math.sin(2.0 * ph + 0.5)
        d = wing_world_deltas(elev_l, elev_r, lag_l, lag_r, hw_elev_offset_deg=-2.5, hw_sweep_extra_deg=3.5)
        d.update(antenna_world_deltas(22.0, 20.0))
        d.update(tucked_legs_deltas(26.0))
        dz = 0.0015 + 0.0008 * math.sin(ph)
        return d, dz, 0.0

    # 3. bfly_perch_bask.caf: 91 frames @ 30 fps (3.0 s sunlit dorsal basking on flower or Henry's finger!)
    def pose_perch_bask(t: float):
        ph = 2.0 * math.pi * t
        # Hold wings wide open (+8..+15 deg) for ~75% of cycle to display full dorsal wingspan,
        # with one slow, graceful gentle pulse up to +34 deg and back open.
        pulse = math.sin(math.pi * t) ** 6
        elev = 9.0 + 4.0 * math.sin(ph) + 24.0 * pulse
        lag = -3.0 * math.sin(ph)
        tw_l = 4.5 * math.sin(2.0 * ph) + 2.0 * math.sin(5.0 * ph)
        tw_r = 4.5 * math.sin(2.0 * ph + 1.1) + 2.0 * math.sin(4.0 * ph)
        d = wing_world_deltas(elev, elev, lag, lag, hw_elev_offset_deg=-2.2, hw_sweep_extra_deg=3.8)
        d.update(antenna_world_deltas(28.0, 22.0, tw_l, tw_r))
        d["abdomen_start"] = kba.mat3_rot_x(2.5 * pulse)
        return d, 0.0, 0.0

    # 4. bfly_perch_closed.caf: 76 frames @ 30 fps (2.5 s wings folded upright at 85 deg showing ventral camouflage)
    def pose_perch_closed(t: float):
        ph = 2.0 * math.pi * t
        sway = 1.8 * math.sin(ph)
        elev_l = 84.5 + sway
        elev_r = 84.5 - sway
        tw_l = 5.0 * math.sin(ph * 2.0)
        tw_r = 5.0 * math.sin(ph * 2.0 + 1.7)
        d = wing_world_deltas(elev_l, elev_r, 0.0, 0.0)
        d.update(antenna_world_deltas(30.0, 18.0, tw_l, tw_r))
        return d, 0.0, 0.0

    # 5. moth_rest.caf: 76 frames @ 30 fps (2.5 s tectiform roof-folded moth rest pose)
    def pose_moth_rest(t: float):
        ph = 2.0 * math.pi * t
        breath = 1.2 * math.sin(ph)
        d = wing_world_deltas(-13.0 + breath, -13.0 + breath, 0.0, 0.0, sweep_back_deg=28.0, hw_elev_offset_deg=-3.0, hw_sweep_extra_deg=8.0)
        d.update(antenna_world_deltas(16.0, 28.0, 2.5 * math.sin(ph), 2.5 * math.sin(ph + 0.9)))
        return d, 0.0, 0.0

    # 6. hawk_hover.caf: 17 frames @ 60 fps (high-speed hummingbird hawkmoth mid-air hover with probing proboscis)
    def pose_hawk_hover(t: float):
        ph = 2.0 * math.pi * 2.0 * t  # 2 crisp beats in 16 intervals -> 7.5 Hz * speed 2.5 = blurred humming stroke
        elev = 8.0 + 44.0 * math.sin(ph)
        lag = -16.0 * math.cos(ph)
        d = wing_world_deltas(elev, elev, lag, lag, sweep_back_deg=0.0)
        d.update(antenna_world_deltas(18.0, 16.0))
        d.update(tucked_legs_deltas(32.0))
        # Subtle proboscis nectar probing
        d["proboscis"] = kba.mat3_rot_x(4.0 * math.sin(ph * 0.5))
        dz = 0.0012 + 0.0006 * math.cos(ph)
        dy = 0.0005 * math.sin(ph * 0.5)
        return d, dz, dy

    specs = [
        ("bfly_flap_fast.caf", 25, 30.0, pose_flap),
        ("bfly_glide.caf", 31, 30.0, pose_glide),
        ("bfly_perch_bask.caf", 91, 30.0, pose_perch_bask),
        ("bfly_perch_closed.caf", 76, 30.0, pose_perch_closed),
        ("moth_rest.caf", 76, 30.0, pose_moth_rest),
        ("hawk_hover.caf", 17, 60.0, pose_hawk_hover),
    ]
    for fname, nf, fps, fn in specs:
        out_p = ANIM_DIR / fname
        nb = build_clip(bones, out_p, nf, fps, fn, loop=True)
        print(f"wrote {out_p.relative_to(REPO)} ({nb} bytes, {nf} frames @ {fps:.0f} fps)")


if __name__ == "__main__":
    main()
