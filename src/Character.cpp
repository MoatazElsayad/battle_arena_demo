#include "Character.h"
#include <iostream>
#include <algorithm>

Character::Character(const std::string& name, int health, int attack, int defense, CharacterType type)
    : name(name), health(health), maxHealth(health), attack(attack), defense(defense), type(type) {}

void Character::takeDamage(int damage) {
    int actualDamage = std::max(0, damage - defense);
    health -= actualDamage;
    if (health < 0) health = 0;
}

int Character::calculateDamage() const {
    return attack;
}

void Character::heal(int amount) {
    health = std::min(maxHealth, health + amount);
}

void Character::displayStats() const {
    std::cout << "=== " << name << " ===" << std::endl;
    std::cout << "Health: " << health << "/" << maxHealth << std::endl;
    std::cout << "Attack: " << attack << std::endl;
    std::cout << "Defense: " << defense << std::endl;
    std::cout << "Type: " << (type == CharacterType::PLAYER ? "Player" : "Enemy") << std::endl;
}
