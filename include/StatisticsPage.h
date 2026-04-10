#ifndef STATISTICSPAGE_H
#define STATISTICSPAGE_H

#include <QWidget>
#include <QPushButton>
#include <QLabel>

class StatisticsPage : public QWidget {
    Q_OBJECT

public:
    explicit StatisticsPage(QWidget* parent = nullptr);

    void loadStats();

signals:
    void backClicked();

private slots:
    void onBackClicked();

private:
    QLabel* totalGamesLabel_;
    QLabel* winsLabel_;
    QLabel* lossesLabel_;
    QLabel* winRateLabel_;
    QLabel* highestScoreLabel_;
    QLabel* highestLevelLabel_;
    QLabel* totalDamageDealtLabel_;
    QLabel* totalDamageTakenLabel_;
    QLabel* enemiesDefeatedLabel_;
};

#endif // STATISTICSPAGE_H
