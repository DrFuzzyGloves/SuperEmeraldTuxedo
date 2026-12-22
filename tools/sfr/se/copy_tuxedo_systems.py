import os
import shutil

src = "/home/joshl08/Pokemon-Tuxedo"
dst = "/home/joshl08/SuperEmeraldTuxedo"

sources = [
    "nuzlocke.c", "reset_system.c", "player_level.c", "wild_zones.c", "wild_families.c",
    "overworld_wild.c", "enemy_rosters.c", "boss_roster.c", "player_shop.c", "legend_hunt.c",
    "stagebox.c", "gameplay_data.c", "option_menu.c", "caps.c",
]
headers = [
    "nuzlocke.h", "reset_system.h", "player_level.h", "wild_families.h", "overworld_wild.h",
    "enemy_rosters.h", "boss_roster.h", "player_shop.h", "legend_hunt.h", "stagebox.h",
    "gameplay_data.h", "caps.h",
]
for name in sources:
    shutil.copy2(os.path.join(src, "src", name), os.path.join(dst, "src", name))
    print("src", name)
for name in headers:
    shutil.copy2(os.path.join(src, "include", name), os.path.join(dst, "include", name))
    print("hdr", name)
for rel in [
    "include/constants/wild_zones.h",
    "include/constants/wild_families.h",
    "src/data/boss_rosters.h",
    "src/data/wild_families.h",
    "src/data/wild_zones.h",
]:
    shutil.copy2(os.path.join(src, rel), os.path.join(dst, rel))
    print(rel)

for rel in ["src/option_menu.c", "src/nuzlocke.c", "src/gameplay_data.c"]:
    path = os.path.join(dst, rel)
    text = open(path, encoding="utf-8").read()
    text = text.replace("gSaveBlock3Ptr->nuzlocke", "gNuzlockeSave")
    text = text.replace('#include "constants/wild_encounter.h"', '#include "constants/tuxedo_wild.h"')
    open(path, "w", encoding="utf-8", newline="\n").write(text)
print("adapted")
