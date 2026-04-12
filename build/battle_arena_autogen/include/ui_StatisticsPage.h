/********************************************************************************
** Form generated from reading UI file 'StatisticsPage.ui'
**
** Created by: Qt User Interface Compiler version 6.4.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_STATISTICSPAGE_H
#define UI_STATISTICSPAGE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_StatisticsPage
{
public:
    QLabel *titleLabel;
    QGridLayout *gridLayout;
    QLabel *totalGamesLabel;
    QLabel *winsLabel;
    QLabel *lossesLabel;
    QLabel *winRateLabel;
    QLabel *highestScoreLabel;
    QLabel *highestLevelLabel;
    QLabel *totalDamageDealtLabel;
    QLabel *totalDamageTakenLabel;
    QLabel *enemiesDefeatedLabel;
    QPushButton *backBtn;

    void setupUi(QWidget *StatisticsPage)
    {
        if (StatisticsPage->objectName().isEmpty())
            StatisticsPage->setObjectName("StatisticsPage");
        StatisticsPage->resize(600, 500);
        StatisticsPage->setStyleSheet(QString::fromUtf8("background: #0f172a;"));
        titleLabel = new QLabel(StatisticsPage);
        titleLabel->setObjectName("titleLabel");
        titleLabel->setGeometry(QRect(180, 30, 240, 40));
        titleLabel->setStyleSheet(QString::fromUtf8("font-size: 32px; font-weight: bold; color: #ea580c; margin-bottom: 20px;"));
        titleLabel->setAlignment(Qt::AlignCenter);
        gridLayout = new QGridLayout(StatisticsPage);
        gridLayout->setObjectName("gridLayout");
        gridLayout->setSpacing(15);
        totalGamesLabel = new QLabel(StatisticsPage);
        totalGamesLabel->setObjectName("totalGamesLabel");
        totalGamesLabel->setGeometry(QRect(50, 90, 120, 25));
        totalGamesLabel->setStyleSheet(QString::fromUtf8("font-size: 14px; color: #94a3b8;"));
        winsLabel = new QLabel(StatisticsPage);
        winsLabel->setObjectName("winsLabel");
        winsLabel->setGeometry(QRect(50, 120, 120, 25));
        winsLabel->setStyleSheet(QString::fromUtf8("font-size: 14px; color: #94a3b8;"));
        lossesLabel = new QLabel(StatisticsPage);
        lossesLabel->setObjectName("lossesLabel");
        lossesLabel->setGeometry(QRect(50, 150, 120, 25));
        lossesLabel->setStyleSheet(QString::fromUtf8("font-size: 14px; color: #94a3b8;"));
        winRateLabel = new QLabel(StatisticsPage);
        winRateLabel->setObjectName("winRateLabel");
        winRateLabel->setGeometry(QRect(50, 180, 120, 25));
        winRateLabel->setStyleSheet(QString::fromUtf8("font-size: 14px; color: #94a3b8;"));
        highestScoreLabel = new QLabel(StatisticsPage);
        highestScoreLabel->setObjectName("highestScoreLabel");
        highestScoreLabel->setGeometry(QRect(50, 210, 120, 25));
        highestScoreLabel->setStyleSheet(QString::fromUtf8("font-size: 14px; color: #94a3b8;"));
        highestLevelLabel = new QLabel(StatisticsPage);
        highestLevelLabel->setObjectName("highestLevelLabel");
        highestLevelLabel->setGeometry(QRect(50, 240, 120, 25));
        highestLevelLabel->setStyleSheet(QString::fromUtf8("font-size: 14px; color: #94a3b8;"));
        totalDamageDealtLabel = new QLabel(StatisticsPage);
        totalDamageDealtLabel->setObjectName("totalDamageDealtLabel");
        totalDamageDealtLabel->setGeometry(QRect(50, 270, 120, 25));
        totalDamageDealtLabel->setStyleSheet(QString::fromUtf8("font-size: 14px; color: #94a3b8;"));
        totalDamageTakenLabel = new QLabel(StatisticsPage);
        totalDamageTakenLabel->setObjectName("totalDamageTakenLabel");
        totalDamageTakenLabel->setGeometry(QRect(50, 300, 120, 25));
        totalDamageTakenLabel->setStyleSheet(QString::fromUtf8("font-size: 14px; color: #94a3b8;"));
        enemiesDefeatedLabel = new QLabel(StatisticsPage);
        enemiesDefeatedLabel->setObjectName("enemiesDefeatedLabel");
        enemiesDefeatedLabel->setGeometry(QRect(50, 330, 120, 25));
        enemiesDefeatedLabel->setStyleSheet(QString::fromUtf8("font-size: 14px; color: #94a3b8;"));
        backBtn = new QPushButton(StatisticsPage);
        backBtn->setObjectName("backBtn");
        backBtn->setGeometry(QRect(200, 450, 200, 40));
        backBtn->setStyleSheet(QString::fromUtf8("QPushButton { background: #1e293b; color: white; border-radius: 8px; font-size: 14px; margin-top: 20px; } QPushButton:hover { background: #334155; }"));

        retranslateUi(StatisticsPage);

        QMetaObject::connectSlotsByName(StatisticsPage);
    } // setupUi

    void retranslateUi(QWidget *StatisticsPage)
    {
        titleLabel->setText(QCoreApplication::translate("StatisticsPage", "STATISTICS", nullptr));
        totalGamesLabel->setText(QCoreApplication::translate("StatisticsPage", "Total Games", nullptr));
        winsLabel->setText(QCoreApplication::translate("StatisticsPage", "Wins", nullptr));
        lossesLabel->setText(QCoreApplication::translate("StatisticsPage", "Losses", nullptr));
        winRateLabel->setText(QCoreApplication::translate("StatisticsPage", "Win Rate", nullptr));
        highestScoreLabel->setText(QCoreApplication::translate("StatisticsPage", "Highest Score", nullptr));
        highestLevelLabel->setText(QCoreApplication::translate("StatisticsPage", "Highest Level", nullptr));
        totalDamageDealtLabel->setText(QCoreApplication::translate("StatisticsPage", "Total Damage Dealt", nullptr));
        totalDamageTakenLabel->setText(QCoreApplication::translate("StatisticsPage", "Total Damage Taken", nullptr));
        enemiesDefeatedLabel->setText(QCoreApplication::translate("StatisticsPage", "Enemies Defeated", nullptr));
        backBtn->setText(QCoreApplication::translate("StatisticsPage", "Back", nullptr));
        (void)StatisticsPage;
    } // retranslateUi

};

namespace Ui {
    class StatisticsPage: public Ui_StatisticsPage {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_STATISTICSPAGE_H
