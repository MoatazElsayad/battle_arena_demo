#ifndef STATISTICSPAGE_H
#define STATISTICSPAGE_H

#include <QWidget>
#include "ui_StatisticsPage.h"

class StatisticsPage : public QWidget {
    Q_OBJECT

public:
    explicit StatisticsPage(QWidget* parent = nullptr);
    ~StatisticsPage();

    void loadStats();

signals:
    void backClicked();

private slots:
    void onBackClicked();

private:
    Ui::StatisticsPage* ui;
};

#endif // STATISTICSPAGE_H
