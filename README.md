# Arimaddana: Rise of Pagan

**Arimaddana: Rise of Pagan** is a 3D open-world historical action-adventure game concept and **Unreal Engine 5 (C++)** gameplay framework set in **1056–1060 CE** during the founding reign of **King Anawrahta (Anawyahta, r. 1044–1077 CE)** of the First Pagan (Bagan) Empire. Blending *Ghost of Tsushima* / *Assassin's Creed*-style swordplay, stealth, and vertical traversal with dual-protagonist storytelling and systemic notoriety, players alternate between Pagan scout **Nga Pyi** and Mon scribe-spy **Mi Thaw** across the capital **Arimaddanapura**, the Irrawaddy River, Thaton, and Kyaukse.

> **Engine verification pending.** The branch includes the five core gameplay phases, source tables, an editor bootstrap and eight Unreal automation tests. UE 5.6 compilation, asset generation and editor automation require an engine installation. See the [setup and verification guide](Docs/UnrealSetupGuide.md).

---

## Folder Map

```text
BaganOpenWorld/
├── README.md
├── .gitignore
├── BaganOpenWorld.uproject
├── Config/
│   ├── DefaultEditor.ini
│   ├── DefaultEngine.ini              # Lumen, Nanite, VSM & BaganGameMode defaults
│   ├── DefaultGame.ini
│   └── DefaultInput.ini               # Enhanced Input classes
├── Source/
│   ├── BaganOpenWorld.Target.cs
│   ├── BaganOpenWorldEditor.Target.cs
│   └── BaganOpenWorld/
│       ├── BaganOpenWorld.Build.cs
│       ├── BaganOpenWorld.h / .cpp
│       ├── Public/                    # Runtime gameplay, UI, subsystems and row schemas
│       └── Private/
├── Content/DataSources/               # Four UTF-8 campaign, trade and codex tables
├── Tools/                             # Editor bootstrap and portable verification
├── Docs/
│   ├── HistoricalReference.md       # Deep historiography: chronicles vs. epigraphy & archaeology
│   ├── GameDesignDocument.md          # 1056-1060 CE loop, combat, mounts, Royal Alarm, UI
│   ├── MapDesign.md                   # 8x8 km Pagan plain, evolving shrines, Thaton & Kyaukse
│   ├── Characters.md                  # Nga Pyi, Mi Thaw, Anawrahta, Paladins & factions
│   ├── Missions.md                    # 3-act 15-mission campaign + 10 period side activities
│   ├── CulturalGuidelines.md          # Sanctuary rules, chronicle vs. archaeology, exclusions
│   ├── ConceptArt.md                  # White-stucco/teak palette & 1057 CE gallery
│   ├── AssetList.md                   # Prioritized 3D, mount, boat, audio & VFX inventory
│   ├── UnrealSetupGuide.md            # UE 5.6+ compile steps, class diagram & mount/water setup
│   └── CodexImplementationPrompt.md   # 5-phase engineering prompt for Codex implementation
└── Art/
    └── Concept/                       # 6 11th-century PNGs + _archive_modern/
```

---

## Documentation Index

