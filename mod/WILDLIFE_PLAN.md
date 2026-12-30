# Bohemian Ambient Wildlife Plan (`moonshine_wildlife`)

Living design and implementation roadmap for expanding *Talk to Anyone*'s ambient Central Bohemian fauna beyond butterflies and moths (`moonshine_butterflies.lua`).

---

## 1. Goals & Design Principles

1. **1403 Central Bohemian Authenticity:**
   - Every species must be historically native to the Polabí, Vrchlice, Kutná Hora (*Kuttenberg*), Sedletz, and Bohemian Paradise (*Trosky*) regions ca. 1403.
   - Exclude post-medieval arrivals and modern range expansions — e.g. **no** North American Grey Squirrel (*Sciurus carolinensis*), and **no** Wasp Spider (*Argiope bruennichi*, which expanded into Bohemia only in the 1980s–1990s).
2. **Shared Performance Budget (`Moonshine.ambientPool`):**
   - All ambient creatures (butterflies, moths, dragonflies, frogs, salamanders, snakes, lizards, spiders, hedgehogs, squirrels, glow-worms) register through `Moonshine.RegisterAmbientEntity` (`mod/assets/pak/Scripts/mods/moonshine_butterflies.lua`).
   - Hard global cap of **`Moonshine.ambientMaxEntities = 5`** active 3D wildlife entities near the player at any time; spawning a closer priority creature smoothly fades out and removes the furthest unprotected entity over `0.45 s` (`M.StartAmbientFadeOut`).
   - All small wildlife entities disable CryEngine shadow-map casting via **both** `MTL_FLAG_NOSHADOW` (`0x20`) in `.mtl` and 2-arg `ent:RenderShadow(false, 0)` + `SetFlags(ENTITY_FLAG_CASTSHADOW, 2)` (`M.BflyDisableWorldShadows` — never 1-arg `ent:RenderShadow(false)`, which sets `ERF_CASTSHADOWMAPS` ON in `WHGame.dll` `0x37cc5dc`).
3. **Complementary Weather, Time-of-Day & Biome Niches:**
   - **Sunny meadows & gardens (day):** Butterflies (`moonshine_butterflies.lua`).
   - **Streams, rivers & fishponds (day):** Dragonflies, damselflies, basking pond frogs, and semi-aquatic grass snakes (detected dynamically via `AI.IsPointInWaterRegion` / `Moonshine.StickWaterDepth` + `StickShoreline`).
   - **Rainy & damp forest paths (all day):** Fire salamanders and common toads — filling the rainy-weather window when butterflies, moths, and dragonflies take shelter.
   - **Sun-warmed rocks, shrines & walls (midday):** Sand lizards and basking grass snakes / slow worms.
   - **Cottage eaves, hedgerows, cellars & mines:** Orb-weaver spiders on radial webs outdoors; house/funnel-weaver spiders on stone walls underground.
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

#### Phase 1B: Pond Frogs & Rainy-Weather Fire Salamanders (Amphibia) — *Implemented*
- **Species:**
  1. **Edible Green Water Frog (*Pelophylax kl. esculentus*, *skokan zelený*) & Marsh Frog (*P. ridibundus*):** Commercial rigged `moonshine_frog.chr` (`cg-bob` Animated Frog). Sits along pond/stream shorelines (`Moonshine.StickShoreline`, `frog_idle.caf`) with occasional `a_l_frogs01..04` croaks; when Henry approaches within `3.6 m` (or sprints/draws weapon within `5.2 m`), leaps along a ballistic arc (`frog_jump.caf`) into `depth >= 0.20 m` water, triggers `f_n_water_ground_splash`, and dives/fades beneath `waterZ`.
  2. **Fire Salamander (*Salamandra salamandra*, *mlok skvrnitý*):** Commercial rigged `moonshine_salamander.chr` (`snowmuffin` Salamandra_LOD2). Spawns **specifically during rain** (`rain > 0.005`) or damp early-morning/dusk shaded paths, walking along two-point terrain-aligned slopes (`salamander_walk.caf` <-> `salamander_idle.caf`).

---

### Phase 2 — Sunny Banks, Rocks & Stone Walls (Reptilia) — *Implemented*

