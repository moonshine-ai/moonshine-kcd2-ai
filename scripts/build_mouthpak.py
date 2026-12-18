#!/usr/bin/env python3
"""Build `Data/moonshine_mouth.pak` (`Animations.img` + custom `.caf` clips + Mannequin ADBs).

Handles two animation extensions that must share the single `Animations/Animations.img`
override in `Data/moonshine_mouth.pak` (CryEngine loads only one `Animations.img` across paks):

1. Optional mouth-shape facial clips (`--clips mod/assets/pak/Animations/humans/facials/moonshine`,
   enabled when `MOONSHINE_MOUTH_SHAPES=1`).
2. Retargeted male partner couple-dance clips (`--couple-dance`): reads Warhorse's four female
   partner couple-dance clips (`quest_wedding_dance_couple_{in,a,b,out}_player_s`) directly from
   the target install's `Data/Animations.pak :: Animations/humans/female/female_quest.dba`,
   retargets their character-space rotations and hip height from `female.chr` onto `male.chr`
   (preserving root motion, `Align`, `LeftHand_IKTarget`, facial smiles, and male weapon-sheath
   parents), writes `Animations/humans/male/moonshine/mn_couple_{in,a,b,out}_partner_m.caf`,
   appends their 404-byte `CHUNK_CAF_HEADER`s (preserving `startLoc`/`endLoc` and cycle/root flags)
   to `Animations/Animations.img`, and binds the two unused precompiled test fragments in
   `tests_male.adb` (`Test_Party_Standing_Dancing_In` and `Test_HalberdierGuard_Transition`,
   already registered in `actor_anim_action.tbl` and `anim_fragment.tbl` with identity align
   and zero quest/AI references) to the retargeted couple-dance sequences.

Zero copyrighted game animation data is stored in git: everything is derived on the fly from
`--game` at build/deploy time, just like `scripts/build_scheduler.py`. All `.pak` entries are
written uncompressed (`ZIP_STORED`) with no ZIP extra fields.
"""

from __future__ import annotations

import argparse
import glob
import math
import re
import struct
import sys
import zipfile
import zlib
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import kcd2_facial  # noqa: E402

CHRPARAMS = (
    "Objects/characters/humans/male/skeleton/male.chrparams",
    "Objects/characters/humans/female/skeleton/female.chrparams",
)
FEMALE_CHR = "Objects/characters/humans/female/skeleton/female.chr"
MALE_CHR = "Objects/characters/humans/male/skeleton/male.chr"

IMG = "Animations/Animations.img"
IMG_PAK = "Animations.pak"
FEMALE_QUEST_DBA = "Animations/humans/female/female_quest.dba"
TESTS_MALE_ADB = "Animations/Mannequin/ADB/tests_male.adb"
MALE_CTRLDEFS = "Animations/Mannequin/ADB/kcd_male_controllerdefs.xml"

CLIP_DIR = "Animations/humans/facials/moonshine"
MALE_DANCE_DIR = "Animations/humans/male/moonshine"

CAF_VERSION = 0x746
CHUNK_MOTION_PARAMS = 0x3002
CHUNK_CONTROLLER = 0x100D
CHUNK_COMPILED_BONES = 0x2000
CHUNK_CAF_HEADER = 0x3007

FORMAT_NO_COMPRESS_QUAT = 1
FORMAT_NO_COMPRESS_VEC3 = 2
KEYTIME_UINT16 = 1
KEYTIME_BYTE = 2

HEADER_VERSION = 0x0971
HEADER_SIZE = 404
LOOSE_FLAGS = 0x2000

COUPLE_DANCE_MAP = (
    ("quest_wedding_dance_couple_in_player_s", "mn_couple_in_partner_m"),
    ("quest_wedding_dance_couple_a_player_s", "mn_couple_a_partner_m"),
    ("quest_wedding_dance_couple_b_player_s", "mn_couple_b_partner_m"),
    ("quest_wedding_dance_couple_out_player_s", "mn_couple_out_partner_m"),
)


def read_member(pak: Path, info: zipfile.ZipInfo) -> bytes:
    """Read one pak member (CryEngine paks store raw deflate or uncompressed streams)."""
    with open(pak, "rb") as f:
        f.seek(info.header_offset)
        _sig, _ver, _flag, method, _mt, _md, _crc, comp, _unc, namelen, extralen = struct.unpack(
            "<IHHHHHIIIHH", f.read(30)
        )
        f.read(namelen + extralen)
        data = f.read(comp)
    return zlib.decompress(data, -15) if method == 8 else data


