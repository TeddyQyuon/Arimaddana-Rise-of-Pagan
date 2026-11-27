# Running Arimaddana in Unreal Engine 5.6

The repository contains runtime C++, campaign source tables and an editor bootstrap. A fresh checkout needs a compiled editor module, generated content and a level. The engineering targets are single-player and the campaign years 1056–1060 CE.

## Build the editor target

Install UE 5.6 with Win64 platform support, Visual Studio 2022 with **Game development with C++**, MSVC v143 and a Windows SDK supported by your engine installation. Generate project files from `BaganOpenWorld.uproject`. In PowerShell at the repository root, set the engine location and run the build.

```powershell
$ue = "C:\Program Files\Epic Games\UE_5.6\Engine"
$project = (Resolve-Path .\BaganOpenWorld.uproject).Path
& "$ue\Build\BatchFiles\Build.bat" BaganOpenWorldEditor Win64 Development "-Project=$project" -WaitMutex
if ($LASTEXITCODE -ne 0) { throw "Editor target build failed" }
```

The equivalent IDE configuration is **Development Editor | Win64**. On Linux with Epic’s matching toolchain use `Engine/Build/BatchFiles/Linux/Build.sh BaganOpenWorldEditor Linux Development <absolute-project-path>`. Enhanced Input and UMG are runtime dependencies. The project enables Python Editor Script Plugin and Editor Scripting Utilities for editor targets.

## Generate the managed assets

Close Play in Editor. From the editor’s **Tools → Execute Python Script**, select `Tools/SetupEditorAssets.py`. Alternatively run two separate editor processes to exercise package persistence.

```powershell
$cmd = "$ue\Binaries\Win64\UnrealEditor-Cmd.exe"
$bootstrap = (Resolve-Path .\Tools\SetupEditorAssets.py).Path
1..2 | ForEach-Object {
    & $cmd $project -run=pythonscript "-script=$bootstrap" -unattended -nop4 -NullRHI -stdout -FullStdOutLogOutput
    if ($LASTEXITCODE -ne 0) { throw "Bootstrap run $_ failed" }
}
```

Each run should print `Bagan bootstrap complete`. Inspect the Output Log for script errors and import warnings. The script checks imported row keys and the prerequisite arrays exported by Unreal. It checks generated Blueprint defaults after compilation. For an idempotence check, verify the same asset paths and counts after reopening the editor, and exactly one mapping for each managed action/key pair. Adding a different key for a designer binding survives a rerun. A pre-existing unowned package at a managed path produces an error identifying the collision. Keep project-specific variants in child Blueprints. The script owns the declared CSV rows, listed bindings and assigned defaults.

| Generated location | Expected content |
| --- | --- |
| `/Game/Input/Actions` and `/Game/Input/IMC_Default` | 19 actions and one context with 22 action/key pairs |
| `/Game/Blueprints` | `BP_BaganCharacter`, `BP_BaganGameMode`, `BP_TempleSite`, `BP_BurmesePony`, `BP_DugoutCanoe` |
| `/Game/Data` | Four DataTables with the names below |
| `/Game/Data/Missions` | 15 main and 10 side mission assets named `DA_<ID>` |
| `/Game/Data/Items` and `/Game/Data/Weapons` | 17 item definitions and seven weapon definitions named `DA_<ItemId>` |

### Source tables and import rules

| UTF-8 CSV under `Content/DataSources` | Unreal row struct | Runtime use |
| --- | --- | --- |
| `DT_MainMissions.csv` | `FBaganMissionRow` | Mission assets, objectives, silver, prerequisites and save lookup |
| `DT_SideActivities.csv` | `FBaganActivityRow` | Side offers and objectives through the mission subsystem |
| `DT_ItemsAndPrices.csv` | `FBaganPriceRow` | Shop stock, remedies, equipment and weapon definitions |
| `DT_HistoricalCodex.csv` | `FHistoricalCodexEntry` | Journal filters unlocked rows by campaign phase |

