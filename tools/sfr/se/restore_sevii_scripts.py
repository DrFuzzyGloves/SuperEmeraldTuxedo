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

deleted = []
for group in groups["group_order"]:
    for folder in groups[group]:
        if folder not in current_maps:
            deleted.append(folder)

# Restore script and text sources only. Layouts and map headers stay deleted.
for folder in deleted:
    listing = subprocess.check_output(["git", "ls-tree", "-r", "--name-only", "HEAD", "data/maps/" + folder], cwd=root, text=True)
    for rel in listing.splitlines():
        if rel.endswith("scripts.inc") or rel.endswith("text.inc") or "/text" in rel:
            subprocess.check_call(["git", "checkout", "HEAD", "--", rel], cwd=root)

# Stub constants that regenerated headers will drop.
stub_lines = [
    "#ifndef GUARD_CONSTANTS_SEVII_REMOVED_H",
    "#define GUARD_CONSTANTS_SEVII_REMOVED_H",
    "",
]
map_header = open(root + "/include/constants/map_groups.h", encoding="utf-8").read().splitlines()
event_header = open(root + "/include/constants/map_event_ids.h", encoding="utf-8").read().splitlines()
deleted_ids = set()
for folder in deleted:
    text = subprocess.check_output(["git", "show", "HEAD:data/maps/%s/map.json" % folder], cwd=root)
    deleted_ids.add(json.loads(text)["id"])

for line in map_header:
    match = re.match(r"\s*(MAP_[A-Z0-9_]+)\s*=", line)
    define = re.match(r"#define\s+(MAP_[A-Z0-9_]+)\s+", line)
    name = None
    if match:
        name = match.group(1)
    elif define:
        name = define.group(1)
    if name in deleted_ids:
        if line.strip().startswith("#define"):
            stub_lines.append(line)
        else:
            # enum form: keep the assigned value
            stub_lines.append("#define " + line.strip().rstrip(","))

# Local ids belonging to deleted maps, copied from the current generated header.
keep = False
for line in event_header:
    if line.startswith("// MAP_"):
        map_name = line[3:].strip()
        keep = map_name in deleted_ids
        continue
    if keep and line.startswith("#define LOCALID_"):
        stub_lines.append(line)

stub_lines.append("")
stub_lines.append("#endif")
open(root + "/include/constants/sevii_removed.h", "w", encoding="utf-8", newline="\n").write("\n".join(stub_lines) + "\n")

scripts = open(root + "/data/event_scripts.s", encoding="utf-8").read()
if "constants/sevii_removed.h" not in scripts:
    scripts = scripts.replace('#include "constants/maps.h"\n', '#include "constants/maps.h"\n#include "constants/sevii_removed.h"\n')
includes = []
for folder in deleted:
    inc = '\t.include "data/maps/%s/scripts.inc"\n' % folder
    if inc not in scripts and os.path.isfile(root + "/data/maps/%s/scripts.inc" % folder):
        includes.append(inc)
if includes:
    scripts += "\n@ Script text from removed Sevii maps, kept so shared trainer and tutor tables still link.\n"
    scripts += "".join(includes)
if 'data/scripts/trainer_tower.inc' not in scripts:
    scripts = scripts.replace('\t.include "data/scripts/fame_checker_frlg.inc"\n', '\t.include "data/scripts/trainer_tower.inc"\n\t.include "data/scripts/fame_checker_frlg.inc"\n')
if 'data/scripts/se_zquest.inc' not in scripts:
    scripts = scripts.replace('\t@ Sevii Z-quest scripts removed with the Sevii maps.\n', '\t.include "data/scripts/se_zquest.inc" @ Super Emerald\n')
open(root + "/data/event_scripts.s", "w", encoding="utf-8", newline="\n").write(scripts)
print("deleted folders", len(deleted), "script includes", len(includes), "stub lines", len(stub_lines))
