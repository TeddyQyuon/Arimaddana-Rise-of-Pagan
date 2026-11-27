# Unreal Engine 5 Setup Guide

This starter project was authored with clean C++ and INI configuration targeting **Unreal Engine 5.6+** (compatible with UE 5.4–5.7 APIs). Because Unreal Engine is not installed in the current environment, the C++ source has not been compiled yet—follow these steps on your workstation to compile, launch the editor, and create binary `.uasset` / `.umap` content.

---

## 1. Prerequisites & Toolchain Installation

1. **Install Unreal Engine 5.6 (or newer 5.x):**
   - Open the **Epic Games Launcher** → **Unreal Engine** → **Library** → **Engine Versions (`+`)** → install **UE 5.6** (if using 5.5 or 5.7, right-click `BaganOpenWorld.uproject` → *Switch Unreal Engine version* after installing).
2. **Install Visual Studio 2022 (Windows):**
   - Install **Visual Studio 2022 Community** (or Professional/Enterprise).
   - In the Visual Studio Installer, check the **"Game development with C++"** workload.
   - Under Individual Components, ensure **Windows 10/11 SDK**, **MSVC v143 C++ x64/x86 build tools**, and **Unreal Engine installer / IDE support** are enabled.

---

## 2. Generate Project Files & Compile

1. Navigate to `C:\Users\Administrator\Downloads\BaganOpenWorld\`.
2. Right-click **`BaganOpenWorld.uproject`** and choose **Generate Visual Studio project files** *(if hidden on Windows 11, click "Show more options")*.
3. Open **`BaganOpenWorld.sln`** in Visual Studio 2022.
4. Set the solution configuration to **`Development Editor`** and platform to **`Win64`**.
5. Right-click **`BaganOpenWorld`** under `Games/` in Solution Explorer and choose **Build** (`Ctrl+Shift+B`).
6. Once compiled, launch the Unreal Editor via Visual Studio (**F5**) or by double-clicking **`BaganOpenWorld.uproject`**.

---

## 3. C++ Architecture Overview

```mermaid
classDiagram
    class ABaganGameMode {
        +DefaultPawnClass = ABaganCharacter
    }
    class ABaganCharacter {
        +USpringArmComponent CameraBoom
        +UCameraComponent FollowCamera
        +UWantedLevelComponent WantedComponent
        +SetInSacredZone(bool)
        +CanUseCombat() bool
        #Interact()
    }
    class UWantedLevelComponent {
        +float CurrentHeat
        +AddHeat(float)
        +ClearHeat()
        +GetWantedStars() int32
        +OnWantedLevelChanged
    }
    class IBaganInteractable {
        <<interface>>
        +Interact(AActor*)
        +GetInteractPrompt() FText
    }
    class ATempleSite {
        +UBoxComponent SacredZoneBounds
        +FText TempleName
        +FText HistoryBlurb
        +OnTempleInfo
    }
    class ADayNightManager {
        +float TimeOfDay
        +float DayLengthMinutes
        +ADirectionalLight Sun
        +IsNight() bool
        +OnHourChanged
    }
    class UBaganMissionData {
        +FName MissionId
        +FText Title
        +EBaganRegion Region
        +int32 CashReward
    }
    class UMissionSubsystem {
        +StartMission(UBaganMissionData*)
        +CompleteMission()
        +CanStartMission() bool
    }
    class ABaganNPC {
        +ENPCRole Role
        +TArray SchedulePoints
    }
    class EBaganRegion {
        <<enumeration>>
        WalledCity
        NyaungU
        Myinkaba
        Lokananda
        EasternPlains
        Irrawaddy
        WestBank
        MountPopa
        Thaton
        Kyaukse
    }
    class ENPCRole {
        <<enumeration>>
        Merchant
        Monk
        Farmer
        Artisan
        RoyalGuard
        Noble
    }

    ABaganGameMode --> ABaganCharacter : spawns
    ABaganCharacter *-- UWantedLevelComponent : owns
    ABaganCharacter ..> IBaganInteractable : sphere traces
    ATempleSite ..|> IBaganInteractable : implements
    ATempleSite ..> ABaganCharacter : SetInSacredZone + ClearHeat
    UMissionSubsystem --> UBaganMissionData : tracks active & completed
    UBaganMissionData --> EBaganRegion : uses
    ABaganNPC --> ENPCRole : uses
