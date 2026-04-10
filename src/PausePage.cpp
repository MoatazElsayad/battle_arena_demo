#include "PausePage.h"

PausePage::PausePage(QWidget* parent) : QWidget(parent) {
    auto* title = new QLabel("Paused");
    title->setStyleSheet("font-size: 34px; font-weight: 800; color: #f8fafc;");
    title->setAlignment(Qt::AlignCenter);

    resumeButton_ = new QPushButton("Resume");
    resumeButton_->setStyleSheet(
        "background: #22c55e; color: white; border: none; border-radius: 10px; "
        "padding: 12px 18px; font-size: 15px; font-weight: 600;");
    resumeButton_->setMinimumWidth(200);

    menuButton_ = new QPushButton("Back to Menu");
    menuButton_->setStyleSheet(
        "background: #ea580c; color: white; border: none; border-radius: 10px; "
        "padding: 12px 18px; font-size: 15px; font-weight: 600;");
    menuButton_->setMinimumWidth(200);

    settingsButton_ = new QPushButton("Settings");
    settingsButton_->setStyleSheet(
        "background: #475569; color: white; border: none; border-radius: 10px; "
        "padding: 12px 18px; font-size: 15px; font-weight: 600;");
    settingsButton_->setMinimumWidth(200);

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(80, 80, 80, 80);
    layout->setSpacing(20);
    layout->addStretch();
    layout->addWidget(title, 0, Qt::AlignCenter);
    layout->addSpacing(32);
    layout->addWidget(resumeButton_, 0, Qt::AlignCenter);
    layout->addWidget(menuButton_, 0, Qt::AlignCenter);
    layout->addWidget(settingsButton_, 0, Qt::AlignCenter);
    layout->addStretch();

    connect(resumeButton_, &QPushButton::clicked, this, &PausePage::resumeClicked);
    connect(menuButton_, &QPushButton::clicked, this, &PausePage::menuClicked);
    connect(settingsButton_, &QPushButton::clicked, this, &PausePage::settingsClicked);
}
