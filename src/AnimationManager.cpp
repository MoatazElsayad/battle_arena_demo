#include "AnimationManager.h"
#include <QDebug>

constexpr int SPRITE_WIDTH = 48;
constexpr int SPRITE_HEIGHT = 64;

AnimationManager::AnimationManager() {
    m_animationNames << "idle" << "run" << "attack1" << "attack2" << "attack3" 
                     << "strong_attack" << "dash" << "jump" << "hurt" << "death";
}

void AnimationManager::loadAnimation(AnimationState state, int frameCount, 
                                      const QString& spriteSheetPath, bool loops, int frameSpeed) {
    QPixmap spriteSheet(spriteSheetPath);
    if (spriteSheet.isNull()) {
        qWarning() << "Failed to load sprite sheet:" << spriteSheetPath;
        return;
    }

    AnimationData data;
    data.frameSpeed = frameSpeed;
    data.loops = loops;

    for (int i = 0; i < frameCount; ++i) {
        QPixmap frame = spriteSheet.copy(i * SPRITE_WIDTH, 0, SPRITE_WIDTH, SPRITE_HEIGHT);
        data.frames.append(frame);
    }

    m_animations[state] = data;
}

QPixmap AnimationManager::getFrame(AnimationState state, int index) const {
    auto it = m_animations.find(state);
    if (it == m_animations.end()) {
        return QPixmap();
    }
    const AnimationData& data = it.value();
    if (index >= 0 && index < data.frames.size()) {
        return data.frames[index];
    }
    return QPixmap();
}

int AnimationManager::getFrameCount(AnimationState state) const {
    auto it = m_animations.find(state);
    if (it == m_animations.end()) {
        return 0;
    }
    return it.value().frames.size();
}

bool AnimationManager::isLooping(AnimationState state) const {
    auto it = m_animations.find(state);
    if (it == m_animations.end()) {
        return false;
    }
    return it.value().loops;
}

int AnimationManager::getFrameSpeed(AnimationState state) const {
    auto it = m_animations.find(state);
    if (it == m_animations.end()) {
        return 100;
    }
    return it.value().frameSpeed;
}

QString AnimationManager::stateToString(AnimationState state) const {
    int index = static_cast<int>(state);
    if (index >= 0 && index < m_animationNames.size()) {
        return m_animationNames[index];
    }
    return QString();
}

AnimationState AnimationManager::stringToState(const QString& str) const {
    int index = m_animationNames.indexOf(str);
    if (index >= 0) {
        return static_cast<AnimationState>(index);
    }
    return AnimationState::IDLE;
}
