#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <string>
#include <vector>

struct ScoreEntry {
    std::string playerName;
    int score;
    int level;
};

struct PlayerStats {
    std::string playerName;
    int totalGames;
    int wins;
    int losses;
    int highestScore;
    int highestLevel;
    int totalDamageDealt;
    int totalDamageTaken;
    int enemiesDefeated;
};

class DatabaseManager {
public:
    DatabaseManager();
    ~DatabaseManager() = default;

    bool saveScore(const std::string& playerName, int score, int level);
    std::vector<ScoreEntry> getTopScores(int limit = 10);
    bool initializeDatabase();

    bool savePlayerStats(const PlayerStats& stats);
    PlayerStats getPlayerStats(const std::string& playerName);
    bool playerExists(const std::string& playerName);

    bool saveGame(const std::string& playerName, int level, int hp, int maxHp, int experience, int round);
    bool loadGame(const std::string& playerName, int& level, int& hp, int& maxHp, int& experience, int& round);
    bool deleteSave(const std::string& playerName);

private:
    std::vector<ScoreEntry> scores;
    std::vector<PlayerStats> playerStats;
};

#endif // DATABASEMANAGER_H
