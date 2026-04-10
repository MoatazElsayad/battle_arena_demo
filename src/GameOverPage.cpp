#include "GameOverPage.h"

GameOverPage::GameOverPage(QWidget* parent) : QWidget(parent) {
    resultLabel_ = new QLabel("Game Over");
    resultLabel_->setStyleSheet("font-size: 34px; font-weight: 800; color: #f8fafc;");
    resultLabel_->setAlignment(Qt::AlignCenter);

    backButton_ = new QPushButton("Back to Menu");
    backButton_->setStyleSheet(
        "background: #ea580c; color: white; border: none; border-radius: 10px; "
        "padding: 12px 18px; font-size: 15px; font-weight: 600;");

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(80, 80, 80, 80);
    layout->setSpacing(20);
    layout->addStretch();
    layout->addWidget(resultLabel_, 0, Qt::AlignCenter);
    layout->addSpacing(32);
    layout->addWidget(backButton_, 0, Qt::AlignCenter);
    layout->addStretch();

    connect(backButton_, &QPushButton::clicked, this, &GameOverPage::backToMenu);
}

void GameOverPage::setResult(bool win) {
    if (win) {
        resultLabel_->setText("You Win!");
        resultLabel_->setStyleSheet("font-size: 34px; font-weight: 800; color: #22c55e;");
    } else {
        resultLabel_->setText("You Lose!");
        resultLabel_->setStyleSheet("font-size: 34px; font-weight: 800; color: #ef4444;");
    }
}
