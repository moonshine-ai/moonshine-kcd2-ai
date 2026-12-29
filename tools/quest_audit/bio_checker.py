#!/usr/bin/env python3
"""NPC Bio, Freeform Persona, Appearance & Casting Consistency Checker.

Extracts complete per-NPC bio dossiers (`npc_person`, `npc_card`, `npc_life_sheet`,
`npc_opinion`, `npc_knowledge`, `npc_seed_answer`, `npc_relationship`, `npc_trade`,
`npc_clothing`, `npc_routine`, `npc_day_place`) for every cast member in a quest and runs
deterministic consistency checks against their quest dialogue, role, and in-world actions.

Bio/role/action mismatches are generally `AUTO_FIXABLE` via one of two mechanisms:
  - `UPDATE_BIO`: Rewrite `npc_person` (`card`, `self_account`, `long_bio`), `npc_opinion`,
    `npc_knowledge` (or add `after_quest` gating), or `npc_seed_answer` to align with the quest.
  - `RECAST_NPC`: Swap the role onto an uncast KCD2 soul in the same settlement whose gender,
    occupation, `dress_tier` / weapons, `public_by_day` reachability, and daily animations match
    the quest role (candidate `soul_name`s are queried automatically from `npcs.sqlite`).
"""

from __future__ import annotations

import dataclasses
import re
import sqlite3
from typing import Any

from .mechanical_checks import (
    ANACHRONISM_PATTERNS,
    AuditIssue,
    BIBLE_BANNED_TERMS_RE,
    BIBLE_JEW_RE,
    DASH_RE,
    STAGE_DIRECTION_RE,
)

# `person-prompt.md` line 80: cards that fix the weather fight the live game clock and are refused.
CARD_WEATHER_RE = re.compile(r"\b(rain|raining|rainy|mud|muddy|snow|snowing|winter)\b", re.I)

# Armed vanilla occupations forbidden as `beat` targets (`kcd2_stories.py` line 229 `ARMED`)
ARMED_OCCUPATIONS = {"soldier", "guard", "mercenary", "bodyguard", "hetman"}

# Unambiguous first-person impoverishment claims in `self_account` that clash with wealthy burgher/noble clothes
FIRST_PERSON_DESTITUTE_RE = re.compile(
    r"\b(i(?:'m|\s+am)\s+a\s+beggar|i\s+beg\s+(?:for|at|on|by)|in\s+these\s+rags|sleep\s+in\s+a\s+barn|sleep\s+in\s+the\s+ditch)\b",
    re.I,
)

# Map routine-derived trades (`npc_trade.why LIKE 'routine:%'`) to whole-word regexes expected if the bio acknowledges that daily work
ROUTINE_TRADE_PATTERNS: dict[str, re.Pattern[str]] = {
    "miner": re.compile(r"\b(miner|miners|mining|hewer|hewers|silver\s+mine|mine\s+shaft|pit\s+shift)\b", re.I),
    "miller's man": re.compile(r"\b(miller|milling|mill|flour|grain\s+sacks?)\b", re.I),
    "woodcutter": re.compile(r"\b(woodcutter|woodwork\w*|timber|lumber\w*|sawyer|felling)\b", re.I),
    "farmhand": re.compile(r"\b(farm|farmer|farmhand|fields?|plough\w*|plow\w*|harvest\w*|reap\w*|hoe\w*|cattle|herd\w*)\b", re.I),
    "houseman": re.compile(r"\b(houseman|hired\s+hand|servant|yard|beasts|fences|chores?)\b", re.I),
}


@dataclasses.dataclass
class CastBioDossier:
    role: str
    soul_name: str
    full_name: str
    gender: str
    settlement: str
    vanilla_occupation: str
    social_class: str
    combat_level: str
    routine_trade: str
    routine_trade_why: str
    public_by_day: int | None
    dress_tier: str
    appearance_summary: str
    runtime_weapons: str
    runtime_armor: str
    runtime_headwear: str
    runtime_price: float
    routines: list[dict[str, Any]]
    relationships: list[str]
    person_issues: str
    card_withheld_at_runtime: bool
    card: str
    self_account: str
    about_again: str
    help_replies: list[tuple[str, str]]          # [(text, refers_to_quest_id)]
    long_bio: str
    life_sheet: str
    opinions: list[dict[str, str]]               # [{"about": ..., "text": ...}]
    knowledge: list[dict[str, str]]              # [{"topic_key": ..., "label": ..., "trust": ..., "after_quest": ..., "after_how": ..., "clue_quest": ..., "text": ...}]
    recast_candidates: list[str] = dataclasses.field(default_factory=list)


