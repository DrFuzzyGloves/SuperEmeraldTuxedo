#ifndef GUARD_OVERWORLD_WILD_H
#define GUARD_OVERWORLD_WILD_H

bool8 OverworldWild_IsEnabled(void);
bool8 OverworldWild_IsActive(void);
bool8 OverworldWild_IsFull(void); // TRUE when OW wild slot cap is reached
bool8 OverworldWild_CanSpawnNow(void); // slot + object + VRAM/palette gates
bool8 OverworldWild_TrySpawnFromPending(bool8 surfing);
bool8 OverworldWild_TryRevealInFront(bool8 onWater); // fishing: spawn sprite only (no battle yet)
bool8 OverworldWild_StartRevealedBattle(void); // start battle from a revealed OW sprite
bool8 OverworldWild_OnPlayerStep(void);
void OverworldWild_Update(void); // per-frame wander + idle spawn timer
void OverworldWild_Clear(void);
void OverworldWild_OnMapConnection(void); // keep on-screen wilds across a camera map change
void OverworldWild_DiscardLoaded(void); // drop saved OW wild sprites; their battle data is not in the save
bool8 OverworldWild_TryInteract(u8 objectEventId); // A-button battle, or ignore a wild with no slot
void OverworldWild_Pause(void);
void OverworldWild_Unpause(void);
void OverworldWild_OnBattleBegin(void); // drop field sprite when transition ends
void OverworldWild_OnReturnToField(void); // re-spawn field sprite after bag/settings/etc.
void OverworldWild_NotifyEncounterOccurred(void); // reset idle timer after any wild encounter
bool8 OverworldWild_EvictFurthestFromPlayer(void); // free furthest temp OW for a real map object

#endif // GUARD_OVERWORLD_WILD_H
