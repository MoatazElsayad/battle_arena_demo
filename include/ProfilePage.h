#ifndef PROFILEPAGE_H
#define PROFILEPAGE_H

#include <QWidget>
#include <QPushButton>
#include <QLabel>

class ProfilePage : public QWidget {
    Q_OBJECT

public:
    explicit ProfilePage(QWidget* parent = nullptr);

    void setUserInfo(const QString& username, int level, int wins, int losses);

signals:
    void playClicked();
    void settingsClicked();
    void leaderboardClicked();
    void statisticsClicked();
    void logoutClicked();

private slots:
    void onPlayClicked();
    void onSettingsClicked();
    void onLeaderboardClicked();
    void onStatisticsClicked();
    void onLogoutClicked();

private:
    QLabel* usernameLabel_;
    QLabel* levelLabel_;
    QLabel* winsLabel_;
    QLabel* lossesLabel_;
    QLabel* winRateLabel_;
};

#endif // PROFILEPAGE_H
