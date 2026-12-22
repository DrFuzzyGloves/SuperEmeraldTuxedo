import re
text = open("/home/joshl08/SuperEmeraldTuxedo/poketuxedosuper.map", encoding="utf-8", errors="ignore").read()
match = re.search(r"0x([0-9a-fA-F]+)\s+__rom_end", text)
end = int(match.group(1), 16)
print(hex(end), 0x0A000000 - end)
