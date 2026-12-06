#!/usr/bin/env python3
"""Read KCD2 skeletons (.chr) and write full-body loose .caf animation clips.

Extends the loose-CAF format proven by scripts/kcd2_facial.py (CrCh 0x746,
MotionParameters 0x3002 v0x0925, Controller 0x100d v0x0829) to emit full-body
NoCompressQuat rotation tracks alongside optional NoCompressVec3 position tracks,
plus a packer that registers the clips in Animations/Animations.img so the game
loads them via male.chrparams / female.chrparams wildcards (Animations/humans/
male/*/*.caf and Animations/humans/female/*/*.caf) without patching chrparams.

Usage:
    # Generate a 2-second looping dance smoke-test clip from male.chr:
    python3 scripts/kcd2_body_anim.py smoke-test --chr male.chr --out mn_dance_smoke.caf

    # Verify / inspect any loose .caf:
    python3 scripts/kcd2_body_anim.py inspect mn_dance_smoke.caf --chr male.chr

    # Pack custom clips + Animations.img into a standalone mod .pak (run on host with game):
    python3 scripts/kcd2_body_anim.py pack --game "C:/Program Files (x86)/Steam/steamapps/common/KingdomComeDeliverance2" \
        --male-dir ./male_clips --out moonshine_dance_test.pak
"""

from __future__ import annotations

import argparse
import glob
import math
import struct
import sys
import zipfile
import zlib
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import kcd2_facial  # noqa: E402

CAF_VERSION = 0x746
CHUNK_MOTION_PARAMS = 0x3002
CHUNK_CONTROLLER = 0x100D
CHUNK_COMPILED_BONES = 0x2000
CHUNK_CAF_HEADER = 0x3007

FORMAT_NO_COMPRESS_QUAT = 1   # 4 floats: (x, y, z, w)
FORMAT_NO_COMPRESS_VEC3 = 2   # 3 floats: (x, y, z)
KEYTIME_UINT16 = 1
KEYTIME_BYTE = 2

HEADER_VERSION = 0x0971
HEADER_SIZE = 404
LOOSE_FLAGS = 0x2000
IMG_PATH = "Animations/Animations.img"
IMG_PAK = "Animations.pak"


# --- math helpers (pure stdlib) ------------------------------------------------

def mat34_mul(a: tuple[float, ...], b: tuple[float, ...]) -> tuple[float, ...]:
    out = [0.0] * 12
    for r in range(3):
        for c in range(3):
            out[r * 4 + c] = a[r * 4] * b[c] + a[r * 4 + 1] * b[4 + c] + a[r * 4 + 2] * b[8 + c]
        out[r * 4 + 3] = a[r * 4] * b[3] + a[r * 4 + 1] * b[7] + a[r * 4 + 2] * b[11] + a[r * 4 + 3]
    return tuple(out)


def mat3_to_quat(m: tuple[float, ...]) -> tuple[float, float, float, float]:
    """Convert row-major 3x4 rotation part to unit quaternion (x, y, z, w)."""
    m00, m01, m02 = m[0], m[1], m[2]
    m10, m11, m12 = m[4], m[5], m[6]
    m20, m21, m22 = m[8], m[9], m[10]
    tr = m00 + m11 + m22
    if tr > 0.0:
        s = math.sqrt(tr + 1.0) * 2.0
        w = 0.25 * s
        x = (m21 - m12) / s
        y = (m02 - m20) / s
        z = (m10 - m01) / s
    elif m00 > m11 and m00 > m22:
        s = math.sqrt(1.0 + m00 - m11 - m22) * 2.0
        w = (m21 - m12) / s
        x = 0.25 * s
        y = (m01 + m10) / s
        z = (m02 + m20) / s
    elif m11 > m22:
        s = math.sqrt(1.0 + m11 - m00 - m22) * 2.0
        w = (m02 - m20) / s
        x = (m01 + m10) / s
        y = 0.25 * s
        z = (m12 + m21) / s
    else:
        s = math.sqrt(1.0 + m22 - m00 - m11) * 2.0
        w = (m10 - m01) / s
        x = (m02 + m20) / s
        y = (m12 + m21) / s
        z = 0.25 * s
    n = math.sqrt(x * x + y * y + z * z + w * w)
    return (x / n, y / n, z / n, w / n)


def quat_mul(a: tuple[float, float, float, float],
             b: tuple[float, float, float, float]) -> tuple[float, float, float, float]:
    ax, ay, az, aw = a
    bx, by, bz, bw = b
    x = aw * bx + ax * bw + ay * bz - az * by
    y = aw * by - ax * bz + ay * bw + az * bx
    z = aw * bz + ax * by - ay * bx + az * bw
    w = aw * bw - ax * bx - ay * by - az * bz
    n = math.sqrt(x * x + y * y + z * z + w * w)
    return (x / n, y / n, z / n, w / n)


def quat_axis_angle(axis: tuple[float, float, float], rad: float) -> tuple[float, float, float, float]:
    ax, ay, az = axis
    n = math.sqrt(ax * ax + ay * ay + az * az)
    s = math.sin(rad * 0.5) / n
    return (ax * s, ay * s, az * s, math.cos(rad * 0.5))


def quat_conj(q: tuple[float, float, float, float]) -> tuple[float, float, float, float]:
    return (-q[0], -q[1], -q[2], q[3])


def mat3_mul(a: tuple[float, ...], b: tuple[float, ...]) -> tuple[float, ...]:
    """Multiply two row-major 3x3 matrices (9-tuples)."""
    out = [0.0] * 9
    for r in range(3):
        for c in range(3):
            out[r * 3 + c] = a[r * 3] * b[c] + a[r * 3 + 1] * b[3 + c] + a[r * 3 + 2] * b[6 + c]
    return tuple(out)


def mat3_T(m: tuple[float, ...]) -> tuple[float, ...]:
    return (m[0], m[3], m[6], m[1], m[4], m[7], m[2], m[5], m[8])


def mat3_from_34(m: tuple[float, ...]) -> tuple[float, ...]:
    return (m[0], m[1], m[2], m[4], m[5], m[6], m[8], m[9], m[10])


