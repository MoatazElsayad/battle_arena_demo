#include "WelcomePage.h"
#include <QVBoxLayout>
#include <QHBoxLayout>

WelcomePage::WelcomePage(QWidget* parent)
    : QWidget(parent),
      timer_(new QTimer(this)) {
    
    setStyleSheet("background: #0f172a;");

    auto* layout = new QVBoxLayout(this);
    layout->setAlignment(Qt::AlignCenter);
    layout->setSpacing(20);

    auto* title = new QLabel("BATTLE ARENA", this);
    title->setStyleSheet("font-size: 48px; font-weight: bold; color: #ea580c;");
    title->setAlignment(Qt::AlignCenter);

    auto* subtitle = new QLabel("Prepare for Battle", this);
    subtitle->setStyleSheet("font-size: 18px; color: #94a3b8;");
    subtitle->setAlignment(Qt::AlignCenter);

    auto* version = new QLabel("v1.0", this);
    version->setStyleSheet("font-size: 12px; color: #64748b; margin-top: 40px;");
    version->setAlignment(Qt::AlignCenter);

    layout->addWidget(title);
    layout->addWidget(subtitle);
    layout->addWidget(version);

    connect(timer_, &QTimer::timeout, this, &WelcomePage::onTimeout);
    timer_->setSingleShot(true);
    timer_->start(2500);
}

void WelcomePage::onTimeout() {
    emit finished();
}
