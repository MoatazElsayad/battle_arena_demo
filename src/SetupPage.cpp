#include "SetupPage.h"

SetupPage::SetupPage(QWidget* parent)
    : QWidget(parent),
      ui(new Ui::SetupPage) {
    ui->setupUi(this);

    connect(ui->createBtn, &QPushButton::clicked, this, &SetupPage::onCreateClicked);
    connect(ui->backBtn, &QPushButton::clicked, this, &SetupPage::onBackClicked);
}

SetupPage::~SetupPage() {
    delete ui;
}

void SetupPage::onCreateClicked() {
    QString username = ui->usernameEdit->text().trimmed();
    QString password = ui->passwordEdit->text();
    QString confirm = ui->confirmPasswordEdit->text();

    if (username.isEmpty()) {
        ui->usernameEdit->setFocus();
        return;
    }
    if (password.isEmpty()) {
        ui->passwordEdit->setFocus();
        return;
    }
    if (password != confirm) {
        ui->confirmPasswordEdit->setFocus();
        return;
    }

    emit accountCreated(username);
}

void SetupPage::onBackClicked() {
    emit backToLogin();
}
