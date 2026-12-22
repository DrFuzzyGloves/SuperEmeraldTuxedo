from pathlib import Path
import re

path = Path("/home/joshl08/SuperEmeraldTuxedo/src/data/player_shop_catalog.h")
text = path.read_text()
kept = []
removed = 0
for line in text.splitlines(True):
    match = re.search(r"ITEM_TM(\d+)", line)
    if match and int(match.group(1)) > 100:
        removed += 1
        continue
    kept.append(line)
path.write_text("".join(kept))
print(f"removed {removed} catalog lines above TM100")
