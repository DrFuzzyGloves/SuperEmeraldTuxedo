#ifndef GUARD_NEW_GAME_H
#define GUARD_NEW_GAME_H

extern bool8 gDifferentSaveFile;
// Shortcuts some randomness in berry_blender.c, and enables debug printing
// in contest.c.
extern bool8 gEnableContestDebugging;

void SetTrainerId(u32 trainerId, u8 *dst);
u32 GetTrainerId(u8 *trainerId);
void CopyTrainerId(u8 *dst, u8 *src);
void NewGameInitData(void);
void ResetMenuAndMonGlobals(void);
void Sav2_ClearSetDefault(void);
void Special_MarkResetPlusRun(void);
void Special_MarkResetStandardRun(void);
void Special_SetResetStartHoenn(void);
void Special_SetResetStartKanto(void);
void Special_SetResetStartCurrentRegion(void);
void Special_GetResetStartRegion(void);
void Special_ClearRegionTravelLabReturn(void);
void Special_TakeRegionTravelLabReturn(void);
void ResetPlusInitData(void);
void SyncDifficultyToSaveBlock(void);
void SyncClockToSystemTime(void);
void ApplyBattleStyleFromAiDifficulty(void);
void ApplyDifficultyPreset(u8 level);
void Special_ApplyDifficultyPreset(void);
void Special_BeginProfessorStartOver(void);
void Special_FinishProfessorStartOver(void);
void Special_TryAwardRegionTicket(void);
void Special_PrepareProfessorLabArrival(void);
void Special_SkipHoennIntro(void);
void Special_ReadyPetalburgGym(void);
void Special_ArmProfessorPrompt(void);
void Special_MigrateRegionTicket(void);
void GetPlayerStartRegion(void);
void SetChosenStartRegion(u8 region);
void MarkRegionObedienceOff(u8 region);
bool8 RegionObedienceIsOff(void);
void Special_MarkCurrentRegionFreshStart(void);

#endif // GUARD_NEW_GAME_H