def read_from_paks(paks: list[str], wanted: tuple[str, ...]) -> dict[str, bytes]:
    """Read wanted members out of the first pak that contains each."""
    want = {p.lower(): p for p in wanted}
    found: dict[str, bytes] = {}
    for pak in paks:
        try:
            z = zipfile.ZipFile(pak)
        except zipfile.BadZipFile:
            continue
        for info in z.infolist():
            key = info.filename.replace("\\", "/").lower()
            if key in want and want[key] not in found:
                found[want[key]] = read_member(Path(pak), info)
    missing = [p for p in wanted if p not in found]
    if missing:
        raise SystemExit("not in the game's paks: " + ", ".join(missing))
    return found


# ------------------------------------------------------------------ quaternion & skeleton math


def quat_mul(
    a: tuple[float, float, float, float], b: tuple[float, float, float, float]
) -> tuple[float, float, float, float]:
    ax, ay, az, aw = a
    bx, by, bz, bw = b
    x = aw * bx + ax * bw + ay * bz - az * by
    y = aw * by - ax * bz + ay * bw + az * bx
    z = aw * bz + ax * by - ay * bx + az * bw
    w = aw * bw - ax * bx - ay * by - az * bz
    n = math.sqrt(x * x + y * y + z * z + w * w)
    return (x / n, y / n, z / n, w / n) if n > 1e-12 else (0.0, 0.0, 0.0, 1.0)


def quat_conj(q: tuple[float, float, float, float]) -> tuple[float, float, float, float]:
    return (-q[0], -q[1], -q[2], q[3])


def mat34_to_quat(m: tuple[float, ...]) -> tuple[float, float, float, float]:
    m00, m01, m02 = m[0], m[1], m[2]
    m10, m11, m12 = m[4], m[5], m[6]
    m20, m21, m22 = m[8], m[9], m[10]
    tr = m00 + m11 + m22
    if tr > 0.0:
        s = math.sqrt(tr + 1.0) * 2.0
        w, x, y, z = 0.25 * s, (m21 - m12) / s, (m02 - m20) / s, (m10 - m01) / s
    elif m00 > m11 and m00 > m22:
        s = math.sqrt(1.0 + m00 - m11 - m22) * 2.0
        w, x, y, z = (m21 - m12) / s, 0.25 * s, (m01 + m10) / s, (m02 + m20) / s
    elif m11 > m22:
        s = math.sqrt(1.0 + m11 - m00 - m22) * 2.0
        w, x, y, z = (m02 - m20) / s, (m01 + m10) / s, 0.25 * s, (m12 + m21) / s
    else:
        s = math.sqrt(1.0 + m22 - m00 - m11) * 2.0
        w, x, y, z = (m10 - m01) / s, (m02 + m20) / s, (m12 + m21) / s, 0.25 * s
    n = math.sqrt(x * x + y * y + z * z + w * w)
    return (x / n, y / n, z / n, w / n)


def read_skeleton_map(chr_bytes: bytes) -> tuple[dict[int, dict], dict[str, dict]]:
    """Return (by_cid, by_name) bone dicts from a .chr CompiledBones chunk."""
    for ctype, _cver, _cid, body in kcd2_facial.chunks(chr_bytes):
        if ctype != CHUNK_COMPILED_BONES:
            continue
        n = (len(body) - 32) // 584
        raw = []
        for i in range(n):
            b = body[32 + i * 584 : 32 + (i + 1) * 584]
            bid = struct.unpack_from("<I", b, 0)[0]
            b2w = struct.unpack_from("<12f", b, 264)
            nm = b[312:568].split(b"\0", 1)[0].decode("ascii", "replace")
            po = struct.unpack_from("<i", b, 572)[0]
            raw.append((bid, nm, i + po if po else -1, b2w))
        by_cid: dict[int, dict] = {}
        by_name: dict[str, dict] = {}
        for i, (bid, nm, pidx, b2w) in enumerate(raw):
            pnm = raw[pidx][1] if pidx >= 0 else None
            rec = {
                "idx": i,
                "cid": bid,
                "name": nm,
                "parent_name": pnm,
                "wq": mat34_to_quat(b2w),
                "wp": (b2w[3], b2w[7], b2w[11]),
            }
            by_cid[bid] = rec
            by_name[nm] = rec
        return by_cid, by_name
    raise SystemExit("no CompiledBones chunk in .chr")


