# Codex Implementation Prompt — Arimaddana: Rise of Pagan (UE5 C++)

You are a Senior Unreal Engine 5 (C++) Gameplay & Systems Engineer working in the repository `TeddyQyuon/Arimaddana-Rise-of-Pagan` (project root: `BaganOpenWorld.uproject`, primary C++ module: `BaganOpenWorld`, targeting **Unreal Engine 5.6+** / stable UE 5.4–5.7 C++ APIs).

---

## 1. Mandatory Context Reading (Read First)

Before writing any code, read these files in order so every class, enum, mechanic, and piece of lore aligns with the project:
1. `README.md`
2. `Docs/GameDesignDocument.md`
3. `Docs/HistoricalReference.md`
4. `Docs/MapDesign.md`
5. `Docs/Characters.md`
6. `Docs/Missions.md`
7. `Docs/CulturalGuidelines.md`
8. `Docs/UnrealSetupGuide.md`
9. All existing headers in `Source/BaganOpenWorld/Public/` and `Source/BaganOpenWorld/BaganOpenWorld.Build.cs`.

---

## 2. Existing Codebase Baseline (Do Not Break Public APIs)

The starter project currently defines:
- `ABaganGameMode` (`BaganGameMode.h/.cpp`)
- `ABaganCharacter` (`BaganCharacter.h/.cpp`) — Enhanced Input (`MoveAction`, `LookAction`, `JumpAction`, `SprintAction`, `InteractAction`), camera boom, sphere-trace `Interact()`, `bInSacredZone`, `SetInSacredZone(bool)`, `IsInSacredZone()`, `CanUseCombat()`, `GetWantedComponent()`
- `IBaganInteractable` (`BaganInteractable.h/.cpp`) — `BlueprintNativeEvent` `Interact(AActor* InstigatorActor)` and `GetInteractPrompt() const`
- `ATempleSite` (`TempleSite.h/.cpp`) — sacred overlap box calling `SetInSacredZone` and `UWantedLevelComponent::ClearHeat()`, broadcasting `OnTempleInfo`
- `UWantedLevelComponent` (`WantedLevelComponent.h/.cpp`) — 0–5 Royal Alarm heat, patrol sighting pause (`SetSeenByPatrol`), cooldown decay, `OnWantedLevelChanged`
- `ADayNightManager` (`DayNightManager.h/.cpp`) — 24h clock starting at `6.0` (48-min default day), `Sun` pitch rotation, `IsNight()`, `SetTimeOfDay`, `GetCurrentHour`, `OnHourChanged`
- `UBaganMissionData` (`BaganMissionData.h/.cpp`) — `EBaganRegion` (`WalledCity`, `NyaungU`, `Myinkaba`, `Lokananda`, `EasternPlains`, `Irrawaddy`, `WestBank`, `MountPopa`, `Thaton`, `Kyaukse`), `MissionId`, `Title`, `Description`, `CashReward` (silver *kyat-tha*), `PrerequisiteMissions`
- `UMissionSubsystem` (`MissionSubsystem.h/.cpp`) — `StartMission`, `CompleteMission`, `IsMissionCompleted`, `CanStartMission`, `CompletedMissions`, `ActiveMission`, `PlayerCash`, `OnMissionStarted`, `OnMissionCompleted`
- `ABaganNPC` (`BaganNPC.h/.cpp`) — `ENPCRole` (`Merchant`, `Monk`, `Farmer`, `Artisan`, `RoyalGuard`, `Noble`), `SchedulePoints`, `AAIController::MoveToLocation` patrol cycling

Preserve backward compatibility with these existing classes and extend them cleanly.

---

## 3. Hard Historical, Cultural & Engineering Guardrails

1. **Strict 1056–1060 CE Setting (First Pagan Dynasty under King Anawrahta):**
   - Zero modern objects, UI metaphors, or post-Anawrahta monuments in code, data tables, strings, or comments.
   - Do not reference modern vehicles, phones, police, tourists, or post-Anawrahta temples (Ananda, Thatbyinnyu, Dhammayangyi, Sulamani, Htilominlo, Gawdawpalin, Mingalazedi, Mahabodhi) anywhere in gameplay code or in-world content.
   - Use period terminology: silver weights (*kyat* / *pe*), *dha* & straight single-handed swords, spears, halberds, maces, *pa-le-kwe* plate armor, wrapped cavalry torso sashes, *pei-za* palm-leaf manuscripts, *ahmudan* / *athi* / *hpaya-kywan* social strata, *arañ* (*araññavāsī*) forest monks, and *Royal Alarm* notoriety.