def is_card_withheld_by_issues(issues_str: str) -> bool:
    """Mirror `PersonaDb::written_is_sound` in `app/src/personadb.cpp:483`:
    any non-empty semicolon-delimited issue not ending in `(soft)` causes `moonshine_app`
    to withhold `npc_card` at runtime."""
    if not issues_str or not issues_str.strip():
        return False
    for part in issues_str.split(";"):
        item = part.strip()
        if item and not item.endswith("(soft)"):
            return True
    return False


class BioCorpusLoader:
    """Loads rich NPC bio dossiers and uncast recast-candidate pools from `npcs.sqlite`."""

    def __init__(self, conn: sqlite3.Connection) -> None:
        self.conn = conn
        self._tables = {r[0] for r in conn.execute("SELECT name FROM sqlite_master WHERE type='table'")}
        self._cast_used_souls: set[str] = set()
        if "npc_circle_member" in self._tables:
            self._cast_used_souls = {r[0] for r in conn.execute("SELECT soul_name FROM npc_circle_member")}
        for r in conn.execute("SELECT giver_soul, target_soul FROM npc_quest"):
            if r[0]:
                self._cast_used_souls.add(r[0])
            if r[1]:
                self._cast_used_souls.add(r[1])
        self._souls_with_routine_override: set[str] = set()
        self._souls_with_dress_override: set[str] = set()
        self._souls_with_weapon_strip: set[str] = set()
        if "npc_quest_lines" in self._tables:
            q_parties = {
                r[0]: (r[1] or "", r[2] or "")
                for r in conn.execute("SELECT quest_id, giver_soul, target_soul FROM npc_quest")
            }
            for qid, fld, txt in conn.execute(
                """
                SELECT quest_id, field, text FROM npc_quest_lines
                WHERE text <> '' AND field IN (
                    'routine', 'routine_day', 'routine_day_target', 'routine_day_helper', 'routine_day_alt',
                    'dress_giver', 'dress_target', 'strip_weapons_giver', 'strip_weapons_target',
                    'helper_soul', 'alt_soul'
                )
                """
            ):
                pass
            lines_by_q: dict[str, dict[str, str]] = {}
            for qid, fld, txt in conn.execute(
                """
                SELECT quest_id, field, text FROM npc_quest_lines
                WHERE text <> '' AND field IN (
                    'routine', 'routine_day', 'routine_day_target', 'routine_day_helper', 'routine_day_alt',
                    'dress_giver', 'dress_target', 'strip_weapons_giver', 'strip_weapons_target',
                    'helper_soul', 'alt_soul'
                )
                """
            ):
                lines_by_q.setdefault(qid, {})[fld] = txt.strip()
            for qid, lm in lines_by_q.items():
                gs, ts = q_parties.get(qid, ("", ""))
                if gs and (lm.get("routine") or lm.get("routine_day")):
                    self._souls_with_routine_override.add(gs)
                if ts and lm.get("routine_day_target"):
                    self._souls_with_routine_override.add(ts)
                if lm.get("helper_soul") and lm.get("routine_day_helper"):
                    self._souls_with_routine_override.add(lm["helper_soul"])
                if lm.get("alt_soul") and lm.get("routine_day_alt"):
                    self._souls_with_routine_override.add(lm["alt_soul"])
                if gs and lm.get("dress_giver"):
                    self._souls_with_dress_override.add(gs)
                if ts and lm.get("dress_target"):
                    self._souls_with_dress_override.add(ts)
                if gs and lm.get("strip_weapons_giver") not in ("", "0"):
                    self._souls_with_weapon_strip.add(gs)
                if ts and lm.get("strip_weapons_target") not in ("", "0"):
                    self._souls_with_weapon_strip.add(ts)
        self._cache: dict[str, CastBioDossier] = {}

    def get_clue_souls_for_quest(self, quest_id: str) -> list[str]:
        if "npc_knowledge" not in self._tables:
            return []
        return [
            r[0]
            for r in self.conn.execute(
                "SELECT DISTINCT soul_name FROM npc_knowledge WHERE clue_quest = ? ORDER BY soul_name",
                (quest_id,),
            )
            if r[0]
        ]

    def load_dossier(self, soul_name: str, role: str) -> CastBioDossier | None:
        if not soul_name:
            return None
        base_key = soul_name
        if base_key in self._cache:
            cached = dataclasses.replace(self._cache[base_key], role=role)
            return cached

        cur = self.conn.cursor()
        nrow = cur.execute(
            """
            SELECT n.soul_id, n.soul_name, COALESCE(n.gender, '') AS gender,
                   COALESCE(n.occupation, '') AS occupation, COALESCE(n.social_class, '') AS social_class,
                   COALESCE(n.settlement, '') AS settlement, COALESCE(n.combat_level, '') AS combat_level,
                   COALESCE(g.full_name, n.display_name, n.soul_name) AS full_name
            FROM npc n
            LEFT JOIN generated_name g USING (soul_id)
            WHERE n.soul_name = ?
            """,
            (soul_name,),
        ).fetchone()
        if not nrow:
            return None

        tr_name, tr_why = "", ""
        if "npc_trade" in self._tables:
            trow = cur.execute("SELECT trade, why FROM npc_trade WHERE soul_name = ?", (soul_name,)).fetchone()
            if trow:
                tr_name, tr_why = trow[0] or "", trow[1] or ""

        pub_day: int | None = None
        if "npc_day_place" in self._tables:
            drow = cur.execute("SELECT public_by_day FROM npc_day_place WHERE soul_name = ?", (soul_name,)).fetchone()
            if drow is not None and drow[0] is not None:
                pub_day = int(drow[0])

        dress_tier = ""
        app_sum = ""
        weap = ""
        arm = ""
        headw = ""
        rprice = 0.0
        if "npc_clothing" in self._tables:
            crow = cur.execute(
                """
                SELECT COALESCE(dress_tier, ''), COALESCE(appearance_summary, ''),
                       COALESCE(runtime_weapons, ''), COALESCE(runtime_armor, ''),
                       COALESCE(runtime_hat, ''), COALESCE(runtime_helmet, ''), COALESCE(runtime_hood, ''),
                       COALESCE(runtime_price, median_price, 0.0)
                FROM npc_clothing WHERE soul_name = ?
                """,
                (soul_name,),
            ).fetchone()
            if crow:
                dress_tier = crow[0]
                app_sum = crow[1]
                weap = crow[2]
                arm = crow[3]
                headw = ", ".join(x for x in (crow[4], crow[5], crow[6]) if x)
                rprice = float(crow[7] or 0.0)

        routines: list[dict[str, Any]] = []
        if "npc_routine" in self._tables:
            for rr in cur.execute(
                """
                SELECT start_min, end_min, activity_family, COALESCE(place_name, '') AS place_name
                FROM npc_routine
                WHERE is_default = 1 AND soul_name = ?
                ORDER BY slot
                """,
                (soul_name,),
            ):
                routines.append(
                    {
                        "start_min": rr[0] or 0,
                        "end_min": rr[1] or 0,
                        "activity_family": rr[2] or "",
                        "place_name": rr[3] or "",
                    }
                )

        rels: list[str] = []
        if "npc_relationship" in self._tables:
            for rr in cur.execute(
                """
                SELECT r.relationship, COALESCE(g.full_name, o.display_name, r.other_soul_name), r.other_soul_name
                FROM npc_relationship r
                JOIN npc o ON o.soul_name = r.other_soul_name
                LEFT JOIN generated_name g ON g.soul_id = o.soul_id
                WHERE r.soul_name = ?
                ORDER BY r.relationship, r.other_soul_name
                """,
                (soul_name,),
            ):
                rels.append(f"{rr[0]}: {rr[1]} ({rr[2]})")

        p_issues = ""
        card = ""
        self_acc = ""
        long_bio = ""
        if "npc_person" in self._tables:
            prow = cur.execute(
                "SELECT COALESCE(issues, ''), COALESCE(card, ''), COALESCE(self_account, ''), COALESCE(long_bio, '') FROM npc_person WHERE soul_name = ?",
                (soul_name,),
            ).fetchone()
            if prow:
                p_issues, card, self_acc, long_bio = prow[0], prow[1], prow[2], prow[3]

        about_again = ""
        help_replies: list[tuple[str, str]] = []
        if "npc_seed_answer" in self._tables:
            arow = cur.execute(
                "SELECT text FROM npc_seed_answer WHERE soul_name = ? AND intent = 'about' AND variant = 1",
                (soul_name,),
            ).fetchone()
            if arow:
                about_again = arow[0] or ""
            for hr in cur.execute(
                "SELECT text, COALESCE(refers_to_quest_id, '') FROM npc_seed_answer WHERE soul_name = ? AND intent = 'help' ORDER BY variant",
                (soul_name,),
            ):
                help_replies.append((hr[0] or "", hr[1] or ""))

        life_sheet = ""
        if "npc_life_sheet" in self._tables:
            lrow = cur.execute("SELECT COALESCE(sheet, '') FROM npc_life_sheet WHERE soul_name = ?", (soul_name,)).fetchone()
            if lrow:
                life_sheet = lrow[0]

        opinions: list[dict[str, str]] = []
        if "npc_opinion" in self._tables:
            for op in cur.execute("SELECT about, text FROM npc_opinion WHERE soul_name = ? ORDER BY about", (soul_name,)):
                opinions.append({"about": op[0] or "", "text": op[1] or ""})

        knowledge: list[dict[str, str]] = []
        if "npc_knowledge" in self._tables:
            for kn in cur.execute(
                """
                SELECT topic_key, label, trust, COALESCE(after_quest, ''), COALESCE(after_how, ''),
                       COALESCE(clue_quest, ''), text
                FROM npc_knowledge
                WHERE soul_name = ?
                ORDER BY rowid
                """,
                (soul_name,),
            ):
                knowledge.append(
                    {
                        "topic_key": kn[0] or "",
                        "label": kn[1] or "",
                        "trust": kn[2] or "",
                        "after_quest": kn[3] if kn[3] != "None" else "",
                        "after_how": kn[4] if kn[4] != "None" else "",
                        "clue_quest": kn[5] if kn[5] != "None" else "",
                        "text": kn[6] or "",
                    }
                )

        dossier = CastBioDossier(
            role=role,
            soul_name=soul_name,
            full_name=nrow["full_name"],
            gender=nrow["gender"],
            settlement=nrow["settlement"],
            vanilla_occupation=nrow["occupation"],
            social_class=nrow["social_class"],
            combat_level=str(nrow["combat_level"] or ""),
            routine_trade=tr_name,
            routine_trade_why=tr_why,
            public_by_day=pub_day,
            dress_tier=dress_tier,
            appearance_summary=app_sum,
            runtime_weapons=weap,
            runtime_armor=arm,
            runtime_headwear=headw,
            runtime_price=rprice,
            routines=routines,
            relationships=rels,
            person_issues=p_issues,
            card_withheld_at_runtime=is_card_withheld_by_issues(p_issues),
            card=card,
            self_account=self_acc,
            about_again=about_again,
            help_replies=help_replies,
            long_bio=long_bio,
            life_sheet=life_sheet,
            opinions=opinions,
            knowledge=knowledge,
        )
        dossier.recast_candidates = self.find_recast_candidates(
            settlement=dossier.settlement,
            gender=dossier.gender,
            prefer_occupations=(dossier.vanilla_occupation,) if dossier.vanilla_occupation else (),
            unarmed=dossier.vanilla_occupation.lower() in ("priest", "parish priest", "monk", "abbot", "townsman"),
        )
        self._cache[base_key] = dossier
        return dataclasses.replace(dossier, role=role)

    def find_recast_candidates(
        self,
        settlement: str,
        gender: str,
        prefer_occupations: tuple[str, ...] = (),
        unarmed: bool = False,
        avoid_routine_trades: tuple[str, ...] = (),
        limit: int = 3,
    ) -> list[str]:
        """Query `npcs.sqlite` for uncast generic named souls in the same settlement matching
        gender, daytime public accessibility, occupation, and weapon/routine constraints."""
        if not settlement:
            return []
        cur = self.conn.cursor()
        has_cl = "npc_clothing" in self._tables
        has_dp = "npc_day_place" in self._tables
        has_tr = "npc_trade" in self._tables

        cl_join = "LEFT JOIN npc_clothing cl ON cl.soul_name = n.soul_name" if has_cl else ""
        dp_join = "LEFT JOIN npc_day_place dp ON dp.soul_name = n.soul_name" if has_dp else ""
        tr_join = "LEFT JOIN npc_trade tr ON tr.soul_name = n.soul_name" if has_tr else ""

        rows = cur.execute(
            f"""
            SELECT n.soul_name, COALESCE(g.full_name, n.soul_name) AS fname,
                   COALESCE(n.occupation, '') AS occ,
                   {"COALESCE(cl.dress_tier, '')" if has_cl else "''"} AS dtier,
                   {"COALESCE(cl.runtime_weapons, '')" if has_cl else "''"} AS weap,
                   {"COALESCE(cl.runtime_hat, '')" if has_cl else "''"} AS hat,
                   {"COALESCE(dp.public_by_day, 1)" if has_dp else "1"} AS pub,
                   {"COALESCE(tr.trade, '')" if has_tr else "''"} AS rtrade
            FROM npc n
            JOIN generated_name g USING (soul_id)
            {cl_join}
            {dp_join}
            {tr_join}
            WHERE COALESCE(n.is_named, 0) = 0
              AND n.settlement = ?
              AND (? = '' OR n.gender = ?)
            ORDER BY pub DESC, n.soul_name
            """,
            (settlement, gender, gender),
        ).fetchall()

        want_occs = {o.lower() for o in prefer_occupations if o}
        avoid_tr = {t.lower() for t in avoid_routine_trades if t}
        scored: list[tuple[int, str]] = []
        for r in rows:
            sn = r["soul_name"]
            if sn in self._cast_used_souls:
                continue
            if avoid_tr and (r["rtrade"] or "").lower() in avoid_tr:
                continue
            if unarmed and r["weap"]:
                continue
            if unarmed and "miner" in (r["hat"] or "").lower():
                continue
            pts = 0
            if int(r["pub"] or 0) == 1:
                pts += 4
            if want_occs and (r["occ"] or "").lower() in want_occs:
                pts += 3
            if not r["weap"]:
                pts += 1
            tag = f"{sn} ({r['fname']}, {r['occ'] or r['dtier'] or 'civilian'})"
            scored.append((-pts, tag))
        scored.sort()
        return [tag for _, tag in scored[:limit]]


