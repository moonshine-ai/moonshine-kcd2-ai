#!/usr/bin/env python3
"""Repeatable KCD2 Quest Dialogue & Story Quality Audit CLI.

Walks compiled Skald <FaderDialog> trees + quest graphs, runs deterministic mechanical /
epistemic / 1403-period / reward-parity checks, evaluates representative basis paths with
Gemini on Vertex AI (cached by SHA-256), separates issues into AUTO_FIXABLE vs. HUMAN_DECISION,
computes calibrated 0-100 quality scores, and emits per-quest reports + in-game walkthrough kits
into `reports/quest_audit/` inside `moonshine-kcd2-ai`.

Strictly READ-ONLY with respect to `npcs.sqlite` unless `--pin-auto-fixes` is explicitly passed.

Examples:
    python3 scripts/audit_quests.py --enabled-only
    python3 scripts/audit_quests.py
    python3 scripts/audit_quests.py --quest "In the Stocks" --quest "Word of the Law"
    python3 scripts/audit_quests.py --no-llm
"""

from __future__ import annotations

import argparse
import concurrent.futures
import os
import sqlite3
import sys
import time
from datetime import datetime, timezone
from pathlib import Path

HERE = Path(__file__).resolve().parent
REPO_ROOT = HERE.parent
VOICE_CHARS_ROOT = REPO_ROOT.parent / "moonshine-voice-characters"
VENV_PYTHON = VOICE_CHARS_ROOT / ".venv" / "bin" / "python"


def ensure_genai_python(need_llm: bool) -> None:
    """Re-exec seamlessly into `../moonshine-voice-characters/.venv/bin/python` if `google.genai` is needed."""
    if not need_llm:
        return
    try:
        import google.genai  # noqa: F401
    except ImportError:
        if VENV_PYTHON.is_file() and Path(sys.executable).resolve() != VENV_PYTHON.resolve():
            os.execv(str(VENV_PYTHON), [str(VENV_PYTHON), *sys.argv])
        raise SystemExit(
            f"google-genai is not installed in {sys.executable} and {VENV_PYTHON} was not found."
        )


def pin_auto_fixes_to_db(
    db_path: Path,
    results: list[tuple],
) -> int:
    """Explicit opt-in (`--pin-auto-fixes`): write AUTO_FIXABLE rewrites into `npc_quest_comment`
    (for quest fields) and `npc_comment` (for `UPDATE_BIO` / `RECAST_NPC` bio findings) without
    ever overwriting human `User:` / editor notes."""
    import re
    conn = sqlite3.connect(db_path)
    conn.execute(
        """
        CREATE TABLE IF NOT EXISTS npc_quest_comment (
            quest_id TEXT NOT NULL,
            field TEXT NOT NULL,
            comment TEXT NOT NULL,
            text_then TEXT,
            written_at TEXT NOT NULL,
            PRIMARY KEY (quest_id, field)
        )
        """
    )
    conn.execute(
        """
        CREATE TABLE IF NOT EXISTS npc_comment (
            soul_name TEXT NOT NULL,
            field TEXT NOT NULL,
            comment TEXT NOT NULL,
            text_then TEXT,
            written_at TEXT NOT NULL,
            PRIMARY KEY (soul_name, field)
        )
        """
    )
    pinned = 0
    stamp = datetime.now(timezone.utc).isoformat(timespec="seconds")
    bio_fld_re = re.compile(r"^(npc_[a-z_]+)\[([^\]]+)\](?:\.(.+))?$")
    for ctx, card in results:
        for iss in card.auto_fixable_issues:
            if not iss.proposed_fix:
                continue
            mb = bio_fld_re.match(iss.field)
            if mb:
                tbl_b, bracket_inner, sub_fld = mb.group(1), mb.group(2), mb.group(3) or "cast"
                soul_target = bracket_inner.split(":", 1)[-1].split("->", 1)[0].strip()
                fld_key = f"{tbl_b}.{sub_fld}" if ":" not in bracket_inner and "->" not in bracket_inner else f"{bracket_inner}.{sub_fld}"
                existing_b = conn.execute(
                    "SELECT comment FROM npc_comment WHERE soul_name = ? AND field = ?",
                    (soul_target, fld_key),
                ).fetchone()
                if existing_b and not str(existing_b[0]).startswith(("audit:", "roads:", "reader:")):
                    continue
                note_b = f'audit [{iss.fix_mechanism or "UPDATE_BIO"}]: {iss.problem} Try: "{iss.proposed_fix}"'
                conn.execute(
                    "INSERT OR REPLACE INTO npc_comment VALUES (?, ?, ?, ?, ?)",
                    (soul_target, fld_key, note_b, iss.current_text or "", stamp),
                )
                pinned += 1
                continue
            if "." not in iss.field:
                continue
            tbl, fld = iss.field.split(".", 1)
            if tbl not in ("npc_quest_text", "npc_quest_lines"):
                continue
            existing = conn.execute(
                "SELECT comment FROM npc_quest_comment WHERE quest_id = ? AND field = ?",
                (ctx.quest_id, fld),
            ).fetchone()
            if existing and not str(existing[0]).startswith(("audit:", "roads:", "reader:")):
                continue
            cur_val = ctx.db_text.get(fld) if tbl == "npc_quest_text" else ctx.db_lines.get(fld, "")
            note = f'audit: {iss.problem} Try: "{iss.proposed_fix}"'
            conn.execute(
                "INSERT OR REPLACE INTO npc_quest_comment VALUES (?, ?, ?, ?, ?)",
                (ctx.quest_id, fld, note, cur_val or "", stamp),
            )
            pinned += 1
    conn.commit()
    conn.close()
    return pinned


