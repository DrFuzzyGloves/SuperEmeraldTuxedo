#ifndef GUARD_CONSTANTS_FLAGS_SE_TERA_H
#define GUARD_CONSTANTS_FLAGS_SE_TERA_H

// Super Emerald: Terastallization and Geeta, Paldea's Champion, in Johto (AUDIT passes 43-44).
// Johto extended block 0x2670-0x268F.
#define FLAG_SE_TERA_ORB_CHARGED         0x2670 // B_FLAG_TERA_ORB_CHARGED: recharged by healing at a Pokémon Center
#define FLAG_SE_TERA_GEETA_MET           0x2671 // Safari Zone gate: Geeta explained Terastallization, battle won, Tera Orb given
#define FLAG_SE_TERA_GEETA_LOST          0x2672 // lost her first battle once (her lines change)
#define FLAG_SE_TERA_GEETA_BLACKTHORN    0x2673 // talked to her in Blackthorn City
#define FLAG_SE_TERA_GEETA_REMATCH       0x2674 // beat her stronger team on Route 26, before Victory Road
#define FLAG_SE_TERA_BLAST_TM_RECEIVED   0x2675 // received TM93 at the Safari Zone gate
#define FLAG_SE_TERA_SHARDS_EXPLAINED    0x2676 // the Tera researcher of the Safari Zone gate introduced herself
#define FLAG_SE_GEETA_PARADOX_GREAT_TUSK   0x2677
#define FLAG_SE_GEETA_PARADOX_IRON_TREADS  0x2678

// Geeta's objects: shown or hidden by SE_TERA_IsObjectHidden (event_object_movement.c), not by their own value
#define FLAG_SE_TOBJ_START               0x2680
#define FLAG_SE_TOBJ_GEETA_SAFARI        0x2680 // Safari Zone gate, before her first battle and after her Route 26 rematch
#define FLAG_SE_TOBJ_GEETA_BLACKTHORN    0x2681 // Blackthorn City, after the Safari, until the player talks to her
#define FLAG_SE_TOBJ_GEETA_ROUTE26       0x2682 // Route 26, with the eight Johto badges, until her rematch is won
#define FLAG_SE_TOBJ_TERA_RESEARCHER     0x2683 // Safari Zone gate, once the player has the Tera Orb
#define FLAG_SE_TOBJ_END                 0x2683

#endif // GUARD_CONSTANTS_FLAGS_SE_TERA_H
