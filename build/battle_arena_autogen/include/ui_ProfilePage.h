/********************************************************************************
** Form generated from reading UI file 'ProfilePage.ui'
**
** Created by: Qt User Interface Compiler version 6.4.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_PROFILEPAGE_H
#define UI_PROFILEPAGE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_ProfilePage
{
public:
    QLabel *titleLabel;
    QLabel *avatarLabel;
    QLabel *usernameLabel;
    QLabel *levelLabel;
    QLabel *winsLabel;
    QLabel *lossesLabel;
    QLabel *winRateLabel;
    QPushButton *playBtn;
    QPushButton *settingsBtn;
    QPushButton *leaderboardBtn;
    QPushButton *statisticsBtn;
    QPushButton *logoutBtn;

    void setupUi(QWidget *ProfilePage)
    {
        if (ProfilePage->objectName().isEmpty())
            ProfilePage->setObjectName("ProfilePage");
        ProfilePage->resize(400, 600);
        ProfilePage->setStyleSheet(QString::fromUtf8("background: #0f172a;"));
        titleLabel = new QLabel(ProfilePage);
        titleLabel->setObjectName("titleLabel");
        titleLabel->setGeometry(QRect(120, 30, 160, 40));
        titleLabel->setStyleSheet(QString::fromUtf8("font-size: 32px; font-weight: bold; color: #ea580c;"));
        titleLabel->setAlignment(Qt::AlignCenter);
        avatarLabel = new QLabel(ProfilePage);
        avatarLabel->setObjectName("avatarLabel");
        avatarLabel->setGeometry(QRect(150, 80, 100, 100));
        avatarLabel->setStyleSheet(QString::fromUtf8("background: #ea580c; border-radius: 50px; font-size: 40px; color: white;"));
        avatarLabel->setAlignment(Qt::AlignCenter);
        usernameLabel = new QLabel(ProfilePage);
        usernameLabel->setObjectName("usernameLabel");
        usernameLabel->setGeometry(QRect(100, 190, 200, 30));
        usernameLabel->setStyleSheet(QString::fromUtf8("font-size: 24px; font-weight: bold; color: #e2e8f0;"));
        usernameLabel->setAlignment(Qt::AlignCenter);
        levelLabel = new QLabel(ProfilePage);
        levelLabel->setObjectName("levelLabel");
        levelLabel->setGeometry(QRect(60, 230, 280, 25));
        levelLabel->setStyleSheet(QString::fromUtf8("font-size: 16px; color: #94a3b8;"));
        winsLabel = new QLabel(ProfilePage);
        winsLabel->setObjectName("winsLabel");
        winsLabel->setGeometry(QRect(60, 260, 280, 25));
        winsLabel->setStyleSheet(QString::fromUtf8("font-size: 16px; color: #22c55e;"));
        lossesLabel = new QLabel(ProfilePage);
        lossesLabel->setObjectName("lossesLabel");
        lossesLabel->setGeometry(QRect(60, 290, 280, 25));
        lossesLabel->setStyleSheet(QString::fromUtf8("font-size: 16px; color: #ef4444;"));
        winRateLabel = new QLabel(ProfilePage);
        winRateLabel->setObjectName("winRateLabel");
        winRateLabel->setGeometry(QRect(60, 320, 280, 25));
        winRateLabel->setStyleSheet(QString::fromUtf8("font-size: 16px; color: #3b82f6;"));
        playBtn = new QPushButton(ProfilePage);
        playBtn->setObjectName("playBtn");
        playBtn->setGeometry(QRect(60, 360, 280, 40));
        playBtn->setStyleSheet(QString::fromUtf8("QPushButton { background: #22c55e; color: white; font-size: 18px; font-weight: bold; border-radius: 8px; } QPushButton:hover { background: #16a34a; }"));
        settingsBtn = new QPushButton(ProfilePage);
        settingsBtn->setObjectName("settingsBtn");
        settingsBtn->setGeometry(QRect(60, 410, 280, 40));
        settingsBtn->setStyleSheet(QString::fromUtf8("QPushButton { background: #1e293b; color: white; font-size: 14px; border-radius: 8px; } QPushButton:hover { background: #334155; }"));
        leaderboardBtn = new QPushButton(ProfilePage);
        leaderboardBtn->setObjectName("leaderboardBtn");
        leaderboardBtn->setGeometry(QRect(60, 460, 280, 40));
        leaderboardBtn->setStyleSheet(QString::fromUtf8("QPushButton { background: #1e293b; color: white; font-size: 14px; border-radius: 8px; } QPushButton:hover { background: #334155; }"));
        statisticsBtn = new QPushButton(ProfilePage);
        statisticsBtn->setObjectName("statisticsBtn");
        statisticsBtn->setGeometry(QRect(60, 510, 280, 40));
        statisticsBtn->setStyleSheet(QString::fromUtf8("QPushButton { background: #1e293b; color: white; font-size: 14px; border-radius: 8px; } QPushButton:hover { background: #334155; }"));
        logoutBtn = new QPushButton(ProfilePage);
        logoutBtn->setObjectName("logoutBtn");
        logoutBtn->setGeometry(QRect(60, 560, 280, 40));
        logoutBtn->setStyleSheet(QString::fromUtf8("QPushButton { background: transparent; color: #94a3b8; border: 1px solid #334155; border-radius: 8px; } QPushButton:hover { color: #ef4444; border-color: #ef4444; }"));

        retranslateUi(ProfilePage);

        QMetaObject::connectSlotsByName(ProfilePage);
    } // setupUi

    void retranslateUi(QWidget *ProfilePage)
    {
        titleLabel->setText(QCoreApplication::translate("ProfilePage", "PROFILE", nullptr));
        avatarLabel->setText(QCoreApplication::translate("ProfilePage", "H", nullptr));
        usernameLabel->setText(QCoreApplication::translate("ProfilePage", "Player", nullptr));
        levelLabel->setText(QCoreApplication::translate("ProfilePage", "Level: 1", nullptr));
        winsLabel->setText(QCoreApplication::translate("ProfilePage", "Wins: 0", nullptr));
        lossesLabel->setText(QCoreApplication::translate("ProfilePage", "Losses: 0", nullptr));
        winRateLabel->setText(QCoreApplication::translate("ProfilePage", "Win Rate: 0%", nullptr));
        playBtn->setText(QCoreApplication::translate("ProfilePage", "Play Game", nullptr));
        settingsBtn->setText(QCoreApplication::translate("ProfilePage", "Settings", nullptr));
        leaderboardBtn->setText(QCoreApplication::translate("ProfilePage", "Leaderboard", nullptr));
        statisticsBtn->setText(QCoreApplication::translate("ProfilePage", "Statistics", nullptr));
        logoutBtn->setText(QCoreApplication::translate("ProfilePage", "Logout", nullptr));
        (void)ProfilePage;
    } // retranslateUi

};

namespace Ui {
    class ProfilePage: public Ui_ProfilePage {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_PROFILEPAGE_H
