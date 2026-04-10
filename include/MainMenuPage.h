#ifndef MAINMENUPAGE_H
#define MAINMENUPAGE_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

class MainMenuPage : public QWidget {
    Q_OBJECT

public:
    MainMenuPage(QWidget* parent = nullptr);

signals:
    void playClicked();
};

#endif // MAINMENUPAGE_H
