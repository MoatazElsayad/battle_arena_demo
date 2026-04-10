#include "DatabaseManager.h"
#include <algorithm>
#include <iostream>
#include <QSettings>

DatabaseManager::DatabaseManager() {
    initializeDatabase();
}

bool DatabaseManager::saveScore(const std::string& playerName, int score, int level) {
    scores.push_back({playerName, score, level});
    std::cout << "Score saved for " << playerName << ": " << score << " points (Level " << level << ")" << std::endl;
    return true;
}

std::vector<ScoreEntry> DatabaseManager::getTopScores(int limit) {
    std::sort(scores.begin(), scores.end(), [](const ScoreEntry& a, const ScoreEntry& b) {
        return a.score > b.score;
    });

    std::vector<ScoreEntry> topScores;
    for (int i = 0; i < std::min(limit, static_cast<int>(scores.size())); ++i) {
        topScores.push_back(scores[i]);
    }

    return topScores;
}

bool DatabaseManager::initializeDatabase() {
    scores = {
        {"Alice", 1500, 5},
        {"Bob", 1200, 4},
        {"Charlie", 1000, 3}
    };
    std::cout << "Database initialized with sample data." << std::endl;
    return true;
}

bool DatabaseManager::savePlayerStats(const PlayerStats& stats) {
    for (auto& existing : playerStats) {
        if (existing.playerName == stats.playerName) {
            existing = stats;
            return true;
        }
    }
    playerStats.push_back(stats);
    return true;
}

PlayerStats DatabaseManager::getPlayerStats(const std::string& playerName) {
    for (const auto& stats : playerStats) {
        if (stats.playerName == playerName) {
            return stats;
        }
    }
    return {playerName, 0, 0, 0, 0, 1, 0, 0, 0};
}

bool DatabaseManager::playerExists(const std::string& playerName) {
    for (const auto& stats : playerStats) {
        if (stats.playerName == playerName) {
            return true;
        }
    }
    return false;
}

bool DatabaseManager::saveGame(const std::string& playerName, int level, int hp, int maxHp, int experience, int round) {
    QSettings settings("BattleArena", "Saves");
    settings.beginGroup(QString::fromStdString(playerName));
    settings.setValue("level", level);
    settings.setValue("hp", hp);
    settings.setValue("maxHp", maxHp);
    settings.setValue("experience", experience);
    settings.setValue("round", round);
    settings.endGroup();
    return true;
}

bool DatabaseManager::loadGame(const std::string& playerName, int& level, int& hp, int& maxHp, int& experience, int& round) {
    QSettings settings("BattleArena", "Saves");
    QString group = QString::fromStdString(playerName);
    if (!settings.childGroups().contains(group)) {
        return false;
    }
    settings.beginGroup(group);
    level = settings.value("level", 1).toInt();
    hp = settings.value("hp", 100).toInt();
    maxHp = settings.value("maxHp", 100).toInt();
    experience = settings.value("experience", 0).toInt();
    round = settings.value("round", 1).toInt();
    settings.endGroup();
    return true;
}

bool DatabaseManager::deleteSave(const std::string& playerName) {
    QSettings settings("BattleArena", "Saves");
    QString group = QString::fromStdString(playerName);
    if (settings.childGroups().contains(group)) {
        settings.remove(group);
        return true;
    }
    return false;
}