The first column, `Name`, is the Unreal row key. Keep the separate gameplay ID column. Use native enum spellings and Unreal array text such as `()` and `(M01)`. To inspect a CSV separately, import into a temporary Content Browser folder, select **DataTable** and the corresponding row struct, then inspect the rows. For runtime content, edit the CSV and rerun the bootstrap. Mission prerequisites are IDs. Dynamically looked-up assets under `/Game/Data` are included in cooking through `DefaultGame.ini`.

### Campaign interpretation

`Docs/Missions.md` gives the narrative order, titles, protagonists, named locations, objectives and side activities. It omits numeric payments and prerequisite lists. The main sequence requires the previous mission and uses the native mission default of **50 kyat**. Each side activity has a **5 kyat** design allowance. The pony race description mentions silver and ornate saddles without specifying weight. Multi-location missions retain the complete location text and use one regional anchor. M01 starts in Nyaung-U, M06 on the Irrawaddy and M15 at the walled palace. The region anchors for generic side challenges are design assignments.

The basket of paddy uses the historical reference’s approximate half-kyat benchmark, represented as **8 pe**. Other goods and equipment carry explicit gameplay estimates. Item weights, restoration amounts, combat tuning and the shop resale factor of 0.75 are design values. The codex separates chronicle tradition from archaeological interpretation. The traditional 849 foundation date, number of elephants at Thaton and individual dedication dates carry different evidential weight. The epilogue shows Myinkaba’s developing Mon quarter. Use workshops and foundations for 1060; the map notes place Manuha Temple’s completed form in 1067.

## Make a playable level

1. Create an **Open World** level and save it as `/Game/Maps/L_ArimaddanaPlain`. Select the map as both startup and game default. Set **World Settings → GameMode Override** or **Project Settings → Maps & Modes → Default GameMode** to `BP_BaganGameMode`. Place a PlayerStart above blocking ground. The generated mode spawns the configured character Blueprint. The native mode continues to spawn `ABaganCharacter`.
2. Place one always-loaded `ADayNightManager`. Assign a movable DirectionalLight. Use `OnHourChanged` for lamps and `SetSeason` for seasonal changes. Set `bInShadeOrWater` from shade or hydration volumes. The initial hour is 06:00 and the day lasts 48 real minutes.
3. Place `BP_TempleSite` around each available sanctuary. Size the **SacredZoneBounds** trigger to the compound, position **PlaqueBounds** at the readable inscription, and fill the name and blurb. The heat-clearing flag is per temple. Meshes for ledges must block Visibility. Add one of `Bagan.Climb.CityWall`, `Bagan.Climb.TimberRoof`, `Bagan.Climb.BambooScaffold` or `Bagan.Climb.ToddyPalm`. Add `Bagan.NoClimb.EnshrinedStupa` to sacred structures even if their kit carries a climb tag.
4. Set up traversable ground and a NavMeshBoundsVolume. Place role-configured NPCs and guards. Give scheduled NPCs world-space slots, for example hour 6 with `Alms`, 9 with `MarketBarter`, 14 with `CourtDuty` or `FieldDuty`, and 19 with `LightLamps`. Use `SchedulePoints` for cyclic patrols. Place `AStealthHideZone` boxes in crowds, alleys, fields and scrub. Connect Royal Alarm gate and backup delegates to gate collision, staged reinforcement actors and ferry blockade art. The subsystem supplies the deployment and blockade state.
5. Place the pony on ground and a canoe at river level. Set the canoe’s **WaterSurfaceZ**, **RiverCurrentVelocity** and **ShorePoints** in world coordinates. Place shore points on walkable ground with clear capsule room and within **ShoreReachCm** of the boat. A failed exit leaves the rider aboard. Point each pawn’s forward X axis along travel. Adjust the root capsule and **RiderAttachScene** to fit the mesh and saddle or seat. For an elephant use a child of the pony Blueprint with **MountType = WarElephant**. M07 unlocks its story charge for M08. Mark eligible timber obstacles `Bagan.DestructibleBarricade`. River movement uses the native flat water surface; a water spline and visual water material are optional art.
6. Place `ABaganActivitySite` actors for quest offers, objectives, merchants, reading a cipher, disguises and rest points. Give each an interaction prompt. For M01 place an **OfferMission** with **RecordId = M01** at the departure point and **CompleteObjective** with the same ID at the gate. Use the same pattern for M02–M15 and S01–S10. A **ReadCipher** objective requires Mi Thaw. Use **BuyGoods**, **SellGoods**, **EquipGear** and **UseRemedy** with the item ID. A shop buys or sells **Quantity** units. Mission-specific encounters, dialogue, objective conditions, saddle art and choreography are level-design work. Mission completion records the ID before notifying listeners.
7. Place `AEvolvingLandmarkActor` instances and assign **LandmarkId** and the phase-to-mesh map. Use `Shwezigon` for staked earth in Act I and scaffold stages thereafter, `Shwesandaw` for rising terraces after M10, `Lokananda` for the port shrine after M12, and `MyinkabaMonQuarter` for the epilogue after M15. M05 starts the expedition. Missing mesh stages inherit the nearest earlier assignment. Set shrine collision and the associated temple’s availability to match placed stages.
8. Assign character, rider, animal and boat meshes, animation Blueprints, weapon sockets, collision and audio. Use the protagonist-changed event for wardrobe and likeness changes. Use the journal and HUD subclasses for art-directed palm-leaf layouts. The native defaults provide text and journal scrolling. Keep the journal focusable and preserve its close action.

