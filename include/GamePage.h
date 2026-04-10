#ifndef GAMEPAGE_H
#define GAMEPAGE_H

#include <QWidget>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>

class BattleWidget;

class GamePage : public QWidget {
    Q_OBJECT

private:
    QLabel* battleTitleLabel_;
    BattleWidget* battleWidget_;

public:
    GamePage(QWidget* parent = nullptr);

    BattleWidget* getBattleWidget() const { return battleWidget_; }
    void setTitle(const QString& title);

public slots:
    void startBattle();
    void stopBattle();
};

#endif // GAMEPAGE_H
