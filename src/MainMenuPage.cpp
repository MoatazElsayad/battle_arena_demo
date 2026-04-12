#include "MainMenuPage.h"

MainMenuPage::MainMenuPage(QWidget* parent)
    : QWidget(parent),
      ui(new Ui::MainMenuPage) {
    ui->setupUi(this);

    connect(ui->playButton, &QPushButton::clicked, this, &MainMenuPage::playClicked);
}

MainMenuPage::~MainMenuPage() {
    delete ui;
}
