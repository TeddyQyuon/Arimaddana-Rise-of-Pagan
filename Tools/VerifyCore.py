"""Run the engine-independent part of the core gameplay verification gate."""
import ast
import csv
import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
MODULE = ROOT / "Source/BaganOpenWorld"
DATA = ROOT / "Content/DataSources"
DOC = (ROOT / "Docs/Missions.md").read_text(encoding="utf-8")
VOCABULARY = re.compile(
    r"tuk[ -]?tuks?|\btuks?\b|e[ -]?bikes?|scooters?|motor[ -]?bikes?|pick[ -]?ups?|balloons?|"
    r"phones?|police|neon|tourists?|vloggers?|new[ _-]*bagan|unesco|(?<!lok)ananda|thatbyinnyu|"
    r"dhammayangyi|sulamani|htilominlo|gawdawpalin|mingalazedi|mahabodhi", re.I)
REGIONS = "WalledCity NyaungU Myinkaba Lokananda EasternPlains Irrawaddy WestBank MountPopa Thaton Kyaukse".split()
PHASES = ("Act1_1056_PaganWalls Act2_1057_ThatonExpedition Act3_1058_ShwesandawRising "
          "Act3_1059_LokanandaPort Epilogue_1060_MyinkabaMonQuarter").split()


def require(condition, detail):
    if not condition:
        raise ValueError(detail)


def table(name, row_id, header, struct):
    with (DATA / (name + ".csv")).open(encoding="utf-8", newline="") as stream:
        reader = csv.reader(stream, strict=True)
        fields = next(reader)
        rows = []
        for line, values in enumerate(reader, 2):
            require(len(values) == len(fields), f"{name} line {line}: wrong column count")
            rows.append(dict(zip(fields, values)))
    require(fields[0] == "Name" and len(set(fields)) == len(fields), f"{name}: invalid header")
    source = (MODULE / "Public" / (header + ".h")).read_text()
    body = re.search(r"struct BAGANOPENWORLD_API " + struct + r" : public FTableRowBase\s*\{(.*?)\n\};", source, re.S)[1]
    props = re.findall(r"UPROPERTY\([^\n]*\)\s*\n\s*[^;\n]+?\s+(\w+)\s*(?:=[^;]+)?;", body)
    require(set(fields[1:]) == set(props), f"{name}: CSV fields {fields[1:]} / C++ properties {props}")
    keys = [r["Name"].casefold() for r in rows]
    require(all(keys) and len(set(keys)) == len(keys), f"{name}: missing or duplicate row keys")
    require(all(r["Name"] == r[row_id] for r in rows), f"{name}: mismatched gameplay ID")
    require(all(r.get("Region", REGIONS[0]) in REGIONS for r in rows), f"{name}: unknown region")
    print(f"{name}: {len(rows)} rows")
    return rows


