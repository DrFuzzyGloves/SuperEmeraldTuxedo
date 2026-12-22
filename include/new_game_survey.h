#ifndef GUARD_NEW_GAME_SURVEY_H
#define GUARD_NEW_GAME_SURVEY_H

#include "task.h"

void StartNewGameSurvey(u8 taskId, TaskFunc resumeFunc, u16 borderTile);
void ApplyStagedNewGameSurvey(void);
bool8 NewGameSurvey_HasStagedAnswers(void);

#endif // GUARD_NEW_GAME_SURVEY_H
