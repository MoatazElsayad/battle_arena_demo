#include "SettingsPage.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QSettings>

SettingsPage::SettingsPage(QWidget* parent)
    : QWidget(parent),
      musicSlider_(new QSlider(Qt::Horizontal, this)),
      sfxSlider_(new QSlider(Qt::Horizontal, this)),
      difficultyCombo_(new QComboBox(this)),
      musicValueLabel_(new QLabel("50%", this)),
      sfxValueLabel_(new QLabel("50%", this)),
      musicVolume_(50),
      sfxVolume_(50),
      difficulty_(1) {

    setStyleSheet("background: #0f172a;");

    auto* layout = new QVBoxLayout(this);
    layout->setAlignment(Qt::AlignCenter);
    layout->setSpacing(20);
    layout->setContentsMargins(40, 40, 40, 40);

    auto* title = new QLabel("SETTINGS", this);
    title->setStyleSheet("font-size: 32px; font-weight: bold; color: #ea580c; margin-bottom: 30px;");
    title->setAlignment(Qt::AlignCenter);

    auto* musicLabel = new QLabel("Music Volume", this);
    musicLabel->setStyleSheet("font-size: 16px; color: #e2e8f0;");
    
    musicSlider_->setRange(0, 100);
    musicSlider_->setValue(musicVolume_);
    musicSlider_->setFixedWidth(300);
    musicSlider_->setStyleSheet(
        "QSlider::groove:horizontal { background: #1e293b; height: 8px; border-radius: 4px; }"
        "QSlider::handle:horizontal { background: #ea580c; width: 20px; margin: -6px 0; border-radius: 10px; }"
        "QSlider::add-page:horizontal { background: #334155; border-radius: 4px; }"
        "QSlider::sub-page:horizontal { background: #ea580c; border-radius: 4px; }");

    musicValueLabel_->setStyleSheet("font-size: 14px; color: #94a3b8; min-width: 50px;");
    musicValueLabel_->setAlignment(Qt::AlignCenter);

    auto* musicRow = new QHBoxLayout();
    musicRow->addWidget(musicSlider_);
    musicRow->addWidget(musicValueLabel_);

    auto* sfxLabel = new QLabel("Sound Effects Volume", this);
    sfxLabel->setStyleSheet("font-size: 16px; color: #e2e8f0; margin-top: 15px;");
    
    sfxSlider_->setRange(0, 100);
    sfxSlider_->setValue(sfxVolume_);
    sfxSlider_->setFixedWidth(300);
    sfxSlider_->setStyleSheet(musicSlider_->styleSheet());

    sfxValueLabel_->setStyleSheet("font-size: 14px; color: #94a3b8; min-width: 50px;");
    sfxValueLabel_->setAlignment(Qt::AlignCenter);

    auto* sfxRow = new QHBoxLayout();
    sfxRow->addWidget(sfxSlider_);
    sfxRow->addWidget(sfxValueLabel_);

    auto* diffLabel = new QLabel("Difficulty", this);
    diffLabel->setStyleSheet("font-size: 16px; color: #e2e8f0; margin-top: 15px;");

    difficultyCombo_->addItems({"Easy", "Normal", "Hard", "Nightmare"});
    difficultyCombo_->setCurrentIndex(difficulty_);
    difficultyCombo_->setFixedWidth(300);
    difficultyCombo_->setStyleSheet(
        "QComboBox { background: #1e293b; color: #e2e8f0; border: 1px solid #334155; "
        "border-radius: 8px; padding: 10px; font-size: 14px; }"
        "QComboBox:focus { border: 1px solid #ea580c; }");

    auto* backBtn = new QPushButton("Back", this);
    backBtn->setFixedWidth(200);
    backBtn->setStyleSheet("margin-top: 30px;");
    connect(backBtn, &QPushButton::clicked, this, &SettingsPage::onBackClicked);

    layout->addWidget(title);
    layout->addWidget(musicLabel);
    layout->addLayout(musicRow);
    layout->addWidget(sfxLabel);
    layout->addLayout(sfxRow);
    layout->addWidget(diffLabel);
    layout->addWidget(difficultyCombo_);
    layout->addWidget(backBtn);

    connect(musicSlider_, &QSlider::valueChanged, this, &SettingsPage::onMusicVolumeChanged);
    connect(sfxSlider_, &QSlider::valueChanged, this, &SettingsPage::onSfxVolumeChanged);
    connect(difficultyCombo_, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &SettingsPage::onDifficultyChanged);
}

void SettingsPage::onBackClicked() {
    saveSettings();
    emit backClicked();
}

void SettingsPage::onMusicVolumeChanged(int value) {
    musicVolume_ = value;
    musicValueLabel_->setText(QString::number(value) + "%");
    emit settingsChanged(musicVolume_, sfxVolume_, difficulty_);
}

void SettingsPage::onSfxVolumeChanged(int value) {
    sfxVolume_ = value;
    sfxValueLabel_->setText(QString::number(value) + "%");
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
