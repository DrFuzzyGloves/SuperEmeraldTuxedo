import json
import subprocess

raw = subprocess.check_output(["git", "show", "HEAD:data/maps/map_groups.json"], cwd="/home/joshl08/SuperEmeraldTuxedo")
groups = json.loads(raw)
for name in (
    "gMapGroup_SpecialArea_Frlg",
    "gMapGroup_IndoorRoute22_Frlg",
    "gMapGroup_IndoorRoute104Prototype",
):
    print(name, groups.get(name))
