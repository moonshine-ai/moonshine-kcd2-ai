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

#### Phase 1B: Pond Frogs & Rainy-Weather Fire Salamanders (Amphibia)
- **Species:**
  1. **Edible Green Water Frog (*Pelophylax kl. esculentus*, *skokan zelený*):** Bright grass-green with dark spots and pale dorsal stripe (`75 mm`). Sits along pond/stream shorelines (`Moonshine.StickShoreline`) with pulsing throat sac (`frog_idle.caf`); when Henry approaches within `3.8 m`, leaps along a ballistic arc (`frog_jump.caf`) into `depth >= 0.22 m` water, triggers a splash, and dives/fades beneath `waterZ`.
  2. **Fire Salamander (*Salamandra salamandra*, *mlok skvrnitý*):** Glossy black with vivid yellow blotches (`165 mm`). Spawns **specifically during or shortly after rain** (`rain > 0.005` or damp forest shade) on woodland paths and Trosky ravines, walking with a slow 10-bone lateral gait (`salamander_walk.caf`).

---

### Phase 2 — Sunny Banks, Rocks & Stone Walls (Reptilia)

#### Grass Snakes (*Natrix natrix*) & Variants
- **Species on shared `moonshine_snake.chr` (16-bone spine + jaw/forked tongue):**
  1. **Grass Snake (*Natrix natrix*, *užovka obojková*):** Olive-slate (`85 cm`) with cream-yellow and black neck collar; basks coiled near pond banks, ditches, and farmstead compost heaps (`snake_coil_bask.caf` with periodic tongue flick). Startles into sinusoidal slither (`snake_slither.caf`) into reeds or **swims across `waterZ`** (`snake_swim.caf` with head elevated `2.5 cm`).
  2. **Slow Worm (*Anguis fragilis*, *slepýš křehký*):** Smooth bronze-copper legless lizard (`38 cm`, `0.45×` scale) on woodland tracks.
  3. **European Adder (*Vipera berus*, *zmije obecná*):** Stockier grey/brown with dark dorsal zigzag (`58 cm`) on sunny rocky/heather clearings in Trosky.
- **Slope conformity:** Two-point (`head` + `tail`, `~0.55 m` baseline) `Physics.RayWorldIntersection` raycast aligns root pitch and roll to uneven pond banks so neither head nor tail clips or floats.

#### Sand Lizards (*Lacerta agilis* — *Ještěrka obecná*)
- Emerald-flanked breeding males and brown-patterned females (`18 cm`) aligned to sunny rock, stone-wall, woodpile, and wayside-shrine surface normals; idle head-bobs + rapid `2.0 m/s` crevice dart when approached within `3.0 m`.

---

### Phase 3 — Eaves, Hedgerows & Cellars (Arachnida)

1. **Cross Orb-Weaver (*Araneus diadematus*, *křižák obecný*) & Four-Spot Orb-Weaver (*A. quadratus*):**
   - Paired **gossamer radial orb-web alpha quad** + `35 mm` spider anchored under cottage eaves, porch posts, window corners, and hedgerow gaps (`moonshine_spider.chr`, 8-leg tetrapod gait).
   - Catches morning sun and lantern light at eye level; retreats rapidly up a radial silk thread into the eave if Henry steps within `1.0 m` or waves a torch.
2. **Barn & Cellar Funnel-Weavers (*Tegenaria domestica* / *Eratigena atrica*, *pokoutník domácí / tmavý*):**
   - Wall-normal aligned (`hit.normal`) on stone cellar walls, silver-mine adits, and barn timbers; freezes briefly in torchlight before scurrying into a mortar joint/corner and fading out.

---

### Phase 4 — Dusk Gardens, Woodland Canopies & Night Woods

1. **Northern White-Breasted Hedgehog (*Erinaceus roumanicus*, *ježek východní*):**
   - Forages along village fences, orchards, and gardens at dusk/night (`hedgehog_waddle.caf`).
   - **Stationary startle defense:** Curls into a breathing spiny ball (`hedgehog_curl.caf`) when Henry or Mutt comes within `2.8 m`, uncurling once the player moves away — avoiding complex obstacle pathfinding.
2. **Eurasian Red Squirrel (*Sciurus vulgaris*, *veverka obecná*):**
   - Both rufous-red and native Bohemian dark chocolate-brown/black morphs (`~35%`) with white bellies and ear tufts.
   - Offline `terrain.pak` tree-trunk extractor indexes `(x, y, z, radius)` of mature oak, beech, and pine trunks.
   - Scoped 3-state loop: **(1) ground nut-nibbling near trunk base -> (2) 2–3 bounding hops to trunk when approached within `8 m` -> (3) helical climb up cylindrical bark (`z = 0.2 -> 4.5 m`) with one pause to peek/flick tail before fading into canopy foliage** (no fragile branch-to-branch jumping).
3. **Midsummer Glow-Worms (*Phausis splendidula* / *Lampyris noctiluca*, *svatojánská muška*):**
   - Soft steady chartreuse-gold emissive points (`Illum` glow, zero dynamic shadow/light cost) drifting slowly above damp dark woodland edges and brooks away from town torches.

---

## 4. Module & File Layout

```
mod/
  WILDLIFE_PLAN.md                                         # This plan
  assets/pak/
    Scripts/mods/moonshine_wildlife.lua                    # Modular runtime spawner & state machines
    Objects/characters/animals/moonshine_odonata/          # Phase 1A Odonata (.chr, .chrparams, .skin, .cdf, .mtl, .dds)
    Animations/animals/moonshine_odonata/                  # Phase 1A .caf clips
  harness/
    wildlife_cases.lua                                     # LuaJIT unit tests for moonshine_wildlife.lua
tools/
  build_odonata_rigs_wl1.py                                # Headless Blender 4.3 + BCry + rc.exe Odonata rig/DDS builder
  build_odonata_anims.py                                   # Loose .caf & .chrparams builder for moonshine_odonata
  odonata_textures.py                                      # CC specimen/atlas texture & vein-normal builder
```
