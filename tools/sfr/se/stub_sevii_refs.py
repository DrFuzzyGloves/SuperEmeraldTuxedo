import json
import os
import re
import subprocess

root = "/home/joshl08/SuperEmeraldTuxedo"
raw = subprocess.check_output(["git", "show", "HEAD:data/maps/map_groups.json"], cwd=root)
groups = json.loads(raw)
current = json.load(open(root + "/data/maps/map_groups.json"))
current_maps = set()
for name in current["group_order"]:
    current_maps.update(current[name])

deleted_ids = set()
for group in groups["group_order"]:
    for folder in groups[group]:
        if folder in current_maps:
            continue
        path = root + "/data/maps/" + folder + "/map.json"
        # folder was deleted; recover id from git
        try:
            text = subprocess.check_output(["git", "show", "HEAD:data/maps/%s/map.json" % folder], cwd=root)
        except subprocess.CalledProcessError:
            continue
        deleted_ids.add(json.loads(text)["id"])

deleted_heals = set()
heal_raw = subprocess.check_output(["git", "show", "HEAD:src/data/heal_locations.json"], cwd=root)
heal = json.loads(heal_raw)

def walk(node):
    if isinstance(node, list):
        for item in node:
            walk(item)
    elif isinstance(node, dict):
        if node.get("map") in deleted_ids and "id" in node:
            deleted_heals.add(node["id"])
        for value in node.values():
            walk(value)

walk(heal)
print("deleted maps", len(deleted_ids), "heals", sorted(deleted_heals))

# Longest ids first so MAP_ONE_ISLAND does not eat MAP_ONE_ISLAND_HARBOR.
ids = sorted(deleted_ids, key=len, reverse=True)
heals = sorted(deleted_heals, key=len, reverse=True)

skip_dirs = {".git", "build", "tools"}
exts = {".c", ".h", ".inc", ".json", ".s"}
changed = []
for dirpath, dirs, files in os.walk(root):
    dirs[:] = [d for d in dirs if d not in skip_dirs]
    for filename in files:
        ext = os.path.splitext(filename)[1]
        if ext not in exts:
            continue
        path = os.path.join(dirpath, filename)
        # generated headers are rebuilt
        if path.endswith("map_groups.h") or path.endswith("heal_locations.h") or path.endswith("map_event_ids.h") or path.endswith("layouts.h"):
            continue
        try:
            text = open(path, encoding="utf-8").read()
        except (UnicodeDecodeError, OSError):
            continue
        original = text
        for heal_id in heals:
            text = text.replace(heal_id, "HEAL_LOCATION_NONE")
        for map_id in ids:
            text = re.sub(r"\b" + map_id + r"\b", "MAP_VERMILION_CITY", text)
        if text != original:
            open(path, "w", encoding="utf-8", newline="\n").write(text)
            changed.append(os.path.relpath(path, root))

print("changed", len(changed))
for path in changed:
    print(path)
