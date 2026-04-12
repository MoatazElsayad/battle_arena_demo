#ifndef MAINMENUPAGE_H
#define MAINMENUPAGE_H

#include <QWidget>
#include "ui_MainMenuPage.h"

class MainMenuPage : public QWidget {
    Q_OBJECT

public:
    MainMenuPage(QWidget* parent = nullptr);
    ~MainMenuPage();

signals:
    void playClicked();

private:
    Ui::MainMenuPage* ui;
};

#endif // MAINMENUPAGE_H
