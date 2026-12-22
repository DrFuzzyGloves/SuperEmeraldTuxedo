#!/usr/bin/env python3
"""Compile a ROM-sized copy of the boss roster source.

The editable source keeps empty SPECIES_NONE slots. Trailing empty ace slots
and empty filler slots are omitted from the compiled header. aceCount records
how many ace entries remain, including any empty slot that sits before a filled one.
"""
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
SRC = ROOT / "src/data/boss_rosters.h"
OUT = ROOT / "build/generated/boss_rosters_build.h"

ACE_START = re.compile(r"^static const struct BossAceEntry (s\w+)\[\] =\s*$")
FAM_START = re.compile(r"^static const enum Species (s\w+)\[\] =\s*$")
POOL_ACES = re.compile(r"^(\s*)\.aces = (s\w+)\s*,?\s*$")
FAMILY = re.compile(r"\.family = (SPECIES_[A-Z0-9_]+)")


def split_ace_entries(block_lines):
    entries = []
    current = []
    depth = 0
    started = False
    for line in block_lines:
        if not started:
            if line.strip() == "{":
                started = True
            continue
        if line.strip() == "};" and depth == 0:
            break
        current.append(line)
        depth += line.count("{") - line.count("}")
        if depth == 0 and current:
            entries.append(current)
            current = []
    return entries


def entry_family(entry):
    for line in entry:
        match = FAMILY.search(line)
        if match:
            return match.group(1)
    return "SPECIES_NONE"


def trim_ace_entries(entries):
    last = -1
    for i, entry in enumerate(entries):
        if entry_family(entry) != "SPECIES_NONE":
            last = i
    if last < 0:
        return []
    return entries[: last + 1]


def trim_families(lines):
    kept = []
    saw_none = False
    for line in lines:
        if "SPECIES_" not in line:
            kept.append(line)
            continue
        if "SPECIES_NONE" in line:
            if not saw_none:
                kept.append("    SPECIES_NONE,")
                saw_none = True
            continue
        if not saw_none:
            kept.append(line)
    if not saw_none:
        kept.append("    SPECIES_NONE,")
    return kept


def main():
    lines = SRC.read_text(encoding="utf-8").splitlines()
    ace_counts = {}
    out = []
    i = 0
    while i < len(lines):
        ace = ACE_START.match(lines[i])
        fam = FAM_START.match(lines[i])
        if ace or fam:
            name = (ace or fam).group(1)
            out.append(lines[i])
            i += 1
            block = []
            while i < len(lines):
                block.append(lines[i])
                if lines[i].strip() == "};":
                    i += 1
                    break
                i += 1
            if ace:
                entries = trim_ace_entries(split_ace_entries(block))
                ace_counts[name] = len(entries)
                out.append("{")
                for entry in entries:
                    out.extend(entry)
                out.append("};")
            else:
                body = []
                for line in block:
                    if line.strip() in ("{", "};"):
                        continue
                    body.append(line)
                out.append("{")
                out.extend(trim_families(body))
                out.append("};")
            continue
        pool = POOL_ACES.match(lines[i])
        if pool:
            name = pool.group(2)
            if name not in ace_counts:
                raise SystemExit(f"ace count missing for {name}")
            out.append(f"{pool.group(1)}.aces = {name},")
            out.append(f"{pool.group(1)}.aceCount = {ace_counts[name]}")
            i += 1
            if i < len(lines) and lines[i].strip() == ",":
                i += 1
            continue
        out.append(lines[i])
        i += 1

    OUT.parent.mkdir(parents=True, exist_ok=True)
    OUT.write_text("\n".join(out) + "\n", encoding="utf-8")
    print(f"boss roster arrays {len(ace_counts)}")


if __name__ == "__main__":
    main()