def run_bio_consistency_checks(
    quest_id: str,
    quest_kind: str,
    db_lines: dict[str, str],
    cast_bios: dict[str, CastBioDossier],
    bio_loader: BioCorpusLoader | None = None,
) -> list[AuditIssue]:
    """Run deterministic checks comparing cast NPC bios, freeform tables, and KCD2 bodies
    against their quest role and actions."""
    issues: list[AuditIssue] = []
    seq = 0

    def add(
        *,
        severity: str,
        disposition: str = "AUTO_FIXABLE",
        fix_mechanism: str = "UPDATE_BIO",
        field: str,
        current_text: str = "",
        problem: str,
        proposed_fix: str = "",
        human_options: list[str] | None = None,
    ) -> None:
        nonlocal seq
        seq += 1
        issues.append(
            AuditIssue(
                issue_id=f"B{seq:02d}",
                source="bio_check",
                severity=severity,
                category="npc_bio",
                disposition=disposition,
                quest_id=quest_id,
                field=field,
                line_ref="",
                current_text=current_text,
                problem=problem,
                proposed_fix=proposed_fix,
                human_options=list(human_options or []),
                fix_mechanism=fix_mechanism,
            )
        )

    for role, bio in cast_bios.items():
        sn = bio.soul_name

        # 1. Runtime PersonaDb soundness block (`npc_person.issues` withholding `card` in `moonshine_app`!)
        if bio.card_withheld_at_runtime:
            hard_parts = [p.strip() for p in bio.person_issues.split(";") if p.strip() and not p.strip().endswith("(soft)")]
            target_col = "long_bio" if any(p.startswith("bio ") for p in hard_parts) else "card"
            cur_val = bio.long_bio[:200] if target_col == "long_bio" else bio.card
            add(
                severity="major",
                fix_mechanism="UPDATE_BIO",
                field=f"npc_person[{sn}].{target_col}",
                current_text=cur_val,
                problem=(
                    f"{bio.full_name} (`{role}`, `{sn}`) has non-soft `npc_person.issues` (`{'; '.join(hard_parts)}`), "
                    f"causing `PersonaDb::written_is_sound` in `moonshine_app` to withhold their freeform persona `card` at runtime."
                ),
                proposed_fix=(
                    f"Update `npc_person.{target_col}` (and `npc_card.card` if `card` changes) for `{sn}` to resolve "
                    f"`{'; '.join(hard_parts)}` — front-loading the active favour in the first half of `card` and removing any unbacked kin claim — then clear the hard entry in `npc_person.issues`."
                ),
            )

        # 2. Fixed weather words in `npc_person.card` (`person-prompt.md` rule)
        if bio.card:
            mw = CARD_WEATHER_RE.search(bio.card)
            if mw:
                add(
                    severity="minor",
                    fix_mechanism="UPDATE_BIO",
                    field=f"npc_person[{sn}].card",
                    current_text=bio.card,
                    problem=f"{bio.full_name}'s freeform `card` fixes weather/season (`{mw.group(0)}`), which fights the live game clock (`person-prompt.md`).",
                    proposed_fix=f"Rewrite `npc_person[{sn}].card` without weather/season words (`rain`, `mud`, `snow`, `winter`).",
                )

        # 3. Spoken first-person bio fields: zero-tolerance Bible bans, 1403 anachronisms, stage directions, and dashes
        spoken_bio_fields: list[tuple[str, str]] = [
            (f"npc_person[{sn}].self_account", bio.self_account),
            (f"npc_seed_answer[{sn}:about_again].text", bio.about_again),
        ]
        for idx_h, (htxt, _) in enumerate(bio.help_replies):
            spoken_bio_fields.append((f"npc_seed_answer[{sn}:help_{idx_h}].text", htxt))
        for op in bio.opinions:
            spoken_bio_fields.append((f"npc_opinion[{sn}->{op['about']}].text", op["text"]))
        for kn in bio.knowledge:
            spoken_bio_fields.append((f"npc_knowledge[{sn}:{kn['topic_key']}].text", kn["text"]))

        for bfld, btxt in spoken_bio_fields:
            if not btxt:
                continue
            m_ban = BIBLE_BANNED_TERMS_RE.search(btxt) or BIBLE_JEW_RE.search(btxt)
            if m_ban:
                add(
                    severity="major",
                    fix_mechanism="UPDATE_BIO",
                    field=bfld,
                    current_text=btxt,
                    problem=f"Spoken bio line for {bio.full_name} (`{role}`) uses Narrative Bible prohibited word `{m_ban.group(0)}`.",
                    proposed_fix="Replace `wench` with `maidservant`/`housemaid` and `varlet` with `hired hand` or specific trade.",
                )
            for pat, reason, hint in ANACHRONISM_PATTERNS:
                ma = pat.search(btxt)
                if ma:
                    add(
                        severity="minor",
                        fix_mechanism="UPDATE_BIO",
                        field=bfld,
                        current_text=btxt,
                        problem=f"Spoken bio line for {bio.full_name} (`{role}`) matched `{ma.group(0)}`: {reason}",
                        proposed_fix=hint,
                    )
                    break
            if bfld.endswith((".self_account", "about_again].text")) and DASH_RE.search(btxt):
                add(
                    severity="polish",
                    fix_mechanism="UPDATE_BIO",
                    field=bfld,
                    current_text=btxt,
                    problem=f"{bio.full_name}'s spoken `{bfld.split('.')[-1]}` contains dashes (`person-prompt.md` requires full stops or commas for TTS).",
                    proposed_fix=DASH_RE.sub(", ", btxt).replace("  ", " "),
                )
            if STAGE_DIRECTION_RE.search(btxt):
                add(
                    severity="minor",
                    fix_mechanism="UPDATE_BIO",
                    field=bfld,
                    current_text=btxt,
                    problem=f"Spoken bio line for {bio.full_name} contains inline stage directions.",
                    proposed_fix="Strip stage directions so TTS does not read them aloud.",
                )

        # 4. Routine-derived `npc_trade` vs. Bio Trade mismatch (`RECAST_NPC` or `UPDATE_BIO`)
        has_routine_override = (
            (role == "giver" and bool(db_lines.get("routine_day") or db_lines.get("routine")))
            or (role == "target" and bool(db_lines.get("routine_day_target")))
            or (bio_loader is not None and sn in bio_loader._souls_with_routine_override)
        )
        if bio.routine_trade and bio.routine_trade_why.startswith("routine:") and not has_routine_override:
            pat_tr = ROUTINE_TRADE_PATTERNS.get(bio.routine_trade.lower())
            combined_bio = f"{bio.self_account} {bio.long_bio} {bio.card}"
            if pat_tr and combined_bio.strip() and not pat_tr.search(combined_bio):
                cands = (
                    bio_loader.find_recast_candidates(
                        settlement=bio.settlement,
                        gender=bio.gender,
                        prefer_occupations=(bio.vanilla_occupation, "townsman"),
                        avoid_routine_trades=(bio.routine_trade,),
                    )
                    if bio_loader
                    else bio.recast_candidates
                )
                cand_str = f" Candidate uncast souls in {bio.settlement}: {', '.join(cands)}." if cands else ""
                add(
                    severity="minor",
                    fix_mechanism="RECAST_NPC",
                    field=f"npc_cast[{role}:{sn}]",
                    current_text=f"routine_trade={bio.routine_trade!r} ({bio.routine_trade_why}) vs self_account={bio.self_account[:120]!r}",
                    problem=(
                        f"{bio.full_name} (`{role}`, `{sn}`) performs `{bio.routine_trade_why}` animations in-game (`npc_trade='{bio.routine_trade}'`), "
                        f"but their bio and quest persona never mention `{bio.routine_trade}` work."
                    ),
                    proposed_fix=(
                        f"Either recast `{role}` off `{sn}` to a {bio.settlement} soul without `{bio.routine_trade_why}` animations"
                        f"{cand_str} Or update `{sn}`'s `npc_person` bio (and add `routine_day` during the quest) to acknowledge their current `{bio.routine_trade}` labour."
                    ),
                )

        # 5. Physical Gear / Appearance / Occupation vs. Bio & Quest Role (`RECAST_NPC`)
        occ_low = bio.vanilla_occupation.lower()
        sa_low = bio.self_account.lower()
        has_dress_override = (
            (role == "giver" and bool(db_lines.get("dress_giver")))
            or (role == "target" and bool(db_lines.get("dress_target")))
            or (bio_loader is not None and sn in bio_loader._souls_with_dress_override)
        )
        has_weapon_strip = (
            (role == "giver" and db_lines.get("strip_weapons_giver", "") not in ("", "0"))
            or (role == "target" and db_lines.get("strip_weapons_target", "") not in ("", "0"))
            or (bio_loader is not None and sn in bio_loader._souls_with_weapon_strip)
        )

        # 5a. Armed guard/soldier cast as `beat` target (`kcd2_stories.py` `ARMED` rule)
        if role == "target" and quest_kind == "beat" and not db_lines.get("counsel_soul") and occ_low in ARMED_OCCUPATIONS:
            cands = (
                bio_loader.find_recast_candidates(
                    settlement=bio.settlement,
                    gender=bio.gender,
                    prefer_occupations=("ruffian", "townsman", "villager", "varlet"),
                )
                if bio_loader
                else bio.recast_candidates
            )
            cand_str = f" Candidate uncast souls: {', '.join(cands)}." if cands else ""
            add(
                severity="major",
                fix_mechanism="RECAST_NPC",
                field=f"npc_cast[target:{sn}]",
                current_text=f"occupation={bio.vanilla_occupation!r}, weapons={bio.runtime_weapons!r}",
                problem=(
                    f"`beat` target {bio.full_name} (`{sn}`) has armed garrison occupation `{bio.vanilla_occupation}`, "
                    f"violating `kcd2_stories.py` `ARMED` rule (fist-fighting a guard/soldier triggers garrison-wide lethal aggro)."
                ),
                proposed_fix=f"Recast `target` to an uncast civilian/ruffian soul in {bio.settlement}.{cand_str}",
            )

        # 5b. Cleric or pious parish clerk visibly wearing martial sword/dagger or miner's hat
        is_clerk_or_cleric = occ_low in ("priest", "parish priest", "monk", "abbot") or bool(
            re.search(r"\b(i'm the parish clerk|as the parish clerk|i am a priest|parish priest)\b", sa_low)
        )
        effective_weapons = "" if (has_dress_override or has_weapon_strip) else bio.runtime_weapons
        has_miner_hat = (not has_dress_override) and ("miner's hat" in bio.appearance_summary.lower())
        if is_clerk_or_cleric and (effective_weapons or has_miner_hat):
            cands = (
                bio_loader.find_recast_candidates(
                    settlement=bio.settlement,
                    gender=bio.gender,
                    prefer_occupations=("priest", "parish priest", "monk", "scribe", "townsman"),
                    unarmed=True,
                )
                if bio_loader
                else bio.recast_candidates
            )
            cand_str = f" Unarmed candidate souls in {bio.settlement}: {', '.join(cands)}." if cands else ""
            add(
                severity="minor",
                fix_mechanism="RECAST_NPC",
                field=f"npc_cast[{role}:{sn}]",
                current_text=bio.appearance_summary,
                problem=(
                    f"Clerical/parish-clerk character {bio.full_name} (`{role}`, `{sn}`) visibly spawns in-game with "
                    f"`{bio.appearance_summary}` (incongruous weapon or trade headwear for their pious role)."
                ),
                proposed_fix=(
                    f"Recast `{role}` onto an unarmed clerical/burgher soul without mining headgear{cand_str} "
                    f"(or apply a `dress_target` clothing preset override)."
                ),
            )

        # 5c. First-person destitute/beggar self-account vs. wealthy burgher/noble clothing
        if bio.dress_tier in ("burgher", "noble") and not has_dress_override and FIRST_PERSON_DESTITUTE_RE.search(bio.self_account):
            cands = (
                bio_loader.find_recast_candidates(
                    settlement=bio.settlement,
                    gender=bio.gender,
                    prefer_occupations=("beggar", "refugee", "villager", "varlet"),
                )
                if bio_loader
                else []
            )
            cand_str = f" Candidate poorer souls: {', '.join(cands)}." if cands else ""
            add(
                severity="minor",
                fix_mechanism="RECAST_NPC",
                field=f"npc_cast[{role}:{sn}]",
                current_text=f"dress_tier={bio.dress_tier} (~{bio.runtime_price:.0f}g) vs self_account={bio.self_account[:120]!r}",
                problem=(
                    f"{bio.full_name} (`{role}`, `{sn}`) describes themselves as destitute in `self_account`, "
                    f"but their KCD2 body wears `{bio.dress_tier}` clothing (`{bio.appearance_summary}`, violating `person-prompt.md` Rule #8)."
                ),
                proposed_fix=f"Recast `{role}` to a `beggar`/`labourer`-tier soul in {bio.settlement}{cand_str} or update `self_account` to match their `{bio.dress_tier}` attire.",
            )

    return issues
