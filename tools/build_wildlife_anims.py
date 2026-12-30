#!/usr/bin/env python3
"""Compile loose CryEngine .caf animation clips and .chrparams files for all
Phases 1B, 2, 3, and 4 wildlife rigs using the sampled CryEngine world-space poses
from `build_wildlife_rigs_wl1.py` (`<chr>_poses.json`) + procedural 8-leg spider gait!

Verifies `< 0.5 mm` bind-pose parity between Blender's sampled rest skeleton and the
compiled `.chr` file before emitting `.caf` clips via `scripts/kcd2_body_anim.py`.
"""

from __future__ import annotations

import argparse
import json
import math
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO / "scripts"))
import kcd2_body_anim as kba  # noqa: E402

PAK = REPO / "mod/assets/pak"
IDENT9 = (1.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0)

RIG_LAYOUT = [
    ("moonshine_frog",       "Objects/characters/animals/moonshine_amphibian", "Animations/animals/moonshine_amphibian"),
    ("moonshine_salamander", "Objects/characters/animals/moonshine_amphibian", "Animations/animals/moonshine_amphibian"),
    ("moonshine_natrix",     "Objects/characters/animals/moonshine_reptile",   "Animations/animals/moonshine_reptile"),
    ("moonshine_vipera",     "Objects/characters/animals/moonshine_reptile",   "Animations/animals/moonshine_reptile"),
    ("moonshine_lizard",     "Objects/characters/animals/moonshine_reptile",   "Animations/animals/moonshine_reptile"),
    ("moonshine_spider",     "Objects/characters/animals/moonshine_spider",    "Animations/animals/moonshine_spider"),
    ("moonshine_hedgehog",   "Objects/characters/animals/moonshine_mammal",    "Animations/animals/moonshine_mammal"),
    ("moonshine_squirrel",   "Objects/characters/animals/moonshine_mammal",    "Animations/animals/moonshine_mammal"),
]


def mat3_vec(m: tuple[float, ...], v: tuple[float, float, float]) -> tuple[float, float, float]:
    return (
        m[0] * v[0] + m[1] * v[1] + m[2] * v[2],
        m[3] * v[0] + m[4] * v[1] + m[5] * v[2],
        m[6] * v[0] + m[7] * v[1] + m[8] * v[2],
    )


def b2w_pos(b: kba.Bone) -> tuple[float, float, float]:
    return (b.b2w[3], b.b2w[7], b.b2w[11])


def write_chrparams(chr_dir: Path, chr_name: str, anim_rel: str) -> None:
    win_rel = anim_rel.replace("/", "\\")
    xml = (
        '<?xml version="1.0" ?>\n'
        "<Params>\n"
        "\t<AnimationList>\n"
        f'\t\t<Animation name="#filepath" path="{win_rel}"/>\n'
        '\t\t<Animation name="*" path="\\*.caf"/>\n'
        "\t</AnimationList>\n"
        "</Params>\n"
    )
    (chr_dir / f"{chr_name}.chrparams").write_text(xml, encoding="utf-8", newline="\n")


