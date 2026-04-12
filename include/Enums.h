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

enum class AnimationState {
    IDLE,
    RUN,
    ATTACK1,
    ATTACK2,
    ATTACK3,
    STRONG_ATTACK,
    DASH,
    JUMP,
    HURT,
    DEATH
};

#endif // ENUMS_H
