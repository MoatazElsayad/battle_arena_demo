#ifndef WELCOMEPAGE_H
#define WELCOMEPAGE_H

#include <QWidget>
#include <QTimer>
#include <QPaintEvent>
#include <QPainter>
#include <QVector>
#include "ui_WelcomePage.h"

struct Particle {
    double x, y;
    double vx, vy;
    double life;
    double maxLife;
    QColor color;
};

class WelcomePage : public QWidget {
    Q_OBJECT

public:
    explicit WelcomePage(QWidget* parent = nullptr);
    ~WelcomePage();

signals:
    void finished();

protected:
    void paintEvent(QPaintEvent *event) override;

private slots:
    void onTimeout();
    void updateParticles();

private:
    Ui::WelcomePage* ui;
    QTimer* timer_;
    QTimer* particleTimer_;
    QVector<Particle> particles_;
    double titleGlow_;
    int glowDirection_;
};

#endif // WELCOMEPAGE_H
