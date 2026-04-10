#ifndef PLAYER_H
#define PLAYER_H

#include "Character.h"

class Player : public Character {
private:
    int experience;
    int level;

public:
    Player(const std::string& name);

    // Getters
    int getExperience() const { return experience; }
    int getLevel() const { return level; }

    // Actions
    void gainExperience(int exp);
    void levelUp();
    void attack(Character& target);

    // Display
    void displayStats() const override;
};

#endif // PLAYER_H