def mat3_to_quat_9(m: tuple[float, ...]) -> tuple[float, float, float, float]:
    return mat3_to_quat((m[0], m[1], m[2], 0.0, m[3], m[4], m[5], 0.0, m[6], m[7], m[8], 0.0))


def mat3_rot_x(deg: float) -> tuple[float, ...]:
    r = math.radians(deg)
    c, s = math.cos(r), math.sin(r)
    return (1.0, 0.0, 0.0, 0.0, c, -s, 0.0, s, c)


def mat3_rot_y(deg: float) -> tuple[float, ...]:
    r = math.radians(deg)
    c, s = math.cos(r), math.sin(r)
    return (c, 0.0, s, 0.0, 1.0, 0.0, -s, 0.0, c)


def mat3_rot_z(deg: float) -> tuple[float, ...]:
    r = math.radians(deg)
    c, s = math.cos(r), math.sin(r)
    return (c, -s, 0.0, s, c, 0.0, 0.0, 0.0, 1.0)


def mat3_vec(m: tuple[float, ...], v: tuple[float, float, float]) -> tuple[float, float, float]:
    return (
        m[0] * v[0] + m[1] * v[1] + m[2] * v[2],
        m[3] * v[0] + m[4] * v[1] + m[5] * v[2],
        m[6] * v[0] + m[7] * v[1] + m[8] * v[2],
    )


def mat3_from_two_vecs(v_from: tuple[float, float, float],
                       v_to: tuple[float, float, float]) -> tuple[float, ...]:
    """Shortest-arc 3x3 rotation matrix aligning unit vector v_from onto v_to."""
    def norm(v):
        n = math.sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2])
        return (v[0] / n, v[1] / n, v[2] / n) if n > 1e-8 else (0.0, 0.0, 1.0)
    a, b = norm(v_from), norm(v_to)
    dot = max(-1.0, min(1.0, a[0] * b[0] + a[1] * b[1] + a[2] * b[2]))
    if dot > 0.999999:
        return (1.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0)
    cx = a[1] * b[2] - a[2] * b[1]
    cy = a[2] * b[0] - a[0] * b[2]
    cz = a[0] * b[1] - a[1] * b[0]
    cn = math.sqrt(cx * cx + cy * cy + cz * cz)
    if cn < 1e-8:
        return (1.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0)
    ux, uy, uz = cx / cn, cy / cn, cz / cn
    ang = math.acos(dot)
    c, s, t = math.cos(ang), math.sin(ang), 1.0 - math.cos(ang)
    return (
        t * ux * ux + c, t * ux * uy - s * uz, t * ux * uz + s * uy,
        t * ux * uy + s * uz, t * uy * uy + c, t * uy * uz - s * ux,
        t * ux * uz - s * uy, t * uy * uz + s * ux, t * uz * uz + c,
    )


# --- skeleton reader -----------------------------------------------------------

class Bone:
    __slots__ = ("index", "cid", "name", "parent", "w2b", "b2w", "rel_pos", "rel_q")

    def __init__(self, index: int, cid: int, name: str, parent: int,
                 w2b: tuple[float, ...], b2w: tuple[float, ...],
                 rel_pos: tuple[float, float, float],
                 rel_q: tuple[float, float, float, float]):
        self.index = index
        self.cid = cid
        self.name = name
        self.parent = parent
        self.w2b = w2b
        self.b2w = b2w
        self.rel_pos = rel_pos
        self.rel_q = rel_q


def read_skeleton(chr_data: bytes) -> list[Bone]:
    """Read CompiledBones (0x2000 v0x0800) with parent-relative bind-pose transforms."""
    for ctype, _cver, _cid, body in kcd2_facial.chunks(chr_data):
        if ctype != CHUNK_COMPILED_BONES:
            continue
        n = (len(body) - 32) // 584
        raw = []
        for i in range(n):
            b = body[32 + i * 584:32 + (i + 1) * 584]
            cid = struct.unpack_from("<I", b, 0)[0]
            w2b = struct.unpack_from("<12f", b, 216)
            b2w = struct.unpack_from("<12f", b, 264)
            name = b[312:568].split(b"\0", 1)[0].decode("ascii", "replace")
            off_p = struct.unpack_from("<i", b, 572)[0]
            parent = i + off_p if off_p else -1
            raw.append((cid, name, parent, w2b, b2w))
        out = []
        for i, (cid, name, parent, w2b, b2w) in enumerate(raw):
            rel = mat34_mul(raw[parent][3], b2w) if parent >= 0 else b2w
            rel_pos = (rel[3], rel[7], rel[11])
            rel_q = mat3_to_quat(rel)
            out.append(Bone(i, cid, name, parent, w2b, b2w, rel_pos, rel_q))
        return out
    raise ValueError("no CompiledBones chunk in .chr")


# --- full-body CAF writer ------------------------------------------------------

def _padded(b: bytes) -> bytes:
    return b + b"\0" * (-len(b) % 4)