def main() -> int:
    default_db = VOICE_CHARS_ROOT / "data" / "kcd2" / "npcs.sqlite"
    if not default_db.is_file():
        default_db = REPO_ROOT / "data" / "kcd2" / "npcs.sqlite"

    default_mod = REPO_ROOT / "release" / "mod" / "moonshine_names"
    if not (default_mod / "Data" / "moonshine_names.pak").is_file() and Path("/tmp/moonshine_names_out/Data/moonshine_names.pak").is_file():
        default_mod = Path("/tmp/moonshine_names_out")

    ap = argparse.ArgumentParser(description="Audit KCD2 quest dialogue trees, narrative sense, and walkthroughs.")
    ap.add_argument("--db", type=Path, default=default_db, help="Path to npcs.sqlite (opened read-only)")
    ap.add_argument("--mod-dir", type=Path, default=default_mod, help="Built mod directory containing Data/moonshine_names.pak")
    ap.add_argument("--out-dir", type=Path, default=REPO_ROOT / "reports" / "quest_audit", help="Output directory for reports")
    ap.add_argument("--quest", action="append", default=[], help="Filter to specific quest ID or title substring (repeatable)")
    ap.add_argument("--story", action="append", default=[], help="Filter to specific story ID or title substring (repeatable)")
    ap.add_argument("--enabled-only", action="store_true", help="Audit only the 14 default-on enabled quests")
    ap.add_argument("--no-llm", action="store_true", help="Run deterministic graph, mechanical, and walkthrough checks only")
    ap.add_argument("--force-llm", action="store_true", help="Re-run LLM judge even if SHA-cached verdict exists")
    ap.add_argument("--model", type=str, default="gemini-3.1-pro-preview", help="Vertex Gemini model name")
    ap.add_argument("--project", type=str, default="charming-opus-506200-t3", help="GCP Vertex project ID")
    ap.add_argument("--location", type=str, default="global", help="GCP Vertex location")
    ap.add_argument("--thinking", type=str, default="high", choices=["low", "medium", "high"], help="Thinking budget")
    ap.add_argument("--workers", type=int, default=8, help="Concurrent Vertex LLM requests")
    ap.add_argument("--pin-auto-fixes", action="store_true", help="Explicitly pin AUTO_FIXABLE rewrites into npc_quest_comment")
    args = ap.parse_args()

    ensure_genai_python(need_llm=not args.no_llm)

    sys.path.insert(0, str(REPO_ROOT))
    from tools.quest_audit.bio_checker import run_bio_consistency_checks
    from tools.quest_audit.graph_walker import ModQuestCorpus
    from tools.quest_audit.llm_judge import VerdictCache, create_vertex_client, estimate_cost_usd, evaluate_quest_with_llm
    from tools.quest_audit.mechanical_checks import load_audio_cache_meta, run_external_quest_lint, run_mechanical_checks
    from tools.quest_audit.report_gen import write_audit_outputs
    from tools.quest_audit.scoring import score_quest

    t0 = time.time()
    if not args.db.is_file():
        print(f"ERROR: Database not found at {args.db}", file=sys.stderr)
        return 2
    if not (args.mod_dir / "Data" / "moonshine_names.pak").is_file():
        print(f"ERROR: Mod pak not found at {args.mod_dir / 'Data/moonshine_names.pak'}", file=sys.stderr)
        return 2

    print(f"[1/4] Loading quest corpus from {args.db.name} + {args.mod_dir}...")
    corpus = ModQuestCorpus(args.db, args.mod_dir)

    # Select target quests
    target_qids: list[str] = []
    for qid in sorted(corpus.repo.quests):
        q = corpus.repo.quests[qid]
        st = corpus.stories_by_qid.get(qid, {})
        if args.enabled_only and qid not in corpus.enabled_qids:
            continue
        if args.quest:
            if not any(
                w.lower() == qid.lower() or w.lower() in q["name"].lower()
                for w in args.quest
            ):
                continue
        if args.story:
            if not any(
                w.lower() in (st.get("story_id", "").lower(), st.get("story_title", "").lower())
                or w.lower() in st.get("story_title", "").lower()
                for w in args.story
            ):
                continue
        target_qids.append(qid)

    if not target_qids:
        print("ERROR: No quests matched selection filters.", file=sys.stderr)
        return 1

    print(f"[2/4] Walking Skald <FaderDialog> trees & running mechanical + NPC bio checks on {len(target_qids)} quest(s)...")
    lint_map = run_external_quest_lint(args.mod_dir, args.db)
    audio_meta = load_audio_cache_meta()

    contexts = {qid: corpus.build_context(qid) for qid in target_qids}
    mech_map = {
        qid: run_mechanical_checks(contexts[qid], lint_map.get(qid, []), audio_meta)
        for qid in target_qids
    }
    bio_map = {
        qid: run_bio_consistency_checks(
            quest_id=qid,
            quest_kind=contexts[qid].kind,
            db_lines=contexts[qid].db_lines,
            cast_bios=contexts[qid].cast_bios,
            bio_loader=corpus.bio_loader,
        )
        for qid in target_qids
    }

    llm_verdicts: dict[str, dict | None] = {qid: None for qid in target_qids}
    spent_usd = 0.0
    cached_hits = 0
    fresh_calls = 0

    if not args.no_llm:
        print(f"[3/4] Evaluating basis paths with {args.model} (workers={args.workers}, thinking={args.thinking})...")
        client = create_vertex_client(args.project, args.location)
        cache = VerdictCache()

        def worker(qid: str):
            return qid, *evaluate_quest_with_llm(
                client=client,
                ctx=contexts[qid],
                mech_issues=mech_map[qid],
                bio_issues=bio_map[qid],
                cache=cache,
                model=args.model,
                thinking=args.thinking,
                force=args.force_llm,
            )

        with concurrent.futures.ThreadPoolExecutor(max_workers=args.workers) as pool:
            futs = [pool.submit(worker, qid) for qid in target_qids]
            done_n = 0
            for fut in concurrent.futures.as_completed(futs):
                done_n += 1
                qid, verdict, usage, from_cache = fut.result()
                llm_verdicts[qid] = verdict
                if from_cache:
                    cached_hits += 1
                else:
                    fresh_calls += 1
                    spent_usd += estimate_cost_usd(usage)
                ctx = contexts[qid]
                sc_preview = score_quest(ctx, mech_map[qid], verdict, bio_issues=bio_map[qid])
                tag = "cached" if from_cache else f"${estimate_cost_usd(usage):.3f}"
                print(
                    f"  [{done_n:2d}/{len(target_qids)}] {ctx.name:30s} ({qid}) -> "
                    f"{sc_preview.overall_score:5.1f}/100 [{sc_preview.priority_queue}] ({tag})",
                    flush=True,
                )
    else:
        print("[3/4] Skipping LLM judge (`--no-llm`).")

    results = [
        (contexts[qid], score_quest(contexts[qid], mech_map[qid], llm_verdicts[qid], bio_issues=bio_map[qid]))
        for qid in target_qids
    ]

    print(f"[4/4] Writing audit reports & walkthrough guides to {args.out_dir}...")
    index_path = write_audit_outputs(
        out_dir=args.out_dir,
        results=results,
        model_used="mechanical-only" if args.no_llm else args.model,
        total_cost_usd=spent_usd,
    )

    if args.pin_auto_fixes:
        n_pinned = pin_auto_fixes_to_db(args.db, results)
        print(f"Pinned {n_pinned} AUTO_FIXABLE notes to npc_quest_comment in {args.db}.")

    elapsed = time.time() - t0
    avg_all = sum(s.overall_score for _, s in results) / len(results)
    print(
        f"\nDone in {elapsed:.1f}s | {len(results)} quests | Mean score: {avg_all:.1f}/100 | "
        f"LLM: {fresh_calls} fresh (${spent_usd:.2f}), {cached_hits} cached\n"
        f"Master leaderboard: {index_path}"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
