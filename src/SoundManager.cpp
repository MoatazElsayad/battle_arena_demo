#include "SoundManager.h"
#include <QSettings>
#include <QDebug>

SoundManager::SoundManager(QObject* parent)
    : QObject(parent),
      musicVolume_(50),
      sfxVolume_(50),
      bgMusic_(new QSoundEffect(this)),
      attackSound_(new QSoundEffect(this)),
      defendSound_(new QSoundEffect(this)),
      victorySound_(new QSoundEffect(this)),
      defeatSound_(new QSoundEffect(this)),
      clickSound_(new QSoundEffect(this)),
      coinSound_(new QSoundEffect(this)) {

    loadSettings();

    bgMusic_->setLoopCount(QSoundEffect::Infinite);
    bgMusic_->setVolume(musicVolume_ / 100.0);
    attackSound_->setVolume(sfxVolume_ / 100.0);
    defendSound_->setVolume(sfxVolume_ / 100.0);
    victorySound_->setVolume(sfxVolume_ / 100.0);
    defeatSound_->setVolume(sfxVolume_ / 100.0);
    clickSound_->setVolume(sfxVolume_ / 100.0);
    coinSound_->setVolume(sfxVolume_ / 100.0);
}

SoundManager::~SoundManager() {
}

SoundManager& SoundManager::instance() {
    static SoundManager instance;
    return instance;
}

void SoundManager::loadSettings() {
    QSettings settings("BattleArena", "Settings");
    musicVolume_ = settings.value("musicVolume", 50).toInt();
    sfxVolume_ = settings.value("sfxVolume", 50).toInt();
}

void SoundManager::setMusicVolume(int volume) {
    musicVolume_ = qBound(0, volume, 100);
    bgMusic_->setVolume(musicVolume_ / 100.0);
    emit musicVolumeChanged(musicVolume_);

    QSettings settings("BattleArena", "Settings");
    settings.setValue("musicVolume", musicVolume_);
}

void SoundManager::setSfxVolume(int volume) {
    sfxVolume_ = qBound(0, volume, 100);
    attackSound_->setVolume(sfxVolume_ / 100.0);
    defendSound_->setVolume(sfxVolume_ / 100.0);
    victorySound_->setVolume(sfxVolume_ / 100.0);
    defeatSound_->setVolume(sfxVolume_ / 100.0);
    clickSound_->setVolume(sfxVolume_ / 100.0);
    coinSound_->setVolume(sfxVolume_ / 100.0);
    emit sfxVolumeChanged(sfxVolume_);

    QSettings settings("BattleArena", "Settings");
    settings.setValue("sfxVolume", sfxVolume_);
}

void SoundManager::playBackgroundMusic() {
    if (musicVolume_ > 0) {
        bgMusic_->play();
    }
}

void SoundManager::stopBackgroundMusic() {
    bgMusic_->stop();
}

void SoundManager::playAttackSound() {
    if (sfxVolume_ > 0) {
        attackSound_->play();
    }
}

void SoundManager::playDefendSound() {
    if (sfxVolume_ > 0) {
        defendSound_->play();
    }
}

void SoundManager::playVictorySound() {
    if (sfxVolume_ > 0) {
        victorySound_->play();
    }
}

void SoundManager::playDefeatSound() {
    if (sfxVolume_ > 0) {
        defeatSound_->play();
    }
}

void SoundManager::playClickSound() {
    if (sfxVolume_ > 0) {
        clickSound_->play();
    }
}

void SoundManager::playCoinSound() {
    if (sfxVolume_ > 0) {
        coinSound_->play();
    }
}