def write_body_caf(
    path: Path | str,
    rot_tracks: dict[int, list[tuple[float, float, float, float]]],
    pos_tracks: dict[int, list[tuple[float, float, float]]],
    frames: list[int],
    fps: float = 30.0,
    loop: bool = True,
    conjugate_quats: bool = False,
) -> int:
    """Write a loose full-body .caf (CrCh 0x746, MotionParameters 0x0925, Controller 0x0829).

    rot_tracks: {controller_id: [(x, y, z, w) per keyframe]}
    pos_tracks: {controller_id: [(x, y, z) per keyframe]}
    frames: ascending integer keyframe indices starting at 0.
    """
    frames = [int(f) for f in frames]
    if not frames or frames != sorted(frames) or frames[0] != 0:
        raise ValueError(f"key frames must start at 0 and ascend: {frames!r}")
    n_keys = len(frames)
    time_fmt = KEYTIME_BYTE if frames[-1] < 256 else KEYTIME_UINT16
    time_code = "B" if time_fmt == KEYTIME_BYTE else "H"
    times_raw = struct.pack(f"<{n_keys}{time_code}", *frames)
    times_pad = _padded(times_raw)

    bodies: list[tuple[int, int, bytes]] = []
    # MotionParameters chunk (0x3002 v0x0925, 132 bytes)
    params = struct.pack("<IIifii", 2 if loop else 0, 0, 1, 1.0 / fps, 0, frames[-1])
    params += struct.pack("<5f", 0.0, 0.0, 0.0, 0.0, 0.0)
    params += struct.pack("<7f", 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0) * 2
    params += struct.pack("<8f", *([-10000.0] * 8))
    assert len(params) == 132
    bodies.append((CHUNK_MOTION_PARAMS, 0x0925, params))

    all_cids = sorted(set(rot_tracks) | set(pos_tracks))
    for cid in all_cids:
        rots = rot_tracks.get(cid)
        poss = pos_tracks.get(cid)
        if rots is not None and len(rots) != n_keys:
            raise ValueError(f"rot track {cid:08x}: {len(rots)} != {n_keys}")
        if poss is not None and len(poss) != n_keys:
            raise ValueError(f"pos track {cid:08x}: {len(poss)} != {n_keys}")

        n_rot = n_keys if rots is not None else 0
        n_pos = n_keys if poss is not None else 0
        rot_fmt = FORMAT_NO_COMPRESS_QUAT if rots is not None else 0
        rot_tfmt = time_fmt if rots is not None else 0
        pos_fmt = FORMAT_NO_COMPRESS_VEC3 if poss is not None else 0
        # When both rot and pos are present, share rot's keytime array (pos_info=0),
        # matching vanilla loose human body CAFs (e.g. rifle_palisade_aimposes_aim_upperbody.caf).
        if rots is not None and poss is not None:
            pos_info = 0
            pos_tfmt = 0
        elif poss is not None:
            pos_info = 1
            pos_tfmt = time_fmt
        else:
            pos_info = 0
            pos_tfmt = 0

        head = struct.pack(
            "<IHH6B",
            cid,
            n_rot,
            n_pos,
            rot_fmt,
            rot_tfmt,
            pos_fmt,
            pos_info,
            pos_tfmt,
            1,  # TracksAligned = 1 (4-byte aligned)
        ) + b"\0\0"
        assert len(head) == 16

        payload = bytearray(head)
        if rots is not None:
            # Ensure hemisphere continuity across frames to avoid slerp flips
            prev = None
            for q in rots:
                if conjugate_quats:
                    q = quat_conj(q)
                if prev is not None and sum(a * b for a, b in zip(prev, q)) < 0.0:
                    q = (-q[0], -q[1], -q[2], -q[3])
                prev = q
                payload += struct.pack("<4f", *q)
            payload += times_pad if poss is not None else times_raw
        if poss is not None:
            for p in poss:
                payload += struct.pack("<3f", *p)
            if pos_info == 1:
                payload += times_pad

        bodies.append((CHUNK_CONTROLLER, 0x0829, bytes(payload)))

    table_at = 16
    data_at = table_at + 16 * len(bodies)
    table = bytearray()
    data = bytearray()
    for k, (ctype, cver, body) in enumerate(bodies):
        table += struct.pack("<HHIII", ctype, cver, k + 1, len(body), data_at + len(data))
        data += _padded(body)
    out = struct.pack("<4sIII", b"CrCh", CAF_VERSION, len(bodies), table_at) + bytes(table) + bytes(data)
    Path(path).parent.mkdir(parents=True, exist_ok=True)
    Path(path).write_bytes(out)
    return len(out)


# --- smoke-test dance generator ------------------------------------------------

CORE_BODY_BONES = (
    "Hips",
    "Spine", "Spine1", "Spine2", "Spine3", "Spine4",
    "Neck", "Neck1", "Head",
    "LeftShoulder", "LeftArm", "LeftForeArm", "LeftHand",
    "RightShoulder", "RightArm", "RightForeArm", "RightHand",
    "LeftUpLeg", "LeftLeg", "LeftFoot", "LeftToeBase",
    "RightUpLeg", "RightLeg", "RightFoot", "RightToeBase",
)


def generate_smoke_test(chr_path: Path, out_path: Path, seconds: float = 2.0,
                        fps: float = 30.0, conjugate_quats: bool = False) -> int:
    """Generate a rhythmic 2-second looping sway + arm-raise smoke test on the bind pose."""
    skel = {b.name: b for b in read_skeleton(chr_path.read_bytes())}
    n_frames = int(round(seconds * fps)) + 1
    frames = list(range(n_frames))

    rot_tracks: dict[int, list[tuple[float, float, float, float]]] = {}
    pos_tracks: dict[int, list[tuple[float, float, float]]] = {}

    for name in CORE_BODY_BONES:
        if name not in skel:
            continue
        bone = skel[name]
        r_keys = []
        p_keys = []
        for f in frames:
            phase = 2.0 * math.pi * f / (n_frames - 1)
            s1 = math.sin(phase)
            s2 = math.sin(2.0 * phase)

            # Start from exact bind-pose local quaternion
            dq = (0.0, 0.0, 0.0, 1.0)
            dp = (0.0, 0.0, 0.0)

            if name == "Hips":
                # Gentle bounce in world Z and sway in world X (Hips is child of Human_Male)
                dp = (0.04 * s1, 0.0, -0.025 * (1.0 - math.cos(2.0 * phase)))
                dq = quat_axis_angle((0.0, 1.0, 0.0), 0.06 * s1)
            elif name in ("Spine", "Spine1", "Spine2"):
                # Torso sway around local Z (side bend) + slight twist around local X
                dq = quat_mul(
                    quat_axis_angle((0.0, 0.0, 1.0), 0.05 * s1),
                    quat_axis_angle((1.0, 0.0, 0.0), 0.04 * s1),
                )
            elif name == "Head":
                # Subtle nod to the beat
                dq = quat_axis_angle((0.0, 1.0, 0.0), 0.08 * s2)
            elif name == "LeftArm":
                # Raise left arm up from A-pose and sway rhythmically
                dq = quat_mul(
                    quat_axis_angle((0.0, 0.0, 1.0), 0.65 + 0.25 * s1),
                    quat_axis_angle((0.0, 1.0, 0.0), 0.25 + 0.15 * s2),
                )
            elif name == "RightArm":
                # Mirror raise on right arm (opposite phase)
                dq = quat_mul(
                    quat_axis_angle((0.0, 0.0, 1.0), 0.65 - 0.25 * s1),
                    quat_axis_angle((0.0, 1.0, 0.0), -0.25 - 0.15 * s2),
                )
            elif name == "LeftForeArm":
                dq = quat_axis_angle((0.0, 0.0, 1.0), 0.70 + 0.20 * s2)
            elif name == "RightForeArm":
                dq = quat_axis_angle((0.0, 0.0, 1.0), 0.70 - 0.20 * s2)

            r_keys.append(quat_mul(bone.rel_q, dq))
            if name == "Hips":
                p_keys.append((bone.rel_pos[0] + dp[0], bone.rel_pos[1] + dp[1], bone.rel_pos[2] + dp[2]))

        rot_tracks[bone.cid] = r_keys
        if p_keys:
            pos_tracks[bone.cid] = p_keys

    return write_body_caf(out_path, rot_tracks, pos_tracks, frames, fps=fps, loop=True,
                          conjugate_quats=conjugate_quats)


