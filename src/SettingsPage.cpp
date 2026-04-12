#include "SettingsPage.h"
#include <QSettings>

SettingsPage::SettingsPage(QWidget* parent)
    : QWidget(parent),
      ui(new Ui::SettingsPage),
      musicVolume_(50),
      sfxVolume_(50),
      difficulty_(1) {
    ui->setupUi(this);

    connect(ui->backBtn, &QPushButton::clicked, this, &SettingsPage::onBackClicked);
    connect(ui->musicSlider, &QSlider::valueChanged, this, &SettingsPage::onMusicVolumeChanged);
    connect(ui->sfxSlider, &QSlider::valueChanged, this, &SettingsPage::onSfxVolumeChanged);
    connect(ui->difficultyCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &SettingsPage::onDifficultyChanged);
}

SettingsPage::~SettingsPage() {
    delete ui;
}

void SettingsPage::onBackClicked() {
    saveSettings();
    emit backClicked();
}

void SettingsPage::onMusicVolumeChanged(int value) {
    musicVolume_ = value;
    ui->musicValueLabel->setText(QString::number(value) + "%");
    emit settingsChanged(musicVolume_, sfxVolume_, difficulty_);
}

void SettingsPage::onSfxVolumeChanged(int value) {
    sfxVolume_ = value;
    ui->sfxValueLabel->setText(QString::number(value) + "%");
    emit settingsChanged(musicVolume_, sfxVolume_, difficulty_);
}

void SettingsPage::onDifficultyChanged(int index) {
    difficulty_ = index;
    emit settingsChanged(musicVolume_, sfxVolume_, difficulty_);
}

void SettingsPage::saveSettings() {
    QSettings settings("BattleArena", "Settings");
    settings.setValue("musicVolume", musicVolume_);
    settings.setValue("sfxVolume", sfxVolume_);
    settings.setValue("difficulty", difficulty_);
}
