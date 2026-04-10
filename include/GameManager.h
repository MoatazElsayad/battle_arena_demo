#ifndef GAMEMANAGER_H
#define GAMEMANAGER_H

#include "Enemy.h"
#include "Enums.h"
#include "Player.h"
#include <memory>
#include <string>

class GameManager {
public:
    GameManager();
    ~GameManager() = default;

    void startGame(const std::string& playerName);
    void returnToMenu();
    std::string processBattleState();

    const Player* getPlayer() const { return player.get(); }
    const Enemy* getCurrentEnemy() const { return currentEnemy.get(); }
    Player* getPlayerMutable() { return player.get(); }
    Enemy* getCurrentEnemyMutable() { return currentEnemy.get(); }
    GameState getCurrentState() const { return currentState; }
    int getRoundCount() const { return roundCount; }
    std::string getLastBattleMessage() const { return lastBattleMessage; }
    bool isBattleActive() const { return currentState == GameState::BATTLE; }

private:
    std::unique_ptr<Player> player;
    std::unique_ptr<Enemy> currentEnemy;
    GameState currentState;
    int roundCount;
    std::string lastBattleMessage;

    bool checkBattleEnd(std::string& battleSummary);
    void createEnemy();
    void endGame(bool victory, std::string& battleSummary);
};

#endif // GAMEMANAGER_H
