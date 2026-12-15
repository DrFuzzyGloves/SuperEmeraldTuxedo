#ifndef GUARD_ROAMER_H
#define GUARD_ROAMER_H

struct Roamer *GetRoamer(u32 index);
bool32 IsRoamerActive(u32 index);
void DeactivateAllRoamers(void);
void StartJohtoBeasts(void);
void SE_StartSinnohRoamer(void);
void SE_ResolveSinnohRoamerBattle(u32 index, u32 outcome);
u16 SE_GetSinnohRoamerMapSection(enum Species species);
void InitRoamer(void);
void UpdateLocationHistoryForRoamer(void);
void RoamerMoveToOtherLocationSet(u32 roamerIndex);
void RoamerMove(u32 roamerIndex);
bool8 IsRoamerAt(u32 roamerIndex, u8 mapGroup, u8 mapNum);
void CreateRoamerMonInstance(u32 roamerIndex);
bool8 TryStartRoamerEncounter(void);
void UpdateRoamerHPStatus(struct Pokemon *mon);
void SetRoamerInactive(u32 roamerIndex);
void GetRoamerLocation(u32 roamerIndex, u8 *mapGroup, u8 *mapNum);
bool8 TryAddRoamer(enum Species species, u8 level);
void MoveAllRoamersToOtherLocationSets(void);
void MoveAllRoamers(void);

extern u8 gEncounteredRoamerIndex;

#endif // GUARD_ROAMER_H
