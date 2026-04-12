/********************************************************************************
** Form generated from reading UI file 'LeaderboardPage.ui'
**
** Created by: Qt User Interface Compiler version 6.4.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_LEADERBOARDPAGE_H
#define UI_LEADERBOARDPAGE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_LeaderboardPage
{
public:
    QLabel *titleLabel;
    QTableWidget *tableWidget;
    QPushButton *backBtn;

    void setupUi(QWidget *LeaderboardPage)
    {
        if (LeaderboardPage->objectName().isEmpty())
            LeaderboardPage->setObjectName("LeaderboardPage");
        LeaderboardPage->resize(600, 500);
        LeaderboardPage->setStyleSheet(QString::fromUtf8("background: #0f172a;"));
        titleLabel = new QLabel(LeaderboardPage);
        titleLabel->setObjectName("titleLabel");
        titleLabel->setGeometry(QRect(150, 30, 300, 40));
        titleLabel->setStyleSheet(QString::fromUtf8("font-size: 32px; font-weight: bold; color: #ea580c; margin-bottom: 20px;"));
        titleLabel->setAlignment(Qt::AlignCenter);
        tableWidget = new QTableWidget(LeaderboardPage);
        tableWidget->setObjectName("tableWidget");
        tableWidget->setGeometry(QRect(50, 80, 500, 350));
        tableWidget->setStyleSheet(QString::fromUtf8("QTableWidget { background: #1e293b; color: #e2e8f0; border: none; gridline-color: #334155; } QTableWidget::item { padding: 10px; } QTableWidget::item:selected { background: #334155; } QHeaderView::section { background: #0f172a; color: #94a3b8; padding: 10px; border: none; font-weight: bold; }"));
        tableWidget->setColumnCount(3);
        backBtn = new QPushButton(LeaderboardPage);
        backBtn->setObjectName("backBtn");
        backBtn->setGeometry(QRect(200, 450, 200, 40));
        backBtn->setStyleSheet(QString::fromUtf8("QPushButton { background: #1e293b; color: white; border-radius: 8px; font-size: 14px; } QPushButton:hover { background: #334155; }"));

        retranslateUi(LeaderboardPage);

        QMetaObject::connectSlotsByName(LeaderboardPage);
    } // setupUi

    void retranslateUi(QWidget *LeaderboardPage)
    {
        titleLabel->setText(QCoreApplication::translate("LeaderboardPage", "LEADERBOARD", nullptr));
        backBtn->setText(QCoreApplication::translate("LeaderboardPage", "Back", nullptr));
        (void)LeaderboardPage;
    } // retranslateUi

};

namespace Ui {
    class LeaderboardPage: public Ui_LeaderboardPage {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_LEADERBOARDPAGE_H