def _decode_rot_track(
    fmt: str, size: int, data: bytes, at: int
) -> list[tuple[float, float, float, float]]:
    out: list[tuple[float, float, float, float]] = []
    if fmt == "NoCompressQuat":
        for k in range(size):
            out.append(struct.unpack_from("<4f", data, at + 16 * k))
        return out
    if fmt == "SmallTree48BitQuat":
        inv = 1.0 / 23170.0
        off_c = 0.707106781186
        for k in range(size):
            u48 = int.from_bytes(data[at + 6 * k : at + 6 * (k + 1)], "little")
            drop = (u48 >> 46) & 3
            v0 = ((u48 >> 0) & 0x7FFF) * inv - off_c
            v1 = ((u48 >> 15) & 0x7FFF) * inv - off_c
            v2 = ((u48 >> 30) & 0x7FFF) * inv - off_c
            w = math.sqrt(max(0.0, 1.0 - (v0 * v0 + v1 * v1 + v2 * v2)))
            vals = (v0, v1, v2)
            q = [0.0, 0.0, 0.0, 0.0]
            vi = 0
            for j in range(4):
                if j == drop:
                    q[j] = w
                else:
                    q[j] = vals[vi]
                    vi += 1
            out.append((q[0], q[1], q[2], q[3]))
        return out
    if fmt == "SmallTree64BitExtQuat":
        inv21 = 1.0 / 1482909.0
        inv20 = 1.0 / 741454.0
        off_c = 0.707106781186
        for k in range(size):
            u64 = struct.unpack_from("<Q", data, at + 8 * k)[0]
            drop = (u64 >> 62) & 3
            v0 = ((u64 >> 0) & 0x1FFFFF) * inv21 - off_c
            v1 = ((u64 >> 21) & 0x1FFFFF) * inv21 - off_c
            v2 = ((u64 >> 42) & 0xFFFFF) * inv20 - off_c
            w = math.sqrt(max(0.0, 1.0 - (v0 * v0 + v1 * v1 + v2 * v2)))
            vals = (v0, v1, v2)
            q = [0.0, 0.0, 0.0, 0.0]
            vi = 0
            for j in range(4):
                if j == drop:
                    q[j] = w
                else:
                    q[j] = vals[vi]
                    vi += 1
            out.append((q[0], q[1], q[2], q[3]))
        return out
    raise SystemExit("unsupported DBA rotation format: " + fmt)


def _padded(b: bytes) -> bytes:
    return b + b"\0" * (-len(b) % 4)


def _pack_keytimes(frames: list[int]) -> tuple[int, bytes]:
    tfmt = KEYTIME_BYTE if frames[-1] < 256 else KEYTIME_UINT16
    code = "B" if tfmt == KEYTIME_BYTE else "H"
    return tfmt, struct.pack("<%d%s" % (len(frames), code), *frames)


def _keep_position_track(bone_name: str) -> bool:
    """Keep root, Align, IK, blend, and facial-pose translations; let male limb bones keep male lengths."""
    if bone_name in ("Human_Male", "Hips", "Align", "Align_Secondary"):
        return True
    if "IK" in bone_name or bone_name.startswith("FA_POSE_") or bone_name.startswith("blend_"):
        return True
    return False


