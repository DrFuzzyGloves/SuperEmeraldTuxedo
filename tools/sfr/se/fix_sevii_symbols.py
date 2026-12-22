import re

root = "/home/joshl08/SuperEmeraldTuxedo"
text = open(root + "/include/constants/sevii_removed.h", encoding="utf-8").read().splitlines()
maps = []
locals_ = []
for line in text:
    match = re.match(r"#define\s+(MAP_[A-Z0-9_]+)\s+(\d+)", line)
    if match:
        maps.append((match.group(1), match.group(2)))
        continue
    match = re.match(r"#define\s+(LOCALID_[A-Z0-9_]+)\s+(\d+)", line)
    if match:
        locals_.append(line)

header = [
    "#ifndef GUARD_CONSTANTS_SEVII_REMOVED_H",
    "#define GUARD_CONSTANTS_SEVII_REMOVED_H",
    "",
    "// map_groups.h still emits these as macros for unused maps.",
    "// The warp macros need assembler symbols, so drop the macros here.",
]
for name, _value in maps:
    header.append("#undef " + name)
header.append("")
header.extend(locals_)
header.append("")
header.append("#endif")
open(root + "/include/constants/sevii_removed.h", "w", encoding="utf-8", newline="\n").write("\n".join(header) + "\n")

sets = ["@ Assembler symbols for removed maps whose scripts are kept for shared text."]
for name, value in maps:
    sets.append("\t.set %s, %s" % (name, value))
open(root + "/data/scripts/sevii_removed_maps.inc", "w", encoding="utf-8", newline="\n").write("\n".join(sets) + "\n")

scripts = open(root + "/data/event_scripts.s", encoding="utf-8").read()
needle = '#include "constants/sevii_removed.h"\n'
insert = needle + '\t.include "data/scripts/sevii_removed_maps.inc"\n'
if "sevii_removed_maps.inc" not in scripts:
    scripts = scripts.replace(needle, insert)
    open(root + "/data/event_scripts.s", "w", encoding="utf-8", newline="\n").write(scripts)
print("maps", len(maps), "locals", len(locals_))
