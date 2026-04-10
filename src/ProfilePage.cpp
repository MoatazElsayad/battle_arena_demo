#include "ProfilePage.h"
#include <QVBoxLayout>
#include <QHBoxLayout>

ProfilePage::ProfilePage(QWidget* parent)
    : QWidget(parent),
      usernameLabel_(new QLabel("Player", this)),
      levelLabel_(new QLabel("Level: 1", this)),
      winsLabel_(new QLabel("Wins: 0", this)),
      lossesLabel_(new QLabel("Losses: 0", this)),
      winRateLabel_(new QLabel("Win Rate: 0%", this)) {

    setStyleSheet("background: #0f172a;");

    auto* layout = new QVBoxLayout(this);
    layout->setAlignment(Qt::AlignCenter);
    layout->setSpacing(15);
    layout->setContentsMargins(0, 0, 0, 0);

    auto* title = new QLabel("PROFILE", this);
    title->setStyleSheet("font-size: 32px; font-weight: bold; color: #ea580c;");
    title->setAlignment(Qt::AlignCenter);

    auto* avatar = new QLabel(this);
    avatar->setFixedSize(100, 100);
    avatar->setStyleSheet(
        "background: #ea580c; border-radius: 50px; font-size: 40px; color: white;");
    avatar->setAlignment(Qt::AlignCenter);
    avatar->setText("H");

    auto* statsContainer = new QWidget(this);
    auto* statsLayout = new QVBoxLayout(statsContainer);
    statsLayout->setSpacing(10);

    usernameLabel_->setStyleSheet("font-size: 24px; font-weight: bold; color: #e2e8f0;");
    usernameLabel_->setAlignment(Qt::AlignCenter);

    levelLabel_->setStyleSheet("font-size: 16px; color: #94a3b8;");
    winsLabel_->setStyleSheet("font-size: 16px; color: #22c55e;");
    lossesLabel_->setStyleSheet("font-size: 16px; color: #ef4444;");
    winRateLabel_->setStyleSheet("font-size: 16px; color: #3b82f6;");

    statsLayout->addWidget(usernameLabel_);
    statsLayout->addWidget(levelLabel_);
    statsLayout->addWidget(winsLabel_);
    statsLayout->addWidget(lossesLabel_);
    statsLayout->addWidget(winRateLabel_);

    auto* playBtn = new QPushButton("Play Game", this);
    playBtn->setFixedWidth(280);
    playBtn->setStyleSheet(
        "QPushButton { background: #22c55e; color: white; font-size: 18px; font-weight: bold; }"
        "QPushButton:hover { background: #16a34a; }");
    connect(playBtn, &QPushButton::clicked, this, &ProfilePage::onPlayClicked);

    auto* settingsBtn = new QPushButton("Settings", this);
    settingsBtn->setFixedWidth(280);
    connect(settingsBtn, &QPushButton::clicked, this, &ProfilePage::onSettingsClicked);

    auto* leaderboardBtn = new QPushButton("Leaderboard", this);
    leaderboardBtn->setFixedWidth(280);
    connect(leaderboardBtn, &QPushButton::clicked, this, &ProfilePage::onLeaderboardClicked);

    auto* statisticsBtn = new QPushButton("Statistics", this);
    statisticsBtn->setFixedWidth(280);
    connect(statisticsBtn, &QPushButton::clicked, this, &ProfilePage::onStatisticsClicked);

    auto* logoutBtn = new QPushButton("Logout", this);
    logoutBtn->setFixedWidth(280);
    logoutBtn->setStyleSheet(
        "QPushButton { background: transparent; color: #94a3b8; border: 1px solid #334155; }"
        "QPushButton:hover { color: #ef4444; border-color: #ef4444; }");
    connect(logoutBtn, &QPushButton::clicked, this, &ProfilePage::onLogoutClicked);

    layout->addWidget(title);
    layout->addWidget(avatar);
    layout->addSpacing(10);
    layout->addWidget(statsContainer);
    layout->addSpacing(20);
    layout->addWidget(playBtn);
    layout->addWidget(settingsBtn);
    layout->addWidget(leaderboardBtn);
    layout->addWidget(statisticsBtn);
    layout->addWidget(logoutBtn);
}

void ProfilePage::setUserInfo(const QString& username, int level, int wins, int losses) {
    usernameLabel_->setText(username);
    levelLabel_->setText(QString("Level: %1").arg(level));
    winsLabel_->setText(QString("Wins: %1").arg(wins));
    lossesLabel_->setText(QString("Losses: %1").arg(losses));

    int total = wins + losses;
    int winRate = total > 0 ? (wins * 100 / total) : 0;
    winRateLabel_->setText(QString("Win Rate: %1%").arg(winRate));
}

void ProfilePage::onPlayClicked() {
    emit playClicked();
}

void ProfilePage::onSettingsClicked() {
    emit settingsClicked();
}

void ProfilePage::onLeaderboardClicked() {
    emit leaderboardClicked();
}

void ProfilePage::onStatisticsClicked() {
    emit statisticsClicked();
}

void ProfilePage::onLogoutClicked() {
    emit logoutClicked();
}
