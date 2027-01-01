#!/usr/bin/env python3
"""Package the Tier 1 (files-only) KCD2 mod for NexusMods and Steam Workshop.

Given a built mod folder (from scripts/build_mod.sh or release/stage/Moonshine/mod/moonshine_names),
this script verifies KCD2 mod invariants and produces two distribution-ready artifacts under --out-dir:

  1. <out-dir>/workshop/<modid>/         Unpacked folder for Steam Workshop upload
  2. <out-dir>/<modid>-<version>.zip     Deflate-compressed archive with <modid>/ at the root
                                         for NexusMods (Vortex + manual extraction into Mods/)

Called automatically by installer/Stage.ps1 during scripts/release.sh so a single release build
produces both the Tier 2 companion installer and the Tier 1 files-only mod packages. Can also be
run standalone on macOS/Linux/Windows.
"""

import argparse
import datetime
import os
import re
import shutil
import sys
import zipfile
from pathlib import Path

SKIP_NAMES = {"inputs.sha256", ".DS_Store", "Thumbs.db", "desktop.ini"}

VOICE_PACK_LANGS: dict[str, tuple[str, str]] = {
    "German": ("de", "German"),
    "Czech": ("cs", "Czech"),
    "French": ("fr", "French"),
    "Spanish": ("es", "Spanish"),
    "Japanese": ("ja", "Japanese"),
}


def should_skip(name: str) -> bool:
    return name in SKIP_NAMES or name.startswith("._")


def is_non_english_voice_pak(rel_path: Path) -> bool:
    """True for optional non-English Localization/<Lang>.pak voice packs (excluded from main mod)."""
    name = rel_path.name.lower()
    return (
        rel_path.parent.name.lower() == "localization"
        and name.endswith(".pak")
        and not name.endswith("_xml.pak")
        and name != "english.pak"
        and not name.startswith("english-part")
    )


def copy_clean_mod(src: Path, dst: Path, *, exclude_non_english_voices: bool = True) -> list[Path]:
    if dst.exists():
        shutil.rmtree(dst)
    dst.mkdir(parents=True, exist_ok=True)
    copied: list[Path] = []
    for root, dirs, files in os.walk(src):
        dirs[:] = sorted(d for d in dirs if not should_skip(d))
        rel_root = Path(root).relative_to(src)
        out_root = dst / rel_root
        out_root.mkdir(parents=True, exist_ok=True)
        for fname in sorted(files):
            if should_skip(fname):
                continue
            rel_file = rel_root / fname
            if exclude_non_english_voices and is_non_english_voice_pak(rel_file):
                continue
            src_file = Path(root) / fname
            dst_file = out_root / fname
            shutil.copy2(src_file, dst_file)
            copied.append(dst_file)
    return copied


def stamp_manifest(manifest_path: Path, version: str) -> str:
    text = manifest_path.read_text(encoding="utf-8")
    if version:
        updated = re.sub(r"<version>[^<]*</version>", f"<version>{version}</version>", text)
        if updated != text:
            manifest_path.write_text(updated, encoding="utf-8", newline="")
            text = updated
    return text


