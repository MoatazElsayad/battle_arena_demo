#include "Player.h"
#include <iostream>

Player::Player(const std::string& name)
    : Character(name, 100, 15, 5, CharacterType::PLAYER), experience(0), level(1) {}

void Player::gainExperience(int exp) {
    experience += exp;

    // Check for level up (simple: every 100 exp)
    if (experience >= level * 100) {
        levelUp();
    }
}

void Player::levelUp() {
    level++;
    maxHealth += 20;
    health = maxHealth; // Full heal on level up
    Character::attack += 5;
    defense += 2;
}

void Player::attack(Character& target) {
    int damage = calculateDamage();
    target.takeDamage(damage);

    if (!target.isAlive()) {
        int expGain = 50;
        gainExperience(expGain);
    }
}

void Player::displayStats() const {
    Character::displayStats();
    std::cout << "Level: " << level << std::endl;
    std::cout << "Experience: " << experience << "/" << level * 100 << std::endl;
}
