/********************************************************************************
** Form generated from reading UI file 'PausePage.ui'
**
** Created by: Qt User Interface Compiler version 6.4.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_PAUSEPAGE_H
#define UI_PAUSEPAGE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_PausePage
{
public:
    QLabel *titleLabel;
    QPushButton *resumeButton;
    QPushButton *menuButton;
    QPushButton *settingsButton;

    void setupUi(QWidget *PausePage)
    {
        if (PausePage->objectName().isEmpty())
            PausePage->setObjectName("PausePage");
        PausePage->resize(600, 500);
        PausePage->setStyleSheet(QString::fromUtf8("background: #0f172a;"));
        titleLabel = new QLabel(PausePage);
        titleLabel->setObjectName("titleLabel");
        titleLabel->setGeometry(QRect(230, 120, 140, 50));
        titleLabel->setStyleSheet(QString::fromUtf8("font-size: 34px; font-weight: 800; color: #f8fafc;"));
        titleLabel->setAlignment(Qt::AlignCenter);
        resumeButton = new QPushButton(PausePage);
        resumeButton->setObjectName("resumeButton");
        resumeButton->setGeometry(QRect(200, 220, 200, 45));
        resumeButton->setStyleSheet(QString::fromUtf8("background: #22c55e; color: white; border: none; border-radius: 10px; padding: 12px 18px; font-size: 15px; font-weight: 600;"));
        menuButton = new QPushButton(PausePage);
        menuButton->setObjectName("menuButton");
        menuButton->setGeometry(QRect(200, 275, 200, 45));
        menuButton->setStyleSheet(QString::fromUtf8("background: #ea580c; color: white; border: none; border-radius: 10px; padding: 12px 18px; font-size: 15px; font-weight: 600;"));
        settingsButton = new QPushButton(PausePage);
        settingsButton->setObjectName("settingsButton");
        settingsButton->setGeometry(QRect(200, 330, 200, 45));
        settingsButton->setStyleSheet(QString::fromUtf8("background: #475569; color: white; border: none; border-radius: 10px; padding: 12px 18px; font-size: 15px; font-weight: 600;"));

        retranslateUi(PausePage);

        QMetaObject::connectSlotsByName(PausePage);
    } // setupUi

    void retranslateUi(QWidget *PausePage)
    {
        titleLabel->setText(QCoreApplication::translate("PausePage", "Paused", nullptr));
        resumeButton->setText(QCoreApplication::translate("PausePage", "Resume", nullptr));
        menuButton->setText(QCoreApplication::translate("PausePage", "Back to Menu", nullptr));
        settingsButton->setText(QCoreApplication::translate("PausePage", "Settings", nullptr));
        (void)PausePage;
    } // retranslateUi

};

namespace Ui {
    class PausePage: public Ui_PausePage {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_PAUSEPAGE_H
