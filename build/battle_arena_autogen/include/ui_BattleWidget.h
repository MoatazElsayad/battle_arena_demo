/********************************************************************************
** Form generated from reading UI file 'BattleWidget.ui'
**
** Created by: Qt User Interface Compiler version 6.4.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_BATTLEWIDGET_H
#define UI_BATTLEWIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_BattleWidget
{
public:

    void setupUi(QWidget *BattleWidget)
    {
        if (BattleWidget->objectName().isEmpty())
            BattleWidget->setObjectName("BattleWidget");
        BattleWidget->resize(980, 620);
        BattleWidget->setStyleSheet(QString::fromUtf8("background: #0f172a;"));
        BattleWidget->setFocusPolicy(Qt::StrongFocus);

        retranslateUi(BattleWidget);

        QMetaObject::connectSlotsByName(BattleWidget);
    } // setupUi

    void retranslateUi(QWidget *BattleWidget)
    {
        (void)BattleWidget;
    } // retranslateUi

};

namespace Ui {
    class BattleWidget: public Ui_BattleWidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_BATTLEWIDGET_H
