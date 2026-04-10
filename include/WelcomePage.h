#ifndef WELCOMEPAGE_H
#define WELCOMEPAGE_H

#include <QWidget>
#include <QLabel>
#include <QTimer>

class WelcomePage : public QWidget {
    Q_OBJECT

public:
    explicit WelcomePage(QWidget* parent = nullptr);

signals:
    void finished();

private slots:
    void onTimeout();

private:
    QTimer* timer_;
};

#endif // WELCOMEPAGE_H
