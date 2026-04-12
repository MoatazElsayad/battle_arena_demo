/********************************************************************************
** Form generated from reading UI file 'MainWindow.ui'
**
** Created by: Qt User Interface Compiler version 6.4.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QStackedWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QStackedWidget *stackedWidget;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(1120, 720);
        MainWindow->setMinimumSize(QSize(1120, 720));
        MainWindow->setMaximumSize(QSize(1120, 720));
        MainWindow->setWindowFlags(Qt::Window | Qt::WindowTitleHint | Qt::WindowCloseButtonHint);
        MainWindow->setStyleSheet(QString::fromUtf8("QMainWindow { background: #0f172a; } \n"
"QWidget { color: #e2e8f0; font-family: 'Segoe UI'; } \n"
"QPushButton { background: #ea580c; color: white; border: none; border-radius: 8px; padding: 12px 18px; font-size: 15px; font-weight: 600; } \n"
"QPushButton:hover { background: #f97316; } \n"
"QPushButton:pressed { background: #c2410c; transform: scale(0.98); } \n"
"QPushButton:disabled { background: #475569; color: #94a3b8; } \n"
"QLineEdit { background: #1e293b; color: #e2e8f0; border: 1px solid #334155; border-radius: 8px; padding: 10px; font-size: 14px; } \n"
"QLineEdit:focus { border: 1px solid #ea580c; } \n"
"QComboBox { background: #1e293b; color: #e2e8f0; border: 1px solid #334155; border-radius: 8px; padding: 8px; } \n"
"QComboBox:focus { border: 1px solid #ea580c; } \n"
"QComboBox::drop-down { border: none; } \n"
"QComboBox::down-arrow { image: none; border-left: 5px solid transparent; border-right: 5px solid transparent; border-top: 5px solid #64748b; margin-right: 8px; } \n"
"QLabel { color: #e2e8f0;"
                        " } \n"
"QTableWidget { background: #1e293b; color: #e2e8f0; border: none; gridline-color: #334155; } \n"
"QTableWidget::item { padding: 8px; } \n"
"QTableWidget::item:selected { background: #334155; } \n"
"QHeaderView::section { background: #0f172a; color: #94a3b8; padding: 8px; border: none; font-weight: bold; } \n"
"QSlider::groove:horizontal { background: #1e293b; height: 8px; border-radius: 4px; } \n"
"QSlider::handle:horizontal { background: #ea580c; width: 20px; margin: -6px 0; border-radius: 10px; } \n"
"QSlider::add-page:horizontal { background: #334155; border-radius: 4px; } \n"
"QSlider::sub-page:horizontal { background: #ea580c; border-radius: 4px; }"));
        stackedWidget = new QStackedWidget(MainWindow);
        stackedWidget->setObjectName("stackedWidget");
        stackedWidget->setGeometry(QRect(0, 0, 1120, 720));
        MainWindow->setCentralWidget(stackedWidget);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "Battle Arena", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
