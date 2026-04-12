#ifndef GAMEPAGE_H
#define GAMEPAGE_H

#include <QWidget>
#include "ui_GamePage.h"

class BattleWidget;

class GamePage : public QWidget {
    Q_OBJECT

public:
    GamePage(QWidget* parent = nullptr);
    ~GamePage();

    BattleWidget* getBattleWidget() const { return ui->battleWidget; }
    void setTitle(const QString& title);

public slots:
    void startBattle();
    void stopBattle();

private:
    Ui::GamePage* ui;
};

#endif // GAMEPAGE_H