# --- pak builder (Clips + Animations.img) --------------------------------------

def _read_pak_member(pak: Path, info: zipfile.ZipInfo) -> bytes:
    with open(pak, "rb") as f:
        f.seek(info.header_offset)
        _sig, _ver, _flag, method, _mt, _md, _crc, comp, _unc, namelen, extralen = struct.unpack(
            "<IHHHHHIIIHH", f.read(30))
        f.read(namelen + extralen)
        data = f.read(comp)
    return zlib.decompress(data, -15) if method == 8 else data


def _clip_facts(caf: bytes) -> tuple[float, int]:
    seconds = 0.0
    controllers = 0
    for ctype, _cver, _cid, body in kcd2_facial.chunks(caf):
        if ctype == CHUNK_MOTION_PARAMS:
            _flags, _comp, ticks, secs_per_tick, start, end = struct.unpack_from("<IIifii", body, 0)
            seconds = (end - start) * ticks * secs_per_tick
        elif ctype == CHUNK_CONTROLLER:
            controllers += 1
    return seconds, controllers


def _clip_header(path: str, seconds: float, controllers: int) -> bytes:
    p = path.lower().replace("\\", "/").encode("ascii")
    if len(p) > 255:
        raise ValueError("clip path too long: " + path)
    b = struct.pack("<I", LOOSE_FLAGS) + p + b"\0" * (256 - len(p))
    b += struct.pack("<II", 0, 0)
    b += struct.pack("<8f", *([-10000.0] * 8))
    b += struct.pack("<fffI", 0.0, seconds, seconds, controllers)
    b += struct.pack("<7f", 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0) * 2
    b += b"\0" * 32
    assert len(b) == HEADER_SIZE
    return b


def _append_img_headers(img: bytes, clips: dict[str, bytes]) -> bytes:
    sig, version, count, table = struct.unpack_from("<4sIII", img, 0)
    if sig != b"CrCh":
        raise ValueError("not a CryEngine chunk file: Animations.img")
    rows = [struct.unpack_from("<HHIII", img, table + 16 * k) for k in range(count)]
    bodies = [img[off:off + size] for (_t, _v, _i, size, off) in rows]
    kinds = [(t, v) for (t, v, _i, _s, _o) in rows]
    next_id = max(i for (_t, _v, i, _s, _o) in rows) + 1
    for path in sorted(clips):
        seconds, controllers = _clip_facts(clips[path])
        kinds.append((CHUNK_CAF_HEADER, HEADER_VERSION))
        bodies.append(_clip_header(path, seconds, controllers))
    out_table = bytearray()
    offset = 16 + 16 * len(bodies)
    for k, ((t, v), body) in enumerate(zip(kinds, bodies)):
        cid = rows[k][2] if k < count else next_id + (k - count)
        out_table += struct.pack("<HHIII", t, v, cid, len(body), offset)
        offset += len(body)
    return struct.pack("<4sIII", b"CrCh", version, len(bodies), 16) + bytes(out_table) + b"".join(bodies)


MALE_PARTY_ADB = "Animations/Mannequin/ADB/male_party.adb"
UNSTANCE_DB = "Libs/Tables/ai/NPCStateUnstanceDatabase.xml"
TABLES_PAK = "Tables.pak"


def _patch_male_party_adb(adb_bytes: bytes, clip_stems: list[str], start_variant: int = 3) -> bytes:
    """Register custom dance clips as variant_03, variant_04, ... under <Party_Standing_Dancing>."""
    text = adb_bytes.decode("utf-8", errors="replace")
    marker = "</Party_Standing_Dancing>"
    idx = text.find(marker)
    if idx < 0:
        raise ValueError("could not find </Party_Standing_Dancing> in male_party.adb")
    blocks = []
    for offset, stem in enumerate(clip_stems):
        vnum = start_variant + offset
        guid = f"c1a000{vnum:02d}-4aaf-44e1-9a55-ddd8c21bdf34"
        blocks.append(
            f'\t\t\t<Fragment BlendOutDuration="0.2" GUID="{guid}" Tags="" FragTags="variant_{vnum:02d}">\r\n'
            f'\t\t\t\t<AnimLayer>\r\n'
            f'\t\t\t\t\t<Blend ExitTime="0" StartTime="0" Duration="0.3" />\r\n'
            f'\t\t\t\t\t<Animation name="{stem}" flags="Loop" />\r\n'
            f'\t\t\t\t</AnimLayer>\r\n'
            f'\t\t\t\t<ProcLayer>\r\n'
            f'\t\t\t\t\t<Blend ExitTime="0" StartTime="0" Duration="0" />\r\n'
            f'\t\t\t\t\t<Procedural type="ColliderMode">\r\n'
            f'\t\t\t\t\t\t<ProceduralParams>\r\n'
            f'\t\t\t\t\t\t\t<ColliderMode value="Interactive" />\r\n'
            f'\t\t\t\t\t\t</ProceduralParams>\r\n'
            f'\t\t\t\t\t</Procedural>\r\n'
            f'\t\t\t\t</ProcLayer>\r\n'
            f'\t\t\t</Fragment>\r\n\t\t'
        )
    patched = text[:idx] + "".join(blocks) + text[idx:]
    return patched.encode("utf-8")


