import json
import os
import shutil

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

def is_sevii(name):
    if (name.startswith("BirthIsland_") or name.startswith("NavelRock_")) and name.endswith("_Frlg"):
        return True
    return any(key in name for key in keys)

maps_dir = root + "/data/maps"
delete_maps = []
delete_ids = set()
for folder in os.listdir(maps_dir):
    path = os.path.join(maps_dir, folder, "map.json")
    if os.path.isfile(path) and is_sevii(folder):
        delete_maps.append(folder)
        delete_ids.add(json.load(open(path))["id"])
print("maps", len(delete_maps))

groups_path = maps_dir + "/map_groups.json"
groups = json.load(open(groups_path))
for group in groups["group_order"]:
    groups[group] = [name for name in groups[group] if name not in delete_maps]
with open(groups_path, "w", newline="\n") as f:
    json.dump(groups, f, indent=2)
    f.write("\n")

keep_layouts = set()
drop_layouts = set()
for folder in os.listdir(maps_dir):
    path = os.path.join(maps_dir, folder, "map.json")
    if not os.path.isfile(path):
        continue
    layout = json.load(open(path)).get("layout")
    if folder in delete_maps:
        drop_layouts.add(layout)
    else:
        keep_layouts.add(layout)
only_layouts = {layout for layout in drop_layouts - keep_layouts if layout}

layouts_path = root + "/data/layouts/layouts.json"
layouts = json.load(open(layouts_path))
before = len(layouts["layouts"])
layouts["layouts"] = [
    layout for layout in layouts["layouts"]
    if not (isinstance(layout, dict) and layout.get("id") in only_layouts)
]
print("layouts", before, "->", len(layouts["layouts"]))
with open(layouts_path, "w", newline="\n") as f:
    json.dump(layouts, f, indent=2)
    f.write("\n")

scripts_path = root + "/data/event_scripts.s"
lines = open(scripts_path, encoding="utf-8").read().splitlines(True)
kept = []
removed = 0
for line in lines:
    if any(("data/maps/%s/" % name) in line for name in delete_maps):
        removed += 1
        continue
    kept.append(line)
open(scripts_path, "w", encoding="utf-8", newline="\n").writelines(kept)
print("script includes", removed)

heal_path = root + "/src/data/heal_locations.json"
heal = json.load(open(heal_path))
# file may be a list or an object with a list
def strip_heals(node):
    if isinstance(node, list):
        return [item for item in node if not (isinstance(item, dict) and item.get("map") in delete_ids)]
    if isinstance(node, dict):
        for key, value in list(node.items()):
            if isinstance(value, list):
                node[key] = strip_heals(value)
    return node
heal = strip_heals(heal)
with open(heal_path, "w", newline="\n") as f:
    json.dump(heal, f, indent=2)
    f.write("\n")

wild_path = root + "/src/data/wild_encounters.json"
wild = json.load(open(wild_path))

def strip_wild(node):
    if isinstance(node, list):
        out = []
        for item in node:
            if isinstance(item, dict) and item.get("map") in delete_ids:
                continue
            out.append(strip_wild(item))
        return out
    if isinstance(node, dict):
        return {key: strip_wild(value) for key, value in node.items()}
    return node

wild = strip_wild(wild)
with open(wild_path, "w", newline="\n") as f:
    json.dump(wild, f, indent=2)
    f.write("\n")

for name in delete_maps:
    path = os.path.join(maps_dir, name)
    if os.path.isdir(path):
        shutil.rmtree(path)

used_dirs = set()
for layout in layouts["layouts"]:
    if not isinstance(layout, dict):
        continue
    for key in ("blockdata_filepath", "border_filepath"):
        fp = layout.get(key) or ""
        parts = fp.split("/")
        if len(parts) >= 3 and parts[0] == "data" and parts[1] == "layouts":
            used_dirs.add(parts[2])

removed_dirs = 0
for name in list(os.listdir(root + "/data/layouts")):
    if name in used_dirs:
        continue
    if is_sevii(name) or name.endswith("_Frlg") and any(key in name for key in ("BirthIsland", "NavelRock", "OneIsland", "MtEmber")):
        path = root + "/data/layouts/" + name
        if os.path.isdir(path):
            shutil.rmtree(path)
            removed_dirs += 1
print("layout dirs", removed_dirs)
print("done")