def verify_mod(mod_dir: Path, modid: str, require_voice: bool = False) -> None:
    manifest_path = mod_dir / "mod.manifest"
    if not manifest_path.is_file():
        raise SystemExit(f"ERROR: missing {manifest_path}")
    manifest = manifest_path.read_text(encoding="utf-8")
    if f"<modid>{modid}</modid>" not in manifest:
        raise SystemExit(f"ERROR: mod.manifest does not declare <modid>{modid}</modid>")
    if "<kcd_version>1.5.*</kcd_version>" not in manifest:
        raise SystemExit("ERROR: mod.manifest must declare <kcd_version>1.5.*</kcd_version>")

    paks = sorted(mod_dir.rglob("*.pak"))
    if not paks:
        raise SystemExit(f"ERROR: no .pak files found in {mod_dir}")

    main_pak = mod_dir / "Data" / f"{modid}.pak"
    if not main_pak.is_file():
        raise SystemExit(f"ERROR: missing main data pak {main_pak}")

    for pak in paks:
        with zipfile.ZipFile(pak, "r") as z:
            bad = [
                i.filename
                for i in z.infolist()
                if i.compress_type != zipfile.ZIP_STORED or i.extra
            ]
            if bad:
                raise SystemExit(
                    f"ERROR: {pak.name} violates CryEngine .pak invariant "
                    f"(must be ZIP_STORED with no extra fields): {bad[:3]}"
                )

    loc_dir = mod_dir / "Localization"
    voice_paks = [
        p for p in sorted(loc_dir.glob("English*.pak"))
        if p.is_file() and p.name != "English_xml.pak"
    ] if loc_dir.is_dir() else []
    has_voice_pak = bool(voice_paks)
    if require_voice and not has_voice_pak:
        raise SystemExit(
            "ERROR: Localization/English.pak (or English-part*.pak) is missing (--require-voice). "
            "Build the mod with --audio-dir build/tier1_baked_audio (or scripts/bake_voice_pak.py) first."
        )
    with zipfile.ZipFile(main_pak, "r") as z:
        names = set(z.namelist())
        has_manifest = "Scripts/mods/moonshine_baked_voice.lua" in names
        if (has_voice_pak or require_voice) and not has_manifest:
            raise SystemExit(
                "ERROR: Baked voice pak(s) present (" + ", ".join(p.name for p in voice_paks) +
                "), but Scripts/mods/moonshine_baked_voice.lua is missing from Data/moonshine_names.pak. "
                "Re-run scripts/bake_voice_pak.py before packaging."
            )
        if has_voice_pak and has_manifest:
            import re as _re
            lua_manifest = z.read("Scripts/mods/moonshine_baked_voice.lua").decode("utf-8")
            manifest_keys = set(_re.findall(r'^t\["([^"]+)"\]=', lua_manifest, flags=_re.M))
            pak_keys: set[str] = set()
            pak_stems: set[str] = set()
            missing_keys = []
            for vp in voice_paks:
                with zipfile.ZipFile(vp, "r") as vz:
                    for vname in vz.namelist():
                        if not vname.lower().endswith(".ogg"):
                            continue
                        stem = Path(vname).stem
                        pak_stems.add(stem)
                        key = stem.split("_", 1)[1] if "_" in stem else stem
                        pak_keys.add(key)
                        if key not in manifest_keys:
                            missing_keys.append(key)
            if missing_keys:
                raise SystemExit(
                    f"ERROR: {len(missing_keys)} .ogg file(s) in Localization/English*.pak are missing "
                    f"from Scripts/mods/moonshine_baked_voice.lua (e.g. {missing_keys[:5]}). "
                    "Run scripts/bake_voice_pak.py --manifest-only before packaging."
                )
            missing_in_pak = sorted(manifest_keys - pak_keys)
            if missing_in_pak:
                raise SystemExit(
                    f"ERROR: {len(missing_in_pak)} key(s) in Scripts/mods/moonshine_baked_voice.lua are missing "
                    f"from Localization/English*.pak (e.g. {missing_in_pak[:5]}). "
                    "Repack Localization/English*.pak with scripts/bake_voice_pak.py before packaging."
                )
            repo_root = Path(__file__).resolve().parent.parent
            db_path = Path(os.environ.get("MOONSHINE_DB", str(repo_root / "data" / "kcd2" / "npcs.sqlite")))
            if db_path.is_file() and (repo_root / "scripts" / "bake_voice_pak.py").is_file():
                sys.path.insert(0, str(repo_root / "scripts"))
                import bake_voice_pak as _bvp
                voice_abbrs = _bvp.load_voice_abbrs(repo_root)
                soul_meta = _bvp.load_soul_meta(db_path, voice_abbrs)
                quest_givers = _bvp.load_quest_givers(db_path)
                lines, _vdirs = _bvp.extract_lines(main_pak, soul_meta, quest_givers)
                unvoiced = [
                    f"{abbr}_{sn}"
                    for sn, abbr, _role, _txt, _soul in lines
                    if abbr and not sn.endswith("_silent") and f"{abbr}_{sn}" not in pak_stems
                ]
                if unvoiced:
                    raise SystemExit(
                        f"ERROR: {len(unvoiced)} spoken Skald line(s) in Data/{modid}.pak have no .ogg in "
                        f"Localization/English*.pak (e.g. {unvoiced[:5]})."
                    )
        lua_name = f"Scripts/mods/{modid}.lua"
        if lua_name in names:
            lua_src = z.read(lua_name).decode("utf-8", errors="replace")
            if ".lipProbe = true" in lua_src:
                print("  WARNING: lipProbe = true is enabled in emitted Lua (verbose kcd.log output)", file=sys.stderr)

    if has_voice_pak:
        print(f"  verified: Tier 1 baked voice pack present ({len(voice_paks)} voice pak(s) + moonshine_baked_voice.lua)")
    else:
        print("  note: no Localization/English*.pak (dialogue will use subtitles unless baked with --audio-dir)")


