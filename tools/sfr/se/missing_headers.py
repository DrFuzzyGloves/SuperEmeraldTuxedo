import os
import re

root = "/home/joshl08/SuperEmeraldTuxedo"
src_root = "/home/joshl08/Pokemon-Tuxedo"
files = []
for folder in ("src", "include"):
    for dirpath, _, names in os.walk(os.path.join(root, folder)):
        for name in names:
            if name.endswith((".c", ".h")):
                files.append(os.path.join(dirpath, name))

missing = set()
pat = re.compile(r'#include\s+"([^"]+)"')
for path in files:
    try:
        text = open(path, encoding="utf-8").read()
    except UnicodeDecodeError:
        continue
    for inc in pat.findall(text):
        candidates = [
            os.path.join(root, inc),
            os.path.join(root, "include", inc),
            os.path.join(root, "src", inc),
        ]
        if any(os.path.isfile(c) for c in candidates):
            continue
        missing.add(inc)

for inc in sorted(missing):
    tuxedo = [
        os.path.join(src_root, inc),
        os.path.join(src_root, "include", inc),
        os.path.join(src_root, "src", inc),
    ]
    found = next((c for c in tuxedo if os.path.isfile(c)), None)
    print(("COPY " if found else "NONE ") + inc + ((" <- " + found) if found else ""))
