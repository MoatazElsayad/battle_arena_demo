#include "GameOverPage.h"

GameOverPage::GameOverPage(QWidget* parent)
    : QWidget(parent),
      ui(new Ui::GameOverPage),
      damageDealt_(0),
      damageTaken_(0),
      enemiesDefeated_(0),
      timeSeconds_(0) {
    ui->setupUi(this);

    connect(ui->backButton, &QPushButton::clicked, this, &GameOverPage::backToMenu);
    connect(ui->playAgainButton, &QPushButton::clicked, this, &GameOverPage::playAgain);
}

GameOverPage::~GameOverPage() {
    delete ui;
}

void GameOverPage::setResult(bool win) {
    if (win) {
        ui->resultLabel->setText("VICTORY!");
        ui->resultLabel->setStyleSheet("font-size: 42px; font-weight: 800; color: #fbbf24;");
    } else {
        ui->resultLabel->setText("DEFEAT");
        ui->resultLabel->setStyleSheet("font-size: 42px; font-weight: 800; color: #ef4444;");
    }
}

void GameOverPage::setBattleStats(int damageDealt, int damageTaken, int enemiesDefeated, int timeSeconds) {
    damageDealt_ = damageDealt;
    damageTaken_ = damageTaken;
    enemiesDefeated_ = enemiesDefeated;
    timeSeconds_ = timeSeconds;

    ui->damageDealtValue->setText(QString::number(damageDealt));
    ui->damageTakenValue->setText(QString::number(damageTaken));
    ui->enemiesValue->setText(QString::number(enemiesDefeated));
    ui->timeValue->setText(QString::number(timeSeconds) + "s");
}