def retarget_couple_dance_clips(
    dba_bytes: bytes, f_chr: bytes, m_chr: bytes
) -> dict[str, tuple[bytes, str]]:
    """Return {pak_caf_path: (caf_bytes, src_stem)} for the 4 retargeted male partner clips."""
    f_by_cid, f_by_name = read_skeleton_map(f_chr)
    _m_by_cid, m_by_name = read_skeleton_map(m_chr)

    # Per-bone character-space bind-pose correction C[m_name] = conj(B_F[f_name]) * B_M[m_name]
    c_rot: dict[str, tuple[float, float, float, float]] = {}
    for m_name, m_rec in m_by_name.items():
        f_name = "Human_Female" if m_name == "Human_Male" else m_name
        if f_name in f_by_name:
            c_rot[m_name] = quat_mul(quat_conj(f_by_name[f_name]["wq"]), m_rec["wq"])
        else:
            c_rot[m_name] = (0.0, 0.0, 0.0, 1.0)

    hips_z_scale = m_by_name["Hips"]["wp"][2] / f_by_name["Hips"]["wp"][2]
    want_map = dict(COUPLE_DANCE_MAP)
    results: dict[str, tuple[bytes, str]] = {}

    for ctype, cver, _cid, c in kcd2_facial.chunks(dba_bytes):
        if ctype != CHUNK_CONTROLLER or cver != 0x0905:
            continue
        p = 0

        def rd(fmt: str):
            nonlocal p
            v = struct.unpack_from(fmt, c, p)
            p += struct.calcsize(fmt)
            return v

        n_pos, n_rot, n_time, n_anims = rd("<4I")
        time_sizes = rd("<%dH" % n_time)
        time_fmts = kcd2_facial._formats_from_counts(rd("<7I"), kcd2_facial.KEYTIME_FORMATS)
        pos_sizes = rd("<%dH" % n_pos)
        pos_fmts = kcd2_facial._formats_from_counts(rd("<9I"), kcd2_facial.VALUE_FORMATS)
        rot_sizes = rd("<%dH" % n_rot)
        rot_fmts = kcd2_facial._formats_from_counts(rd("<9I"), kcd2_facial.VALUE_FORMATS)
        time_offs = rd("<%di" % n_time)
        pos_offs = rd("<%di" % n_pos)
        rot_offs = rd("<%di" % (n_rot + 1))
        in_place = n_time > 0 and time_offs[0] < 0
        if in_place:
            padding = rd("<I")[0]
            p += padding
        p = (p + 3) & ~3
        base = len(c) if in_place else p
        if not in_place:
            p += rot_offs[n_rot]

        entries_start = p
        entries = []
        for _ in range(n_anims):
            plen = rd("<H")[0]
            path = c[p : p + plen].rstrip(b"\0").decode("ascii", "replace")
            p += plen
            mp_bytes = c[p : p + 132]
            p += 132
            n_foot = rd("<H")[0]
            p += n_foot
            n_ctrl = rd("<H")[0]
            if in_place:
                ctrl_at = entries_start + rd("<i")[0]
            else:
                ctrl_at = p
                p += 20 * n_ctrl
            entries.append((path, mp_bytes, n_ctrl, ctrl_at))

        time_cache: dict[int, list[int]] = {}
        pos_cache: dict[int, list[tuple[float, float, float]]] = {}
        rot_cache: dict[int, list[tuple[float, float, float, float]]] = {}

        def get_times(idx: int) -> list[int]:
            if idx not in time_cache:
                time_cache[idx] = kcd2_facial._keytimes(
                    time_fmts[idx], time_sizes[idx], c, base + time_offs[idx]
                )
            return time_cache[idx]

        def get_pos(idx: int) -> list[tuple[float, float, float]]:
            if idx not in pos_cache:
                pos_cache[idx] = kcd2_facial._positions(
                    pos_fmts[idx], pos_sizes[idx], c, base + pos_offs[idx]
                )
            return pos_cache[idx]

        def get_rot(idx: int) -> list[tuple[float, float, float, float]]:
            if idx not in rot_cache:
                rot_cache[idx] = _decode_rot_track(
                    rot_fmts[idx], rot_sizes[idx], c, base + rot_offs[idx]
                )
            return rot_cache[idx]

        for path, mp_bytes, n_ctrl, ctrl_at in entries:
            stem = path.rsplit("/", 1)[-1][:-4]
            if stem not in want_map:
                continue
            dst_stem = want_map[stem]
            bodies: list[tuple[int, int, bytes]] = [(CHUNK_MOTION_PARAMS, 0x0925, mp_bytes)]
            ctrl_chunks: list[tuple[int, bytes]] = []

            for k in range(n_ctrl):
                bcid, pt, pv, rt, rv = struct.unpack_from("<5I", c, ctrl_at + 20 * k)
                f_rec = f_by_cid.get(bcid)
                if f_rec is None:
                    continue
                f_name = f_rec["name"]
                m_name = "Human_Male" if f_name == "Human_Female" else f_name
                m_rec = m_by_name.get(m_name)
                if m_rec is None:
                    continue
                f_par = f_rec["parent_name"]
                f_par_mapped = "Human_Male" if f_par == "Human_Female" else f_par
                m_par = m_rec["parent_name"]
                # Skip weapon-slot attachments whose parent bone differs between skeletons
                if f_par_mapped != m_par:
                    continue

                m_cid = m_rec["cid"]
                has_rot = rv != 0xFFFFFFFF
                has_pos = pv != 0xFFFFFFFF and _keep_position_track(m_name)
                if not has_rot and not has_pos:
                    continue

                r_frames = get_times(rt) if has_rot else []
                p_frames = get_times(pt) if has_pos else []

                rots: list[tuple[float, float, float, float]] | None = None
                if has_rot:
                    src_rots = get_rot(rv)
                    if m_par is None or m_name in ("Human_Male", "Align", "Align_Secondary") or "IK" in m_name or m_name.startswith("FA_POSE_"):
                        rots = list(src_rots)
                    else:
                        cp_inv = quat_conj(c_rot[m_par])
                        cb = c_rot[m_name]
                        rots = [quat_mul(quat_mul(cp_inv, q), cb) for q in src_rots]

                poss: list[tuple[float, float, float]] | None = None
                if has_pos:
                    src_pos = get_pos(pv)
                    if m_name == "Hips":
                        poss = [(px, py, pz * hips_z_scale) for (px, py, pz) in src_pos]
                    else:
                        poss = list(src_pos)

                n_r = len(rots) if rots is not None else 0
                n_p = len(poss) if poss is not None else 0
                r_fmt = FORMAT_NO_COMPRESS_QUAT if rots is not None else 0
                p_fmt = FORMAT_NO_COMPRESS_VEC3 if poss is not None else 0

                r_tfmt, r_tbytes = _pack_keytimes(r_frames) if rots is not None else (0, b"")
                p_tfmt, p_tbytes = _pack_keytimes(p_frames) if poss is not None else (0, b"")

                share_times = rots is not None and poss is not None and r_frames == p_frames
                if share_times:
                    pos_info = 0
                    p_tfmt_hdr = 0
                elif poss is not None:
                    pos_info = 1
                    p_tfmt_hdr = p_tfmt
                else:
                    pos_info = 0
                    p_tfmt_hdr = 0

                head = (
                    struct.pack(
                        "<IHH6B",
                        m_cid,
                        n_r,
                        n_p,
                        r_fmt,
                        r_tfmt,
                        p_fmt,
                        pos_info,
                        p_tfmt_hdr,
                        1,  # TracksAligned = 1
                    )
                    + b"\0\0"
                )
                payload = bytearray(head)
                if rots is not None:
                    prev = None
                    for q in rots:
                        if prev is not None and (
                            prev[0] * q[0] + prev[1] * q[1] + prev[2] * q[2] + prev[3] * q[3]
                        ) < 0.0:
                            q = (-q[0], -q[1], -q[2], -q[3])
                        prev = q
                        payload += struct.pack("<4f", *q)
                    payload += _padded(r_tbytes) if poss is not None else r_tbytes
                if poss is not None:
                    for pt_xyz in poss:
                        payload += struct.pack("<3f", *pt_xyz)
                    if pos_info == 1:
                        payload += _padded(p_tbytes)
                ctrl_chunks.append((m_cid, bytes(payload)))

            # CryEngine requires controller chunks sorted ascending by controller ID for binary search!
            ctrl_chunks.sort(key=lambda item: item[0])
            for _mcid, payload in ctrl_chunks:
                bodies.append((CHUNK_CONTROLLER, 0x0829, payload))

            table_at = 16
            data_at = table_at + 16 * len(bodies)
            tbl_buf = bytearray()
            dat_buf = bytearray()
            for idx_b, (bt, bv, bbody) in enumerate(bodies):
                tbl_buf += struct.pack("<HHIII", bt, bv, idx_b + 1, len(bbody), data_at + len(dat_buf))
                dat_buf += _padded(bbody)
            caf_bytes = (
                struct.pack("<4sIII", b"CrCh", CAF_VERSION, len(bodies), table_at)
                + bytes(tbl_buf)
                + bytes(dat_buf)
            )
            results["%s/%s.caf" % (MALE_DANCE_DIR, dst_stem)] = (caf_bytes, stem)

    if len(results) != len(COUPLE_DANCE_MAP):
        raise SystemExit(
            "expected %d couple dance clips in %s, found %d"
            % (len(COUPLE_DANCE_MAP), FEMALE_QUEST_DBA, len(results))
        )
    return results


