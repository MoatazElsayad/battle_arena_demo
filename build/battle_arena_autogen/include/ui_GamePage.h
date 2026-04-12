/********************************************************************************
** Form generated from reading UI file 'GamePage.ui'
**
** Created by: Qt User Interface Compiler version 6.4.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_GAMEPAGE_H
#define UI_GAMEPAGE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QWidget>
#include "BattleWidget.h"

QT_BEGIN_NAMESPACE

class Ui_GamePage
{
public:
    BattleWidget *battleWidget;
    QLabel *battleTitleLabel;

    void setupUi(QWidget *GamePage)
    {
        if (GamePage->objectName().isEmpty())
            GamePage->setObjectName("GamePage");
        GamePage->resize(800, 600);
        GamePage->setStyleSheet(QString::fromUtf8("background: #0f172a;"));
        battleWidget = new BattleWidget(GamePage);
        battleWidget->setObjectName("battleWidget");
        battleWidget->setGeometry(QRect(36, 64, 728, 536));
        battleTitleLabel = new QLabel(GamePage);
        battleTitleLabel->setObjectName("battleTitleLabel");
        battleTitleLabel->setGeometry(QRect(36, 24, 150, 30));
        battleTitleLabel->setStyleSheet(QString::fromUtf8("font-size: 22px; font-weight: 700; color: #f8fafc;"));

        retranslateUi(GamePage);

        QMetaObject::connectSlotsByName(GamePage);
    } // setupUi

    void retranslateUi(QWidget *GamePage)
    {
        battleTitleLabel->setText(QCoreApplication::translate("GamePage", "Arena Battle", nullptr));
        (void)GamePage;
    } // retranslateUi

};

namespace Ui {
    class GamePage: public Ui_GamePage {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_GAMEPAGE_H