#### Grass Snakes (*Natrix natrix*), Slow Worms & European Adders
- **Species on commercial rigged `moonshine_natrix.chr` & `moonshine_vipera.chr` (`snowmuffin`):**
  1. **Grass Snake (*Natrix natrix*, *užovka obojková*):** Olive-slate (`77 cm`) with cream-yellow and black neck collar; basks near pond banks (`natrix_idle.caf`), startles into slither (`natrix_slither.caf`), and **swims smoothly across `waterZ`** when entering water (`StickWaterDepth > 0.08`).
  2. **Slow Worm (*Anguis fragilis*, *slepýš křehký*):** Smooth bronze-copper morph (`0.50×` scale on `moonshine_natrix.chr`) on woodland tracks.
  3. **European Adder (*Vipera berus*, *zmije obecná*):** Stockier grey/brown with dark dorsal zigzag (`58 cm`, `moonshine_vipera.chr`) on sunny rocky/dry clearings.
- **Slope conformity:** Two-point `M.WlifeGroundPose` raycast aligns root pitch and roll to uneven banks so neither head nor tail clips or floats.

#### Sand Lizards (*Lacerta agilis*) & Wall Lizards (*Podarcis muralis*)
- Commercial rigged `moonshine_lizard.chr` (`snowmuffin` Podarcis_muralis_LOD2) textured for both emerald-flanked breeding-male Bohemian Sand Lizards (`sand_lizard`, `1.08×`) and mottled Common Wall Lizards (`wall_lizard`, `1.0×`); alternates `lizard_idle.caf` with quick repositions and darts away at `~1.8 m/s` when approached within `2.8 m`.

---

### Phase 3 — Eaves, Hedgerows & Cellars (Arachnida) — *Implemented*

1. **Cross Orb-Weaver (*Araneus diadematus*, *křižák obecný*):**
   - Paired gossamer radial orb-web (`moonshine_orb_web.cgf`) + 25-bone `moonshine_spider.chr` (`spider_orb.skin`, CC0 GBIF `6195603252`) suspended head-down at the hub under outdoor eaves, posts, and hedgerows (`M.WlifeFindSpiderSpot`); retreats rapidly up the web (`spider_walk.caf`) if Henry steps within `1.05 m` or draws a weapon.
2. **Barn & Cellar Funnel-Weaver (*Tegenaria domestica*, *pokoutník domácí*):**
   - Wall-normal aligned via `M.WlifeAnglesFromBasis` (`spider_funnel.skin`, CC0 GBIF `6130363489`/`6185215906`), active **indoors / cellars / barns** as well as shaded exterior stone walls; scurries along the wall plane when approached within `1.85 m`.

---

### Phase 4 — Dusk Gardens, Woodland Canopies & Night Woods — *Implemented*

1. **Northern White-Breasted Hedgehog (*Erinaceus roumanicus*, *ježek východní*):**
   - Commercial rigged `moonshine_hedgehog.chr` (`katerynabondarenko`). Forages at dusk and night (`hedgehog_walk.caf`) and curls defensively (`hedgehog_curl.caf` -> `hedgehog_ball_idle.caf`) whenever Henry or Mutt comes within `2.8 m`, uncurling once clear (`> 4.8 m`).
2. **Eurasian Red Squirrel (*Sciurus vulgaris*, *veverka obecná*):**
   - Commercial rigged `moonshine_squirrel.chr` (`animated3d` Squirrel_A3 + procedural ear tufts), supporting both rufous (`red_squirrel`, 65%) and native Bohemian dark morphs (`dark_squirrel`, 35%).
   - Dynamic vertical trunk discovery (`M.WlifeFindTreeTrunk`) drives a 3-state loop: `sq_forage` (`squirrel_eat`/`squirrel_idle`) -> `sq_bound` (`squirrel_run` to trunk base within `6.5 m`) -> `sq_climb` (aligned vertically up the bark via `WlifeAnglesFromBasis`, pausing once at `~2.6 m` to peek before fading into the canopy).
3. **Midsummer Glow-Worms (*Lampyris noctiluca*, *svatojánská muška*):**
   - Emissive segmented `moonshine_glowworm.cgf` (`SubMtl2` chartreuse `560 nm` glow) + subtle non-shadow `0.35 m` point light (`nCastShadows = 0`) along dark night brooks away from town torches.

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
    Objects/characters/animals/moonshine_spider/           # Phase 3 Cross Orb-Weaver, Funnel-Weaver & Orb-Web CGF
    Objects/characters/animals/moonshine_mammal/           # Phase 4 Hedgehog, Red/Dark Squirrels & Glow-Worm CGF
    Animations/animals/moonshine_{odonata,amphibian,reptile,spider,mammal}/  # Compiled .caf clips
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