def _patch_unstance_db(db_bytes: bytes, clip_stems: list[str], start_variant: int = 3) -> bytes:
    """Register each custom dance clip as a looping unstance in NPCStateUnstanceDatabase.xml."""
    text = db_bytes.decode("utf-8", errors="replace")
    marker = '<UnstanceData Name="party_standing_dancing_02">'
    idx = text.find(marker)
    if idx < 0:
        raise ValueError("could not find party_standing_dancing_02 in NPCStateUnstanceDatabase.xml")
    blocks = []
    for offset, stem in enumerate(clip_stems):
        vnum = start_variant + offset
        blocks.append(
            f'<UnstanceData Name="{stem}" IsAligned="false">\r\n'
            f'\t\t\t<In />\r\n'
            f'\t\t\t<Loop Fragment="Party_Standing_Dancing" Tags="variant_{vnum:02d}" />\r\n'
            f'\t\t\t<Out />\r\n'
            f'\t\t</UnstanceData>\r\n\r\n\t\t'
        )
    patched = text[:idx] + "".join(blocks) + text[idx:]
    return patched.encode("utf-8")


def pack_clips(game: Path, male_dir: Path | None, female_dir: Path | None, out_pak: Path,
               patch_adb: bool = True) -> None:
    """Build a standalone .pak with the custom .caf clips, Animations.img, male_party.adb, and unstance DB."""
    clips: dict[str, bytes] = {}
    male_stems: list[str] = []
    if male_dir:
        for p in sorted(male_dir.glob("*.caf")):
            clips[f"Animations/humans/male/moonshine/{p.name}"] = p.read_bytes()
            male_stems.append(p.stem)
    if female_dir:
        for p in sorted(female_dir.glob("*.caf")):
            clips[f"Animations/humans/female/moonshine/{p.name}"] = p.read_bytes()
    if not clips:
        raise SystemExit("no .caf files found to pack")

    anim_pak = game / "Data" / IMG_PAK
    img_bytes = None
    adb_bytes = None
    with zipfile.ZipFile(anim_pak) as z:
        for info in z.infolist():
            low = info.filename.replace("\\", "/").lower()
            if low == IMG_PATH.lower():
                img_bytes = _read_pak_member(anim_pak, info)
            elif patch_adb and low == MALE_PARTY_ADB.lower():
                adb_bytes = _read_pak_member(anim_pak, info)
    if img_bytes is None:
        raise SystemExit(f"{IMG_PATH} not found in {anim_pak}")

    unstance_bytes = None
    if patch_adb and male_stems:
        tables_pak = game / "Data" / TABLES_PAK
        with zipfile.ZipFile(tables_pak) as z:
            for info in z.infolist():
                if info.filename.replace("\\", "/").lower() == UNSTANCE_DB.lower():
                    unstance_bytes = _read_pak_member(tables_pak, info)
                    break

    members = dict(clips)
    members[IMG_PATH] = _append_img_headers(img_bytes, clips)
    if patch_adb and male_stems and adb_bytes is not None:
        members[MALE_PARTY_ADB] = _patch_male_party_adb(adb_bytes, male_stems)
        if unstance_bytes is not None:
            members[UNSTANCE_DB] = _patch_unstance_db(unstance_bytes, male_stems)
        for i, stem in enumerate(male_stems):
            print(f"  Mannequin + Unstance: {stem} -> Party_Standing_Dancing variant_{3 + i:02d}")

    out_pak.parent.mkdir(parents=True, exist_ok=True)
    with zipfile.ZipFile(out_pak, "w") as z:
        for name in sorted(members):
            info = zipfile.ZipInfo(name, (1980, 1, 1, 0, 0, 0))
            info.compress_type = zipfile.ZIP_STORED
            info.create_system = 0
            z.writestr(info, members[name], compress_type=zipfile.ZIP_STORED)
    print(f"wrote {out_pak} ({len(clips)} clips + {IMG_PATH})")


# --- BVH parser & retargeter ---------------------------------------------------

# Coordinate conversion matrix from standard Y-up, +Z-forward, +X-left BVH world
# to KCD2's Z-up, +Y-forward, -X-left world: det(C) = +1 (proper right-handed rotation).
BVH_TO_KCD_C = (-1.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0, 1.0, 0.0)
BVH_TO_KCD_CT = mat3_T(BVH_TO_KCD_C)

# Common BVH joint name aliases -> KCD2 bone names (after stripping "mixamorig:" prefix).
BVH_ALIASES = {
    "pelvis": "Hips",
    "hips": "Hips",
    "root": "Hips",
    "spine": "Spine",
    "lowerback": "Spine",
    "spine1": "Spine1",
    "spine2": "Spine2",
    "chest": "Spine1",
    "upperchest": "Spine2",
    "neck": "Neck",
    "neck1": "Neck1",
    "head": "Head",
    "leftshoulder": "LeftShoulder",
    "lshoulder": "LeftShoulder",
    "leftclavicle": "LeftShoulder",
    "leftarm": "LeftArm",
    "leftupperarm": "LeftArm",
    "lupperarm": "LeftArm",
    "leftforearm": "LeftForeArm",
    "leftlowerarm": "LeftForeArm",
    "llowerarm": "LeftForeArm",
    "lefthand": "LeftHand",
    "lhand": "LeftHand",
    "rightshoulder": "RightShoulder",
    "rshoulder": "RightShoulder",
    "rightclavicle": "RightShoulder",
    "rightarm": "RightArm",
    "rightupperarm": "RightArm",
    "rupperarm": "RightArm",
    "rightforearm": "RightForeArm",
    "rightlowerarm": "RightForeArm",
    "rlowerarm": "RightForeArm",
    "righthand": "RightHand",
    "rhand": "RightHand",
    "leftupleg": "LeftUpLeg",
    "leftthigh": "LeftUpLeg",
    "lthigh": "LeftUpLeg",
    "leftleg": "LeftLeg",
    "leftshin": "LeftLeg",
    "leftcalf": "LeftLeg",
    "lshin": "LeftLeg",
    "leftfoot": "LeftFoot",
    "lfoot": "LeftFoot",
    "lefttoebase": "LeftToeBase",
    "lefttoe": "LeftToeBase",
    "rightupleg": "RightUpLeg",
    "rightthigh": "RightUpLeg",
    "rthigh": "RightUpLeg",
    "rightleg": "RightLeg",
    "rightshin": "RightLeg",
    "rightcalf": "RightLeg",
    "rshin": "RightLeg",
    "rightfoot": "RightFoot",
    "rfoot": "RightFoot",
    "righttoebase": "RightToeBase",
    "righttoe": "RightToeBase",
}

