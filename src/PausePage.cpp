#include "PausePage.h"

PausePage::PausePage(QWidget* parent)
    : QWidget(parent),
      ui(new Ui::PausePage) {
    ui->setupUi(this);

    connect(ui->resumeButton, &QPushButton::clicked, this, &PausePage::resumeClicked);
    connect(ui->menuButton, &QPushButton::clicked, this, &PausePage::menuClicked);
    connect(ui->settingsButton, &QPushButton::clicked, this, &PausePage::settingsClicked);
}

PausePage::~PausePage() {
    delete ui;
}
