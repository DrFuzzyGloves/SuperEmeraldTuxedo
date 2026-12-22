import json
import re
import subprocess

root = "/home/joshl08/SuperEmeraldTuxedo"
groups = json.loads(subprocess.check_output(["git", "show", "HEAD:data/maps/map_groups.json"], cwd=root))
current = json.load(open(root + "/data/maps/map_groups.json"))
current_maps = set()
for name in current["group_order"]:
    current_maps.update(current[name])

deleted = []
for group in groups["group_order"]:
    for folder in groups[group]:
        if folder in current_maps:
            continue
        try:
            text = subprocess.check_output(["git", "show", "HEAD:data/maps/%s/map.json" % folder], cwd=root)
        except subprocess.CalledProcessError:
            continue
        deleted.append(json.loads(text)["id"])

heals = []
heal = json.loads(subprocess.check_output(["git", "show", "HEAD:src/data/heal_locations.json"], cwd=root))

def walk(node):
    if isinstance(node, list):
        for item in node:
            walk(item)
    elif isinstance(node, dict):
        if node.get("map") in deleted and "id" in node:
            heals.append(node["id"])
        for value in node.values():
            walk(value)

walk(heal)
pat = re.compile(r"\b(" + "|".join(sorted(deleted, key=len, reverse=True)) + r")\b")

path = root + "/src/se_battle_presentation.c"
lines = open(path, encoding="utf-8").read().splitlines(True)
kept = []
for line in lines:
    if pat.search(line) and line.lstrip().startswith("case "):
        continue
    kept.append(line)
open(path, "w", encoding="utf-8", newline="\n").write("".join(kept))

path = root + "/src/region_map.c"
text = open(path, encoding="utf-8").read()
for heal_id in sorted(heals, key=len, reverse=True):
    text = text.replace(heal_id, "HEAL_LOCATION_NONE")
for map_id in sorted(deleted, key=len, reverse=True):
    text = re.sub(r"\b" + map_id + r"\b", "MAP_VERMILION_CITY", text)
open(path, "w", encoding="utf-8", newline="\n").write(text)
print("patched battle presentation and region map")
