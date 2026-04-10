#ifndef GAMEOVERPAGE_H
#define GAMEOVERPAGE_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

class GameOverPage : public QWidget {
    Q_OBJECT

private:
    QLabel* resultLabel_;
    QPushButton* backButton_;

public:
    GameOverPage(QWidget* parent = nullptr);

    void setResult(bool win);

signals:
    void backToMenu();
};

#endif // GAMEOVERPAGE_H
