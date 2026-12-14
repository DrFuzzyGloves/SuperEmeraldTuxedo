// Super Emerald: new Hoenn story scenes (AUDIT pass 57). The rival's object visibility.
#include "global.h"
#include "event_data.h"
#include "constants/flags.h"

// TRUE if the object with this FLAG_SE_HOBJ_* flag is hidden at this point
bool32 SE_HOENN_IsObjectHidden(u16 flagId)
{
    if (FlagGet(FLAG_SYS_GAME_CLEAR))
        return TRUE;
    switch (flagId)
    {
    case FLAG_SE_HOBJ_RIVAL_MOSSDEEP:
        return !FlagGet(FLAG_RECEIVED_HM_DIVE) || FlagGet(FLAG_SE_HOENN_RIVAL_MOSSDEEP);
    case FLAG_SE_HOBJ_RIVAL_EVERGRANDE:
        return !FlagGet(FLAG_BADGE08_GET) || FlagGet(FLAG_SE_HOENN_RIVAL_EVERGRANDE);
    }
    return FALSE;
}
