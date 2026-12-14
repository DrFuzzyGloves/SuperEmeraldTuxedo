#ifndef GUARD_CONSTANTS_FLAGS_SE_HOENN_H
#define GUARD_CONSTANTS_FLAGS_SE_HOENN_H

// Super Emerald: new Hoenn story scenes (AUDIT pass 57 on). Free part of the Johto extended block, 0x26A0-0x26EF.
#define FLAG_SE_HOENN_RIVAL_MOSSDEEP     0x26A0 // the rival gave the Dive Balls in Mossdeep City
#define FLAG_SE_HOENN_RIVAL_EVERGRANDE   0x26A1 // beat the rival at the Victory Road entrance
// Zinnia and the meteoroid, after the Hoenn League (AUDIT pass 58)
#define FLAG_SE_ZINNIA_MET_FALLS         0x26A2 // beat Zinnia in Meteor Falls
#define FLAG_SE_ZINNIA_SPACE_CENTER      0x26A3 // Zinnia explained the meteoroid at the Space Center
#define FLAG_SE_ZINNIA_SKY_PILLAR        0x26A4 // beat Zinnia at the top of Sky Pillar; Rayquaza destroyed the meteoroid
#define FLAG_SE_ZINNIA_EPILOGUE          0x26A5 // the Space Center scientist told of the signal near Birth Island

// Objects shown or hidden by SE_HOENN_IsObjectHidden (se_hoenn.c), not by their own value
#define FLAG_SE_HOBJ_START               0x26B0
#define FLAG_SE_HOBJ_RIVAL_MOSSDEEP      0x26B0 // Mossdeep City, from HM08 until the Dive Balls are given
#define FLAG_SE_HOBJ_RIVAL_EVERGRANDE    0x26B1 // Ever Grande City, with eight badges until beaten
#define FLAG_SE_HOBJ_ZINNIA_FALLS        0x26B2 // Meteor Falls, after the Hall of Fame until beaten
#define FLAG_SE_HOBJ_ZINNIA_SPACE_CENTER 0x26B3 // Mossdeep Space Center 1F, until she has spoken
#define FLAG_SE_HOBJ_ZINNIA_SKY_PILLAR   0x26B4 // Sky Pillar top, until beaten
#define FLAG_SE_HOBJ_END                 0x26BF

#endif // GUARD_CONSTANTS_FLAGS_SE_HOENN_H