# ------------------------------------------------------------------ Mannequin XML patching


def patch_male_controllerdefs(xml_bytes: bytes) -> bytes:
    """Grant FacialExpression+Looking scope ownership to the two repurposed tests_male.adb fragments."""
    text = xml_bytes.decode("utf-8")
    for frag in ("Test_Party_Standing_Dancing_In", "Test_HalberdierGuard_Transition"):
        old = f'<{frag} scopes="FullBody" />'
        new = f'<{frag} scopes="FullBody+FacialExpression+Looking" />'
        if new not in text:
            if old not in text:
                raise SystemExit(old + " not found in " + MALE_CTRLDEFS)
            text = text.replace(old, new, 1)
    return text.encode("utf-8")


def patch_tests_male_adb(adb_bytes: bytes) -> bytes:
    """Bind `Test_Party_Standing_Dancing_In` (variant 1) and `Test_HalberdierGuard_Transition` (variant 2)
    in `tests_male.adb` while keeping their exact precompiled GUIDs from `actor_anim_action.tbl`."""
    text = adb_bytes.decode("utf-8")
    nl = "\r\n" if "\r\n" in text[:400] else "\n"

    def dance_tag_block(tag_name: str, guid_body: str, guid_look: str, loop_clip: str) -> str:
        return (
            f"<{tag_name}>{nl}"
            f'\t\t\t<Fragment BlendOutDuration="0.2" GUID="{guid_look}" Tags="Scope_Looking">{nl}'
            f"\t\t\t\t<ProcLayer>{nl}"
            f'\t\t\t\t\t<Blend ExitTime="0" StartTime="0" Duration="0.2" />{nl}'
            f'\t\t\t\t\t<Procedural type="" />{nl}'
            f"\t\t\t\t</ProcLayer>{nl}"
            f"\t\t\t</Fragment>{nl}"
            f'\t\t\t<Fragment BlendOutDuration="0.2" GUID="{guid_body}" Tags="">{nl}'
            f"\t\t\t\t<AnimLayer>{nl}"
            f'\t\t\t\t\t<Blend ExitTime="0" StartTime="0" Duration="0" />{nl}'
            f'\t\t\t\t\t<Animation name="mn_couple_in_partner_m" />{nl}'
            f'\t\t\t\t\t<Blend ExitTime="-1" StartTime="0" Duration="0.2" />{nl}'
            f'\t\t\t\t\t<Animation name="{loop_clip}" />{nl}'
            f'\t\t\t\t\t<Blend ExitTime="-1" StartTime="0" Duration="0.2" />{nl}'
            f'\t\t\t\t\t<Animation name="mn_couple_out_partner_m" />{nl}'
            f"\t\t\t\t</AnimLayer>{nl}"
            f"\t\t\t\t<ProcLayer>{nl}"
            f'\t\t\t\t\t<Blend ExitTime="0" StartTime="0" Duration="0.3" />{nl}'
            f'\t\t\t\t\t<Procedural type="ColliderMode">{nl}'
            f"\t\t\t\t\t\t<ProceduralParams>{nl}"
            f'\t\t\t\t\t\t\t<ColliderMode value="Interactive" />{nl}'
            f"\t\t\t\t\t\t</ProceduralParams>{nl}"
            f"\t\t\t\t\t</Procedural>{nl}"
            f"\t\t\t\t</ProcLayer>{nl}"
            f"\t\t\t\t<ProcLayer>{nl}"
            f'\t\t\t\t\t<Blend ExitTime="0" StartTime="0" Duration="0.3" />{nl}'
            f'\t\t\t\t\t<Procedural type="MovementControlMethod">{nl}'
            f"\t\t\t\t\t\t<ProceduralParams>{nl}"
            f'\t\t\t\t\t\t\t<Horizontal value="2" />{nl}'
            f'\t\t\t\t\t\t\t<Vertical value="2" />{nl}'
            f'\t\t\t\t\t\t\t<XyMove value="0" />{nl}'
            f'\t\t\t\t\t\t\t<ZMove value="0" />{nl}'
            f'\t\t\t\t\t\t\t<Rotate value="0" />{nl}'
            f'\t\t\t\t\t\t\t<Velocity value="0" />{nl}'
            f'\t\t\t\t\t\t\t<Inertia value="0" />{nl}'
            f"\t\t\t\t\t\t</ProceduralParams>{nl}"
            f"\t\t\t\t\t</Procedural>{nl}"
            f"\t\t\t\t</ProcLayer>{nl}"
            f"\t\t\t\t<ProcLayer>{nl}"
            f'\t\t\t\t\t<Blend ExitTime="0" StartTime="0" Duration="0" />{nl}'
            f'\t\t\t\t\t<Procedural type="PositionAdjustAlignBone">{nl}'
            f"\t\t\t\t\t\t<ProceduralParams>{nl}"
            f'\t\t\t\t\t\t\t<UseZAxis value="true" />{nl}'
            f'\t\t\t\t\t\t\t<RotateInAll value="false" />{nl}'
            f'\t\t\t\t\t\t\t<AlignWOBone value="false" />{nl}'
            f'\t\t\t\t\t\t\t<ForceAfterBlendIn value="true" />{nl}'
            f"\t\t\t\t\t\t</ProceduralParams>{nl}"
            f"\t\t\t\t\t</Procedural>{nl}"
            f"\t\t\t\t</ProcLayer>{nl}"
            f"\t\t\t\t<ProcLayer>{nl}"
            f'\t\t\t\t\t<Blend ExitTime="0" StartTime="0" Duration="0.3" />{nl}'
            f'\t\t\t\t\t<Procedural type="GroundAlignment">{nl}'
            f"\t\t\t\t\t\t<ProceduralParams>{nl}"
            f'\t\t\t\t\t\t\t<Enable value="0" />{nl}'
            f'\t\t\t\t\t\t\t<KeepZeroRootOffset value="false" />{nl}'
            f"\t\t\t\t\t\t</ProceduralParams>{nl}"
            f"\t\t\t\t\t</Procedural>{nl}"
            f"\t\t\t\t</ProcLayer>{nl}"
            f"\t\t\t</Fragment>{nl}"
            f"\t\t</{tag_name}>"
        )

    replacements = (
        (
            "Test_Party_Standing_Dancing_In",
            "66ac6333-e60c-4ad9-9030-1107707d5610",
            "c22662dd-5576-4dd4-8bb2-4783ca944ea1",
            "mn_couple_a_partner_m",
        ),
        (
            "Test_HalberdierGuard_Transition",
            "15ec5454-31da-4c80-bd0f-7d62015c7657",
            "c20228f2-55de-4d92-b2a0-6388a27d5d65",
            "mn_couple_b_partner_m",
        ),
    )
    for tag_name, guid_body, guid_look, loop_clip in replacements:
        pat = re.compile(rf"<{tag_name}>.*?</{tag_name}>", re.DOTALL)
        if not pat.search(text):
            raise SystemExit(f"<{tag_name}> not found in {TESTS_MALE_ADB}")
        text = pat.sub(dance_tag_block(tag_name, guid_body, guid_look, loop_clip), text, count=1)
    return text.encode("utf-8")


