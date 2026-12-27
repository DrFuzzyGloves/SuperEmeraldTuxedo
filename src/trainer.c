#include "global.h"
#include "constants/trainers.h"
#include "field_player_avatar.h"

static enum TrainerPicID GetEmeraldTrainerPic(enum Gender gender)
{
    return gender == MALE ? TRAINER_PIC_BRENDAN : TRAINER_PIC_MAY;
}
static enum TrainerPicID GetRSTrainerPic(enum Gender gender)
{
    return gender == MALE ? TRAINER_PIC_RS_BRENDAN : TRAINER_PIC_RS_MAY;
}

static enum TrainerPicID GetKantoTrainerPic(enum Gender gender)
{
    return gender == MALE ? TRAINER_PIC_RED : TRAINER_PIC_LEAF;
}

enum TrainerPicID GetPlayerTrainerPic(enum Gender gender, enum GameVersion version)
{
    switch (version)
    {
        case VERSION_SAPPHIRE:
        case VERSION_RUBY:
            return GetRSTrainerPic(gender);
        case VERSION_LEAF_GREEN:
        case VERSION_FIRE_RED:
            return GetKantoTrainerPic(gender);
        case VERSION_EMERALD:
        default:
            return GetEmeraldTrainerPic(gender);
    }
}

enum TrainerPicID GetLocalPlayerTrainerPic(void)
{
    switch (GetPlayerAppearance())
    {
    case PLAYER_APPEARANCE_RED:
        return TRAINER_PIC_RED;
    case PLAYER_APPEARANCE_LEAF:
        return TRAINER_PIC_LEAF;
    case PLAYER_APPEARANCE_GOLD:
        return TRAINER_PIC_PLAYER_GOLD;
    case PLAYER_APPEARANCE_KRIS:
        return TRAINER_PIC_PLAYER_KRIS;
    case PLAYER_APPEARANCE_MAY:
        return TRAINER_PIC_MAY;
    case PLAYER_APPEARANCE_LUCAS:
        return TRAINER_PIC_PLAYER_LUCAS;
    case PLAYER_APPEARANCE_XY_G:
    case PLAYER_APPEARANCE_DAWN:
        return TRAINER_PIC_PLAYER_XY_GIRL;
    case PLAYER_APPEARANCE_S_ASH:
        return TRAINER_PIC_PLAYER_SINNOH_ASH;
    case PLAYER_APPEARANCE_H_ASH:
        return TRAINER_PIC_PLAYER_HOENN_ASH;
    case PLAYER_APPEARANCE_BRENDAN:
    default:
        return TRAINER_PIC_BRENDAN;
    }
}