2. **Sacred Sanctuary Enforcement (Non-Negotiable):**
   - Inside `ATempleSite` (`bInSacredZone == true`): block all weapon drawing, melee, ranged, bow aiming, stealth takedowns, sprinting, jumping, and mount entry.
   - `ENPCRole::Monk` actors must never be valid combat targets, lock-on candidates, or take damage (enforce in C++ damage and targeting filters).
   - Enshrined stupas must never be climbable (enforce via a dedicated actor tag or interface check such as `Bagan.NoClimb.EnshrinedStupa`).
3. **Unreal Engine 5 C++ Standards:**
   - Never fabricate or write binary `.uasset` or `.umap` files manually. Put all logic in clean C++, DataTable-importable CSV/JSON under `Content/DataSources/`, and Unreal Editor Python scripts under `Tools/`.
   - Every `UCLASS` / `USTRUCT` / `UINTERFACE` header must use `BAGANOPENWORLD_API`, `GENERATED_BODY()`, forward declarations where possible, and keep `#include "<ClassName>.generated.h"` as the **final** `#include`.
   - Use `TObjectPtr<>` for `UObject` member properties, clean `UPROPERTY` / `UFUNCTION` specifiers suitable for Blueprint designers, and avoid deprecated UE4 APIs.
   - Keep `Source/BaganOpenWorld/BaganOpenWorld.Build.cs` dependencies accurate whenever adding modules (e.g., `GameplayTags`, `NavigationSystem`, `Slate`, `SlateCore`).

---

## 4. Phased Implementation Plan

Implement the game architecture across 5 clear phases. Deliver clean, modular C++ with doc comments, Blueprint hooks, and Unreal Automation Tests.

### Phase 1 — Dual Protagonists, Stamina & Period Combat
- **Dual Protagonist System (`UProtagonistSubsystem : UGameInstanceSubsystem` & `EBaganProtagonistId`):**
  - Support switching between **Nga Pyi** (Scout/Horseman: bonus mounted stamina, toddy-palm climb speed, *lethwei* unarmed damage) and **Mi Thaw** (Mon Scribe-Spy: faster crowd stealth decay, palm-leaf cipher interaction, stealth dagger multiplier, bow precision).
  - Persist each protagonist's active world transform, health, stamina, equipped gear, and inventory when switching; block switching during active combat or high Royal Alarm unless mission-scripted.
- **Health, Stamina & Dry-Season Heat (`UBaganVitalsComponent : UActorComponent`):**
  - Health, Stamina (drain on sprint, climb, dodge, melee; faster recovery in shade/water or via herbal/food items), and `TakeBaganDamage` rejecting damage if attacker is inside a sacred zone or victim is `ENPCRole::Monk`.
- **Period Combat (`UBaganCombatComponent : UActorComponent` & `UBaganWeaponData : UPrimaryDataAsset`):**
  - Weapon types (`EBaganWeaponType`): `UnarmedLethwei`, `StraightSword`, `CurvedDha`, `Spear`, `Halberd`, `Mace`, `RecurveBow`, `ConcealedDagger`.
  - Armor mitigation (`EBaganArmorTier`: `Cloth`, `WrappedSash`, `PaLeKwePlate`).
  - Light/heavy melee swing traces, timed parry window (staggering attackers), dodge-roll with brief i-frames, bow draw/release projectile or line trace, and crouch stealth takedowns.
  - Strictly gate all offensive actions on `ABaganCharacter::CanUseCombat()`; automatically sheathe weapons when `SetInSacredZone(true)` fires.
- Extend `ABaganCharacter` with Enhanced Input actions for `AttackAction`, `ParryAction`, `DodgeAction`, `CrouchAction`, `SwitchProtagonistAction`, and `ToggleJournalAction`.

