#include "MainMenuPage.h"
#include <QLabel>

MainMenuPage::MainMenuPage(QWidget* parent) : QWidget(parent) {
    auto* title = new QLabel("OOP Gladiators");
    title->setStyleSheet("font-size: 34px; font-weight: 800; color: #f8fafc;");
    title->setAlignment(Qt::AlignCenter);

    auto* subtitle = new QLabel("A real-time side-view duel battle game");
    subtitle->setStyleSheet("font-size: 16px; color: #94a3b8;");
    subtitle->setAlignment(Qt::AlignCenter);

    auto* playButton = new QPushButton("Play");
    playButton->setStyleSheet(
        "background: #ea580c; color: white; border: none; border-radius: 10px; "
        "padding: 12px 18px; font-size: 15px; font-weight: 600;");
    playButton->setMinimumWidth(200);

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(48, 48, 48, 48);
    layout->setSpacing(24);
    layout->addStretch();
    layout->addWidget(title);
    layout->addWidget(subtitle);
    layout->addSpacing(32);
    layout->addWidget(playButton, 0, Qt::AlignCenter);
    layout->addStretch();

    connect(playButton, &QPushButton::clicked, this, &MainMenuPage::playClicked);
}
