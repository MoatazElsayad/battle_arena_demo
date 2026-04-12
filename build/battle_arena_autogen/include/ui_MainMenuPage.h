/********************************************************************************
** Form generated from reading UI file 'MainMenuPage.ui'
**
** Created by: Qt User Interface Compiler version 6.4.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINMENUPAGE_H
#define UI_MAINMENUPAGE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainMenuPage
{
public:
    QLabel *titleLabel;
    QLabel *subtitleLabel;
    QPushButton *playButton;

    void setupUi(QWidget *MainMenuPage)
    {
        if (MainMenuPage->objectName().isEmpty())
            MainMenuPage->setObjectName("MainMenuPage");
        MainMenuPage->resize(600, 500);
        MainMenuPage->setStyleSheet(QString::fromUtf8("background: #0f172a;"));
        titleLabel = new QLabel(MainMenuPage);
        titleLabel->setObjectName("titleLabel");
        titleLabel->setGeometry(QRect(150, 120, 300, 50));
        titleLabel->setStyleSheet(QString::fromUtf8("font-size: 34px; font-weight: 800; color: #f8fafc;"));
        titleLabel->setAlignment(Qt::AlignCenter);
        subtitleLabel = new QLabel(MainMenuPage);
        subtitleLabel->setObjectName("subtitleLabel");
        subtitleLabel->setGeometry(QRect(160, 180, 280, 30));
        subtitleLabel->setStyleSheet(QString::fromUtf8("font-size: 16px; color: #94a3b8;"));
        subtitleLabel->setAlignment(Qt::AlignCenter);
        playButton = new QPushButton(MainMenuPage);
        playButton->setObjectName("playButton");
        playButton->setGeometry(QRect(200, 280, 200, 45));
        playButton->setStyleSheet(QString::fromUtf8("background: #ea580c; color: white; border: none; border-radius: 10px; padding: 12px 18px; font-size: 15px; font-weight: 600;"));
        playButton->setMinimumWidth(200);

        retranslateUi(MainMenuPage);

        QMetaObject::connectSlotsByName(MainMenuPage);
    } // setupUi

    void retranslateUi(QWidget *MainMenuPage)
    {
        titleLabel->setText(QCoreApplication::translate("MainMenuPage", "OOP Gladiators", nullptr));
        subtitleLabel->setText(QCoreApplication::translate("MainMenuPage", "A real-time side-view duel battle game", nullptr));
        playButton->setText(QCoreApplication::translate("MainMenuPage", "Play", nullptr));
        (void)MainMenuPage;
    } // retranslateUi

};

namespace Ui {
    class MainMenuPage: public Ui_MainMenuPage {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINMENUPAGE_H