### Phase 2 — Period Climbing, Mounts & River Craft
- **Climbing Component (`UBaganClimbingComponent : UActorComponent`):**
  - Detect climbable surfaces (`EBaganClimbSurface`: `CityWall`, `TimberRoof`, `BambooScaffold`, `ToddyPalm`) via forward/upward traces and surface tags.
  - Explicitly reject any actor tagged `Bagan.NoClimb.EnshrinedStupa` or implementing `ATempleSite` sanctum protection.
  - Apply Nga Pyi's toddy-tapper speed bonus on `ToddyPalm` and `BambooScaffold` surfaces; consume stamina per second.
- **Mount System (`ABaganMountPawn : APawn`, `IBaganInteractable`):**
  - Support `EBaganMountType`: `BurmesePony`, `OxCart`, `WarElephant`.
  - Mount/dismount flow via `IBaganInteractable::Interact` swapping `APlayerController` possession cleanly, attaching rider mesh to a mount socket, and automatically halting/preventing entry into `ATempleSite` sacred zones.
  - Per-mount movement tuning: Pony (agile gallop/turn), OxCart (slow steady cargo slots), WarElephant (heavy charge capable of smashing actors tagged `Bagan.DestructibleBarricade`, unlocked via story flag).
- **River Craft (`ABaganBoatPawn : APawn`, `IBaganInteractable`):**
  - Support `EBaganBoatType`: `DugoutCanoe`, `MerchantRaft`, `RoyalWarBarge`.
  - Water-plane thrust, rudder steering, current drift vector (configurable for Irrawaddy flow & Monsoon multiplier), and boarding/disembarking at river landings.

### Phase 3 — Royal Alarm Escalation, Guard AI & Living World Schedules
- **Royal Alarm Manager (`URoyalAlarmSubsystem : UWorldSubsystem`):**
  - Listen to player's `UWantedLevelComponent::OnWantedLevelChanged` and coordinate the 5 escalation tiers:
    1. Town Watch foot investigation
    2. Mounted garrison patrols
    3. Paladin-led pursuit squad
    4. City gate lockdown signals (`OnCityGatesLockdownChanged`) & War Elephant deployment triggers
    5. Province-wide Royal Manhunt (land + river barge patrol alert)
  - Support stealth concealment zones (`AStealthHideZone : AActor` for market crowds and tall rice fields) and disguise clothing resets (`ClearHeat` / accelerated decay).
- **NPC Social Strata & Dynamic Schedules (`ABaganNPC` + `ABaganGuardController : AAIController`):**
  - Add `ESocialStratum` (`Ahmudan`, `Athi`, `HpayaKywan`, `Monastic`, `Nobility`) to `ABaganNPC`.
  - Upgrade `ABaganNPC` schedules to hourly blocks (`FNPCScheduleSlot { int32 StartHour; FVector TargetLocation; FName ActivityTag; }`) bound to `ADayNightManager::OnHourChanged` (e.g., 06:00 monk alms rounds, 09:00 market barter, 14:00 court/field work, 19:00 dusk lamps).
  - Implement `ABaganGuardController` with perception/sightline updates feeding `UWantedLevelComponent::SetSeenByPatrol(bool)` and non-lethal/lethal pursuit states.

### Phase 4 — Silver Bullion Economy, World Evolution, Save System & Journal UI Base
- **Economy & Inventory (`UBaganEconomySubsystem : UGameInstanceSubsystem`, `UBaganItemData : UPrimaryDataAsset`):**
  - Currency in silver weights (`int64 SilverPe`, where `1 kyat = 16 pe` plus formatted display helpers in *kyat* and *pe*), integrated cleanly with `UMissionSubsystem` rewards.
  - Inventory & barter trade supporting historical goods (Kyaukse rice baskets at ~0.5 *kyat*, dried fish, sesame oil, woven cloth, lacquerware, palm-leaf manuscripts, herbal poultices, weapons/armor).
- **World Evolution (`UWorldStateSubsystem : UGameInstanceSubsystem`):**
  - Track campaign era stages (`EBaganWorldPhase`: `Act1_1056_PaganWalls`, `Act2_1057_ThatonExpedition`, `Act3_1058_ShwesandawRising`, `Act3_1059_LokanandaPort`, `Epilogue_1060_MyinkabaMonQuarter`).
  - Broadcast `OnWorldPhaseChanged` so placed world actors (`AEvolvingLandmarkActor : AActor`) swap visible stage meshes/scaffolding (e.g., Shwezigon foundation → rising bamboo scaffolding; Shwesandaw terraced construction; Myinkaba Nanpaya/Manuha late-game emergence).
