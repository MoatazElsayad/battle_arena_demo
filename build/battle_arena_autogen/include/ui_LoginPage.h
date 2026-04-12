/********************************************************************************
** Form generated from reading UI file 'LoginPage.ui'
**
** Created by: Qt User Interface Compiler version 6.4.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_LOGINPAGE_H
#define UI_LOGINPAGE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_LoginPage
{
public:
    QLabel *titleLabel;
    QLabel *userLabel;
    QLineEdit *usernameEdit;
    QLabel *passLabel;
    QLineEdit *passwordEdit;
    QPushButton *loginBtn;
    QPushButton *registerBtn;

    void setupUi(QWidget *LoginPage)
    {
        if (LoginPage->objectName().isEmpty())
            LoginPage->setObjectName("LoginPage");
        LoginPage->resize(400, 500);
        LoginPage->setStyleSheet(QString::fromUtf8("background: #0f172a;"));
        titleLabel = new QLabel(LoginPage);
        titleLabel->setObjectName("titleLabel");
        titleLabel->setGeometry(QRect(80, 60, 240, 50));
        titleLabel->setStyleSheet(QString::fromUtf8("font-size: 32px; font-weight: bold; color: #ea580c; margin-bottom: 30px;"));
        titleLabel->setAlignment(Qt::AlignCenter);
        userLabel = new QLabel(LoginPage);
        userLabel->setObjectName("userLabel");
        userLabel->setGeometry(QRect(60, 150, 280, 20));
        userLabel->setStyleSheet(QString::fromUtf8("color: #94a3b8; font-size: 14px;"));
        usernameEdit = new QLineEdit(LoginPage);
        usernameEdit->setObjectName("usernameEdit");
        usernameEdit->setGeometry(QRect(60, 175, 280, 40));
        usernameEdit->setStyleSheet(QString::fromUtf8("QLineEdit { background: #1e293b; color: #e2e8f0; border: 1px solid #334155; border-radius: 8px; padding: 10px; font-size: 14px; } QLineEdit:focus { border: 1px solid #ea580c; }"));
        passLabel = new QLabel(LoginPage);
        passLabel->setObjectName("passLabel");
        passLabel->setGeometry(QRect(60, 230, 280, 20));
        passLabel->setStyleSheet(QString::fromUtf8("color: #94a3b8; font-size: 14px; margin-top: 10px;"));
        passwordEdit = new QLineEdit(LoginPage);
        passwordEdit->setObjectName("passwordEdit");
        passwordEdit->setGeometry(QRect(60, 255, 280, 40));
        passwordEdit->setStyleSheet(QString::fromUtf8("QLineEdit { background: #1e293b; color: #e2e8f0; border: 1px solid #334155; border-radius: 8px; padding: 10px; font-size: 14px; } QLineEdit:focus { border: 1px solid #ea580c; }"));
        passwordEdit->setEchoMode(QLineEdit::Password);
        loginBtn = new QPushButton(LoginPage);
        loginBtn->setObjectName("loginBtn");
        loginBtn->setGeometry(QRect(60, 310, 280, 40));
        loginBtn->setStyleSheet(QString::fromUtf8("QPushButton { background: #ea580c; color: white; border-radius: 8px; font-size: 14px; font-weight: bold; } QPushButton:hover { background: #c2410c; }"));
        registerBtn = new QPushButton(LoginPage);
        registerBtn->setObjectName("registerBtn");
        registerBtn->setGeometry(QRect(60, 360, 280, 40));
        registerBtn->setStyleSheet(QString::fromUtf8("QPushButton { background: transparent; color: #94a3b8; border: 1px solid #334155; border-radius: 8px; } QPushButton:hover { color: #e2e8f0; border-color: #64748b; }"));

        retranslateUi(LoginPage);

        QMetaObject::connectSlotsByName(LoginPage);
    } // setupUi

    void retranslateUi(QWidget *LoginPage)
    {
        titleLabel->setText(QCoreApplication::translate("LoginPage", "LOGIN", nullptr));
        userLabel->setText(QCoreApplication::translate("LoginPage", "Username:", nullptr));
        usernameEdit->setPlaceholderText(QCoreApplication::translate("LoginPage", "Enter username", nullptr));
        passLabel->setText(QCoreApplication::translate("LoginPage", "Password:", nullptr));
        passwordEdit->setPlaceholderText(QCoreApplication::translate("LoginPage", "Enter password", nullptr));
        loginBtn->setText(QCoreApplication::translate("LoginPage", "Login", nullptr));
        registerBtn->setText(QCoreApplication::translate("LoginPage", "Create Account", nullptr));
        (void)LoginPage;
    } // retranslateUi

};

namespace Ui {
    class LoginPage: public Ui_LoginPage {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_LOGINPAGE_H
