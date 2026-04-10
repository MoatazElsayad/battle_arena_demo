#ifndef SETUPPAGE_H
#define SETUPPAGE_H

#include <QWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QComboBox>

class SetupPage : public QWidget {
    Q_OBJECT

public:
    explicit SetupPage(QWidget* parent = nullptr);

signals:
    void accountCreated(const QString& username);
    void backToLogin();

private slots:
    void onCreateClicked();
    void onBackClicked();

private:
    QLineEdit* usernameEdit_;
    QLineEdit* passwordEdit_;
    QLineEdit* confirmPasswordEdit_;
    QComboBox* difficultyCombo_;
};

#endif // SETUPPAGE_H
