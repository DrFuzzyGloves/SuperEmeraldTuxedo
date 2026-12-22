import json
import os
import re
import subprocess

root = "/home/joshl08/SuperEmeraldTuxedo"
groups = json.loads(subprocess.check_output(["git", "show", "HEAD:data/maps/map_groups.json"], cwd=root))
current = json.load(open(root + "/data/maps/map_groups.json"))
current_maps = set()
for name in current["group_order"]:
    current_maps.update(current[name])

deleted_ids = []
for group in groups["group_order"]:
    for folder in groups[group]:
        if folder in current_maps:
            continue
        try:
            text = subprocess.check_output(["git", "show", "HEAD:data/maps/%s/map.json" % folder], cwd=root)
        except subprocess.CalledProcessError:
            continue
        deleted_ids.append(json.loads(text)["id"])

deleted_heals = []
heal = json.loads(subprocess.check_output(["git", "show", "HEAD:src/data/heal_locations.json"], cwd=root))

def walk(node):
    if isinstance(node, list):
        for item in node:
            walk(item)
    elif isinstance(node, dict):
        if node.get("map") in deleted_ids and "id" in node:
            deleted_heals.append(node["id"])
        for value in node.values():
            walk(value)

walk(heal)
pattern = re.compile(r"\b(" + "|".join(sorted(deleted_ids + deleted_heals, key=len, reverse=True)) + r")\b")

skip_dirs = {".git", "build", "tools"}
generated = {"map_groups.h", "heal_locations.h", "map_event_ids.h", "layouts.h", "wild_encounters.h"}
for dirpath, dirs, files in os.walk(root):
    dirs[:] = [d for d in dirs if d not in skip_dirs]
    for filename in files:
        if filename in generated:
            continue
        if os.path.splitext(filename)[1] not in {".c", ".h", ".inc", ".json", ".s"}:
            continue
        path = os.path.join(dirpath, filename)
        try:
            lines = open(path, encoding="utf-8").read().splitlines()
        except (UnicodeDecodeError, OSError):
            continue
        hits = [(i + 1, line) for i, line in enumerate(lines) if pattern.search(line)]
        if hits:
            rel = os.path.relpath(path, root)
            print("%s %d" % (rel, len(hits)))
            for lineno, line in hits[:8]:
                print("  %d:%s" % (lineno, line.strip()[:140]))
