# Arimaddana: Rise of Pagan — Game Design Document

> **Working Title:** Arimaddana: Rise of Pagan *(Arimaddanapura — classical name of Pagan)*  
> **Genre:** 3D Open-World Historical Action-Adventure  
> **Engine:** Unreal Engine 5.6+ (World Partition, Nanite, Lumen)  
> **Setting:** First Pagan (Bagan) Dynasty under King Anawrahta (Burmese: Anawyahta, r. 1044–1077 CE), **1056–1060 CE**  
> **Target Platforms:** PC (Windows), PlayStation 5, Xbox Series X|S  
> **Target Rating:** ESRB M (17+) / PEGI 16–18 *(Historical warfare, palace intrigue, and melee combat with strict non-violence inside religious sanctuaries)*

---

## 1. Elevator Pitch

Set across an atmospheric **1056–1060 CE** open-world recreation of the Pagan plains along the Irrawaddy River, **Arimaddana: Rise of Pagan** blends the sweeping historical immersion of *Ghost of Tsushima* and *Assassin's Creed* with dual-protagonist storytelling and systemic notoriety. Players alternate between **Nga Pyi**, a Pagan-born horse-trader's son and river smuggler recruited as a royal scout, and **Mi Thaw**, a Mon scribe and intelligence courier from Thaton caught between warring kingdoms. Witness King Anawrahta transform a regional city-state into the First Burmese Empire—from the arrival of Shin Arahan and the 1057 campaign against Thaton to the raising of gleaming white-stucco pagodas and irrigation weirs at Kyaukse.

---

## 2. Core Design Pillars

1. **A Living 11th-Century Capital**  
   Far fewer brick temples dot the plains than in later centuries; instead, fresh white-stuccoed stupas with gilded finials shine above teak *pyatthat* palace roofs, bamboo artisan quarters, toddy-palm groves, scrub forest, and flooded rice paddies.
2. **Dual Protagonists & Two Sides of Conquest**  
   Swap between Pagan scout **Nga Pyi** and Mon scribe-spy **Mi Thaw** to experience both the ambition of Anawrahta's rising court and the cultural pride of Thaton's scholars and artisans.
3. **Land, River & Rooftop Traversal**  
   Ride nimble Burmese ponies and creaking ox carts, command armored war elephants in key battles and late-game progression, paddle dugout canoes and royal war barges down the Irrawaddy, and scale city walls, timber rooftops, bamboo scaffolding, and tall toddy palms—while strictly respecting sacred stupas.
4. **Sacred Sanctuaries & Cultural Dignity**  
   Pagoda compounds and monasteries are absolute non-combat zones. Crossing a sacred threshold automatically removes footwear, sheaths weapons, halts mounts outside, and clears active pursuit—honoring living Burmese and Mon Buddhist traditions.

---

## 3. Core Gameplay Loop

```mermaid
flowchart TD
    A["Explore 8x8 km Pagan Plain, River & Hills"] --> B["Take Royal Scout Orders, Guild Work, or Story Leads"]
    B --> C{"Choose Protagonist & Approach"}
    C -->|Nga Pyi: Scout, Horse & River| D["Mounted Pursuit, Palm Climbing, Melee & Barge Raids"]
    C -->|Mi Thaw: Scribe, Stealth & Intrigue| E["Palm-Leaf Decryption, Disguises, Rooftop Infiltration"]
    D --> F["Earn Silver Kyat-tha, Rice/Cloth Trade & Faction Trust"]
    E --> F
    F --> G{"Royal Alarm Triggered?"}
    G -->|Town Watch or Guards Alerted| H["Blend into Market Crowds, Tall Rice Fields, or Enter Sanctuary"]
    G -->|Clean Extraction| I["Return to Camp / Workshop / Scribe Quarters"]
    H --> I
    I --> J["Upgrade Dha, Bows, Mount Tack & Advance World Construction"]
    J --> A
```

---

## 4. Gameplay Systems

