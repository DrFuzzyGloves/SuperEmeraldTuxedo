from pathlib import Path

text = Path("/home/joshl08/SuperEmeraldTuxedo/poketuxedosuper.map").read_text(errors="ignore")
end = None
for line in text.splitlines():
    if "__rom_end" in line and "0x" in line:
        for part in line.split():
            if part.startswith("0x") or part.startswith("0X"):
                end = int(part, 16)
                break
print("rom_end", hex(end) if end else "missing", "free", (0x0A000000 - end) if end else "n/a")

names = [
    "RollWildZoneMon",
    "Nuzlocke_OnTrainerBattle",
    "ApplyBossRoster",
    "ShowBattleStageboxes",
    "CB2_InitOptionMenu",
    "PlayerShop_ShouldOverrideMart",
    "LegendHunt_OnWildEncounter",
    "GetWildEncounterMode",
    "ApplyPlayerLevel",
    "CreateEnemyRosterParty",
]
for name in names:
    print(name, "linked" if name in text else "absent")
