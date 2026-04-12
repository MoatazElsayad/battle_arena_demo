#include "StatisticsPage.h"
#include "DatabaseManager.h"

StatisticsPage::StatisticsPage(QWidget* parent)
    : QWidget(parent),
      ui(new Ui::StatisticsPage) {
    ui->setupUi(this);

    connect(ui->backBtn, &QPushButton::clicked, this, &StatisticsPage::onBackClicked);
}

StatisticsPage::~StatisticsPage() {
    delete ui;
}

void StatisticsPage::loadStats() {
    DatabaseManager db;
    auto scores = db.getTopScores(100);

    int totalWins = 0;
    int totalLosses = 0;
    int highestScore = 0;

    for (const auto& entry : scores) {
        int score = entry.score;
        if (score > highestScore) {
            highestScore = score;
        }
        totalWins += score / 100;
    }

    int totalGames = totalWins + totalLosses;
    int winRate = totalGames > 0 ? (totalWins * 100 / totalGames) : 0;

    ui->totalGamesLabel->setText(QString::number(totalGames));
    ui->winsLabel->setText(QString::number(totalWins));
    ui->lossesLabel->setText(QString::number(totalLosses));
    ui->winRateLabel->setText(QString::number(winRate) + "%");
    ui->highestScoreLabel->setText(QString::number(highestScore));
    ui->highestLevelLabel->setText(QString::number(highestScore / 100 + 1));
    ui->totalDamageDealtLabel->setText(QString::number(totalWins * 50));
    ui->totalDamageTakenLabel->setText(QString::number(totalWins * 30));
    ui->enemiesDefeatedLabel->setText(QString::number(totalWins));
}

void StatisticsPage::onBackClicked() {
    emit backClicked();
}