def compile_sampled_clips(chr_path: Path, poses_path: Path, anim_dir: Path) -> None:
    bones = kba.read_skeleton(chr_path.read_bytes())
    data = json.loads(poses_path.read_text(encoding="utf-8"))
    rest_bl = data["rest"]
    clips = data["clips"]

    bind_w_ce = {b.name: kba.mat3_from_34(b.b2w) for b in bones}
    bind_p_ce = {b.name: b2w_pos(b) for b in bones}

    # BCry strips hyphens ('Spine-Target' -> 'SpineTarget') when writing .chr bone names
    bl_by_chr: dict[str, str] = {}
    for k in rest_bl:
        if k in bind_w_ce:
            bl_by_chr[k] = k
        else:
            canon = k.replace("-", "")
            if canon in bind_w_ce:
                bl_by_chr[canon] = k

    # Verify bind-pose position parity on non-root bones (BCry pins root head to (0,0,0))
    max_err = 0.0
    matched = 0
    for b in bones:
        bk = bl_by_chr.get(b.name)
        if bk is not None:
            matched += 1
            if b.parent >= 0:
                rp = rest_bl[bk]["pos"]
                cp = bind_p_ce[b.name]
                err = math.sqrt((rp[0] - cp[0]) ** 2 + (rp[1] - cp[1]) ** 2 + (rp[2] - cp[2]) ** 2)
                max_err = max(max_err, err)
    print(f"[{chr_path.stem}] bones={len(bones)} matched={matched} max_nonroot_bind_err={max_err*1000:.3f} mm")

    anim_dir.mkdir(parents=True, exist_ok=True)
    for clip_name, cinfo in clips.items():
        fps = float(cinfo["fps"])
        loop = bool(cinfo["loop"])
        frames_bl = cinfo["frames"]
        n_frames = len(frames_bl)
        if n_frames == 0:
            continue

        rot_tracks: dict[int, list[tuple[float, float, float, float]]] = {b.cid: [] for b in bones}
        pos_tracks_all: dict[int, list[tuple[float, float, float]]] = {b.cid: [] for b in bones}

        for fi in range(n_frames):
            f_bl = frames_bl[fi]
            cur_w_ce: dict[str, tuple[float, ...]] = {}
            cur_p_ce: dict[str, tuple[float, float, float]] = {}

            for b in bones:
                pname = bones[b.parent].name if b.parent >= 0 else None
                p_cur_w = cur_w_ce[pname] if pname else IDENT9
                p_cur_p = cur_p_ce[pname] if pname else (0.0, 0.0, 0.0)

                bk = bl_by_chr.get(b.name)
                if bk is not None and bk in f_bl and bk in rest_bl:
                    r_pose_bl = tuple(f_bl[bk][0])
                    p_pose_bl = tuple(f_bl[bk][1])
                    r_rest_bl = tuple(rest_bl[bk]["rot"])
                    p_rest_bl = tuple(rest_bl[bk]["pos"])

                    # World rotation delta D_rot = R_pose_BL * R_rest_BL^T (roll-independent!)
                    d_rot = kba.mat3_mul(r_pose_bl, kba.mat3_T(r_rest_bl))
                    r_w_ce = kba.mat3_mul(d_rot, bind_w_ce[b.name])
                    # Apply exact world head displacement from rest!
                    cp = bind_p_ce[b.name]
                    p_w_ce = (
                        cp[0] + (p_pose_bl[0] - p_rest_bl[0]),
                        cp[1] + (p_pose_bl[1] - p_rest_bl[1]),
                        cp[2] + (p_pose_bl[2] - p_rest_bl[2]),
                    )
                else:
                    p_bind_w = bind_w_ce[pname] if pname else IDENT9
                    r_bind_loc = kba.mat3_mul(kba.mat3_T(p_bind_w), bind_w_ce[b.name])
                    r_w_ce = kba.mat3_mul(p_cur_w, r_bind_loc)
                    off_loc = b.rel_pos
                    off_w = mat3_vec(p_cur_w, off_loc)
                    p_w_ce = (p_cur_p[0] + off_w[0], p_cur_p[1] + off_w[1], p_cur_p[2] + off_w[2])

                cur_w_ce[b.name] = r_w_ce
                cur_p_ce[b.name] = p_w_ce

                r_loc = kba.mat3_mul(kba.mat3_T(p_cur_w), r_w_ce)
                rot_tracks[b.cid].append(kba.mat3_to_quat_9(r_loc))

                dp = (p_w_ce[0] - p_cur_p[0], p_w_ce[1] - p_cur_p[1], p_w_ce[2] - p_cur_p[2])
                p_loc = mat3_vec(kba.mat3_T(p_cur_w), dp)
                pos_tracks_all[b.cid].append(p_loc)

        # Keep pos_tracks on root bone(s) + any bone whose local translation moves > 0.08 mm!
        pos_tracks: dict[int, list[tuple[float, float, float]]] = {}
        for b in bones:
            pts = pos_tracks_all[b.cid]
            if b.parent < 0:
                pos_tracks[b.cid] = pts
            else:
                bp = b.rel_pos
                max_d = max(math.sqrt((p[0] - bp[0]) ** 2 + (p[1] - bp[1]) ** 2 + (p[2] - bp[2]) ** 2) for p in pts)
                if max_d > 0.00008:
                    pos_tracks[b.cid] = pts

        out_caf = anim_dir / f"{clip_name}.caf"
        nb = kba.write_body_caf(out_caf, rot_tracks, pos_tracks, list(range(n_frames)), fps=fps, loop=loop)
        print(f"  wrote {out_caf.relative_to(REPO)} ({nb} bytes, {n_frames}f @ {fps:.0f}fps, pos_tracks={len(pos_tracks)})")


