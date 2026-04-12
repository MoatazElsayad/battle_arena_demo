/********************************************************************************
** Form generated from reading UI file 'WelcomePage.ui'
**
** Created by: Qt User Interface Compiler version 6.4.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_WELCOMEPAGE_H
#define UI_WELCOMEPAGE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_WelcomePage
{
public:
    QLabel *titleLabel;
    QLabel *subtitleLabel;
    QLabel *versionLabel;

    void setupUi(QWidget *WelcomePage)
    {
        if (WelcomePage->objectName().isEmpty())
            WelcomePage->setObjectName("WelcomePage");
        WelcomePage->resize(400, 500);
        WelcomePage->setStyleSheet(QString::fromUtf8("background: #0f172a;"));
        titleLabel = new QLabel(WelcomePage);
        titleLabel->setObjectName("titleLabel");
        titleLabel->setGeometry(QRect(50, 150, 300, 60));
        titleLabel->setStyleSheet(QString::fromUtf8("font-size: 48px; font-weight: bold; color: #ea580c;"));
        titleLabel->setAlignment(Qt::AlignCenter);
        subtitleLabel = new QLabel(WelcomePage);
        subtitleLabel->setObjectName("subtitleLabel");
        subtitleLabel->setGeometry(QRect(120, 220, 160, 30));
        subtitleLabel->setStyleSheet(QString::fromUtf8("font-size: 18px; color: #94a3b8;"));
        subtitleLabel->setAlignment(Qt::AlignCenter);
        versionLabel = new QLabel(WelcomePage);
        versionLabel->setObjectName("versionLabel");
        versionLabel->setGeometry(QRect(170, 350, 60, 20));
        versionLabel->setStyleSheet(QString::fromUtf8("font-size: 12px; color: #64748b; margin-top: 40px;"));
        versionLabel->setAlignment(Qt::AlignCenter);

        retranslateUi(WelcomePage);

        QMetaObject::connectSlotsByName(WelcomePage);
    } // setupUi

    void retranslateUi(QWidget *WelcomePage)
    {
        titleLabel->setText(QCoreApplication::translate("WelcomePage", "BATTLE ARENA", nullptr));
        subtitleLabel->setText(QCoreApplication::translate("WelcomePage", "Prepare for Battle", nullptr));
        versionLabel->setText(QCoreApplication::translate("WelcomePage", "v1.0", nullptr));
        (void)WelcomePage;
    } // retranslateUi

};

namespace Ui {
    class WelcomePage: public Ui_WelcomePage {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_WELCOMEPAGE_H
