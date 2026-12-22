#ifndef GUARD_FREE_TRAIN_SCREEN_H
#define GUARD_FREE_TRAIN_SCREEN_H

struct Pokemon;

void ShowFreeTrainScreen(struct Pokemon *party, u8 slotId, void (*callback)(void));

#endif // GUARD_FREE_TRAIN_SCREEN_H
