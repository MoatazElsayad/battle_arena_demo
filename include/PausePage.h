#ifndef PAUSEPAGE_H
#define PAUSEPAGE_H

#include <QWidget>
#include "ui_PausePage.h"

class PausePage : public QWidget {
    Q_OBJECT

public:
    PausePage(QWidget* parent = nullptr);
    ~PausePage();

signals:
    void resumeClicked();
    void menuClicked();
    void settingsClicked();

private:
    Ui::PausePage* ui;
};

#endif // PAUSEPAGE_H
