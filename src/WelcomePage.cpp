#include "WelcomePage.h"
#include <QRandomGenerator>
#include <QGraphicsDropShadowEffect>

WelcomePage::WelcomePage(QWidget* parent)
    : QWidget(parent),
      ui(new Ui::WelcomePage),
      timer_(new QTimer(this)),
      particleTimer_(new QTimer(this)),
      titleGlow_(8.0),
      glowDirection_(1) {
    ui->setupUi(this);
    setAttribute(Qt::WA_OpaquePaintEvent);

    connect(timer_, &QTimer::timeout, this, &WelcomePage::onTimeout);
    timer_->setSingleShot(true);
    timer_->start(3000);

    connect(particleTimer_, &QTimer::timeout, this, &WelcomePage::updateParticles);
    particleTimer_->start(50);

    for (int i = 0; i < 30; ++i) {
        Particle p;
        p.x = QRandomGenerator::global()->bounded(width());
        p.y = QRandomGenerator::global()->bounded(height());
        p.vx = (QRandomGenerator::global()->bounded(20) - 10) * 0.5;
        p.vy = -QRandomGenerator::global()->bounded(30) - 10;
        p.life = QRandomGenerator::global()->bounded(100) / 100.0;
        p.maxLife = p.life;
        p.color = QColor(234, 88, 12, QRandomGenerator::global()->bounded(150) + 50);
        particles_.append(p);
    }
}

WelcomePage::~WelcomePage() {
    delete ui;
    delete particleTimer_;
}

void WelcomePage::paintEvent(QPaintEvent *) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    painter.fillRect(rect(), QColor("#0f172a"));

    for (auto& p : particles_) {
        double alpha = p.life / p.maxLife;
        QColor col = p.color;
        col.setAlpha(static_cast<int>(col.alpha() * alpha));
        painter.setPen(Qt::NoPen);
        painter.setBrush(col);
        painter.drawEllipse(QPointF(p.x, p.y), 3.0 * alpha + 1.0, 3.0 * alpha + 1.0);
    }

    titleGlow_ += glowDirection_ * 0.5;
    if (titleGlow_ >= 30.0 || titleGlow_ <= 8.0) {
        glowDirection_ *= -1;
    }

    if (ui->titleLabel) {
        QGraphicsDropShadowEffect* shadow = new QGraphicsDropShadowEffect(this);
        shadow->setBlurRadius(titleGlow_);
        shadow->setColor(QColor(234, 88, 12, 180));
        shadow->setOffset(0, 0);
        ui->titleLabel->setGraphicsEffect(shadow);
    }

    painter.setPen(QColor(234, 88, 12, static_cast<int>(30 + 20 * sin(titleGlow_ * 0.1))));
    painter.setBrush(Qt::NoBrush);
    painter.drawRoundedRect(width() / 2 - 150, height() / 2 - 80, 300, 160, 20, 20);
}

void WelcomePage::updateParticles() {
    for (auto& p : particles_) {
        p.x += p.vx;
        p.y += p.vy;
        p.vy += 0.5;
        p.life -= 0.02;
    }

    particles_.erase(
        std::remove_if(particles_.begin(), particles_.end(),
                       [](const Particle& p) { return p.life <= 0; }),
        particles_.end());

    while (particles_.size() < 30) {
        Particle p;
        p.x = QRandomGenerator::global()->bounded(width());
        p.y = height() + 10;
        p.vx = (QRandomGenerator::global()->bounded(20) - 10) * 0.5;
        p.vy = -QRandomGenerator::global()->bounded(40) - 20;
        p.life = QRandomGenerator::global()->bounded(100) / 100.0 + 0.5;
        p.maxLife = p.life;
        p.color = QColor(234, 88, 12, QRandomGenerator::global()->bounded(150) + 50);
        particles_.append(p);
    }

    update();
}

void WelcomePage::onTimeout() {
    emit finished();
}
