#!/usr/bin/env python3
"""Pack stripped boss ace bands into 8-byte records.

The editable roster stays src/data/boss_rosters.h. strip_empty.py writes the
ROM-sized header first. This script replaces each band initializer with
BOSS_PACKED_BAND so the compiled table stores the packed bytes.
"""
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
HEADER = ROOT / "build/generated/boss_rosters_build.h"

BAND = re.compile(
    r"\{\s*"
    r"\.moves = \{([^}]+)\},\s*"
    r"\.heldItem = ([A-Za-z0-9_]+),\s*"
    r"\.abilityNum = (\d+),\s*"
    r"\.forcedSpecies = ([A-Za-z0-9_]+),\s*"
    r"\}",
    re.S,
)


def pack_band(match):
    moves = [part.strip() for part in match.group(1).split(",")]
    if len(moves) != 4 or any(not move for move in moves):
        raise SystemExit(f"ace band needs 4 moves: {match.group(0)}")
    item = match.group(2)
    ability = match.group(3)
    species = match.group(4)
    return (
        "BOSS_PACKED_BAND("
        + ", ".join(moves)
        + f", {item}, {ability}, {species})"
    )


def main():
    text = HEADER.read_text(encoding="utf-8")
    packed, count = BAND.subn(pack_band, text)
    if count == 0:
        raise SystemExit("no boss ace bands found to pack")
    if ".moves" in packed or ".heldItem" in packed or ".forcedSpecies" in packed:
        raise SystemExit("unpacked ace band fields remain after packing")
    HEADER.write_text(packed, encoding="utf-8")
    print(f"packed boss ace bands {count}")


if __name__ == "__main__":
    main()
