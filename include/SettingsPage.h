#ifndef SETTINGSPAGE_H
#define SETTINGSPAGE_H

#include <QWidget>
#include <QSlider>
#include <QPushButton>
#include <QLabel>
#include <QComboBox>

class SettingsPage : public QWidget {
    Q_OBJECT

public:
    explicit SettingsPage(QWidget* parent = nullptr);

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

    QSlider* musicSlider_;
    QSlider* sfxSlider_;
    QComboBox* difficultyCombo_;
    QLabel* musicValueLabel_;
    QLabel* sfxValueLabel_;
    int musicVolume_;
    int sfxVolume_;
    int difficulty_;
};

#endif // SETTINGSPAGE_H