```

---

## 4. Creating Required Binary Assets in the Editor

Because `.uasset` and `.umap` files are binary Unreal assets, create the initial playable content inside the Unreal Editor once compiled:

### 4.1 Open-World Map & 11th-Century Landscape (World Partition)
1. **File → New Level → Open World** (creates a World Partition map with SkyAtmosphere, VolumetricCloud, ExponentialHeightFog, and DirectionalLight pre-configured). Save as `/Game/Maps/L_ArimaddanaPlain`.
2. Set `L_ArimaddanaPlain` as your **Editor Startup Map** and **Game Default Map** in **Project Settings → Maps & Modes**.
3. **Landscape Tips for 1056–1060 CE Pagan:**
   - Target an **8065 × 8065** vertex landscape (approx. 8×8 km at 1m/vertex) using World Partition landscape proxies.
   - Sculpt mostly flat terrain (`Z = 0–15 m`) with **far fewer temple placements** than modern ruins—leaving large open zones for dry forest, thorny scrub, toddy-palm groves, and terraced rice paddies.
   - Carve the broad **Irrawaddy River** channel along the western side (`Z = -12 m`) and raise **Tant Kyi Taung** on the West Bank (`Z = 150–250 m`) plus **Tuyin Taung** to the east.
4. Enable **HLODs** via **Build → Build HLODs** so distant white-stucco spires and the teak royal palace stay visible across the river plain.

### 4.2 Enhanced Input Assets & `BP_BaganCharacter`
1. Create `/Game/Input/Actions/` and add **Input Action** assets:
   - `IA_Move` (**Axis2D / Vector2D**)
   - `IA_Look` (**Axis2D / Vector2D**)
   - `IA_Jump` (**Digital / bool**)
   - `IA_Sprint` (**Digital / bool**)
   - `IA_Interact` (**Digital / bool**)
2. Create an **Input Mapping Context** `/Game/Input/IMC_Default`:
   - `IA_Move`: `W/S/A/D` (*Swizzle Input Axis Values* on `W`/`S`; *Negate* on `S`/`A`).
   - `IA_Look`: `Mouse XY 2D-Axis`.
   - `IA_Jump`: `Space Bar`
   - `IA_Sprint`: `Left Shift`
   - `IA_Interact`: `E`
3. Create **`BP_BaganCharacter`** inheriting from `ABaganCharacter`, assign `IMC_Default` and the five `IA_*` assets, and assign a skeletal mesh and animation blueprint.
4. Create **`BP_BaganGameMode`** inheriting from `ABaganGameMode`, set **Default Pawn Class** to `BP_BaganCharacter`, and assign it in **Project Settings → Maps & Modes**.

### 4.3 Day/Night Cycle (`ADayNightManager`)
1. Select the level's **`DirectionalLight`** (Sun) and set **Mobility** to **Movable**.
2. Drag **`ADayNightManager`** into the level and assign the `DirectionalLight` to its **`Sun`** property (starts at `6.0` sunrise over the Irrawaddy).
3. Bind Blueprint events to `OnHourChanged` and `IsNight()` to light clay oil lamps across Nyaung-U, Lokananda, and the walled city bazaars at dusk.

### 4.4 Sacred Sanctuaries (`ATempleSite`) & NPCs (`ABaganNPC`)
1. Create **`BP_TempleSite`** inheriting from `ATempleSite`, place it over Bupaya, Nat Hlaung Kyaung, Pahtothamya, and Shwesandaw, and size `SacredZoneBounds` to the sanctuary courtyard wall.
2. Fill `TempleName` and `HistoryBlurb` on each placed instance; walk inside and press **`E`** to verify non-combat rules and Royal Alarm clearing.
3. Place a **`NavMeshBoundsVolume`** covering Arimaddanapura's bazaars and monastery lanes, add **`ABaganNPC`** actors with `Role` (`Merchant`, `Monk`, `Farmer`, `Artisan`, `RoyalGuard`, `Noble`), and populate `SchedulePoints`.

### 4.5 Mission Data Assets (`UBaganMissionData`)
1. Create **Data Assets** (`BaganMissionData`) in `/Game/Data/Missions/` (e.g., `DA_M01_GatesOfArimaddanapura`), assigning `MissionId`, `Title`, `Description`, `Region`, `CashReward` (silver *kyat-tha*), and `PrerequisiteMissions`.
2. Drive quest triggers and the Palm-Leaf Journal UI via **`UMissionSubsystem`**.

---

## 5. Next-Step Open-World Tooling

- **Mount System (Burmese Pony & War Elephant):** Implement custom `APawn` / `ACharacter` mount Blueprints using controller possession swapping (`Possess` mount on interact, restore `ABaganCharacter` on dismount) paired with **Motion Matching** animation sets for smooth equine gallops, ox-cart pulls, and armored war-elephant stomps.
- **River Craft (UE Water Plugin):** Enable the built-in **Water** plugin to build the Irrawaddy River spline and add **Buoyancy Components** to dugout canoes, merchant bamboo rafts, and paddled royal war barges.
- **PCG & Fab/Quixel Megascans:** Enable **PCG** to densely scatter toddy palms, thorny acacia scrub, bamboo fences, and rice paddies across the Eastern Plains while masking out earthen roads and walled compounds; source weathered brick, white lime plaster, timber planks, and tropical foliage from **Fab**.
