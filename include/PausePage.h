#ifndef PAUSEPAGE_H
#define PAUSEPAGE_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

class PausePage : public QWidget {
    Q_OBJECT

private:
    QPushButton* resumeButton_;
    QPushButton* menuButton_;
    QPushButton* settingsButton_;

public:
    PausePage(QWidget* parent = nullptr);

signals:
    void resumeClicked();
    void menuClicked();
    void settingsClicked();
};

#endif // PAUSEPAGE_H
