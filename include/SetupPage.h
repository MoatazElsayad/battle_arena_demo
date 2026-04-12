#ifndef SETUPPAGE_H
#define SETUPPAGE_H

#include <QWidget>
#include "ui_SetupPage.h"

class SetupPage : public QWidget {
    Q_OBJECT

public:
    explicit SetupPage(QWidget* parent = nullptr);
    ~SetupPage();

signals:
    void accountCreated(const QString& username);
    void backToLogin();

private slots:
    void onCreateClicked();
    void onBackClicked();

private:
    Ui::SetupPage* ui;
};

#endif // SETUPPAGE_H
