#ifndef LOGINPAGE_H
#define LOGINPAGE_H

#include <QWidget>
#include <QPushButton>
#include "ui_LoginPage.h"

class LoginPage : public QWidget {
    Q_OBJECT

public:
    explicit LoginPage(QWidget* parent = nullptr);
    ~LoginPage();

signals:
    void loginSuccess(const QString& username);
    void goToSetup();

private slots:
    void onLoginClicked();
    void onRegisterClicked();

private:
    Ui::LoginPage* ui;
};

#endif // LOGINPAGE_H
