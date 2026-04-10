#ifndef ENEMY_H
#define ENEMY_H

#include "Character.h"

class Enemy : public Character {
private:
    int rewardExp;

public:
    Enemy(const std::string& name, int health, int attack, int defense, int rewardExp = 50);

    // Getters
    int getRewardExp() const { return rewardExp; }

    // Actions
    void attack(Character& target);
};

#endif // ENEMY_H
