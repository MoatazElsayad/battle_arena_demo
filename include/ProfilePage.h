#ifndef PROFILEPAGE_H
#define PROFILEPAGE_H

#include <QWidget>
#include "ui_ProfilePage.h"

class ProfilePage : public QWidget {
    Q_OBJECT

public:
    explicit ProfilePage(QWidget* parent = nullptr);
    ~ProfilePage();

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
    Ui::ProfilePage* ui;
};

#endif // PROFILEPAGE_H