- **Save & Load (`UBaganSaveGame : USaveGame`, `UBaganSaveSubsystem : UGameInstanceSubsystem`):**
  - Serialize completed/active missions, silver bullion & inventory, active protagonist & transforms, `TimeOfDay`, `EBaganSeason` (`CoolDry`, `Hot`, `Monsoon`), and `EBaganWorldPhase`.
  - Block manual saving during active combat or when `GetWantedStars() > 0`.
- **Palm-Leaf Journal & Cloth Map C++ Widget Bases (`UPalmLeafJournalWidget : UUserWidget`, `UBaganHUDWidget : UUserWidget`):**
  - Clean `BindWidgetOptional` C++ base classes exposing active/available missions, codex entries (distinguishing *"Chronicle Tradition"* vs. *"Archaeology & Epigraphy"*), silver balance, protagonist state, Royal Alarm stars, and sacred-zone indicator so Blueprint UMG designers can style them cleanly.

### Phase 5 — Data Sources, Editor Python Bootstrap & Automated Verification
- **Structured Data Sources (`Content/DataSources/`):**
  - Create CSV/JSON DataTable sources for all **15 main story missions (M01–M15)** from `Docs/Missions.md`, **10 side activities**, **period items/weapons/prices** calibrated to `Docs/HistoricalReference.md`, and **historical codex entries** (clearly qualifying chronicle dates).
- **Unreal Editor Python Setup Script (`Tools/SetupEditorAssets.py`):**
  - Write a clean `unreal` Python API script runnable inside UE 5.6 Editor to auto-create Enhanced Input Actions (`IA_*`), `IMC_Default`, `UBaganMissionData` assets from CSV, and baseline Blueprint wrappers (`BP_BaganCharacter`, `BP_BaganGameMode`, `BP_TempleSite`).
- **Automated Tests (`Source/BaganOpenWorld/Private/Tests/BaganCoreTests.cpp`):**
  - Write `IMPLEMENT_SIMPLE_AUTOMATION_TEST` suites covering:
    1. Sacred zone blocks combat, sprint, and jump, and clears Royal Alarm heat.
    2. Monks (`ENPCRole::Monk`) cannot take damage or be targeted.
    3. Enshrined stupa tag blocks climbing.
    4. `UMissionSubsystem` prerequisite chaining and silver reward payouts.
    5. `UBaganEconomySubsystem` silver weight conversion and buy/sell validation.
    6. `UWorldStateSubsystem` phase progression broadcasts.
- Update `Docs/UnrealSetupGuide.md` with any new classes, input actions, plugins, and `Tools/SetupEditorAssets.py` instructions.

---

## 5. Execution & Verification Requirements

- Work incrementally on clean feature branches or logical commits per phase.
- If Unreal Engine / `UnrealBuildTool` is installed in your environment:
  - Compile `BaganOpenWorldEditor Win64 Development` after every phase and fix all compiler/UHT warnings and errors.
  - Run the Automation Tests via `UnrealEditor-Cmd.exe` and report pass/fail results.
- If Unreal Engine is NOT installed in your environment:
  - Explicitly state that compilation was not run.
  - Run automated static checks before finishing each phase:
    1. Validate `BaganOpenWorld.uproject` JSON.
    2. Verify every header in `Public/` has a matching `.cpp` in `Private/`, includes `<Name>.generated.h` as its **last** `#include`, uses `GENERATED_BODY()`, and exports with `BAGANOPENWORLD_API`.
    3. Verify every `UPROPERTY` / `UFUNCTION` macro syntax, forward declaration, `#include`, and `Build.cs` module dependency is valid for UE 5.6.
    4. Run an anachronism scan over `Source/` and `Content/DataSources/` to confirm zero modern terms or post-Anawrahta monuments leaked into in-world content.
- Summarize files created/modified, design decisions, and any manual Unreal Editor asset steps remaining.
