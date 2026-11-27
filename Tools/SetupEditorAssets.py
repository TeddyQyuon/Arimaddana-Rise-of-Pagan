"""Run in the compiled project's Unreal Editor Python environment."""
import csv
import json
import re
from pathlib import Path

import unreal

LIB = unreal.EditorAssetLibrary
TOOLS = unreal.AssetToolsHelpers.get_asset_tools()
DATA = Path(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir())) / "Content/DataSources"
OWNER = "Bagan.CoreBootstrap"
BLUEPRINTS = "/Game/Blueprints"
ACTION_DIR = "/Game/Input/Actions"
KEYS = {
    "Move": ("W", "S", "A", "D"),
    "Look": ("Mouse2D",),
    "Jump": ("SpaceBar",),
    "Sprint": ("LeftShift",),
    "Interact": ("E",),
    "DrawWeapon": ("R",),
    "Attack": ("LeftMouseButton",),
    "HeavyAttack": ("H",),
    "Parry": ("Q",),
    "Dodge": ("LeftAlt",),
    "Crouch": ("C",),
    "Bow": ("RightMouseButton",),
    "Takedown": ("F",),
    "Climb": ("V",),
    "SwitchProtagonist": ("Tab",),
    "ToggleJournal": ("J",),
    "SprintGallop": ("G",),
    "Dismount": ("X",),
    "Charge": ("B",),
}


def managed(folder, name, kind, factory):
    path = f"{folder}/{name}"
    if LIB.does_asset_exist(path):
        asset = LIB.load_asset(path)
        if not isinstance(asset, kind) or LIB.get_metadata_tag(asset, OWNER) != "1":
            raise RuntimeError(f"Existing asset at {path} has a different owner or class. Move it or choose a different managed path.")
    else:
        asset = TOOLS.create_asset(name, folder, kind, factory)
        if not asset:
            raise RuntimeError(f"Could not create {path} as {kind.__name__}")
        LIB.set_metadata_tag(asset, OWNER, "1")
    return asset


def save(asset):
    if not LIB.save_loaded_asset(asset, only_if_is_dirty=False):
        raise RuntimeError(f"Could not save {asset.get_path_name()}. Check package write access.")


def data_asset(folder, name, kind):
    factory = unreal.DataAssetFactory()
    factory.set_editor_property("data_asset_class", kind)
    return managed(folder, name, kind, factory)


def assign(obj, values):
    for prop, value in values.items():
        try:
            obj.set_editor_property(prop, value)
        except Exception as error:
            raise RuntimeError(f"{obj.get_path_name()}.{prop} = {value!r}") from error


def enum_value(enum, spelling):
    for key in dir(enum):
        if key.replace("_", "").lower() == spelling.lower():
            return getattr(enum, key)
    raise ValueError(f"Unknown {enum.__name__} value {spelling}")


def read_table(name, row_type):
    source = DATA / f"{name}.csv"
    with source.open(encoding="utf-8", newline="") as stream:
        rows = list(csv.DictReader(stream, strict=True))
    ids = {row["Name"] for row in rows}
    if len(ids) != len(rows) or not all(ids):
        raise ValueError(f"Invalid row keys in {source}")
    schema = row_type.static_struct()
    factory = unreal.DataTableFactory()
    factory.set_editor_property("struct", schema)
    table = managed("/Game/Data", name, unreal.DataTable, factory)
    api = unreal.DataTableFunctionLibrary
    existing = set(map(str, api.get_data_table_row_names(table)))
    if existing - ids:
        raise RuntimeError(f"{name} has additional rows {sorted(existing - ids)}. Preserve these in the CSV before import.")
    if not api.fill_data_table_from_csv_file(table, str(source), schema):
        raise RuntimeError(f"Could not import {source} as {row_type.__name__}. See LogDataTable.")
    if set(map(str, api.get_data_table_row_names(table))) != ids:
        raise RuntimeError(f"Row keys after import disagree with {source}")
    if name == "DT_MainMissions":
        exported = json.loads(api.export_data_table_to_json_string(table))
        for record in exported:
            source_row = next(row for row in rows if row["MissionId"] == record["MissionId"])
            if record["Prerequisites"] != prerequisites(source_row):
                raise ValueError(f"Prerequisite import failed for {record['MissionId']}")
    save(table)
    return rows


def prerequisites(row):
    return [key.strip() for key in row["Prerequisites"][1:-1].split(",") if key.strip()]


def campaign():
    main = read_table("DT_MainMissions", unreal.BaganMissionRow)
    sides = read_table("DT_SideActivities", unreal.BaganActivityRow)
    read_table("DT_HistoricalCodex", unreal.HistoricalCodexEntry)
    for row in main + sides:
        ident = row["Name"]
        asset = data_asset("/Game/Data/Missions", "DA_" + ident, unreal.BaganMissionData)
        assign(asset, {
            "mission_id": ident, "title": row["Title"], "description": row["Objective"],
            "region": enum_value(unreal.BaganRegion, row["Region"]),
            "cash_reward": int(row["SilverRewardKyat"]), "location": row.get("Location", row["Region"]),
            "protagonist": row.get("Protagonist", ""), "prerequisite_missions": prerequisites(row) if "Prerequisites" in row else [],
        })
        save(asset)


