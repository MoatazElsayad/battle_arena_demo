#include "GameManager.h"
#include <cstdlib>
#include <ctime>
#include <sstream>

GameManager::GameManager() : currentState(GameState::MENU), roundCount(0) {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
}

void GameManager::startGame(const std::string& playerName) {
    const std::string resolvedName = playerName.empty() ? "Hero" : playerName;
    player = std::make_unique<Player>(resolvedName);
    currentState = GameState::BATTLE;
    roundCount = 0;
    createEnemy();

    std::ostringstream intro;
    intro << "Welcome, " << resolvedName << "!\n";
    intro << "A wild " << currentEnemy->getName() << " enters the arena.";
    lastBattleMessage = intro.str();
}

void GameManager::returnToMenu() {
    currentState = GameState::MENU;
    currentEnemy.reset();
    player.reset();
    roundCount = 0;
    lastBattleMessage = "Back at the arena gate.";
}

std::string GameManager::processBattleState() {
    if (!isBattleActive() || !player || !currentEnemy) {
        return {};
    }

    checkBattleEnd(lastBattleMessage);
    return lastBattleMessage;
}

bool GameManager::checkBattleEnd(std::string& battleSummary) {
    if (!player->isAlive()) {
        endGame(false, battleSummary);
        return true;
    }

    if (!currentEnemy->isAlive()) {
        player->gainExperience(currentEnemy->getRewardExp());
        battleSummary += "\n" + currentEnemy->getName() + " has been defeated!";

        if (player->getLevel() >= 3) {
            endGame(true, battleSummary);
            return true;
        }

        createEnemy();
        battleSummary += "\nA new challenger appears: " + currentEnemy->getName() + ".";
        return false;
    }

    return false;
}

void GameManager::createEnemy() {
    static int enemyCount = 1;
    const std::string enemyNames[] = {"Goblin", "Orc", "Troll", "Dragon", "Dark Knight"};

    const std::string name = enemyNames[std::rand() % 5] + " " + std::to_string(enemyCount);
    const int health = 55 + (enemyCount * 12);
    const int attack = 8 + (enemyCount * 3);
    const int defense = 2 + enemyCount;

    currentEnemy = std::make_unique<Enemy>(name, health, attack, defense, 60 + enemyCount * 15);
    ++enemyCount;
}

void GameManager::endGame(bool victory, std::string& battleSummary) {
    currentState = victory ? GameState::VICTORY : GameState::GAME_OVER;
    battleSummary += victory
        ? "\n\nYou conquered the arena and won the demo!"
        : "\n\nYou were defeated. The crowd demands another run.";
}