# Limb bones whose bind-pose axis should be aligned from KCD2's A-pose to the BVH's T-pose.
LIMB_CHILD_FOR_ALIGN = {
    "LeftArm": "LeftForeArm",
    "LeftForeArm": "LeftHand",
    "RightArm": "RightForeArm",
    "RightForeArm": "RightHand",
    "LeftUpLeg": "LeftLeg",
    "LeftLeg": "LeftFoot",
    "RightUpLeg": "RightLeg",
    "RightLeg": "RightFoot",
}


class BvhJoint:
    __slots__ = ("name", "kcd_name", "parent", "offset", "channels", "ch_start", "children")

    def __init__(self, name: str, parent: int):
        self.name = name
        norm = name.split(":")[-1].lower().replace("_", "").replace(" ", "")
        self.kcd_name = BVH_ALIASES.get(norm, name.split(":")[-1])
        self.parent = parent
        self.offset = (0.0, 0.0, 0.0)
        self.channels: list[str] = []
        self.ch_start = 0
        self.children: list[int] = []


def parse_bvh(path: Path) -> tuple[list[BvhJoint], float, list[list[float]]]:
    """Parse a standard BVH file into (joints, frame_time, frames_data)."""
    lines = path.read_text(encoding="utf-8", errors="replace").splitlines()
    joints: list[BvhJoint] = []
    stack: list[int] = []
    in_end_site = False
    ch_cursor = 0
    idx = 0
    n_lines = len(lines)

    while idx < n_lines:
        line = lines[idx].strip()
        idx += 1
        if not line or line == "HIERARCHY":
            continue
        if line == "MOTION":
            break
        parts = line.split()
        tok = parts[0]
        if tok in ("ROOT", "JOINT"):
            parent = stack[-1] if stack else -1
            j = BvhJoint(parts[1], parent)
            j_idx = len(joints)
            joints.append(j)
            if parent >= 0:
                joints[parent].children.append(j_idx)
            stack.append(j_idx)
            in_end_site = False
        elif tok == "End":
            in_end_site = True
            stack.append(-1)
        elif tok == "OFFSET":
            if not in_end_site and stack and stack[-1] >= 0:
                joints[stack[-1]].offset = (float(parts[1]), float(parts[2]), float(parts[3]))
        elif tok == "CHANNELS":
            if not in_end_site and stack and stack[-1] >= 0:
                cnt = int(parts[1])
                joints[stack[-1]].channels = parts[2:2 + cnt]
                joints[stack[-1]].ch_start = ch_cursor
                ch_cursor += cnt
        elif tok == "}":
            if stack:
                popped = stack.pop()
                if popped == -1:
                    in_end_site = False

    frame_time = 1.0 / 30.0
    frames_data: list[list[float]] = []
    while idx < n_lines:
        line = lines[idx].strip()
        idx += 1
        if not line:
            continue
        if line.startswith("Frames:"):
            continue
        if line.startswith("Frame Time:"):
            frame_time = float(line.split(":", 1)[1].strip())
            continue
        vals = [float(x) for x in line.split()]
        if len(vals) >= ch_cursor:
            frames_data.append(vals)

    return joints, frame_time, frames_data


def _bvh_joint_rot(ch_names: list[str], vals: list[float]) -> tuple[float, ...]:
    """Compose BVH local rotation channels in exact intrinsic order."""
    m: tuple[float, ...] = (1.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0)
    for cname, v in zip(ch_names, vals):
        if cname == "Xrotation":
            m = mat3_mul(m, mat3_rot_x(v))
        elif cname == "Yrotation":
            m = mat3_mul(m, mat3_rot_y(v))
        elif cname == "Zrotation":
            m = mat3_mul(m, mat3_rot_z(v))
    return m


def _bvh_joint_pos(ch_names: list[str], vals: list[float]) -> tuple[float, float, float]:
    px = py = pz = 0.0
    for cname, v in zip(ch_names, vals):
        if cname == "Xposition":
            px = v
        elif cname == "Yposition":
            py = v
        elif cname == "Zposition":
            pz = v
    return (px, py, pz)