def campaign():
    missions = table("DT_MainMissions", "MissionId", "BaganCampaignRows", "FBaganMissionRow")
    ids = [f"M{i:02}" for i in range(1, 16)]
    require([r["MissionId"] for r in missions] == ids, "Expected ordered M01–M15")
    sources = [[s.strip().replace("*", "") for s in line.strip("|").split("|")]
               for line in DOC.splitlines() if line.startswith("| **M")]
    require(len(sources) == len(ids), "Unexpected mission count in design")
    anchors = "NyaungU WalledCity WalledCity EasternPlains Lokananda Irrawaddy Thaton Thaton Thaton Thaton Kyaukse Myinkaba Lokananda WalledCity WalledCity".split()
    prior = set()
    for row, source, anchor in zip(missions, sources, anchors):
        mid, title, hero, location, objective, _ = source
        require([row[k] for k in ("MissionId", "Title", "Protagonist", "Location", "Objective")] ==
                [mid, title, hero, location, objective], f"Mission differs from design: {mid}")
        require(row["Region"] == anchor and int(row["SilverRewardKyat"]) == 50, f"Region or design reward: {mid}")
        deps = row["Prerequisites"]
        require(re.fullmatch(r"\((M\d\d(,M\d\d)*)?\)", deps), f"Array syntax: {mid}")
        keys = deps[1:-1].split(",") if deps != "()" else []
        require(all(k in prior for k in keys), f"Unresolved or cyclic prerequisite: {mid}")
        require(keys == ([ids[len(prior)-1]] if prior else []), f"Campaign order: {mid}")
        prior.add(mid)
    sides = table("DT_SideActivities", "ActivityId", "BaganCampaignRows", "FBaganActivityRow")
    sources = re.findall(r"^(\d+)\. \*\*(.+?):\*\* (.+)$", DOC, re.M)
    require(len(sides) == len(sources) == 10, "Expected ten side activities")
    for row, (number, title, objective) in zip(sides, sources):
        require((row["ActivityId"], row["Title"], row["Objective"]) ==
                (f"S{int(number):02}", title.replace("*", ""), objective.replace("*", "")), f"Side activity {number}")
        require(row["RewardNote"] and int(row["SilverRewardKyat"]) == 5, "Side reward estimate")
    items = table("DT_ItemsAndPrices", "ItemId", "BaganCampaignRows", "FBaganPriceRow")
    by_id = {r["ItemId"]: r for r in items}
    require(by_id["PaddyBasket"]["BaseValuePe"] == "8", "Paddy basket benchmark")
    require(set("DriedFish SesameOil WovenCloth Herbs CurvedDha StraightSword Spear PaLeKwePlate RecurveBow".split()) <= by_id.keys(), "Missing required goods")
    for row in items:
        require(row["Category"] in "GrainAndFood TradeGood HerbAndRemedy Manuscript Equipment Offering".split()
                and row["PriceBasis"] and int(row["BaseValuePe"]) >= 0, f"Price row {row['ItemId']}")
    codex = table("DT_HistoricalCodex", "EntryId", "PalmLeafJournalWidget", "FHistoricalCodexEntry")
    require(len(codex) >= 12, "Codex too short")
    for row in codex:
        require(all(row[k].strip() for k in ("Title", "ChronicleAccount", "ArchaeologicalNote")) and
                row["AvailableFrom"] in PHASES and row["bUnlocked"] in ("True", "False"), f"Codex row {row['EntryId']}")


def main():
    descriptor = json.loads((ROOT / "BaganOpenWorld.uproject").read_text())
    require(descriptor["EngineAssociation"] == "5.6", "Engine association")
    headers = sorted((MODULE / "Public").rglob("*.h"))
    for header in headers:
        src = header.read_text()
        require((MODULE / "Private" / (header.stem + ".cpp")).exists(), header)
        require("BAGANOPENWORLD_API" in src and "GENERATED_BODY()" in src and
                re.findall(r'^#include\s+"([^"]+)"', src, re.M)[-1] == header.stem + ".generated.h", header)
    for folder in (ROOT / "Source", DATA):
        for path in folder.rglob("*"):
            if path.is_file():
                for number, line in enumerate(path.read_text(encoding="utf-8").splitlines(), 1):
                    require(not VOCABULARY.search(line), f"{path}:{number}: {line}")
    campaign()
    script = ROOT / "Tools/SetupEditorAssets.py"
    ast.parse(script.read_text(), filename=str(script))
    test_source = (MODULE / "Private/Tests/BaganCoreTests.cpp").read_text()
    names = re.findall(r'IMPLEMENT_SIMPLE_AUTOMATION_TEST\(\w+, "(BaganOpenWorld\.[^"]+)"', test_source)
    require(len(names) == len(set(names)) and names, "Duplicate or missing automation names")
    print(f"Project JSON valid; {len(headers)} header pairs; vocabulary matches 0; bootstrap syntax valid.")
    print(f"{len(names)} automation tests declared in source. Engine discovery and execution are separate checks.")


if __name__ == "__main__":
    main()
