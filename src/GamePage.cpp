#include "GamePage.h"
#include "BattleWidget.h"

GamePage::GamePage(QWidget* parent) : QWidget(parent), battleTitleLabel_(nullptr), battleWidget_(nullptr) {
    battleTitleLabel_ = new QLabel("Arena Battle");
    battleTitleLabel_->setStyleSheet("font-size: 22px; font-weight: 700; color: #f8fafc;");

    battleWidget_ = new BattleWidget();

    auto* topBar = new QHBoxLayout();
    topBar->addWidget(battleTitleLabel_);
    topBar->addStretch();

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(36, 24, 36, 24);
    layout->setSpacing(16);
    layout->addLayout(topBar);
    layout->addWidget(battleWidget_);
}

void GamePage::setTitle(const QString& title) {
    battleTitleLabel_->setText(title);
}

void GamePage::startBattle() {
    battleWidget_->startBattle();
}

void GamePage::stopBattle() {
    battleWidget_->stopBattle();
}
