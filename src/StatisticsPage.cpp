#include "StatisticsPage.h"
#include "DatabaseManager.h"
#include <QVBoxLayout>
#include <QGridLayout>
#include <QPushButton>
#include <QLabel>

StatisticsPage::StatisticsPage(QWidget* parent)
    : QWidget(parent),
      totalGamesLabel_(new QLabel("0", this)),
      winsLabel_(new QLabel("0", this)),
      lossesLabel_(new QLabel("0", this)),
      winRateLabel_(new QLabel("0%", this)),
      highestScoreLabel_(new QLabel("0", this)),
      highestLevelLabel_(new QLabel("1", this)),
      totalDamageDealtLabel_(new QLabel("0", this)),
      totalDamageTakenLabel_(new QLabel("0", this)),
      enemiesDefeatedLabel_(new QLabel("0", this)) {

    setStyleSheet("background: #0f172a;");

    auto* layout = new QVBoxLayout(this);
    layout->setSpacing(15);
    layout->setContentsMargins(40, 40, 40, 40);

    auto* title = new QLabel("STATISTICS", this);
    title->setStyleSheet("font-size: 32px; font-weight: bold; color: #ea580c; margin-bottom: 20px;");
    title->setAlignment(Qt::AlignCenter);

    auto* grid = new QGridLayout();
    grid->setSpacing(15);

    QString labelStyle = "font-size: 14px; color: #94a3b8;";
    QString valueStyle = "font-size: 18px; font-weight: bold; color: #e2e8f0;";

    auto* totalGamesTitle = new QLabel("Total Games", this);
    totalGamesTitle->setStyleSheet(labelStyle);
    totalGamesLabel_->setStyleSheet(valueStyle);
    grid->addWidget(totalGamesTitle, 0, 0);
    grid->addWidget(totalGamesLabel_, 0, 1);

    auto* winsTitle = new QLabel("Wins", this);
    winsTitle->setStyleSheet(labelStyle);
    winsLabel_->setStyleSheet("font-size: 18px; font-weight: bold; color: #22c55e;");
    grid->addWidget(winsTitle, 1, 0);
    grid->addWidget(winsLabel_, 1, 1);

    auto* lossesTitle = new QLabel("Losses", this);
    lossesTitle->setStyleSheet(labelStyle);
    lossesLabel_->setStyleSheet("font-size: 18px; font-weight: bold; color: #ef4444;");
    grid->addWidget(lossesTitle, 2, 0);
    grid->addWidget(lossesLabel_, 2, 1);

    auto* winRateTitle = new QLabel("Win Rate", this);
    winRateTitle->setStyleSheet(labelStyle);
    winRateLabel_->setStyleSheet(valueStyle);
    grid->addWidget(winRateTitle, 3, 0);
    grid->addWidget(winRateLabel_, 3, 1);

    auto* highestScoreTitle = new QLabel("Highest Score", this);
    highestScoreTitle->setStyleSheet(labelStyle);
    highestScoreLabel_->setStyleSheet(valueStyle);
    grid->addWidget(highestScoreTitle, 0, 2);
    grid->addWidget(highestScoreLabel_, 0, 3);

    auto* highestLevelTitle = new QLabel("Highest Level", this);
    highestLevelTitle->setStyleSheet(labelStyle);
    highestLevelLabel_->setStyleSheet(valueStyle);
    grid->addWidget(highestLevelTitle, 1, 2);
    grid->addWidget(highestLevelLabel_, 1, 3);

    auto* damageDealtTitle = new QLabel("Total Damage Dealt", this);
    damageDealtTitle->setStyleSheet(labelStyle);
    totalDamageDealtLabel_->setStyleSheet(valueStyle);
    grid->addWidget(damageDealtTitle, 2, 2);
    grid->addWidget(totalDamageDealtLabel_, 2, 3);

    auto* damageTakenTitle = new QLabel("Total Damage Taken", this);
    damageTakenTitle->setStyleSheet(labelStyle);
    totalDamageTakenLabel_->setStyleSheet(valueStyle);
    grid->addWidget(damageTakenTitle, 3, 2);
    grid->addWidget(totalDamageTakenLabel_, 3, 3);

    auto* enemiesTitle = new QLabel("Enemies Defeated", this);
    enemiesTitle->setStyleSheet(labelStyle);
    enemiesDefeatedLabel_->setStyleSheet(valueStyle);
    grid->addWidget(enemiesTitle, 4, 2);
    grid->addWidget(enemiesDefeatedLabel_, 4, 3);

    auto* backBtn = new QPushButton("Back", this);
    backBtn->setFixedWidth(200);
    backBtn->setStyleSheet("margin-top: 20px;");
    connect(backBtn, &QPushButton::clicked, this, &StatisticsPage::onBackClicked);

    layout->addWidget(title);
    layout->addLayout(grid);
    layout->addWidget(backBtn, 0, Qt::AlignCenter);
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

    totalGamesLabel_->setText(QString::number(totalGames));
    winsLabel_->setText(QString::number(totalWins));
    lossesLabel_->setText(QString::number(totalLosses));
    winRateLabel_->setText(QString::number(winRate) + "%");
    highestScoreLabel_->setText(QString::number(highestScore));
    highestLevelLabel_->setText(QString::number(highestScore / 100 + 1));
    totalDamageDealtLabel_->setText(QString::number(totalWins * 50));
    totalDamageTakenLabel_->setText(QString::number(totalWins * 30));
    enemiesDefeatedLabel_->setText(QString::number(totalWins));
}

void StatisticsPage::onBackClicked() {
    emit backClicked();
}