def _is_precompressed_voice_pak(path: Path) -> bool:
    name = path.name.lower()
    return (
        path.parent.name.lower() == "localization"
        and name.endswith(".pak")
        and not name.endswith("_xml.pak")
    )


def verify_pak_invariants(pak: Path) -> int:
    """Verify CryEngine .pak invariant (ZIP_STORED, no extra fields) and return .ogg count."""
    ogg_count = 0
    with zipfile.ZipFile(pak, "r") as z:
        bad = []
        for info in z.infolist():
            if info.compress_type != zipfile.ZIP_STORED or info.extra:
                bad.append(info.filename)
            if info.filename.lower().endswith(".ogg"):
                ogg_count += 1
        if bad:
            raise SystemExit(
                f"ERROR: {pak.name} violates CryEngine .pak invariant "
                f"(must be ZIP_STORED with no extra fields): {bad[:3]}"
            )
    return ogg_count


def package_voice_pack(
    src_mod_dir: Path,
    out_dir: Path,
    language: str,
    version: str,
    base_modid: str = "moonshine_names",
) -> None:
    """Package a standalone Steam Workshop + NexusMods optional voice pack for `language`."""
    if language not in VOICE_PACK_LANGS:
        raise SystemExit(
            f"ERROR: unsupported voice pack language {language!r}; expected one of {sorted(VOICE_PACK_LANGS)}"
        )
    code, display_name = VOICE_PACK_LANGS[language]
    loc_dir = src_mod_dir / "Localization"
    paks = [
        p for p in sorted(loc_dir.glob(f"{language}*.pak"))
        if p.is_file() and not p.name.endswith("_xml.pak")
    ] if loc_dir.is_dir() else []
    if not paks:
        raise SystemExit(f"ERROR: no Localization/{language}.pak found in {src_mod_dir}")

    pack_modid = f"{base_modid}_voice_{code}"
    workshop_root = out_dir / "workshop"
    pack_dir = workshop_root / pack_modid
    if pack_dir.exists():
        shutil.rmtree(pack_dir)
    pack_loc = pack_dir / "Localization"
    pack_loc.mkdir(parents=True, exist_ok=True)

    total_oggs = 0
    for pak in paks:
        total_oggs += verify_pak_invariants(pak)
        shutil.copy2(pak, pack_loc / pak.name)

    today = datetime.date.today().isoformat()
    manifest_xml = (
        '<?xml version="1.0" encoding="utf-8"?>\n'
        '<kcd_mod>\n'
        '\t<info>\n'
        f'\t\t<name>Talk to Anyone - {display_name} Voice Pack</name>\n'
        f'\t\t<modid>{pack_modid}</modid>\n'
        f'\t\t<description>Optional {display_name} voice audio pack for Talk to Anyone ({base_modid}). Requires the main Talk to Anyone mod.</description>\n'
        '\t\t<author>Moonshine AI</author>\n'
        f'\t\t<version>{version}</version>\n'
        f'\t\t<created_on>{today}</created_on>\n'
        '\t\t<modifies_level>false</modifies_level>\n'
        '\t</info>\n'
        '\t<supports>\n'
        '\t\t<kcd_version>1.5.*</kcd_version>\n'
        '\t</supports>\n'
        '</kcd_mod>\n'
    )
    (pack_dir / "mod.manifest").write_text(manifest_xml, encoding="utf-8", newline="")

    zip_path = out_dir / f"{pack_modid}-{version}.zip"
    build_nexus_zip(workshop_root, pack_modid, zip_path)
    raw_mb = sum(p.stat().st_size for p in pack_dir.rglob("*") if p.is_file()) / (1024 * 1024)
    zip_mb = zip_path.stat().st_size / (1024 * 1024)
    print(f"  voice pack [{display_name}]: {pack_dir} ({total_oggs} .ogg, {raw_mb:.1f} MB)")
    print(f"  nexus zip  [{display_name}]: {zip_path} ({zip_mb:.1f} MB)")


