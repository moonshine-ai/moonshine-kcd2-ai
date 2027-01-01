# Bohemian Ambient Wildlife Plan (`moonshine_wildlife`)

Living design and implementation roadmap for expanding *Talk to Anyone*'s ambient Central Bohemian fauna beyond butterflies and moths (`moonshine_butterflies.lua`).

---

## 1. Goals & Design Principles

1. **1403 Central Bohemian Authenticity:**
   - Every species must be historically native to the Polabí, Vrchlice, Kutná Hora (*Kuttenberg*), Sedletz, and Bohemian Paradise (*Trosky*) regions ca. 1403.
   - Exclude post-medieval arrivals and modern range expansions — e.g. **no** North American Grey Squirrel (*Sciurus carolinensis*), and **no** Wasp Spider (*Argiope bruennichi*, which expanded into Bohemia only in the 1980s–1990s).
2. **Shared Performance Budget (`Moonshine.ambientPool`):**
   - All ambient creatures (butterflies, moths, dragonflies, frogs, salamanders, snakes, lizards, hedgehogs, squirrels, glow-worms) register through `Moonshine.RegisterAmbientEntity` (`mod/assets/pak/Scripts/mods/moonshine_butterflies.lua`).
   - Hard global cap of **`Moonshine.ambientMaxEntities = 5`** active 3D wildlife entities near the player at any time; spawning a closer priority creature smoothly fades out and removes the furthest unprotected entity over `0.45 s` (`M.StartAmbientFadeOut`).
   - All small wildlife entities disable CryEngine shadow-map casting via **both** `MTL_FLAG_NOSHADOW` (`0x20`) in `.mtl` and 2-arg `ent:RenderShadow(false, 0)` + `SetFlags(ENTITY_FLAG_CASTSHADOW, 2)` (`M.BflyDisableWorldShadows` — never 1-arg `ent:RenderShadow(false)`, which sets `ERF_CASTSHADOWMAPS` ON in `WHGame.dll` `0x37cc5dc`).
3. **Complementary Weather, Time-of-Day & Biome Niches:**
   - **Sunny meadows & gardens (day):** Butterflies (`moonshine_butterflies.lua`).
   - **Streams, rivers & fishponds (day):** Dragonflies, damselflies, basking pond frogs, and semi-aquatic grass snakes (detected dynamically via `AI.IsPointInWaterRegion` / `Moonshine.StickWaterDepth` + `StickShoreline`).
   - **Rainy & damp forest paths (all day):** Fire salamanders and common toads — filling the rainy-weather window when butterflies, moths, and dragonflies take shelter.
   - **Sun-warmed rocks, shrines & walls (midday):** Sand lizards and basking grass snakes / slow worms.
   - **Dusk villages & dark nights:** Nocturnal moths around torches/lanterns, hedgehogs snuffling along village fences, and midsummer glow-worms along dark woodland streams.
   - **Mature oak, beech & pine woods (day):** Eurasian red squirrels (rufous and dark Bohemian morphs) foraging near indexed tree trunks.
