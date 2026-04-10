#ifndef SOUNDMANAGER_H
#define SOUNDMANAGER_H

#include <QObject>
#include <QSoundEffect>
#include <QString>

class SoundManager : public QObject {
    Q_OBJECT

public:
    static SoundManager& instance();

    void setMusicVolume(int volume);
    void setSfxVolume(int volume);
    int getMusicVolume() const { return musicVolume_; }
    int getSfxVolume() const { return sfxVolume_; }

    void playBackgroundMusic();
    void stopBackgroundMusic();
    void playAttackSound();
    void playDefendSound();
    void playVictorySound();
    void playDefeatSound();
    void playClickSound();
    void playCoinSound();

    void loadSettings();

signals:
    void musicVolumeChanged(int volume);
    void sfxVolumeChanged(int volume);

private:
    SoundManager(QObject* parent = nullptr);
    ~SoundManager();

    SoundManager(const SoundManager&) = delete;
    SoundManager& operator=(const SoundManager&) = delete;

    int musicVolume_;
    int sfxVolume_;

    QSoundEffect* bgMusic_;
    QSoundEffect* attackSound_;
    QSoundEffect* defendSound_;
    QSoundEffect* victorySound_;
    QSoundEffect* defeatSound_;
    QSoundEffect* clickSound_;
    QSoundEffect* coinSound_;
};

#endif // SOUNDMANAGER_H
