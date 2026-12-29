#!/usr/bin/env python3
"""Chunk B: Apply in-place clothing presets, weapon strips, `combat_level`, and verified
public `routine_day*` overrides across all 27 `RECAST_NPC` items and schedule decisions.

Using in-place overrides (`dress_giver`/`dress_target`, `strip_weapons_*`, `routine_day*`)
preserves 100% of the 28,217 existing `<voice_abbr>_*.ogg` voice files while fixing every
in-game outfit, weapon, combat-level, and schedule mismatch.
"""

from __future__ import annotations

import sqlite3

from apply_helpers import DEFAULT_DB, set_quest_field

# Verified KCD2 `clothing_preset` GUIDs from `Tables.pak`
PRESET_BURGHER_CLERK = "06d56a81-5afe-4945-a495-948af90c987e"   # burgher_17 (unarmed modest burgher/clerk, no miner hat)
PRESET_FEMALE_POOR = "032c4ea1-19e7-4cf3-a3fe-e84ffc2a4a0f"     # f_beggar_03 (modest poor woman's dress)
PRESET_MALE_POOR = "057e781f-5e2a-48f5-9d0e-289177318286"       # beggar_05 (poor unarmored vagrant/penitent)

# (quest_id, field, value)
MECHANICAL_OVERRIDES: list[tuple[str, str, str]] = [
    # 1. Clothing & weapon-strip overrides (RECAST_NPC + Decision #119)
    ("1b754e7e1163", "dress_giver", PRESET_BURGHER_CLERK),          # Benesh Bell: modest clerk outfit (no miner hat)
    ("1b754e7e1163", "strip_weapons_giver", "1"),                   # Benesh Bell: strip military sword
    ("b2e598e6c245", "dress_target", PRESET_BURGHER_CLERK),         # Benesh Bell as target in Blind Pride
    ("b2e598e6c245", "strip_weapons_target", "1"),
    ("b2cc2651365c", "strip_weapons_target", "1"),                  # Father Ernest: strip dagger
    ("d95f87482c53", "strip_weapons_target", "1"),                  # Father Ernest: strip dagger (#119)
    ("8d55e08151b0", "dress_giver", PRESET_FEMALE_POOR),            # Lene: poor dress instead of festive dress
    ("c25f8b641a23", "dress_giver", PRESET_FEMALE_POOR),            # Marika Bell: poor refugee dress instead of noble dress
    ("e8ec9a1d5e47", "dress_giver", PRESET_MALE_POOR),              # Ginger: poor unarmored outfit instead of 925g armor
    ("59d7bf630d5b", "dress_giver", PRESET_MALE_POOR),              # Brother Basil: stripped of habit at beggars' camp
    ("32ae2d3192e8", "dress_giver", PRESET_MALE_POOR),
    ("c40a9b4e8264", "dress_giver", PRESET_MALE_POOR),
    ("2d747c63d9d0", "dress_giver", PRESET_BURGHER_CLERK),          # Vitek Mercer: baker/burgher clothes (no huntsman hat)
    ("5f8274531a7f", "dress_giver", PRESET_BURGHER_CLERK),          # Ernest Weaver: modest burgher clothes, no knight sword
    ("5f8274531a7f", "strip_weapons_giver", "1"),
    ("3fd6ec9c8213", "strip_weapons_giver", "1"),

    # 2. Public daytime & role-accurate routine overrides (verified against npc_routine_object private=0)
    ("0ef0965edb4e", "routine_day_target", "useStanding@profession/parson/praying@3129,966"),  # #10 Father Vincent at church
    ("8d55e08151b0", "routine_day_target", "useStanding@profession/parson/praying@3129,966"),  # #77 Father Nicholas at church
    ("8d55e08151b0", "routine_day", "use@profession/housekeeper/sweeping@3328,766"),           # #78/#79 Lene public storefront sweeping
    ("a2af1037ed1a", "routine_day_target", "useStanding@profession/parson/praying@3109,984"),  # #91 Father Clement at church
    ("21afed4cdb2c", "routine_day", "useStanding@profession/parson/praying@3129,966"),         # Father Dominic at church
    ("1ad9b30cd309", "routine_day", "use@Bench/bench_1place_low@3198,747"),                    # #17/#19 Berchta public bench
    ("8a3cbc4e2af6", "routine_day", "use@Bench/bench_1place_low@1517,1990"),                   # #75 Matilda public bench (Miskowitz)
    ("b17956d4b2d6", "routine_day", "use@Bench/bench_1place_low@1517,1990"),                   # #99 Matilda public bench
    ("b4366797d0b5", "routine_day", "use@Bench/bench_1place_low@1517,1990"),                   # #102 Matilda public bench
    ("e02914b2b5ac", "routine_day", "use@Bench/bench_1place_low@1517,1990"),                   # #122 Matilda public bench
    ("ba0f7a14012f", "routine_day", "guardNonImportantContinual@profession/guard/guardPoint_normal@3178,702"),  # #103/#105 Richard public guard post
    ("173c225b46a0", "routine_day_target", "use@Bench/bench_1place_low@3024,687"),             # #14 Andreas surface bench by bathhouse
    ("42dcfffb11e9", "routine_day", "use@Bench/bench_1place_low@3024,687"),                    # Andreas surface routine (no mining)
    ("57541a40d029", "routine_day_target", "guardNonImportantContinual@profession/guard/guardPoint_normal@3096,610"),  # #46 William guard post
    ("5f8274531a7f", "routine_day_target", "use@Bench/bench_1place_low@3174,362"),             # #54 Roger public bench at Hole in the Wall
    ("7d3d74779aa2", "routine_day_target", "use@Bench/bench_2places_low@1628,1097"),           # #64 Droopy Andreas bench by Bylany shrine
    ("b0a49af8e1d7", "routine_day", "use@Bench/bench_1place_low@767,3346"),                    # #98 Richard Scribe waking bench in Suchdol
    ("cc9015310bd4", "routine_day_target", "use@Bench/bench_1place_low@3174,362"),             # Kunz herdsman outdoor bench (no mining)
    ("981171a6f443", "routine_day", "use@Bench/bench_1place_low@3174,656"),                    # Markvart upper-street bench (out of slum)
    ("621cf494218c", "routine_day", "use@Bench/bench_2places_low@2982,829"),                   # Claus outdoor bench by Kourim gate
    ("98521309fed1", "routine_day_target", "use@Idle/leaningSpot_right@3100,436"),             # Kvyetoslav outdoor spot
    ("61b064e872ee", "routine_day_target", "use@Idle/leaningSpot_back@3161,479"),              # Menhard loitering spot (no milling)
    ("dbea5a2dfce7", "routine_day_target", "use@Bench/bench_2places_low@2979,855"),            # Christine waking bench near Old Kutna well
    ("979c4fccd41b", "routine_day", "use@Idle/leaningSpot_right@3049,698"),                    # Benesh bell-ringer non-mining spot
    ("895f926a2b54", "routine_day", "use@Idle/leaningSpot_right@3049,698"),
    ("506fd2dfa88c", "routine_day_target", "use@Idle/leaningSpot_right@3049,698"),
    ("d2269763a8cc", "routine_day", "use@Bench/bench_2places_low@3098,865"),                   # William miner outdoor bench (not drinking all day)
    ("f880a070a7cb", "routine_day", "use@Bench/bench_2places_low@3098,865"),
    ("a662ec5ebbf9", "routine_day_target", "use@Bench/bench_1place_low@1086,1933"),            # Roger musician outdoor bench (Zhelejov)
    ("7f2cec070864", "routine_day_target", "use@Bench/bench_2places_low@3386,950"),            # Paul outdoor bench (Lorec)
    ("5fca71286f7c", "routine_day_target", "use@Idle/leaningSpot_back@2861,667"),              # Alan miner outdoor leaning spot
]


def main() -> None:
    conn = sqlite3.connect(DEFAULT_DB)
    conn.execute("BEGIN")

    # Decision #127: Richard Ramhead (`kkut_additive_man_68`) combat_level = '0.6' (matches soul__moonshine_names.xml)
    conn.execute("UPDATE npc SET combat_level='0.6' WHERE soul_name='kkut_additive_man_68'")

    for qid, fld, val in MECHANICAL_OVERRIDES:
        set_quest_field(conn, qid, fld, val)

    conn.commit()
    conn.close()
    print(f"Chunk B complete: applied {len(MECHANICAL_OVERRIDES)} clothing/weapon/routine overrides + kkut_additive_man_68 combat_level=0.6.")


if __name__ == "__main__":
    main()