### Controls

| Context | Bindings |
| --- | --- |
| On foot | WASD movement, mouse look, Space jump, Left Shift sprint, E interact, V hold to climb |
| Combat | R draw/sheathe, left mouse light, H heavy, Q parry, Left Alt dodge, C crouch, F takedown, right mouse hold/release bow |
| Protagonist and journal | Tab switch, J open/close journal, Escape close journal |
| Mounted | E board on foot, WASD steer and move, mouse look, G gallop, B elephant charge, X dismount |
| River craft | E board on foot, W/S paddle, A/D rudder, mouse look, X disembark |

A bow or dagger can be purchased and equipped at an activity site. A character without a weapon can use lethwei. A drawn bow checks sanctuary status again when released. The parry window defaults to 0.20 seconds unarmed and 0.24 seconds on a weapon asset. A successful parry staggers for 1.2 seconds. Combat remains active for six seconds after an attack or hit. Sanctuary entry and sheathing leave that timer intact.

### Save slots

Use **SaveRest** and **LoadRest** sites with the same slot name, or call the save subsystem from a widget. A clock and active player are required. Manual saves require zero stars and expired combat. Load in the saved map with its actors streamed in. A mounted save records the rider, seat pose, actor identity and safe boarding location. Loading validates the mission IDs, equipment references, vitals, quantities, phases and mount availability before changing the session. Mission completion delegates are reserved for actual completions.

## Runtime ownership

```mermaid
classDiagram
    ABaganGameMode --> ABaganCharacter : spawns
    ABaganCharacter *-- UBaganCombatComponent
    ABaganCharacter *-- UBaganClimbingComponent
    ABaganCharacter *-- UBaganVitalsComponent
    ABaganCharacter *-- UWantedLevelComponent
    ABaganRiddenPawn o-- ABaganCharacter : rider
    ABaganRiddenPawn <|-- ABaganMountPawn
    ABaganRiddenPawn <|-- ABaganBoatPawn
    APlayerController --> ABaganRiddenPawn : possesses while riding
    APlayerController --> ABaganCharacter : possesses on foot
```

```mermaid
classDiagram
    UMissionSubsystem --> UBaganMissionData
    UMissionSubsystem --> UBaganEconomySubsystem : grants pe
    UMissionSubsystem --> UWorldStateSubsystem : applies milestone
    UWorldStateSubsystem --> AEvolvingLandmarkActor : updates stage
    UBaganSaveSubsystem --> UBaganSaveGame : writes and validates
    UBaganSaveSubsystem --> UProtagonistSubsystem : restores both heroes
    UPalmLeafJournalWidget --> UMissionSubsystem : reads progress
    UBaganHUDWidget --> ABaganRiddenPawn : resolves rider
```