def build_nexus_zip(workshop_root: Path, modid: str, zip_path: Path) -> None:
    if zip_path.exists():
        zip_path.unlink()
    mod_dir = workshop_root / modid
    # Store pre-compressed Ogg Vorbis voice paks (English.pak / English-part*.pak) uncompressed
    # so packaging 6+ GB of audio takes seconds instead of ~15 minutes, while fast-deflating
    # XML/Lua/data paks (moonshine_names.pak, English_xml.pak, mod.manifest).
    with zipfile.ZipFile(
        zip_path,
        "w",
        compression=zipfile.ZIP_DEFLATED,
        compresslevel=1,
        allowZip64=True,
    ) as z:
        for path in sorted(mod_dir.rglob("*")):
            if path.is_dir():
                continue
            arcname = path.relative_to(workshop_root).as_posix()
            if _is_precompressed_voice_pak(path):
                z.write(path, arcname, compress_type=zipfile.ZIP_STORED)
            else:
                z.write(path, arcname, compress_type=zipfile.ZIP_DEFLATED, compresslevel=1)


def main() -> None:
    ap = argparse.ArgumentParser(description="Package Tier 1 KCD2 mod for NexusMods and Steam Workshop.")
    ap.add_argument("--mod-dir", required=True, help="Path to built moonshine_names mod folder")
    ap.add_argument("--out-dir", required=True, help="Output directory (e.g. release/out/<version>)")
    ap.add_argument("--version", default="", help="Version string for mod.manifest and zip filename")
    ap.add_argument("--modid", default="moonshine_names", help="Mod ID / top-level folder name")
    ap.add_argument(
        "--require-voice",
        action="store_true",
        help="Fail if Localization/English.pak or Scripts/mods/moonshine_baked_voice.lua is missing",
    )
    ap.add_argument(
        "--voice-packs",
        default="",
        help="Comma-separated non-English voice packs to build as standalone Workshop/Nexus add-ons (or 'all' for all present)",
    )
    ap.add_argument(
        "--voice-packs-only",
        action="store_true",
        help="Only build standalone --voice-packs without packaging the main mod",
    )
    args = ap.parse_args()

    src = Path(args.mod_dir).resolve()
    out_dir = Path(args.out_dir).resolve()
    if not src.is_dir():
        raise SystemExit(f"ERROR: --mod-dir does not exist: {src}")

    out_dir.mkdir(parents=True, exist_ok=True)
    version = args.version
    if not version and (src / "mod.manifest").is_file():
        m = re.search(r"<version>([^<]+)</version>", (src / "mod.manifest").read_text(encoding="utf-8"))
        version = m.group(1).strip() if m else "dev"
    version = version or "dev"

    if not args.voice_packs_only:
        workshop_root = out_dir / "workshop"
        workshop_mod = workshop_root / args.modid
        copied = copy_clean_mod(src, workshop_mod, exclude_non_english_voices=True)

        stamp_manifest(workshop_mod / "mod.manifest", version)
        verify_mod(workshop_mod, args.modid, require_voice=args.require_voice)

        zip_path = out_dir / f"{args.modid}-{version}.zip"
        build_nexus_zip(workshop_root, args.modid, zip_path)

        raw_mb = sum(p.stat().st_size for p in copied) / (1024 * 1024)
        zip_mb = zip_path.stat().st_size / (1024 * 1024)
        print(f"  workshop: {workshop_mod} ({len(copied)} files, {raw_mb:.1f} MB)")
        print(f"  nexus:    {zip_path} ({zip_mb:.1f} MB)")

    if args.voice_packs:
        if args.voice_packs.strip().lower() == "all":
            loc_dir = src / "Localization"
            langs = [
                lang for lang in VOICE_PACK_LANGS
                if loc_dir.is_dir() and any(
                    p.is_file() and not p.name.endswith("_xml.pak")
                    for p in loc_dir.glob(f"{lang}*.pak")
                )
            ]
        else:
            langs = [x.strip() for x in args.voice_packs.split(",") if x.strip()]
        for lang in langs:
            package_voice_pack(src, out_dir, lang, version, base_modid=args.modid)


if __name__ == "__main__":
    main()
