#ifndef SETTINGSPAGE_H
#define SETTINGSPAGE_H

#include <QWidget>
#include "ui_SettingsPage.h"

class SettingsPage : public QWidget {
    Q_OBJECT

public:
    explicit SettingsPage(QWidget* parent = nullptr);
    ~SettingsPage();

signals:
    void backClicked();
    void settingsChanged(int musicVolume, int sfxVolume, int difficulty);

private slots:
    void onBackClicked();
    void onMusicVolumeChanged(int value);
    void onSfxVolumeChanged(int value);
    void onDifficultyChanged(int index);

private:
    void saveSettings();

    Ui::SettingsPage* ui;
    int musicVolume_;
    int sfxVolume_;
    int difficulty_;
};

#endif // SETTINGSPAGE_H
