#include "ProfilePage.h"

ProfilePage::ProfilePage(QWidget* parent)
    : QWidget(parent),
      ui(new Ui::ProfilePage) {
    ui->setupUi(this);

    connect(ui->playBtn, &QPushButton::clicked, this, &ProfilePage::onPlayClicked);
    connect(ui->settingsBtn, &QPushButton::clicked, this, &ProfilePage::onSettingsClicked);
    connect(ui->leaderboardBtn, &QPushButton::clicked, this, &ProfilePage::onLeaderboardClicked);
    connect(ui->statisticsBtn, &QPushButton::clicked, this, &ProfilePage::onStatisticsClicked);
    connect(ui->logoutBtn, &QPushButton::clicked, this, &ProfilePage::onLogoutClicked);
}

ProfilePage::~ProfilePage() {
    delete ui;
}

void ProfilePage::setUserInfo(const QString& username, int level, int wins, int losses) {
    ui->usernameLabel->setText(username);
    ui->levelLabel->setText(QString("Level: %1").arg(level));
    ui->winsLabel->setText(QString("Wins: %1").arg(wins));
    ui->lossesLabel->setText(QString("Losses: %1").arg(losses));

    int total = wins + losses;
    int winRate = total > 0 ? (wins * 100 / total) : 0;
    ui->winRateLabel->setText(QString("Win Rate: %1%").arg(winRate));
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
