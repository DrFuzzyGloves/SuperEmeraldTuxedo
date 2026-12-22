import json, re, subprocess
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
pat = re.compile(r"\b(" + "|".join(sorted(deleted, key=len, reverse=True)) + r")\b")
for path in [
    "src/field_specials.c",
    "src/se_battle_presentation.c",
    "src/region_map.c",
]:
    print("==", path)
    for i, line in enumerate(open(root + "/" + path, encoding="utf-8"), 1):
        if pat.search(line):
            print("%d:%s" % (i, line.rstrip()))
