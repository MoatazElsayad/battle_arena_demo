#ifndef LEADERBOARDPAGE_H
#define LEADERBOARDPAGE_H

#include <QWidget>
#include <QPushButton>
#include <QTableWidget>
#include <QLabel>

class LeaderboardPage : public QWidget {
    Q_OBJECT

public:
    explicit LeaderboardPage(QWidget* parent = nullptr);

    void loadScores();

signals:
    void backClicked();

private slots:
    void onBackClicked();

private:
    QTableWidget* table_;
};

#endif // LEADERBOARDPAGE_H
