from pathlib import Path
import re

root = Path("/home/joshl08/Pokemon-Tuxedo/src")
needles = [
    "Nuzlocke_",
    "RollWildZoneMon",
    "TryGenerateFieldWildMon",
    "WildEncounterUsesZones",
    "ApplyBossRoster",
    "BossRoster_",
    "CreateEnemyRoster",
    "EnemyRoster",
    "ShowBattleStageboxes",
    "HideBattleStageboxes",
    "PlayerShop_",
    "LegendHunt_",
    "ApplyPlayerLevel",
    "PlayerLevel_",
    "OverworldWild",
    "OwWild",
    "Caps_",
    "GetCurrentLevelCap",
    "physSpecSplit",
    "xpShare",
    "gimmickMega",
    "gimmickTera",
    "battleItems",
    "ResetSystem",
    "Special_Reset",
    "ApplyOptionsSoundLive",
    "diffAI",
    "diffLevel",
    "IsGrindItemFree",
]
skip = {
    "nuzlocke.c", "wild_zones.c", "wild_families.c", "boss_roster.c",
    "enemy_rosters.c", "stagebox.c", "player_shop.c", "legend_hunt.c",
    "player_level.c", "overworld_wild.c", "caps.c", "option_menu.c",
    "gameplay_data.c", "reset_system.c", "free_train_screen.c",
    "player_skills_screen.c",
}

for path in sorted(root.glob("*.c")):
    if path.name in skip:
        continue
    hits = []
    for i, line in enumerate(path.read_text(errors="ignore").splitlines(), 1):
        if any(n in line for n in needles):
            hits.append(f"{i}:{line.strip()}")
    if hits:
        print(f"## {path.name}")
        for hit in hits[:40]:
            print(hit)
        if len(hits) > 40:
            print(f"... {len(hits) - 40} more")
