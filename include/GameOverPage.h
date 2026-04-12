#ifndef GAMEOVERPAGE_H
#define GAMEOVERPAGE_H

#include <QWidget>
#include "ui_GameOverPage.h"

class GameOverPage : public QWidget {
    Q_OBJECT

public:
    GameOverPage(QWidget* parent = nullptr);
    ~GameOverPage();

    void setResult(bool win);
    void setBattleStats(int damageDealt, int damageTaken, int enemiesDefeated, int timeSeconds);

signals:
    void backToMenu();
    void playAgain();

private:
    Ui::GameOverPage* ui;
    int damageDealt_;
    int damageTaken_;
    int enemiesDefeated_;
    int timeSeconds_;
};

#endif // GAMEOVERPAGE_H
