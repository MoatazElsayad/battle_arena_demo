#include "Enemy.h"
#include <iostream>

Enemy::Enemy(const std::string& name, int health, int attack, int defense, int rewardExp)
    : Character(name, health, attack, defense, CharacterType::ENEMY), rewardExp(rewardExp) {}

void Enemy::attack(Character& target) {
    target.takeDamage(calculateDamage());
}