- **[Deep Historical Reference](Docs/HistoricalReference.md)** — Full historiography (chronicles vs. Luce, Than Tun, Michael Aung-Thwin, Bob Hudson, Pichard, Stadtner), 1044–1297 dynastic arc, bullion prices, *ahmudan*/*athi*/*kywan*, and 11th-century murals.
- **[Game Design Document](Docs/GameDesignDocument.md)** — Elevator pitch, pillars, core loop, climbing, mounts & river craft, *dha*/bow/*lethwei* combat, 5-tier Royal Alarm, silver *kyat-tha* economy, palm-leaf journal, and instanced campaign regions.
- **[Map Design](Docs/MapDesign.md)** — Arimaddanapura (Walled City), Nyaung-U, Myinkaba, Lokananda, Eastern Plains & Tuyin Taung, Irrawaddy River, West Bank (Tant Kyi Taung), Mount Popa, instanced Thaton & Kyaukse, and era-valid monuments.
- **[Characters & Historical Figures](Docs/Characters.md)** — Dual protagonists (Nga Pyi & Mi Thaw), King Anawrahta, Shin Arahan, the Four Paladins, King Manuha, Prince Sawlu, *nat*-legend figures, fictional antagonist Lord Thuriya Kyaw, and nuanced Ari & Mon factions.
- **[Missions & Side Activities](Docs/Missions.md)** — 3-act 15-mission campaign (1056 Pagan intrigue, 1057 Siege of Thaton, 1058–1060 Kyaukse/Lokananda/Shwesandaw) plus 10 period side activities.
- **[Cultural & Historical Guidelines](Docs/CulturalGuidelines.md)** — Sacred non-combat sanctuaries, non-climbable enshrined stupas, chronicle vs. scholarly dates, dignified Mon & Ari depictions, and deliberately excluded later monuments.
- **[Concept Art](Docs/ConceptArt.md)** — Fresh white-stucco, gilded finial, and teakwood color palette with 6 generated 11th-century illustrations.
- **[Asset List](Docs/AssetList.md)** — P0/P1/P2 asset breakdown across teak/stucco architecture, mounts, river vessels, weapons, audio, and Niagara VFX.
- **[Unreal Setup Guide](Docs/UnrealSetupGuide.md)** — Toolchain install, Visual Studio build instructions, updated C++ class diagram, landscape density tips, and mount/water setup.
- **[Codex Implementation Prompt](Docs/CodexImplementationPrompt.md)** — 5-phase C++, AI, mounts/boats, economy, UI, and test implementation specification for Codex.

---

## Quick Start

1. Install **Unreal Engine 5.6+** and **Visual Studio 2022** (*Game development with C++* workload).
2. Right-click **`BaganOpenWorld.uproject`** → **Generate Visual Studio project files**.
3. Open `BaganOpenWorld.sln` and build **`Development Editor | Win64`**.
4. Run `Tools/SetupEditorAssets.py` in the editor twice. Select `BP_BaganGameMode`, place a PlayerStart, one clock, a temple and interaction sites in a walkable level.
5. Run `python Tools/VerifyCore.py` for static checks and the **BaganOpenWorld** suite in the editor. The setup guide gives the build and automation commands, complete class inventory, row types, controls, asset counts and map assignments.

### Gameplay systems

| Runtime entry point | What it drives |
| --- | --- |
| Character input and overlap events | Combat, vitals, climbing, protagonist snapshots, sanctuary truce, journal and HUD |
| Mount and canoe interaction | Possession, rider stamina, ground or river movement, safe dismount and shore selection |
| Guard sight, cover and clock | Five Royal Alarm tiers, crowd blending, social roles, daily activity and seasonal recovery |
| Mission offers, objectives and merchants | M01–M15, ten side activities, one-time kyat and pe credits, real item transactions and milestone-driven landmarks |
| Save and load | Both heroes, equipped assets, mission and item ledgers, time, season, phase, flags and rider state |

The editor generates the input assets, data assets, tables and five configured Blueprints. Level composition, mission encounter staging, character and mount art, navigation, collision, shore points, stage meshes and final widget layouts remain designer assignments. The runtime relationships and the responsibilities of every class are listed in the [Unreal setup guide](Docs/UnrealSetupGuide.md#runtime-ownership).


---

## Development Roadmap

1. **Milestone 1 — Vertical Slice (Walled City & Tharabar Gate, 1056 CE):**  
   Playable `BP_BaganCharacter` exploring Arimaddanapura's wooden streets, Tharabar Gate, and Bupaya sanctuary (`ATempleSite`), 48-minute `ADayNightManager` sunrise, Burmese pony riding, *dha* melee prototype, and Mission M01.
2. **Milestone 2 — Southern Expedition (Thaton Campaign & River Warfare, 1057 CE):**  
   Instanced Thaton siege region, paddled royal war barges (`UE Water`), armored war elephant gate breach, Mi Thaw stealth/scriptorium infiltration, and 5-tier Royal Alarm escalation (`UWantedLevelComponent`).
3. **Milestone 3 — Rise of Pagan (Full Plain, Kyaukse & Mount Popa, 1058–1060+ CE):**  
   Full 8×8 km World Partition streaming, Shwesandaw & Lokananda world progression, Shwezigon scaffolding stages, Myinkaba artisan settlement, Kyaukse weir defense, and Mount Popa *nat* pilgrimage expansion.
