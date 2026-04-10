#ifndef ENUMS_H
#define ENUMS_H

enum class CharacterType {
    PLAYER,
    ENEMY
};

enum class AttackType {
    MELEE,
    RANGED,
    MAGIC
};

enum class GameState {
    MENU,
    BATTLE,
    GAME_OVER,
    VICTORY
};

#endif // ENUMS_H
