#include "LoginPage.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>

LoginPage::LoginPage(QWidget* parent)
    : QWidget(parent),
      usernameEdit_(new QLineEdit(this)),
      passwordEdit_(new QLineEdit(this)) {

    setStyleSheet("background: #0f172a;");

    auto* layout = new QVBoxLayout(this);
    layout->setAlignment(Qt::AlignCenter);
    layout->setSpacing(15);
    layout->setContentsMargins(0, 0, 0, 0);

    auto* title = new QLabel("LOGIN", this);
    title->setStyleSheet("font-size: 32px; font-weight: bold; color: #ea580c; margin-bottom: 30px;");
    title->setAlignment(Qt::AlignCenter);

    auto* userLabel = new QLabel("Username:", this);
    userLabel->setStyleSheet("color: #94a3b8; font-size: 14px;");

    usernameEdit_->setPlaceholderText("Enter username");
    usernameEdit_->setFixedWidth(280);
    usernameEdit_->setStyleSheet(
        "QLineEdit { background: #1e293b; color: #e2e8f0; border: 1px solid #334155; "
        "border-radius: 8px; padding: 10px; font-size: 14px; }"
        "QLineEdit:focus { border: 1px solid #ea580c; }");

    auto* passLabel = new QLabel("Password:", this);
    passLabel->setStyleSheet("color: #94a3b8; font-size: 14px; margin-top: 10px;");

    passwordEdit_->setPlaceholderText("Enter password");
    passwordEdit_->setEchoMode(QLineEdit::Password);
    passwordEdit_->setFixedWidth(280);
    passwordEdit_->setStyleSheet(
        "QLineEdit { background: #1e293b; color: #e2e8f0; border: 1px solid #334155; "
        "border-radius: 8px; padding: 10px; font-size: 14px; }"
        "QLineEdit:focus { border: 1px solid #ea580c; }");

    auto* loginBtn = new QPushButton("Login", this);
    loginBtn->setFixedWidth(280);
    connect(loginBtn, &QPushButton::clicked, this, &LoginPage::onLoginClicked);

    auto* registerBtn = new QPushButton("Create Account", this);
    registerBtn->setFixedWidth(280);
    registerBtn->setStyleSheet(
        "QPushButton { background: transparent; color: #94a3b8; border: 1px solid #334155; }"
        "QPushButton:hover { color: #e2e8f0; border-color: #64748b; }");
    connect(registerBtn, &QPushButton::clicked, this, &LoginPage::onRegisterClicked);

    layout->addWidget(title);
    layout->addWidget(userLabel);
    layout->addWidget(usernameEdit_);
    layout->addWidget(passLabel);
    layout->addWidget(passwordEdit_);
    layout->addWidget(loginBtn);
    layout->addWidget(registerBtn);
}

void LoginPage::onLoginClicked() {
    QString username = usernameEdit_->text().trimmed();
    if (username.isEmpty()) {
        usernameEdit_->setFocus();
        return;
    }
    emit loginSuccess(username);
}

void LoginPage::onRegisterClicked() {
    emit goToSetup();
}
