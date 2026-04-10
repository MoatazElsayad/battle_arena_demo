#ifndef CHARACTER_H
#define CHARACTER_H

#include <string>
#include "Enums.h"

class Character {
protected:
    std::string name;
    int health;
    int maxHealth;
    int attack;
    int defense;
    CharacterType type;

public:
    Character(const std::string& name, int health, int attack, int defense, CharacterType type);
    virtual ~Character() = default;

    // Getters
    std::string getName() const { return name; }
    int getHealth() const { return health; }
    int getMaxHealth() const { return maxHealth; }
    int getAttack() const { return attack; }
    int getDefense() const { return defense; }
    CharacterType getType() const { return type; }
    bool isAlive() const { return health > 0; }

    // Actions
    virtual void takeDamage(int damage);
    virtual int calculateDamage() const;
    virtual void heal(int amount);

    // Display
    virtual void displayStats() const;
};

#endif // CHARACTER_H