# ------------------------------------------------------------------ the animation image


def clip_facts(caf: bytes) -> tuple[float, int]:
    """(seconds, controller count) of a clip."""
    seconds = 0.0
    controllers = 0
    for ctype, _cver, _cid, body in kcd2_facial.chunks(caf):
        if ctype == CHUNK_MOTION_PARAMS:
            _flags, _comp, ticks, secs_per_tick, start, end = struct.unpack_from("<IIifii", body, 0)
            seconds = (end - start) * ticks * secs_per_tick
        elif ctype == CHUNK_CONTROLLER:
            controllers += 1
    return seconds, controllers


def clip_header(
    path: str, seconds: float, controllers: int, template_hdr: bytes | None = None
) -> bytes:
    """Build a 404-byte CHUNK_CAF_HEADER for a loose .caf, optionally inheriting flags/startLoc/endLoc."""
    p = path.lower().replace("\\", "/").encode("ascii")
    if len(p) > 255:
        raise SystemExit("clip path too long for a header: " + path)
    if template_hdr is not None and len(template_hdr) == HEADER_SIZE:
        orig_flags = struct.unpack_from("<I", template_hdr, 0)[0]
        flags = (orig_flags & ~0x1) | LOOSE_FLAGS
        plants = template_hdr[268:300]
        locs_and_tail = template_hdr[316:404]
        b = struct.pack("<I", flags) + p + b"\0" * (256 - len(p))
        b += struct.pack("<II", 0, 0)
        b += plants
        b += struct.pack("<fffI", 0.0, seconds, seconds, controllers)
        b += locs_and_tail
        assert len(b) == HEADER_SIZE
        return b

    b = struct.pack("<I", LOOSE_FLAGS) + p + b"\0" * (256 - len(p))
    b += struct.pack("<II", 0, 0)
    b += struct.pack("<8f", *([-10000.0] * 8))
    b += struct.pack("<fffI", 0.0, seconds, seconds, controllers)
    b += struct.pack("<7f", 0, 0, 0, 1, 0, 0, 0) * 2
    b += b"\0" * 32
    assert len(b) == HEADER_SIZE
    return b


