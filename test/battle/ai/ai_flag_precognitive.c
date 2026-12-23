#include "global.h"
#include "test/battle.h"
#include "battle_ai_util.h"

#define BOSS_FLAGS (AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_TRY_TO_FAINT | AI_FLAG_CHECK_VIABILITY | AI_FLAG_HP_AWARE | AI_FLAG_SMART_SWITCHING | AI_FLAG_SMART_MON_CHOICES | AI_FLAG_PP_STALL_PREVENTION | AI_FLAG_SMART_TERA | AI_FLAG_OMNISCIENT | AI_FLAG_RANDOMIZE_SWITCHIN)
#define PRECOG_FLAGS (BOSS_FLAGS | AI_FLAG_PRECOGNITIVE)

AI_DOUBLE_BATTLE_TEST("AI_FLAG_PRECOGNITIVE: without precog Electabuzz still aims at the Pokemon that was out")
{
    GIVEN {
        AI_FLAGS(BOSS_FLAGS);
        PLAYER(SPECIES_TURTWIG) { Level(15); Moves(MOVE_WITHDRAW); MaxHP(200); HP(200); }
        PLAYER(SPECIES_SANDILE) { Level(15); Moves(MOVE_BITE); MaxHP(200); HP(200); }
        PLAYER(SPECIES_SQUIRTLE) { Level(15); Moves(MOVE_WATER_GUN); MaxHP(200); HP(200); }
        OPPONENT(SPECIES_ELECTABUZZ) { Level(20); Moves(MOVE_THUNDERBOLT, MOVE_AQUA_JET); }
        OPPONENT(SPECIES_LARVITAR) { Level(16); Moves(MOVE_SCARY_FACE); }
    } WHEN {
        TURN {
            MOVE(playerLeft, MOVE_WITHDRAW);
            SWITCH(playerRight, 2);
            EXPECT_MOVE(opponentLeft, MOVE_THUNDERBOLT, target: playerLeft);
            SEND_OUT(playerRight, 2);
        }
    }
}

AI_DOUBLE_BATTLE_TEST("AI_FLAG_PRECOGNITIVE: rescoring after a switch uses the incoming Pokemon")
{
    GIVEN {
        AI_FLAGS(PRECOG_FLAGS);
        PLAYER(SPECIES_TURTWIG) { Level(15); Moves(MOVE_WITHDRAW); MaxHP(200); HP(200); }
        PLAYER(SPECIES_SANDILE) { Level(15); Moves(MOVE_BITE); MaxHP(200); HP(200); }
        PLAYER(SPECIES_SQUIRTLE) { Level(15); Moves(MOVE_WATER_GUN); MaxHP(200); HP(200); }
        OPPONENT(SPECIES_ELECTABUZZ) { Level(20); Moves(MOVE_THUNDERBOLT, MOVE_AQUA_JET); }
        OPPONENT(SPECIES_LARVITAR) { Level(16); Moves(MOVE_SCARY_FACE); }
    } WHEN {
        TURN {
            MOVE(playerLeft, MOVE_WITHDRAW);
            SWITCH(playerRight, 2);
            EXPECT_MOVE(opponentLeft, MOVE_THUNDERBOLT, target: playerRight);
            SEND_OUT(playerRight, 2);
        }
    }
}

AI_DOUBLE_BATTLE_TEST("AI_FLAG_PRECOGNITIVE: Tirtouga rechecks after Sandile switches to Squirtle")
{
    GIVEN {
        AI_FLAGS(PRECOG_FLAGS);
        PLAYER(SPECIES_TURTWIG) { Level(15); Moves(MOVE_TACKLE, MOVE_WITHDRAW, MOVE_ABSORB, MOVE_RAZOR_LEAF); }
        PLAYER(SPECIES_SANDILE) { Level(15); Moves(MOVE_BITE, MOVE_SAND_ATTACK, MOVE_HONE_CLAWS, MOVE_SAND_TOMB); }
        PLAYER(SPECIES_SQUIRTLE) { Level(15); Moves(MOVE_RAPID_SPIN, MOVE_BITE, MOVE_WATER_PULSE, MOVE_WITHDRAW); }
        PLAYER(SPECIES_TOTODILE) { Level(15); Moves(MOVE_SCRATCH, MOVE_LEER, MOVE_WATER_GUN, MOVE_BITE); }
        OPPONENT(SPECIES_TIRTOUGA) { Level(15); Ability(ABILITY_SOLID_ROCK); Moves(MOVE_AQUA_JET, MOVE_SMACK_DOWN, MOVE_ANCIENT_POWER, MOVE_BITE); }
        OPPONENT(SPECIES_LARVITAR) { Level(16); Moves(MOVE_BITE, MOVE_SCARY_FACE, MOVE_ROCK_SLIDE, MOVE_PAYBACK); }
    } WHEN {
        TURN {
            MOVE(playerLeft, MOVE_WITHDRAW);
            SWITCH(playerRight, 2);
            EXPECT_MOVE(opponentLeft, MOVE_ANCIENT_POWER, target: playerRight);
            SEND_OUT(playerRight, 2);
        }
    }
}