def equipment():
    # Reach in centimetres. These values tune the game and carry no historical price claim.
    weapons = {"CurvedDha": (22, 9, 160), "StraightSword": (21, 9, 170), "Spear": (23, 11, 250),
               "Halberd": (28, 15, 235), "Mace": (26, 14, 145), "RecurveBow": (19, 12, 4000),
               "ConcealedDagger": (14, 6, 120)}
    for row in read_table("DT_ItemsAndPrices", unreal.BaganPriceRow):
        ident = row["ItemId"]
        item = data_asset("/Game/Data/Items", "DA_" + ident, unreal.BaganItemData)
        assign(item, {
            "item_id": ident, "display_name": row["DisplayName"], "description": row["Description"],
            "category": enum_value(unreal.BaganItemCategory, row["Category"]), "base_value_pe": int(row["BaseValuePe"]),
            "weight_kg": float(row["WeightKg"]), "health_restore": float(row["HealthRestore"]),
            "stamina_restore": float(row["StaminaRestore"]),
        })
        save(item)
        if ident in weapons:
            damage, cost, reach = weapons[ident]
            weapon = data_asset("/Game/Data/Weapons", "DA_" + ident, unreal.BaganWeaponData)
            assign(weapon, {
                "weapon_id": ident, "display_name": row["DisplayName"], "weapon_type": enum_value(unreal.BaganWeaponType, ident),
                "base_damage": damage, "stamina_cost": cost, "reach_cm": reach,
                "is_ranged": ident == "RecurveBow", "supports_stealth_takedown": ident == "ConcealedDagger",
                "silver_price_pe": int(row["BaseValuePe"]),
            })
            save(weapon)


def input_assets():
    context = data_asset("/Game/Input", "IMC_Default", unreal.InputMappingContext)
    mappings = list(context.get_editor_property("mappings"))
    actions = {}
    for action_name, keys in KEYS.items():
        action = data_asset(ACTION_DIR, "IA_" + action_name, unreal.InputAction)
        axis = action_name in {"Move", "Look"}
        action.set_editor_property("value_type", unreal.InputActionValueType.AXIS2D if axis else unreal.InputActionValueType.BOOLEAN)
        save(action)
        actions[action_name] = action
        for key_name in keys:
            matches = [m for m in mappings if m.action == action and str(m.key.get_editor_property("key_name")) == key_name]
            if len(matches) > 1:
                raise RuntimeError(f"Duplicate existing mappings for {action_name} on {key_name}")
            if matches:
                continue
            key = unreal.Key()
            key.set_editor_property("key_name", key_name)
            mods = []
            if key_name in {"S", "A"}:
                mods.append(unreal.InputModifierNegate(outer=context))
            if key_name in {"W", "S"}:
                swizzle = unreal.InputModifierSwizzleAxis(outer=context)
                swizzle.set_editor_property("order", unreal.InputAxisSwizzle.YXZ)
                mods.append(swizzle)
            triggers = [] if axis else [unreal.InputTriggerDown(outer=context)]
            mappings.append(unreal.EnhancedActionKeyMapping(action=action, key=key, modifiers=mods, triggers=triggers))
    context.set_editor_property("mappings", mappings)
    save(context)
    return context, actions


def blueprint(name, parent, values):
    factory = unreal.BlueprintFactory()
    factory.set_editor_property("parent_class", parent)
    bp = managed(BLUEPRINTS, name, unreal.Blueprint, factory)
    kind = LIB.load_blueprint_class(f"{BLUEPRINTS}/{name}")
    defaults = unreal.get_default_object(kind)
    if not isinstance(defaults, parent):
        raise RuntimeError(f"{name} must inherit from {parent.__name__}")
    bp.modify()
    defaults.modify()
    assign(defaults, values)
    unreal.BlueprintEditorLibrary.compile_blueprint(bp)
    save(bp)
    kind = LIB.load_blueprint_class(f"{BLUEPRINTS}/{name}")
    defaults = unreal.get_default_object(kind)
    for prop, expected in values.items():
        if defaults.get_editor_property(prop) != expected:
            raise RuntimeError(f"Class default {name}.{prop} did not survive compilation")
    return kind


def main():
    campaign()
    equipment()
    context, actions = input_assets()

    def bindings(names):
        return {re.sub(r"(?<!^)(?=[A-Z])", "_", name).lower() + "_action": actions[name] for name in names}

    riding = {"SprintGallop", "Charge", "Dismount"}
    character = bindings([name for name in actions if name not in riding])
    character["default_mapping_context"] = context
    pawn = blueprint("BP_BaganCharacter", unreal.BaganCharacter, character)
    blueprint("BP_BaganGameMode", unreal.BaganGameMode, {"default_pawn_class": pawn})
    blueprint("BP_TempleSite", unreal.TempleSite, {})
    mount = bindings(["Move", "Look", "SprintGallop", "Dismount", "Charge"])
    mount["mount_type"] = enum_value(unreal.BaganMountType, "BurmesePony")
    blueprint("BP_BurmesePony", unreal.BaganMountPawn, mount)
    boat = bindings(["Move", "Look", "Dismount"])
    boat["boat_type"] = enum_value(unreal.BaganBoatType, "DugoutCanoe")
    blueprint("BP_DugoutCanoe", unreal.BaganBoatPawn, boat)
    unreal.log("Bagan bootstrap complete: 4 tables, 25 missions/activities, 17 items, 7 weapons, 19 actions, 1 mapping context, 5 Blueprints.")


if __name__ == "__main__":
    main()
