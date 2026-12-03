# Moonshine AI for KCD2 — Agent Workflow & Project Rules

## Repository Layout & Boundaries

- **`moonshine-kcd2-ai` (this repo)** builds and integrates:
  - `mod/`: `kcd2modgen` deterministic `.pak` generator (`mod/src/emit.cpp` emits Lua), hand-authored pak overrides (`mod/assets/pak/`), and the LuaJIT test harness (`mod/harness/`). See `mod/NPC_ORDERS.md` for direct Lua NPC movement, animations, and couple dancing (`Moonshine.NpcOrder`, `Moonshine.NpcDanceWithPlayer`), and `.agents/skills/kcd2-quest-mechanics/SKILL.md` for the standardized cookbook of reusable quest primitives (clues, Look-At/Examine, self-talk, decals, hidden markers, waiting cuts, NPC summoning/doubles, clothing/props, and audio) — **always consult and update it when implementing or fixing quest mechanics**.
  - `app/`: C++20 companion engine (`moonshine_app`) and native WebView2/WKWebView GUI (`app/gui/`).
  - `installer/`: Windows Inno Setup staging (`Stage.ps1`), publishing (`publish.py`), and verifiers.
  - `cloud/bug-reports/`: Cloudflare Worker + R2 bug report receiver (`reports.moonshine.ai`).
  - `scripts/`: build, fetch, release, and `wl1`/`wl2` deploy scripts.
- **Data repo (`../moonshine-voice-characters`)** owns character/quest generation, design journals, and `quest-design/scripts/`. This repo consumes pinned drops via `data/DROP` and `tools/assemble_db.py` — do not hand-edit assembled SQLite outputs.
- **Submodule note:** `app/vendor/llama.cpp` is patched at CMake configure time from `app/vendor/patches/`, so `git status` will normally show modified files inside `app/vendor/llama.cpp`. Do not discard or commit those submodule changes unless explicitly updating patches.

## Build & Test Loop (Local, Mac)

- **Mod build + Lua parse + LuaJIT harness tests:**
  ```sh
  scripts/build_mod.sh /tmp/moonshine_names_out
  ```
- **App build + C++ unit tests:**
  ```sh
  cmake -S app -B app/build && cmake --build app/build -j8 && app/build/moonshine_tests
  ```
- Always run the relevant local test suite (`build_mod.sh` for `mod/` changes, `moonshine_tests` for `app/` changes) before deploying or committing.

## Remote Windows Testing & Deploy (`wl1`, `wl2`)

- **Fast dev deploy + launch on `wl1` (or `wl2`):**
  ```sh
  scripts/start-moonshine-on-wl1.sh --no-drop          # code/mod change only (~1 min)
  scripts/start-moonshine-on-wl1.sh                    # includes data drop from ../moonshine-voice-characters
  scripts/start-moonshine-on-wl1.sh wl2 --no-drop      # target wl2
  ```
- **Windows OpenSSH PowerShell quirk:** When piping multi-line PowerShell to `wl1`/`wl2` over SSH, use `scripts/ps_stdin.sh <host>` instead of raw `ssh <host> powershell -Command -`, which can hang on EOF or drop trailing blocks.
- **Releases:** `scripts/release.sh` packages whatever `release/mod/moonshine_names` is on the build host and verifies `inputs.sha256`; run `scripts/deploy_wl1.sh` after any `mod/` change before releasing.

## Standing Note & Review Conventions

- **`bugs.txt` (repo root):** Top-level quest sections use `# <Quest Name>`. User bug notes are prefixed with `User:`. When diagnosing or fixing an item, reply directly beneath the note with details of the fix.
- **Inline quest script notes (`../moonshine-voice-characters/data/kcd2/quest-design/scripts/*.md` and `scripts/roads/*.md`):**
  - `User:` lines and `Agent:` replies are harvested and preserved across re-exports by `scripts/script_notes.py` until manually deleted by the user.
  - When asked to review notes without editing quest data, write concise `Agent:` replies directly under each `User:` note.

## KCD2 Mod Invariants

- `<kcd_version>` in `mod.manifest` must match `wh_sys_version` (`1.5.*`, not `1.5`).
- `.pak` entries must be stored uncompressed with no ZIP extra fields (`mod/src/pak.cpp`).
- Localization XML (`Localization/text__moonshine_names.xml`) must be UTF-8 with **no BOM** and **no XML declaration**.
- Direct NPC movement/animation orders route through the `switch:teleportRequest` sentinel (`shouldUseWuidPosition = false`, `positionWuid = npc.this.id`) on `mrkev` (`mod/assets/pak/AI/npc/basic/switch/`).