def with_headers(
    img: bytes,
    clips: dict[str, bytes],
    template_stems: dict[str, str] | None = None,
) -> bytes:
    """Append CHUNK_CAF_HEADER entries for `clips` onto `Animations.img`."""
    sig, version, count, table = struct.unpack_from("<4sIII", img, 0)
    if sig != b"CrCh":
        raise SystemExit("not a chunk file: %s" % IMG)
    rows = [struct.unpack_from("<HHIII", img, table + 16 * k) for k in range(count)]
    bodies = [img[off : off + size] for (_t, _v, _i, size, off) in rows]
    kinds = [(t, v) for (t, v, _i, _s, _o) in rows]

    by_stem: dict[str, bytes] = {}
    if template_stems:
        wanted_src = set(template_stems.values())
        for (t, _v), body in zip(kinds, bodies):
            if t == CHUNK_CAF_HEADER and len(body) == HEADER_SIZE:
                raw_p = body[4:260].split(b"\0", 1)[0].decode("ascii", "replace")
                st = raw_p.rsplit("/", 1)[-1][:-4]
                if st in wanted_src:
                    by_stem[st] = body

    next_id = max(i for (_t, _v, i, _s, _o) in rows) + 1
    for path in sorted(clips):
        seconds, controllers = clip_facts(clips[path])
        tmpl = by_stem.get(template_stems[path]) if (template_stems and path in template_stems) else None
        kinds.append((CHUNK_CAF_HEADER, HEADER_VERSION))
        bodies.append(clip_header(path, seconds, controllers, tmpl))
    out_table = bytearray()
    data_at = 16 + 16 * len(bodies)
    offset = data_at
    for k, ((t, v), body) in enumerate(zip(kinds, bodies)):
        cid = rows[k][2] if k < count else next_id + (k - count)
        out_table += struct.pack("<HHIII", t, v, cid, len(body), offset)
        offset += len(body)
    return struct.pack("<4sIII", b"CrCh", version, len(bodies), 16) + bytes(out_table) + b"".join(bodies)


# ------------------------------------------------------------------ the chrparams


