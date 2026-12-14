// Super Emerald: new Hoenn story scenes (AUDIT passes 57-58). Object visibility for the rival
// late in the story and for Zinnia after the League.
#include "global.h"
#include "event_data.h"
#include "constants/flags.h"

// TRUE if the object with this FLAG_SE_HOBJ_* flag is hidden at this point
bool32 SE_HOENN_IsObjectHidden(u16 flagId)
{
    bool32 champion = FlagGet(FLAG_SYS_GAME_CLEAR);

    switch (flagId)
    {
    case FLAG_SE_HOBJ_RIVAL_MOSSDEEP:
        return champion || !FlagGet(FLAG_RECEIVED_HM_DIVE) || FlagGet(FLAG_SE_HOENN_RIVAL_MOSSDEEP);
    case FLAG_SE_HOBJ_RIVAL_EVERGRANDE:
        return champion || !FlagGet(FLAG_BADGE08_GET) || FlagGet(FLAG_SE_HOENN_RIVAL_EVERGRANDE);
    case FLAG_SE_HOBJ_ZINNIA_FALLS:
        return !champion || FlagGet(FLAG_SE_ZINNIA_MET_FALLS);
    case FLAG_SE_HOBJ_ZINNIA_SPACE_CENTER:
        return !FlagGet(FLAG_SE_ZINNIA_MET_FALLS) || FlagGet(FLAG_SE_ZINNIA_SPACE_CENTER);
    case FLAG_SE_HOBJ_ZINNIA_SKY_PILLAR:
        return !FlagGet(FLAG_SE_ZINNIA_SPACE_CENTER) || FlagGet(FLAG_SE_ZINNIA_SKY_PILLAR);
    }
    return FALSE;
}
