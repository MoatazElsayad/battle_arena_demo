#ifndef LEADERBOARDPAGE_H
#define LEADERBOARDPAGE_H

#include <QWidget>
#include "ui_LeaderboardPage.h"

class LeaderboardPage : public QWidget {
    Q_OBJECT

public:
    explicit LeaderboardPage(QWidget* parent = nullptr);
    ~LeaderboardPage();

    void loadScores();

signals:
    void backClicked();

private slots:
    void onBackClicked();

private:
    Ui::LeaderboardPage* ui;
};

#endif // LEADERBOARDPAGE_H