4. **Open-Access Reference Textures & Two-Position Visual QA:**
   - Derive species textures from CC0 / CC BY 4.0 museum entomology/zoology photography via [GBIF](https://www.gbif.org/) (recording catalog numbers, links, and modification notices in `README.md`), paired with clean procedural/licensed low-poly rigs compiled through headless Blender 4.3 + `BCry` + `rc.exe` and `scripts/kcd2_body_anim.py`.
   - Every visual milestone must pass LuaJIT harness tests (`scripts/build_mod.sh`) **and** two-position grounded screenshot verification (`pos1` context view + `pos2` orthogonal close-up, `.agents/skills/kcd2-quest-mechanics/SKILL.md` §3.C).

---

## 2. Existing KCD2 Baseline (Local `Tables.pak` & `atl_triggers.tsv` Audit)

- **Shipped visual animals:** Horses, cattle, sheep, pigs, dogs/wolves, hares, red/roe deer, wild boar, hens, cats, ravens/birds, boid rats (`b_rat_idle`/`b_rat_scared`), and bats (`a_o_netopyr_idle`/`a_o_netopyr_scared`).
- **Shipped audio with no visual counterpart:**
  - Pond frog choruses: `a_l_frogs01`..`a_l_frogs05` (`event:/world/AAA/other/frogs_01..05`).
  - Water splashes: `f_n_water_ground_splash` (`event:/foleys/npc/water/...`).
  - Ambient insect loops: `a_l_garden_insects_loop`, `a_l_bees_amb`.
- **Completely absent visually in vanilla KCD2:** Dragonflies/damselflies, frogs/toads/salamanders, snakes/lizards, spiders/webs, hedgehogs, squirrels, and glow-worms.

---

## 3. Phased Implementation Roadmap

### Phase 1 — Waterside & Rainy-Weather Fauna (`Scripts/mods/moonshine_wildlife.lua`)

#### Phase 1A: Dragonflies & Damselflies (Odonata) — *Implemented*
- **Species:**
  1. **Beautiful Demoiselle (*Calopteryx virgo*, *motýlice obecná*):** Metallic emerald-blue body (`48 mm` length, `62 mm` span) with broad, iridescent cobalt-blue wings (`odonata_demoiselle.skin`). Folds wings upright over its back at rest (`demoiselle_perch.caf`) and flutters over shaded brooks.
  2. **Emperor Dragonfly (*Anax imperator*, *šídlo královské*):** Sky-blue abdomen (`76 mm` length, `102 mm` span), apple-green thorax, and crystal-clear veined hyaline wings (`odonata_dragonfly.skin`). Holds all four wings flat/horizontal at rest (`dragonfly_perch.caf`), skims `20–45 cm` over ponds, hovers dead-still (`odonata_hover.caf`), and executes crisp `90°` snap-turns.
  3. **Broad-Bodied Chaser (*Libellula depressa*, *vážka ploská*):** Flattened powder-blue abdomen (`44 mm` length, `74 mm` span) with dark amber-brown triangular wing-base patches (`odonata_dragonfly.skin`); darts out from shoreline perches and returns to guard territory.
- **Technical architecture:**
  - Dedicated `moonshine_odonata.chr` skeleton (head, thorax, segmented abdomen, tucked raptorial legs, and 4 independent fore/hind wing chains) + 4 `.caf` clips (`odonata_fly_dart.caf`, `odonata_hover.caf`, `dragonfly_perch.caf`, `demoiselle_perch.caf`).
  - Real-time water discovery via `Moonshine.StickWaterDepth(pt)` (`AI.IsPointInWaterRegion`) scanning `2.5–15 m` around Henry; perches on waterside blooms/reeds or hovers/skims directly over `waterZ`.

#### Phase 1B: Pond Frogs & Rainy-Weather Fire Salamanders (Amphibia) — *Archived (`archive/amphibians-reptiles-hedgehogs-glowworms`)*

- Deferred from this release and preserved on `archive/amphibians-reptiles-hedgehogs-glowworms`.

---

### Phase 2 — Sunny Banks, Rocks & Stone Walls (Reptilia) — *Archived (`archive/amphibians-reptiles-hedgehogs-glowworms`)*

- Deferred from this release and preserved on `archive/amphibians-reptiles-hedgehogs-glowworms` (Grass Snake, Slow Worm, European Adder, Sand Lizard, Wall Lizard).

---

### Phase 3 — Eaves, Hedgerows & Cellars (Arachnida) — *Archived (`archive/spiders-and-webs`)*

- Deferred from this release and preserved in full on git branch `archive/spiders-and-webs` (Cross Orb-Weaver, Barn/Cellar Funnel-Weaver, 8 gossamer web variations, and prebaked world web index).

---

### Phase 4 — Woodland Canopies — *Implemented (Squirrels); Hedgehogs & Glow-Worms Archived (`archive/amphibians-reptiles-hedgehogs-glowworms`)*

1. **Eurasian Red Squirrel (*Sciurus vulgaris*, *veverka obecná*):**
   - Commercial rigged `moonshine_squirrel.chr` (`animated3d` Squirrel_A3 + procedural ear tufts), supporting both rufous (`red_squirrel`, 65%) and native Bohemian dark morphs (`dark_squirrel`, 35%).
   - Dynamic vertical trunk discovery (`M.WlifeFindTreeTrunk`) drives a return-to-foraging loop: `sq_forage` (`squirrel_eat`/`squirrel_idle`) -> `sq_bound` (`squirrel_run` to trunk base within `1.0 m`) -> `sq_climb` -> `sq_peek` (waits on trunk until Henry backs `>= 2.2 m` away for 10 s) -> `sq_descend` -> `sq_return` -> `sq_forage`.
2. **Hedgehogs & Midsummer Glow-Worms:** Preserved on `archive/amphibians-reptiles-hedgehogs-glowworms`.

---

## 4. Module & File Layout

```
mod/
  WILDLIFE_PLAN.md                                         # This plan
  assets/pak/
    Scripts/mods/moonshine_wildlife.lua                    # Modular runtime spawner & state machines (Phases 1A–4)
    Objects/characters/animals/moonshine_odonata/          # Phase 1A Odonata (.chr, .chrparams, .skin, .cdf, .mtl, .dds)
    Objects/characters/animals/moonshine_amphibian/        # Phase 1B Frogs & Fire Salamander
    Objects/characters/animals/moonshine_reptile/          # Phase 2 Grass Snake, Slow Worm, Adder, Sand & Wall Lizards
    Objects/characters/animals/moonshine_mammal/           # Phase 4 Hedgehog, Red/Dark Squirrels & Glow-Worm CGF
    Animations/animals/moonshine_{odonata,amphibian,reptile,mammal}/  # Compiled .caf clips
  harness/
    wildlife_cases.lua                                     # LuaJIT unit tests across all phases
tools/
  build_odonata_rigs_wl1.py                                # Headless Blender 4.3 + BCry Odonata rig builder
  build_odonata_anims.py                                   # Loose .caf & .chrparams builder for moonshine_odonata
  odonata_textures.py                                      # CC specimen/atlas texture & vein-normal builder
  build_wildlife_rigs_wl1.py                               # Headless Blender 4.3 + BCry Phases 1B–4 rig/CGF exporter
  build_wildlife_anims.py                                  # Roll-independent .caf compiler for Phases 1B–4
  wildlife_textures.py                                     # Phases 1B–4 .tif/.mtl/.cdf builder (commercial + CC0 refs)
```