def retarget_bvh_to_caf(
    bvh_path: Path,
    chr_path: Path,
    out_path: Path,
    target_fps: float = 30.0,
    start_sec: float = 0.0,
    duration_sec: float | None = None,
    in_place: bool = False,
    loop: bool = True,
    ref_frame: int = -1,
) -> tuple[int, int, float]:
    """Retarget a Y-up BVH mocap clip onto KCD2's .chr skeleton and write a loose .caf.

    ref_frame: if >= 0, treat that BVH frame as the T-pose reference orientation (needed for
    bone-local-axis BVHs like Ubisoft LAFAN1 whose zero-rotation pose is not a standing T-pose).
    """
    bvh_joints, src_ft, src_frames = parse_bvh(bvh_path)
    if not src_frames:
        raise ValueError(f"no motion frames in {bvh_path}")
    src_fps = 1.0 / src_ft

    skel_list = read_skeleton(chr_path.read_bytes())
    skel = {b.name: b for b in skel_list}
    bvh_by_kcd = {j.kcd_name: i for i, j in enumerate(bvh_joints)}

    # Estimate scale from BVH leg bone lengths to KCD2 Hips Z height (~0.904 m)
    bvh_leg_h = 0.0
    for leg_name in ("LeftLeg", "LeftFoot", "LeftToeBase"):
        if leg_name in bvh_by_kcd:
            ox, oy, oz = bvh_joints[bvh_by_kcd[leg_name]].offset
            bvh_leg_h += math.sqrt(ox * ox + oy * oy + oz * oz)
    kcd_hips_z = skel["Hips"].b2w[11]
    pos_scale = (kcd_hips_z / bvh_leg_h) if bvh_leg_h > 1e-3 else 0.0254

    ident = (1.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0)

    def _fk_world_rot(row: list[float]) -> list[tuple[float, ...]]:
        wr = [ident] * len(bvh_joints)
        for ji, j in enumerate(bvh_joints):
            ch_vals = row[j.ch_start:j.ch_start + len(j.channels)]
            r_loc = _bvh_joint_rot(j.channels, ch_vals) if j.channels else ident
            wr[ji] = mat3_mul(wr[j.parent], r_loc) if j.parent >= 0 else r_loc
        return wr

    bvh_ref_r = _fk_world_rot(src_frames[ref_frame]) if ref_frame >= 0 else [ident] * len(bvh_joints)
    bvh_ref_rt = [mat3_T(r) for r in bvh_ref_r]

    # Compute T-pose alignment rotation R_tpose[bone] so KCD2's A-pose limbs match the BVH rest/ref pose
    r_kcd_bind_w: dict[str, tuple[float, ...]] = {
        b.name: mat3_from_34(b.b2w) for b in skel_list
    }
    r_kcd_bind_loc: dict[str, tuple[float, ...]] = {
        b.name: mat3_mul(mat3_T(r_kcd_bind_w[skel_list[b.parent].name]), r_kcd_bind_w[b.name])
        if b.parent >= 0 else r_kcd_bind_w[b.name]
        for b in skel_list
    }
    r_tpose: dict[str, tuple[float, ...]] = {}
    for bname, cname in LIMB_CHILD_FOR_ALIGN.items():
        if bname in skel and cname in skel and bname in bvh_by_kcd and cname in bvh_by_kcd:
            bp = (skel[bname].b2w[3], skel[bname].b2w[7], skel[bname].b2w[11])
            cp = (skel[cname].b2w[3], skel[cname].b2w[7], skel[cname].b2w[11])
            v_kcd = (cp[0] - bp[0], cp[1] - bp[1], cp[2] - bp[2])
            bvh_limb_ref = mat3_vec(bvh_ref_r[bvh_by_kcd[bname]], bvh_joints[bvh_by_kcd[cname]].offset)
            v_bvh_kcd = mat3_vec(BVH_TO_KCD_C, bvh_limb_ref)
            r_tpose[bname] = mat3_from_two_vecs(v_kcd, v_bvh_kcd)

    # Select and resample frames to target_fps
    total_src_sec = (len(src_frames) - 1) * src_ft
    end_sec = total_src_sec if duration_sec is None else min(total_src_sec, start_sec + duration_sec)
    n_out = max(2, int(round((end_sec - start_sec) * target_fps)) + 1)
    sample_indices = [
        min(len(src_frames) - 1, max(0, int(round((start_sec + k / target_fps) * src_fps))))
        for k in range(n_out)
    ]

    # Sample frame-0 root pos for centering
    root_j = bvh_joints[0]
    p0_bvh = _bvh_joint_pos(root_j.channels, src_frames[sample_indices[0]][root_j.ch_start:root_j.ch_start + len(root_j.channels)])
    p0_kcd = mat3_vec(BVH_TO_KCD_C, p0_bvh)

    # Core bones in topological (parent-before-child) order
    ordered_core = [b for b in skel_list if b.name in CORE_BODY_BONES]
    rot_tracks: dict[int, list[tuple[float, float, float, float]]] = {b.cid: [] for b in ordered_core}
    pos_tracks: dict[int, list[tuple[float, float, float]]] = {skel["Hips"].cid: []}

    for fi in sample_indices:
        row = src_frames[fi]
        # 1. Forward kinematics in BVH world space -> delta from reference T-pose -> KCD2 world
        bvh_world_r = _fk_world_rot(row)

        # 2. Compute target world rotation for each KCD2 core bone
        kcd_world_r: dict[str, tuple[float, ...]] = {"Human_Male": ident, "Human_Female": ident}
        for b in ordered_core:
            pname = skel_list[b.parent].name if b.parent >= 0 else "Human_Male"
            if b.name in bvh_by_kcd:
                ji = bvh_by_kcd[b.name]
                # Delta rotation from BVH reference T-pose in BVH world, then conjugated into KCD2 world
                r_delta_bvh = mat3_mul(bvh_world_r[ji], bvh_ref_rt[ji])
                r_delta_kcd = mat3_mul(mat3_mul(BVH_TO_KCD_C, r_delta_bvh), BVH_TO_KCD_CT)
                r_align = r_tpose.get(b.name, ident)
                r_w = mat3_mul(r_delta_kcd, mat3_mul(r_align, r_kcd_bind_w[b.name]))
            else:
                # Unmapped intermediate spine/neck bone: preserve natural bind curve off parent
                r_w = mat3_mul(kcd_world_r[pname], r_kcd_bind_loc[b.name])
            kcd_world_r[b.name] = r_w

            r_parent_w = kcd_world_r.get(pname, ident)
            r_local = mat3_mul(mat3_T(r_parent_w), r_w)
            rot_tracks[b.cid].append(mat3_to_quat_9(r_local))

        # 3. Root (Hips) translation relative to frame-0 X/Y, anchored to KCD2 Hips height
        p_bvh = _bvh_joint_pos(root_j.channels, row[root_j.ch_start:root_j.ch_start + len(root_j.channels)])
        p_kcd = mat3_vec(BVH_TO_KCD_C, p_bvh)
        dx = 0.0 if in_place else (p_kcd[0] - p0_kcd[0]) * pos_scale
        dy = 0.0 if in_place else (p_kcd[1] - p0_kcd[1]) * pos_scale
        dz = (p_kcd[2] - p0_kcd[2]) * pos_scale
        hips = skel["Hips"]
        pos_tracks[hips.cid].append((hips.rel_pos[0] + dx, hips.rel_pos[1] + dy, hips.rel_pos[2] + dz))

    out_frames = list(range(n_out))
    nbytes = write_body_caf(out_path, rot_tracks, pos_tracks, out_frames, fps=target_fps, loop=loop)
    return nbytes, n_out, (n_out - 1) / target_fps


