#include "LoginPage.h"
#include <QMessageBox>

LoginPage::LoginPage(QWidget* parent)
    : QWidget(parent),
      ui(new Ui::LoginPage) {
    ui->setupUi(this);

    connect(ui->loginBtn, &QPushButton::clicked, this, &LoginPage::onLoginClicked);
    connect(ui->registerBtn, &QPushButton::clicked, this, &LoginPage::onRegisterClicked);
}

LoginPage::~LoginPage() {
    delete ui;
}

void LoginPage::onLoginClicked() {
    QString username = ui->usernameEdit->text().trimmed();
    if (username.isEmpty()) {
        ui->usernameEdit->setFocus();
        return;
    }
    emit loginSuccess(username);
}

void LoginPage::onRegisterClicked() {
    emit goToSetup();
}
