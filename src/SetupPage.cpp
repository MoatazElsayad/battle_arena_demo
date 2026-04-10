#include "SetupPage.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QComboBox>

SetupPage::SetupPage(QWidget* parent)
    : QWidget(parent),
      usernameEdit_(new QLineEdit(this)),
      passwordEdit_(new QLineEdit(this)),
      confirmPasswordEdit_(new QLineEdit(this)),
      difficultyCombo_(new QComboBox(this)) {

    setStyleSheet("background: #0f172a;");

    auto* layout = new QVBoxLayout(this);
    layout->setAlignment(Qt::AlignCenter);
    layout->setSpacing(12);
    layout->setContentsMargins(0, 0, 0, 0);

    auto* title = new QLabel("CREATE ACCOUNT", this);
    title->setStyleSheet("font-size: 28px; font-weight: bold; color: #ea580c; margin-bottom: 25px;");
    title->setAlignment(Qt::AlignCenter);

    auto* userLabel = new QLabel("Username:", this);
    userLabel->setStyleSheet("color: #94a3b8; font-size: 14px;");

    usernameEdit_->setPlaceholderText("Choose a username");
    usernameEdit_->setFixedWidth(280);
    usernameEdit_->setStyleSheet(
        "QLineEdit { background: #1e293b; color: #e2e8f0; border: 1px solid #334155; "
        "border-radius: 8px; padding: 10px; font-size: 14px; }"
        "QLineEdit:focus { border: 1px solid #ea580c; }");

    auto* passLabel = new QLabel("Password:", this);
    passLabel->setStyleSheet("color: #94a3b8; font-size: 14px; margin-top: 8px;");

    passwordEdit_->setPlaceholderText("Choose a password");
    passwordEdit_->setEchoMode(QLineEdit::Password);
    passwordEdit_->setFixedWidth(280);
    passwordEdit_->setStyleSheet(
        "QLineEdit { background: #1e293b; color: #e2e8f0; border: 1px solid #334155; "
        "border-radius: 8px; padding: 10px; font-size: 14px; }"
        "QLineEdit:focus { border: 1px solid #ea580c; }");

    auto* confirmLabel = new QLabel("Confirm Password:", this);
    confirmLabel->setStyleSheet("color: #94a3b8; font-size: 14px; margin-top: 8px;");

    confirmPasswordEdit_->setPlaceholderText("Confirm your password");
    confirmPasswordEdit_->setEchoMode(QLineEdit::Password);
    confirmPasswordEdit_->setFixedWidth(280);
    confirmPasswordEdit_->setStyleSheet(
        "QLineEdit { background: #1e293b; color: #e2e8f0; border: 1px solid #334155; "
        "border-radius: 8px; padding: 10px; font-size: 14px; }"
        "QLineEdit:focus { border: 1px solid #ea580c; }");

    auto* diffLabel = new QLabel("Difficulty:", this);
    diffLabel->setStyleSheet("color: #94a3b8; font-size: 14px; margin-top: 8px;");

    difficultyCombo_->addItems({"Easy", "Normal", "Hard", "Nightmare"});
    difficultyCombo_->setFixedWidth(280);
    difficultyCombo_->setStyleSheet(
        "QComboBox { background: #1e293b; color: #e2e8f0; border: 1px solid #334155; "
        "border-radius: 8px; padding: 10px; font-size: 14px; }"
        "QComboBox:focus { border: 1px solid #ea580c; }"
        "QComboBox::drop-down { border: none; }"
        "QComboBox::down-arrow { image: none; border-left: 5px solid transparent; border-right: 5px solid transparent; border-top: 5px solid #64748b; }");

    auto* createBtn = new QPushButton("Create Account", this);
    createBtn->setFixedWidth(280);
    connect(createBtn, &QPushButton::clicked, this, &SetupPage::onCreateClicked);

    auto* backBtn = new QPushButton("Back to Login", this);
    backBtn->setFixedWidth(280);
    backBtn->setStyleSheet(
        "QPushButton { background: transparent; color: #94a3b8; border: 1px solid #334155; margin-top: 10px; }"
        "QPushButton:hover { color: #e2e8f0; border-color: #64748b; }");
    connect(backBtn, &QPushButton::clicked, this, &SetupPage::onBackClicked);

    layout->addWidget(title);
    layout->addWidget(userLabel);
    layout->addWidget(usernameEdit_);
    layout->addWidget(passLabel);
    layout->addWidget(passwordEdit_);
    layout->addWidget(confirmLabel);
    layout->addWidget(confirmPasswordEdit_);
    layout->addWidget(diffLabel);
    layout->addWidget(difficultyCombo_);
    layout->addWidget(createBtn);
    layout->addWidget(backBtn);
}

void SetupPage::onCreateClicked() {
    QString username = usernameEdit_->text().trimmed();
    QString password = passwordEdit_->text();
    QString confirm = confirmPasswordEdit_->text();

    if (username.isEmpty()) {
        usernameEdit_->setFocus();
        return;
    }
    if (password.isEmpty()) {
        passwordEdit_->setFocus();
        return;
    }
    if (password != confirm) {
        confirmPasswordEdit_->setFocus();
        return;
    }

    emit accountCreated(username);
}

void SetupPage::onBackClicked() {
    emit backToLogin();
}
