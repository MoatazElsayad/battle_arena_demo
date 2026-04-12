#include "GamePage.h"
#include "BattleWidget.h"

GamePage::GamePage(QWidget* parent)
    : QWidget(parent),
      ui(new Ui::GamePage) {
    ui->setupUi(this);
}

GamePage::~GamePage() {
    delete ui;
}

void GamePage::setTitle(const QString& title) {
    ui->battleTitleLabel->setText(title);
}

void GamePage::startBattle() {
    ui->battleWidget->startBattle();
}

void GamePage::stopBattle() {
    ui->battleWidget->stopBattle();
}