# --- inspector -----------------------------------------------------------------

def inspect_caf(caf_path: Path, chr_path: Path | None) -> None:
    names = {}
    if chr_path:
        names = {b.cid: b.name for b in read_skeleton(chr_path.read_bytes())}
    data = caf_path.read_bytes()
    n_ctrl = 0
    for ctype, cver, _cid, body in kcd2_facial.chunks(data):
        if ctype == CHUNK_MOTION_PARAMS:
            flags, comp, ticks, spt, start, end = struct.unpack_from("<IIifii", body, 0)
            fps = 1.0 / (ticks * spt)
            print(f"MotionParams v{cver:04x}: flags={flags} (loop={bool(flags & 2)}) "
                  f"fps={fps:.1f} frames={start}..{end} ({(end - start) / fps:.2f}s)")
        elif ctype == CHUNK_CONTROLLER:
            n_ctrl += 1
            b_cid, n_rot, n_pos, rot_fmt, rot_tfmt, pos_fmt, pos_info, pos_tfmt, aligned = \
                struct.unpack_from("<IHH6B", body, 0)
            bname = names.get(b_cid, f"{b_cid:08x}")
            extra = ""
            if n_rot > 0 and rot_fmt == FORMAT_NO_COMPRESS_QUAT:
                q0 = struct.unpack_from("<4f", body, 16)
                extra += f" q0=({q0[0]:+.3f},{q0[1]:+.3f},{q0[2]:+.3f},{q0[3]:+.3f})"
            if n_pos > 0 and pos_fmt == FORMAT_NO_COMPRESS_VEC3:
                off = 16
                if n_rot > 0:
                    off += n_rot * 16
                    t_sz = 1 if rot_tfmt == KEYTIME_BYTE else 2
                    off += ((n_rot * t_sz) + 3) & ~3
                p0 = struct.unpack_from("<3f", body, off)
                extra += f" p0=({p0[0]:+.3f},{p0[1]:+.3f},{p0[2]:+.3f})"
            print(f"  Ctrl {bname:<16s} n_rot={n_rot:3d} (fmt={rot_fmt},tfmt={rot_tfmt}) "
                  f"n_pos={n_pos:3d} (fmt={pos_fmt},info={pos_info}){extra}")
    print(f"Total controllers: {n_ctrl}, file size: {len(data)} bytes")


# --- CLI -----------------------------------------------------------------------

def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)

    s = sub.add_parser("smoke-test", help="generate a 2s looping dance smoke-test .caf")
    s.add_argument("--chr", type=Path, required=True, help="male.chr or female.chr")
    s.add_argument("--out", type=Path, required=True, help="output .caf path")
    s.add_argument("--seconds", type=float, default=2.0)
    s.add_argument("--fps", type=float, default=30.0)
    s.add_argument("--conjugate", action="store_true", help="write conjugated quaternions (for A/B testing)")

    i = sub.add_parser("inspect", help="inspect a loose .caf")
    i.add_argument("caf", type=Path)
    i.add_argument("--chr", type=Path)

    p = sub.add_parser("pack", help="pack custom .caf clips + Animations.img into a mod .pak")
    p.add_argument("--game", type=Path, required=True, help="KCD2 install root")
    p.add_argument("--male-dir", type=Path, help="folder of male .caf clips")
    p.add_argument("--female-dir", type=Path, help="folder of female .caf clips")
    p.add_argument("--out", type=Path, required=True, help="output .pak path")

    b = sub.add_parser("bvh", help="retarget a Y-up BVH mocap clip onto KCD2 .chr and write a .caf")
    b.add_argument("--bvh", type=Path, required=True, help="source .bvh file")
    b.add_argument("--chr", type=Path, required=True, help="male.chr or female.chr")
    b.add_argument("--out", type=Path, required=True, help="output .caf path")
    b.add_argument("--fps", type=float, default=30.0)
    b.add_argument("--start", type=float, default=0.0, help="start time in seconds")
    b.add_argument("--duration", type=float, default=None, help="max duration in seconds")
    b.add_argument("--in-place", action="store_true", help="lock Hips X/Y to origin (preserve vertical bounce)")
    b.add_argument("--no-loop", action="store_true", help="clear loop flag in MotionParameters")
    b.add_argument("--ref-frame", type=int, default=-1, help="BVH T-pose reference frame index (e.g. 100 for LAFAN1)")

    args = ap.parse_args()
    if args.cmd == "smoke-test":
        nbytes = generate_smoke_test(args.chr, args.out, args.seconds, args.fps, args.conjugate)
        print(f"wrote {args.out} ({nbytes} bytes)")
    elif args.cmd == "inspect":
        inspect_caf(args.caf, args.chr)
    elif args.cmd == "pack":
        pack_clips(args.game.expanduser(), args.male_dir, args.female_dir, args.out)
    elif args.cmd == "bvh":
        nbytes, nframes, secs = retarget_bvh_to_caf(
            args.bvh, args.chr, args.out,
            target_fps=args.fps, start_sec=args.start, duration_sec=args.duration,
            in_place=args.in_place, loop=not args.no_loop, ref_frame=args.ref_frame,
        )
        print(f"wrote {args.out} ({nbytes} bytes, {nframes} frames, {secs:.2f}s @ {args.fps:.1f} fps)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