### 4.1 On-Foot Movement & Period Climbing
- **Locomotion:** Walk (`450 cm/s`), sprint (`750 cm/s`), dodge-roll, crouch-stealth in tall grass and rice paddies, and swim across river shallows.
- **Climbing Surfaces:** Scale earthen city ramparts, Tharabar Gate masonry ledges, wooden *pyatthat* eaves, bamboo construction scaffolding around growing monuments like Shwezigon, and tall toddy palms using traditional toddy-tapper climbing notches and woven loops.
- **Sacred Climbing Restriction:** Enshrined stupas and consecrated Buddha sanctuaries are **never** climbable out of respect for sacred architecture.

### 4.2 Mounts & River Vessels

| Category | Mount / Vessel | Role & Handling | Availability |
| :--- | :--- | :--- | :--- |
| **Land Mount** | **Burmese Pony** | Fast, agile upland mount suited to narrow paths, scrubland, and mounted scouting | Available early (Nga Pyi's starter mount) |
| **Land Cart** | **Two-Wheel Ox Cart** | Slow, sturdy wooden cargo transport carrying rice sacks, timber, or hidden passengers | Market & village roads |
| **Heavy Mount** | **War Elephant (with Howdah)** | Towering battle mount capable of smashing timber barricades and intimidating patrols | Story sieges & late-game royal unlock |
| **River Craft** | **Dugout Canoe** | Quiet single- or two-person carved log boat for sneaking along reed banks | Early access along river landings |
| **River Cargo** | **Merchant Bamboo Raft / Boat** | Broad river vessel used for smuggling and trade runs between Lokananda and Nyaung-U | River ports & side jobs |
| **River Warship** | **Paddled Royal War Barge** | Multi-oar sleek warship with gilded prow for Irrawaddy blockades and boarding actions | Mid-to-late campaign |

### 4.3 Melee, Ranged & Unarmed Combat
- **Swords (*Dha* & Straight Blades):** Straight single-handed swords (seen in early Pahtothamya/Abeyadana murals) alongside curved *dha* blades; timed parries, stance breaks, and tempered hilt customization.
- **Polearms, Shock & Defense:** Long spears, halberds, heavy maces/clubs, and hide or lacquered shields for mounted skirmishes and holding narrow gatehouse chokepoints.
- **Period Armor:** Guards and warriors wear metallic chest and shoulder plates (*pa-le-kwe*) strapped for tropical agility, while horsemen bind tightly wrapped cloth torso sashes for protection and saddle grip.
- **Recurve & Bamboo Bow:** Silent long-range hunting and watchtower takedowns using standard, whistling-signal, or fire-tipped siege arrows.
- **Unarmed *Lethwei*-Style Fighting & Concealed Dagger:** Knee strikes, elbow clinches, and non-lethal knockouts for Nga Pyi; swift shadow strikes and palm-leaf distraction throws for Mi Thaw.

### 4.4 Royal Alarm Notoriety System (`UWantedLevelComponent`, Levels 1–5)
1. **Level 1 — Town Watch:** Foot watchmen and market wardens investigate thefts, brawls, or trespassing.
2. **Level 2 — Mounted Guards:** Horseback garrison scouts patrol main roads between Tharabar Gate, Nyaung-U, and Myinkaba.
3. **Level 3 — Paladin-Led Squad:** Veteran royal retainers coordinate flank sweeps and blockade river ferries.
4. **Level 4 — Gates Closed & War Elephants:** City gates drop heavy timber bars and armored war elephants deploy onto major avenues.
5. **Level 5 — Royal Manhunt:** Full mobilization across land trails and Irrawaddy war barges until the threat vanishes.
- **Cooling Off:** Break sightlines by blending into bustling bazaar crowds or dense rice fields, swap into clean traveling clothes/disguises, or step peacefully into any consecrated monastery or pagoda sanctuary (`ATempleSite`).

### 4.5 Economy, Trade & Society
- **Silver Bullion & Barter:** Measured in uncoined **silver weights (*kyat* / *kyat-tha* and smaller *pe*)** calibrated to historical epigraphic prices (e.g., ~**0.5 *kyat*** per basket of paddy rice, **1–20 *kyats*** per *pe* of farmland depending on proximity to Pagan), paired with physical barter in Kyaukse rice, dried fish, woven cloth, sesame oil, and lacquerware.
- **Social Tiers:** NPCs reflect the three documented strata of Pagan society—***ahmudan*** (hereditary crown service personnel), ***athi*** (tax-paying free commoners), and ***kywan*** (institutional dependents, including tax-exempt ***hpaya-kywan*** sanctuary attendants).
- **Spending:** Commissioning better *dha* and straight-sword blades, *pa-le-kwe* armor, horse tack, bowstrings, herbal remedies, bribing gate wardens, or funding workshop crafts.

### 4.6 Palm-Leaf Journal & Woven Cloth Map UI
Replacing any modern HUD overlay, opening the menu unfolds:
- **Palm-Leaf Manuscript (*Pei-za*):** Records active quests, historical codex notes, faction standing, and Mi Thaw's translated Mon/Pali ciphers.
- **Hand-Painted Cloth Map:** Displays Pagan's plain, regional ferry landings, known *nat* shrines, and dynamic scouting markers sketched in ink and vermilion pigment.

### 4.7 Day/Night Cycle, Seasons & NPC Schedules
- **48-Minute World Clock (`ADayNightManager`):** Starts at **06:00 AM** sunrise over the Irrawaddy mist.
- **Three Classical Seasons:**
  - *Cool/Dry Season:* Crisp golden light, bustling palace festivals, peak construction at Shwezigon.
  - *Hot Season:* Shimmering midday dust haze along unpaved trails; river sandbars emerge cleanly.
  - *Monsoon Season:* Heavy tropical rains swell the Irrawaddy, flood paddy dikes, and muffle footsteps for stealth.
- **NPC Daily Schedules (`ABaganNPC`):** Dawn monks walking silent alms rounds; midday market bartering; afternoon royal court audiences; dusk oil-lamp lighting along city ramparts.

### 4.8 Photo Mode, Side Activities, Progression & Saves
- **Vantage Composition Mode:** Freeze the frame to compose painterly scenes along riverbanks, viewing hills, or court halls.
- **Skills & Progression:** Separate skill trees for **Nga Pyi** (Horsemanship, *Dha* Mastery, *Lethwei* Clinch, Toddy-Tapper Agility) and **Mi Thaw** (Mon Ciphering, Crowd Disguise, Bow Precision, Herbalism).
- **Save System:** Automatic saves at campfires, river landings, and mission milestones; manual saves anytime outside active combat or Royal Alarm chases.

### 4.9 Technical Targets & Instanced Campaign Regions
- **UE5 Architecture:** World Partition streaming across the 8×8 km plain, Nanite for whitewashed stucco relief and carved teak *pyatthat* timberwork, Lumen for sunlit stucco bounce and oil-lamp interiors, HLODs for distant hilltop shrines, and PCG to populate lush scrub, forest, and toddy palms.
- **Instanced Campaign Regions:** Two large off-map campaign spaces load seamlessly for major story chapters: **Thaton** (the fortified southern Mon capital during the 1057 siege) and **Kyaukse** (the fertile eastern river valley where Anawrahta's stone irrigation weirs and canals are engineered).

---

## 5. Documentation Index

- **Deep History & Historiography:** [HistoricalReference.md](HistoricalReference.md)
- **World & Regions:** [MapDesign.md](MapDesign.md)
- **Characters & Historical Figures:** [Characters.md](Characters.md)
- **Story Campaign & Side Activities:** [Missions.md](Missions.md)
- **Cultural & Historical Guidelines:** [CulturalGuidelines.md](CulturalGuidelines.md)
- **Art Direction & Concept Gallery:** [ConceptArt.md](ConceptArt.md)
- **Asset Production Inventory:** [AssetList.md](AssetList.md)
- **Unreal Engine 5 Setup Guide:** [UnrealSetupGuide.md](UnrealSetupGuide.md)
