#!/usr/bin/env python3
"""Interactive & scriptable Human-in-the-Loop (HITL) Quest Audit Decision Reviewer.

Launches a zero-dependency local web workbench (`http://127.0.0.1:8780`) showing every
`HUMAN_DECISION` question from `reports/quest_audit/` in ROI triage order (`P0` live enabled
quests first, then `P2` high-potential promotions), alongside full on-demand context:
  - Compiled Skald walkthrough paths (auto-scrolled & highlighted at `line_ref`)
  - Upstream/downstream quest chain links & live `npcs.sqlite` quest/slate fields
  - Built-in KCD2 Item GUID finder (9,600+ shipped & custom items) for `reward_class` choices
  - Full authored source story (`stories.md` / `generated-stories.md`) & primary historical citations
  - Complete cast bios, schedules, clothing, ungated opinions/knowledge, and `-devmode` teleports
  - Sibling `HUMAN_DECISION` and `AUTO_FIXABLE` items on the same quest

Every decision is persisted to `reports/quest_audit/decisions.json` (using content-stable keys
that survive `scripts/audit_quests.py` re-runs) and exported to `reports/quest_audit/DECISIONS.md`
as an agent-ready execution spec. Read-only wrt `npcs.sqlite` unless `--sync-db-notes` is passed.

Examples:
    python3 scripts/review_quest_decisions.py
    python3 scripts/review_quest_decisions.py --port 8780 --no-browser
    python3 scripts/review_quest_decisions.py --summary
    python3 scripts/review_quest_decisions.py --export-md
    python3 scripts/review_quest_decisions.py --decide 21afed4cdb2c::npc_quest_lines.reward_class --choice 2 --note "Set reward_groschen=15"
    python3 scripts/review_quest_decisions.py --sync-db-notes
"""

from __future__ import annotations

import argparse
import sys
import threading
import webbrowser
from pathlib import Path

HERE = Path(__file__).resolve().parent
REPO_ROOT = HERE.parent
sys.path.insert(0, str(REPO_ROOT))

from tools.quest_audit.decision_reviewer import (  # noqa: E402
    DEFAULT_AUDIT_DIR,
    DecisionReviewWorkspace,
    create_review_server,
)


def print_summary(ws: DecisionReviewWorkspace) -> None:
    st = ws.summary_stats()
    c = st["counts"]
    print(
        f"Human-in-the-Loop Quest Audit Decisions ({ws.audit_dir}):\n"
        f"  Total:     {c['total']}\n"
        f"  Pending:   {c['pending']}\n"
        f"  Decided:   {c['decided']}\n"
        f"  Dismissed: {c['dismissed']}\n"
        f"  Deferred:  {c['deferred']}\n"
    )
    print("By Priority Queue:")
    for q_name, qb in st["by_queue"].items():
        print(
            f"  {q_name:30s}  open={qb['pending']:2d} / total={qb['total']:2d}  "
            f"(decided={qb['decided']}, dismissed={qb['dismissed']}, deferred={qb['deferred']})"
        )


def main() -> int:
    ap = argparse.ArgumentParser(description="Review human-in-the-loop quest audit questions with full context.")
    ap.add_argument("--audit-dir", type=Path, default=DEFAULT_AUDIT_DIR, help="Audit output directory (`reports/quest_audit`)")
    ap.add_argument("--db", type=Path, default=None, help="Optional path to npcs.sqlite (opened read-only unless --sync-db-notes)")
    ap.add_argument("--host", type=str, default="127.0.0.1", help="HTTP bind address")
    ap.add_argument("--port", type=int, default=8780, help="HTTP port (default: 8780)")
    ap.add_argument("--no-browser", action="store_true", help="Do not auto-open browser window")
    ap.add_argument("--summary", action="store_true", help="Print decision progress summary and exit")
    ap.add_argument("--export-md", action="store_true", help="Write `reports/quest_audit/DECISIONS.md` and exit")
    ap.add_argument("--decide", type=str, default="", help="Record a decision from CLI by `decision_key` (or unique prefix)")
    ap.add_argument("--choice", type=str, default="", help="For `--decide`: option number `1..N`, `custom`, `dismiss`, `defer`, or `pending`")
    ap.add_argument("--note", type=str, default="", help="Optional implementation note / GUID / rewrite for `--decide`")
    ap.add_argument("--sync-db-notes", action="store_true", help="Explicit opt-in: mirror `decided` items into `npc_quest_comment` in npcs.sqlite")
    args = ap.parse_args()

    if not args.audit_dir.is_dir():
        print(f"ERROR: Audit directory {args.audit_dir} not found. Run `python3 scripts/audit_quests.py` first.", file=sys.stderr)
        return 2

    ws = DecisionReviewWorkspace(audit_dir=args.audit_dir, db_path=args.db)
    try:
        if args.decide:
            ch = (args.choice or "").strip().lower()
            if not ch:
                print("ERROR: `--decide` requires `--choice <1..N|custom|dismiss|defer|pending>`.", file=sys.stderr)
                return 2
            if ch.isdigit():
                updated = ws.record_decision(args.decide, status="decided", chosen_option_index=int(ch), note=args.note)
            elif ch == "custom":
                updated = ws.record_decision(args.decide, status="decided", chosen_option_index=None, note=args.note)
            elif ch in ("dismiss", "dismissed"):
                updated = ws.record_decision(args.decide, status="dismissed", chosen_option_index=None, note=args.note)
            elif ch in ("defer", "deferred"):
                updated = ws.record_decision(args.decide, status="deferred", chosen_option_index=None, note=args.note)
            elif ch == "pending":
                updated = ws.record_decision(args.decide, status="pending", chosen_option_index=None, note="")
            else:
                print(f"ERROR: Unrecognized `--choice {args.choice!r}`.", file=sys.stderr)
                return 2
            print(f"Recorded [{updated['status'].upper()}] on {updated['decision_key']} ({updated['quest_name']})")
            return 0

        if args.sync_db_notes:
            n_synced = ws.sync_decisions_to_db_notes()
            print(f"Mirrored {n_synced} approved decision(s) into `npc_quest_comment` in {ws.db_path}.")
            return 0

        if args.export_md:
            out_md = ws.write_decisions_markdown()
            print(f"Wrote {out_md}")
            return 0

        if args.summary:
            print_summary(ws)
            return 0

        # Ensure initial DECISIONS.md exists so `/decisions.md` and disk match immediately
        ws.write_decisions_markdown()
        server = create_review_server(ws, host=args.host, port=args.port)
        url = f"http://{args.host}:{args.port}/"
        st = ws.summary_stats()["counts"]
        print(
            f"Moonshine HITL Quest Decision Workbench running at {url}\n"
            f"  Items: {st['pending']} pending / {st['total']} total  |  Ledger: {ws.audit_dir / 'decisions.json'}\n"
            f"  Agent handoff spec: {ws.audit_dir / 'DECISIONS.md'}  (Ctrl-C to stop)",
            flush=True,
        )
        if not args.no_browser:
            threading.Timer(0.25, lambda: webbrowser.open(url)).start()
        try:
            server.serve_forever()
        except KeyboardInterrupt:
            print("\nStopped.")
        finally:
            server.server_close()
        return 0
    finally:
        ws.close()


if __name__ == "__main__":
    raise SystemExit(main())
