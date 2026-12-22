import json

path = "/home/joshl08/SuperEmeraldTuxedo/data/maps/map_groups.json"
groups = json.load(open(path))
empty = [name for name in groups["group_order"] if not groups.get(name)]
print("empty", empty)
groups["group_order"] = [name for name in groups["group_order"] if groups.get(name)]
for name in empty:
    groups.pop(name, None)
with open(path, "w", newline="\n") as f:
    json.dump(groups, f, indent=2)
    f.write("\n")