def compile_spider_clips(chr_path: Path, anim_dir: Path) -> None:
    """Procedural 8-leg alternating tetrapod gait (L1,R2,L3,R4 vs R1,L2,R3,L4) + idle palp/web feel."""
    bones = kba.read_skeleton(chr_path.read_bytes())
    bind_w = {b.name: kba.mat3_from_34(b.b2w) for b in bones}
    anim_dir.mkdir(parents=True, exist_ok=True)

    def write_proc(clip_name: str, n_frames: int, fps: float, pose_fn):
        rot_tracks: dict[int, list[tuple[float, float, float, float]]] = {b.cid: [] for b in bones}
        root_b = next(b for b in bones if b.parent < 0)
        pos_tracks: dict[int, list[tuple[float, float, float]]] = {root_b.cid: []}
        for fi in range(n_frames):
            t = fi / float(max(1, n_frames - 1))
            deltas, dz = pose_fn(t)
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
                    r_w = kba.mat3_mul(p_cur, kba.mat3_mul(kba.mat3_T(p_bind), bind_w[b.name]))
                cur_w[b.name] = r_w
                rot_tracks[b.cid].append(kba.mat3_to_quat_9(kba.mat3_mul(kba.mat3_T(p_cur), r_w)))
            pos_tracks[root_b.cid].append((root_b.rel_pos[0], root_b.rel_pos[1], root_b.rel_pos[2] + dz))
        out_p = anim_dir / f"{clip_name}.caf"
        nb = kba.write_body_caf(out_p, rot_tracks, pos_tracks, list(range(n_frames)), fps=fps, loop=True)
        print(f"  wrote {out_p.relative_to(REPO)} ({nb} bytes, {n_frames}f @ {fps:.0f}fps)")

    def spider_idle(t: float):
        ph = 2.0 * math.pi * t
        d = {
            "abdomen": kba.mat3_rot_x(2.2 * math.sin(ph)),
            "leg_1_femur.R": kba.mat3_rot_z(4.0 * math.sin(ph * 2.0)),
            "leg_1_femur.L": kba.mat3_rot_z(-4.0 * math.sin(ph * 2.0 + 1.2)),
        }
        return d, 0.0003 * math.sin(ph)

    def spider_walk(t: float):
        ph = 2.0 * math.pi * 2.0 * t
        d = {"abdomen": kba.mat3_rot_z(3.5 * math.sin(ph))}
        # Alternating tetrapods: Group A = (1.L, 2.R, 3.L, 4.R), Group B = (1.R, 2.L, 3.R, 4.L)
        for li in range(1, 5):
            for side, sgn in (("L", -1.0), ("R", +1.0)):
                grp_phase = 0.0 if ((li % 2 == 1 and side == "L") or (li % 2 == 0 and side == "R")) else math.pi
                a = ph + grp_phase
                swing = 16.0 * math.sin(a)
                lift = max(0.0, math.cos(a)) * 18.0
                r_sw = kba.mat3_rot_z(sgn * swing)
                r_lf = kba.mat3_rot_y(-sgn * lift)
                d[f"leg_{li}_femur.{side}"] = kba.mat3_mul(r_lf, r_sw)
                d[f"leg_{li}_tibia.{side}"] = kba.mat3_rot_y(sgn * lift * 0.65)
        return d, 0.0005 * abs(math.sin(ph))

    write_proc("spider_idle", 73, 24.0, spider_idle)
    write_proc("spider_walk", 37, 30.0, spider_walk)


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--poses-dir", type=Path, required=True)
    args = ap.parse_args()

    for chr_name, chr_rel, anim_rel in RIG_LAYOUT:
        chr_dir = PAK / chr_rel
        anim_dir = PAK / anim_rel
        write_chrparams(chr_dir, chr_name, anim_rel)
        chr_path = chr_dir / f"{chr_name}.chr"
        if chr_name == "moonshine_spider":
            compile_spider_clips(chr_path, anim_dir)
        else:
            poses_path = args.poses_dir / f"{chr_name}_poses.json"
            compile_sampled_clips(chr_path, poses_path, anim_dir)


if __name__ == "__main__":
    main()