def with_clips(chrparams: bytes, stems: list[str]) -> bytes:
    """Insert explicit <Animation> entries at the head of <AnimationList>."""
    text = chrparams.decode("utf-8")
    m = re.search(r"<AnimationList>[^\n]*\n", text)
    if m is None:
        raise SystemExit("no <AnimationList> in the chrparams")
    indent = "\t\t"
    lines = "".join(
        '%s<Animation name="%s" path="%s\\%s.caf"/>\n'
        % (indent, stem, CLIP_DIR.replace("/", "\\"), stem)
        for stem in stems
    )
    head = (
        "%s<!-- The Moonshine mod's mouth shapes (scripts/build_mouthpak.py); the rest is the game's own. -->\n"
        % indent
    )
    return (text[: m.end()] + head + lines + text[m.end() :]).encode("utf-8")


# ------------------------------------------------------------------ the pak


def write_pak(path: Path, members: dict[str, bytes]) -> None:
    """Write uncompressed (`ZIP_STORED`) pak entries at the DOS epoch with no extra fields."""
    path.parent.mkdir(parents=True, exist_ok=True)
    with zipfile.ZipFile(path, "w") as z:
        for name in sorted(members):
            info = zipfile.ZipInfo(name, (1980, 1, 1, 0, 0, 0))
            info.compress_type = zipfile.ZIP_STORED
            info.create_system = 0
            info.extra = b""
            z.writestr(info, members[name], compress_type=zipfile.ZIP_STORED)


def build(
    game: Path,
    mouth_clips: dict[str, bytes],
    out: Path,
    chrparams: bool,
    couple_dance: bool,
) -> None:
    members: dict[str, bytes] = {}
    all_img_clips: dict[str, bytes] = dict(mouth_clips)
    template_stems: dict[str, str] = {}

    wanted_anim = [IMG]
    if couple_dance:
        wanted_anim.extend([FEMALE_QUEST_DBA, TESTS_MALE_ADB, MALE_CTRLDEFS])
    anim_files = read_from_paks([str(game / "Data" / IMG_PAK)], tuple(wanted_anim))

    if couple_dance:
        char_paks = sorted(glob.glob(str(game / "Data" / "IPL_Characters*.pak")))
        chrs = read_from_paks(char_paks, (FEMALE_CHR, MALE_CHR))
        retargeted = retarget_couple_dance_clips(
            anim_files[FEMALE_QUEST_DBA], chrs[FEMALE_CHR], chrs[MALE_CHR]
        )
        for caf_path, (caf_bytes, src_stem) in retargeted.items():
            members[caf_path] = caf_bytes
            all_img_clips[caf_path] = caf_bytes
            template_stems[caf_path] = src_stem
        members[MALE_CTRLDEFS] = patch_male_controllerdefs(anim_files[MALE_CTRLDEFS])
        members[TESTS_MALE_ADB] = patch_tests_male_adb(anim_files[TESTS_MALE_ADB])

    members[IMG] = with_headers(anim_files[IMG], all_img_clips, template_stems)

    if chrparams and mouth_clips:
        base = read_from_paks(
            sorted(glob.glob(str(game / "Data" / "IPL_Characters*.pak"))), CHRPARAMS
        )
        stems = sorted(Path(p).stem for p in mouth_clips)
        members.update({p: with_clips(b, stems) for p, b in base.items()})

    write_pak(out, members)
    desc = []
    if mouth_clips:
        desc.append("%d mouth clips" % len(mouth_clips))
    if couple_dance:
        desc.append("4 retargeted male couple-dance clips + tests_male.adb bindings")
    print("  %s: %s in %s" % (out, ", ".join(desc), IMG), file=sys.stderr)


def read_clips(folder: Path | None) -> dict[str, bytes]:
    if folder is None or not folder.is_dir():
        return {}
    return {
        "%s/%s" % (CLIP_DIR, Path(p).name): Path(p).read_bytes()
        for p in glob.glob(str(folder / "*.caf"))
    }


def main() -> None:
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument(
        "--clips",
        type=Path,
        default=None,
        help="optional folder of mouth-shape clips (mn_vis_*.caf)",
    )
    ap.add_argument(
        "--couple-dance",
        action="store_true",
        help="retarget Warhorse couple-dance partner clips onto male.chr and patch male_party.adb",
    )
    ap.add_argument("--game", help="the game root, to read Animations.pak and IPL_Characters*.pak")
    ap.add_argument("--out", type=Path, help="the pak to write (Data/moonshine_mouth.pak)")
    ap.add_argument(
        "--chrparams",
        action="store_true",
        help="also name mouth-shape clips in the skeletons' chrparams",
    )
    args = ap.parse_args()

    mouth_clips = read_clips(args.clips)
    if not mouth_clips and not args.couple_dance:
        print("  no mouth-shape or couple-dance clips requested; no animation override", file=sys.stderr)
        return
    if not args.out:
        raise SystemExit("--out is needed to build")
    if not args.game:
        raise SystemExit("--game is needed for the base files")
    build(Path(args.game).expanduser(), mouth_clips, args.out, args.chrparams, args.couple_dance)


if __name__ == "__main__":
    main()
