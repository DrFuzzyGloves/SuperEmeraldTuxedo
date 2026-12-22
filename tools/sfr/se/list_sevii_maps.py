import json
import os

root = "/home/joshl08/SuperEmeraldTuxedo"
keys = (
    "OneIsland", "TwoIsland", "ThreeIsland", "FourIsland", "FiveIsland",
    "SixIsland", "SevenIsland", "MtEmber", "TrainerTower", "Kindle",
    "TreasureBeach", "CapeBrink", "BondBridge", "ThreeIsle", "ResortGorgeous",
    "WaterLabyrinth", "FiveIsle", "MemorialPillar", "Outcast", "GreenPath",
    "WaterPath", "RuinValley", "DottedHole", "PatternBush", "LostCave",
    "Tanoby", "Sevault", "RocketWarehouse", "BerryForest", "Icefall",
    "AlteringCave_Frlg",
)
groups = json.load(open(root + "/data/maps/map_groups.json"))
found = []
for group in groups["group_order"]:
    for name in groups[group]:
        if any(key in name for key in keys) or name.startswith("BirthIsland_") and name.endswith("_Frlg") or name.startswith("NavelRock_") and name.endswith("_Frlg"):
            found.append(name)
print(len(found))
for name in found:
    print(name)