| Class or reflected data | Responsibility |
| --- | --- |
| `ABaganGameMode`, `ABaganCharacter`, `IBaganInteractable` | Native spawn default, Enhanced Input and local-player context, capsule interaction trace and Blueprint-dispatched prompts/actions |
| `ATempleSite`, `UBaganClimbingComponent` | Overlapping sanctuary membership, plaque, truce and heat clearing; tagged surface movement and sacred-structure veto |
| `UBaganVitalsComponent`, `UBaganCombatComponent`, `UBaganWeaponData` | Health, stamina and seasonal recovery; armor, traces, parry, stagger and dodge; weapon tuning |
| `UProtagonistSubsystem`, `FProtagonistSnapshot`, `BaganTypes.h` | Active identity, per-hero pose and gear, abilities, shared period enums and schedule slots |
| `ABaganRiddenPawn`, `ABaganMountPawn`, `ABaganBoatPawn` | Seat transfer, grounded clearance and camera; land travel and charges; paddling, river drift and safe shore selection |
| `UWantedLevelComponent`, `URoyalAlarmSubsystem`, `AStealthHideZone` | Heat and observer/cover aggregation; world-scoped tier and escalation signals; crouching and crowd blending |
| `ABaganGuardController`, `UBaganNPCMovement` | Perception, patrol/search/pursuit and close combat; movement-step sanctuary veto for royal guards |
| `ABaganNPC`, `ADayNightManager` | Social role, monk protection, hourly activity with legacy waypoint fallback; lighting, hour and season |
| `UBaganMissionData`, `UMissionSubsystem`, `ABaganActivitySite` | Mission identity, region and prerequisites; active/completed ledger and reward transaction; placed interaction entry points |
| `UBaganEconomySubsystem`, `UBaganItemData` | Silver and inventory, validated trades, equipping and consumption; item prices and effects |
| `UWorldStateSubsystem`, `AEvolvingLandmarkActor` | Monotonic story milestones, flags and unlocks; phase mesh selection and Blueprint visuals |
| `UBaganSaveSubsystem`, `UBaganSaveGame` | Validation and restoration of live session state; versioned slot payload with soft asset references |
| `UPalmLeafJournalWidget`, `UBaganHUDWidget`, `FHistoricalCodexEntry` | Journal, codex filtering and UI focus; rider-aware vitals, alarm, clock and interaction prompt; paired historical accounts |
| `FBaganMissionRow`, `FBaganActivityRow`, `FBaganPriceRow` | Native import schemas for campaign, side and economy sources |

## Verification

Run the portable gate from the project root.

```shell
python Tools/VerifyCore.py
python -m py_compile Tools/SetupEditorAssets.py
git diff --check
```

With the editor target compiled and the bootstrap complete, run **Tools → Test Automation** and select **BaganOpenWorld** or use the command line.

```powershell
$report = Join-Path $PWD "Saved/Automation/Core"
& $cmd $project -unattended -nop4 -NullRHI -nosplash -stdout -FullStdOutLogOutput "-ExecCmds=Automation RunTests BaganOpenWorld." "-TestExit=Automation Test Queue Empty" "-ReportExportPath=$report"
if ($LASTEXITCODE -ne 0) { throw "Automation process failed" }
$result = Get-Content "$report/index.json" -Raw | ConvertFrom-Json
$result.tests | Select-Object fullTestPath, state
if ($result.succeeded -ne 8 -or $result.failed -ne 0) { throw "Expected eight successful tests" }
```

Expected cases cover overlapping sanctuaries, monk and stupa protection, prerequisite and reward transactions, atomic trade, phase broadcasts, protagonist switching, a slot round trip between fresh game instances, and mount/boat possession with multiple guard observers. The save case uses generated M01, M02 and bow assets. Inspect discovery count, test states, editor errors and the JSON report. Run PIE separately to check input, mounted possession, close-distance guards, shoreline placement, scene collision and designer layouts.
