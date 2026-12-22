import json
import os

root = "/home/joshl08/SuperEmeraldTuxedo/data/maps"
keys = (
    "OneIsland", "TwoIsland", "ThreeIsland", "FourIsland", "FiveIsland",
    "SixIsland", "SevenIsland", "MtEmber", "TrainerTower", "Kindle",
    "TreasureBeach", "CapeBrink", "BondBridge", "ThreeIsle", "ResortGorgeous",
    "WaterLabyrinth", "FiveIsle", "MemorialPillar", "Outcast", "GreenPath",
    "WaterPath", "RuinValley", "DottedHole", "PatternBush", "LostCave",
    "Tanoby", "Sevault", "RocketWarehouse", "BerryForest", "Icefall",
    "AlteringCave_Frlg", "BirthIsland_", "NavelRock_",
)

def is_sevii(name):
    if name.endswith("_Frlg") and (name.startswith("BirthIsland_") or name.startswith("NavelRock_")):
        return True
    return any(key in name for key in keys)

sevii = set()
for folder in os.listdir(root):
    if os.path.isfile(os.path.join(root, folder, "map.json")) and is_sevii(folder):
        sevii.add(folder)

# map id -> folder
id_to_folder = {}
for folder in os.listdir(root):
    path = os.path.join(root, folder, "map.json")
    if os.path.isfile(path):
        id_to_folder[json.load(open(path))["id"]] = folder

print("sevii folders", len(sevii))
for folder in sorted(os.listdir(root)):
    path = os.path.join(root, folder, "map.json")
    if not os.path.isfile(path) or folder in sevii:
        continue
    data = json.load(open(path))
    for warp in data.get("warp_events") or []:
        dest = id_to_folder.get(warp.get("dest_map"))
        if dest in sevii:
            print("WARP", folder, "->", dest)
    for conn in data.get("connections") or []:
        dest = id_to_folder.get(conn.get("map"))
        if dest in sevii:
            print("CONN", folder, "->", dest)
