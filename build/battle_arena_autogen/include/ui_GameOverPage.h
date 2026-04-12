/********************************************************************************
** Form generated from reading UI file 'GameOverPage.ui'
**
** Created by: Qt User Interface Compiler version 6.4.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_GAMEOVERPAGE_H
#define UI_GAMEOVERPAGE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_GameOverPage
{
public:
    QLabel *resultLabel;
    QLabel *scoreLabel;
    QWidget *statsContainer;
    QLabel *damageDealtLabel;
    QLabel *damageDealtValue;
    QLabel *damageTakenLabel;
    QLabel *damageTakenValue;
    QLabel *enemiesLabel;
    QLabel *enemiesValue;
    QLabel *timeLabel;
    QLabel *timeValue;
    QPushButton *playAgainButton;
    QPushButton *backButton;

    void setupUi(QWidget *GameOverPage)
    {
        if (GameOverPage->objectName().isEmpty())
            GameOverPage->setObjectName("GameOverPage");
        GameOverPage->resize(600, 550);
        GameOverPage->setStyleSheet(QString::fromUtf8("background: #0f172a;"));
        resultLabel = new QLabel(GameOverPage);
        resultLabel->setObjectName("resultLabel");
        resultLabel->setGeometry(QRect(150, 40, 300, 50));
        resultLabel->setStyleSheet(QString::fromUtf8("font-size: 42px; font-weight: 800; color: #f8fafc;"));
        resultLabel->setAlignment(Qt::AlignCenter);
        scoreLabel = new QLabel(GameOverPage);
        scoreLabel->setObjectName("scoreLabel");
        scoreLabel->setGeometry(QRect(150, 95, 300, 40));
        scoreLabel->setStyleSheet(QString::fromUtf8("font-size: 24px; font-weight: 600; color: #ea580c;"));
        scoreLabel->setAlignment(Qt::AlignCenter);
        statsContainer = new QWidget(GameOverPage);
        statsContainer->setObjectName("statsContainer");
        statsContainer->setGeometry(QRect(100, 150, 400, 120));
        statsContainer->setStyleSheet(QString::fromUtf8("background: #1e293b; border-radius: 12px;"));
        damageDealtLabel = new QLabel(GameOverPage);
        damageDealtLabel->setObjectName("damageDealtLabel");
        damageDealtLabel->setGeometry(QRect(120, 160, 180, 25));
        damageDealtLabel->setStyleSheet(QString::fromUtf8("font-size: 14px; color: #94a3b8;"));
        damageDealtValue = new QLabel(GameOverPage);
        damageDealtValue->setObjectName("damageDealtValue");
        damageDealtValue->setGeometry(QRect(120, 180, 180, 30));
        damageDealtValue->setStyleSheet(QString::fromUtf8("font-size: 20px; font-weight: bold; color: #f97316;"));
        damageTakenLabel = new QLabel(GameOverPage);
        damageTakenLabel->setObjectName("damageTakenLabel");
        damageTakenLabel->setGeometry(QRect(320, 160, 160, 25));
        damageTakenLabel->setStyleSheet(QString::fromUtf8("font-size: 14px; color: #94a3b8;"));
        damageTakenValue = new QLabel(GameOverPage);
        damageTakenValue->setObjectName("damageTakenValue");
        damageTakenValue->setGeometry(QRect(320, 180, 160, 30));
        damageTakenValue->setStyleSheet(QString::fromUtf8("font-size: 20px; font-weight: bold; color: #ef4444;"));
        enemiesLabel = new QLabel(GameOverPage);
        enemiesLabel->setObjectName("enemiesLabel");
        enemiesLabel->setGeometry(QRect(120, 215, 180, 25));
        enemiesLabel->setStyleSheet(QString::fromUtf8("font-size: 14px; color: #94a3b8;"));
        enemiesValue = new QLabel(GameOverPage);
        enemiesValue->setObjectName("enemiesValue");
        enemiesValue->setGeometry(QRect(120, 235, 180, 30));
        enemiesValue->setStyleSheet(QString::fromUtf8("font-size: 20px; font-weight: bold; color: #22c55e;"));
        timeLabel = new QLabel(GameOverPage);
        timeLabel->setObjectName("timeLabel");
        timeLabel->setGeometry(QRect(320, 215, 160, 25));
        timeLabel->setStyleSheet(QString::fromUtf8("font-size: 14px; color: #94a3b8;"));
        timeValue = new QLabel(GameOverPage);
        timeValue->setObjectName("timeValue");
        timeValue->setGeometry(QRect(320, 235, 160, 30));
        timeValue->setStyleSheet(QString::fromUtf8("font-size: 20px; font-weight: bold; color: #3b82f6;"));
        playAgainButton = new QPushButton(GameOverPage);
        playAgainButton->setObjectName("playAgainButton");
        playAgainButton->setGeometry(QRect(120, 290, 170, 45));
        playAgainButton->setStyleSheet(QString::fromUtf8("background: #22c55e; color: white; border: none; border-radius: 10px; padding: 12px; font-size: 15px; font-weight: 600;"));
        backButton = new QPushButton(GameOverPage);
        backButton->setObjectName("backButton");
        backButton->setGeometry(QRect(310, 290, 170, 45));
        backButton->setStyleSheet(QString::fromUtf8("background: #475569; color: white; border: none; border-radius: 10px; padding: 12px; font-size: 15px; font-weight: 600;"));

        retranslateUi(GameOverPage);

        QMetaObject::connectSlotsByName(GameOverPage);
    } // setupUi

    void retranslateUi(QWidget *GameOverPage)
    {
        resultLabel->setText(QCoreApplication::translate("GameOverPage", "Game Over", nullptr));
        scoreLabel->setText(QCoreApplication::translate("GameOverPage", "Score: 0", nullptr));
        damageDealtLabel->setText(QCoreApplication::translate("GameOverPage", "Damage Dealt", nullptr));
        damageDealtValue->setText(QCoreApplication::translate("GameOverPage", "0", nullptr));
        damageTakenLabel->setText(QCoreApplication::translate("GameOverPage", "Damage Taken", nullptr));
        damageTakenValue->setText(QCoreApplication::translate("GameOverPage", "0", nullptr));
        enemiesLabel->setText(QCoreApplication::translate("GameOverPage", "Enemies Defeated", nullptr));
        enemiesValue->setText(QCoreApplication::translate("GameOverPage", "0", nullptr));
        timeLabel->setText(QCoreApplication::translate("GameOverPage", "Time Survived", nullptr));
        timeValue->setText(QCoreApplication::translate("GameOverPage", "0s", nullptr));
        playAgainButton->setText(QCoreApplication::translate("GameOverPage", "Play Again", nullptr));
        backButton->setText(QCoreApplication::translate("GameOverPage", "Back to Menu", nullptr));
        (void)GameOverPage;
    } // retranslateUi

};

namespace Ui {
    class GameOverPage: public Ui_GameOverPage {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_GAMEOVERPAGE_H
