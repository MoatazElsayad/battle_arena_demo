/********************************************************************************
** Form generated from reading UI file 'SetupPage.ui'
**
** Created by: Qt User Interface Compiler version 6.4.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_SETUPPAGE_H
#define UI_SETUPPAGE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_SetupPage
{
public:
    QLabel *titleLabel;
    QLabel *userLabel;
    QLineEdit *usernameEdit;
    QLabel *passLabel;
    QLineEdit *passwordEdit;
    QLabel *confirmLabel;
    QLineEdit *confirmPasswordEdit;
    QLabel *diffLabel;
    QComboBox *difficultyCombo;
    QPushButton *createBtn;
    QPushButton *backBtn;

    void setupUi(QWidget *SetupPage)
    {
        if (SetupPage->objectName().isEmpty())
            SetupPage->setObjectName("SetupPage");
        SetupPage->resize(400, 600);
        SetupPage->setStyleSheet(QString::fromUtf8("background: #0f172a;"));
        titleLabel = new QLabel(SetupPage);
        titleLabel->setObjectName("titleLabel");
        titleLabel->setGeometry(QRect(60, 50, 280, 40));
        titleLabel->setStyleSheet(QString::fromUtf8("font-size: 28px; font-weight: bold; color: #ea580c; margin-bottom: 25px;"));
        titleLabel->setAlignment(Qt::AlignCenter);
        userLabel = new QLabel(SetupPage);
        userLabel->setObjectName("userLabel");
        userLabel->setGeometry(QRect(60, 120, 280, 20));
        userLabel->setStyleSheet(QString::fromUtf8("color: #94a3b8; font-size: 14px;"));
        usernameEdit = new QLineEdit(SetupPage);
        usernameEdit->setObjectName("usernameEdit");
        usernameEdit->setGeometry(QRect(60, 145, 280, 40));
        usernameEdit->setStyleSheet(QString::fromUtf8("QLineEdit { background: #1e293b; color: #e2e8f0; border: 1px solid #334155; border-radius: 8px; padding: 10px; font-size: 14px; } QLineEdit:focus { border: 1px solid #ea580c; }"));
        passLabel = new QLabel(SetupPage);
        passLabel->setObjectName("passLabel");
        passLabel->setGeometry(QRect(60, 195, 280, 20));
        passLabel->setStyleSheet(QString::fromUtf8("color: #94a3b8; font-size: 14px; margin-top: 8px;"));
        passwordEdit = new QLineEdit(SetupPage);
        passwordEdit->setObjectName("passwordEdit");
        passwordEdit->setGeometry(QRect(60, 220, 280, 40));
        passwordEdit->setStyleSheet(QString::fromUtf8("QLineEdit { background: #1e293b; color: #e2e8f0; border: 1px solid #334155; border-radius: 8px; padding: 10px; font-size: 14px; } QLineEdit:focus { border: 1px solid #ea580c; }"));
        passwordEdit->setEchoMode(QLineEdit::Password);
        confirmLabel = new QLabel(SetupPage);
        confirmLabel->setObjectName("confirmLabel");
        confirmLabel->setGeometry(QRect(60, 270, 280, 20));
        confirmLabel->setStyleSheet(QString::fromUtf8("color: #94a3b8; font-size: 14px; margin-top: 8px;"));
        confirmPasswordEdit = new QLineEdit(SetupPage);
        confirmPasswordEdit->setObjectName("confirmPasswordEdit");
        confirmPasswordEdit->setGeometry(QRect(60, 295, 280, 40));
        confirmPasswordEdit->setStyleSheet(QString::fromUtf8("QLineEdit { background: #1e293b; color: #e2e8f0; border: 1px solid #334155; border-radius: 8px; padding: 10px; font-size: 14px; } QLineEdit:focus { border: 1px solid #ea580c; }"));
        confirmPasswordEdit->setEchoMode(QLineEdit::Password);
        diffLabel = new QLabel(SetupPage);
        diffLabel->setObjectName("diffLabel");
        diffLabel->setGeometry(QRect(60, 345, 280, 20));
        diffLabel->setStyleSheet(QString::fromUtf8("color: #94a3b8; font-size: 14px; margin-top: 8px;"));
        difficultyCombo = new QComboBox(SetupPage);
        difficultyCombo->setObjectName("difficultyCombo");
        difficultyCombo->setGeometry(QRect(60, 370, 280, 40));
        difficultyCombo->setStyleSheet(QString::fromUtf8("QComboBox { background: #1e293b; color: #e2e8f0; border: 1px solid #334155; border-radius: 8px; padding: 10px; font-size: 14px; } QComboBox:focus { border: 1px solid #ea580c; } QComboBox::drop-down { border: none; } QComboBox::down-arrow { image: none; border-left: 5px solid transparent; border-right: 5px solid transparent; border-top: 5px solid #64748b; }"));
        createBtn = new QPushButton(SetupPage);
        createBtn->setObjectName("createBtn");
        createBtn->setGeometry(QRect(60, 430, 280, 40));
        createBtn->setStyleSheet(QString::fromUtf8("QPushButton { background: #ea580c; color: white; border-radius: 8px; font-size: 14px; font-weight: bold; } QPushButton:hover { background: #c2410c; }"));
        backBtn = new QPushButton(SetupPage);
        backBtn->setObjectName("backBtn");
        backBtn->setGeometry(QRect(60, 480, 280, 40));
        backBtn->setStyleSheet(QString::fromUtf8("QPushButton { background: transparent; color: #94a3b8; border: 1px solid #334155; margin-top: 10px; border-radius: 8px; } QPushButton:hover { color: #e2e8f0; border-color: #64748b; }"));

        retranslateUi(SetupPage);

        QMetaObject::connectSlotsByName(SetupPage);
    } // setupUi

    void retranslateUi(QWidget *SetupPage)
    {
        titleLabel->setText(QCoreApplication::translate("SetupPage", "CREATE ACCOUNT", nullptr));
        userLabel->setText(QCoreApplication::translate("SetupPage", "Username:", nullptr));
        usernameEdit->setPlaceholderText(QCoreApplication::translate("SetupPage", "Choose a username", nullptr));
        passLabel->setText(QCoreApplication::translate("SetupPage", "Password:", nullptr));
        passwordEdit->setPlaceholderText(QCoreApplication::translate("SetupPage", "Choose a password", nullptr));
        confirmLabel->setText(QCoreApplication::translate("SetupPage", "Confirm Password:", nullptr));
        confirmPasswordEdit->setPlaceholderText(QCoreApplication::translate("SetupPage", "Confirm your password", nullptr));
        diffLabel->setText(QCoreApplication::translate("SetupPage", "Difficulty:", nullptr));
        createBtn->setText(QCoreApplication::translate("SetupPage", "Create Account", nullptr));
        backBtn->setText(QCoreApplication::translate("SetupPage", "Back to Login", nullptr));
        (void)SetupPage;
    } // retranslateUi

};

namespace Ui {
    class SetupPage: public Ui_SetupPage {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SETUPPAGE_H
