#include "AnimatedCharacter.h"
#include <QGraphicsScene>
#include <QTransform>

AnimatedCharacter::AnimatedCharacter(QGraphicsItem* parent)
    : QGraphicsPixmapItem(parent)
    , m_animManager(nullptr)
    , m_currentState(AnimationState::IDLE)
    , m_frameIndex(0)
    , m_facingRight(true)
    , m_isDead(false)
    , m_animationTimer(new QTimer(this))
{
    connect(m_animationTimer, &QTimer::timeout, this, &AnimatedCharacter::advanceFrame);
}

AnimatedCharacter::~AnimatedCharacter() {
}

void AnimatedCharacter::setAnimationManager(AnimationManager* manager) {
    m_animManager = manager;
    setAnimationState(AnimationState::IDLE);
    m_animationTimer->start(100);
}

void AnimatedCharacter::setAnimationState(AnimationState state) {
    if (m_isDead && state != AnimationState::DEATH) {
        return;
    }
    
    if (m_currentState != state) {
        m_currentState = state;
        m_frameIndex = 0;
        
        int frameSpeed = m_animManager ? m_animManager->getFrameSpeed(state) : 100;
        m_animationTimer->start(frameSpeed);
        
        updateAnimation();
    }
}

void AnimatedCharacter::setPosition(qreal x, qreal y) {
    setPos(x, y);
}

void AnimatedCharacter::updateAnimation() {
    if (!m_animManager) return;
    
    QPixmap frame = m_animManager->getFrame(m_currentState, m_frameIndex);
    if (!frame.isNull()) {
        setPixmap(frame);
    }
}

void AnimatedCharacter::advanceFrame() {
    if (!m_animManager) return;
    
    int frameCount = m_animManager->getFrameCount(m_currentState);
    if (frameCount == 0) return;
    
    m_frameIndex++;
    
    if (m_frameIndex >= frameCount) {
        if (m_animManager->isLooping(m_currentState)) {
            m_frameIndex = 0;
        } else {
            m_frameIndex = frameCount - 1;
            if (m_currentState == AnimationState::DEATH) {
                m_isDead = true;
            } else if (m_currentState != AnimationState::IDLE) {
                setAnimationState(AnimationState::IDLE);
            }
        }
    }
    
    updateAnimation();
}

void AnimatedCharacter::tryChangeState(AnimationState newState) {
    if (m_isDead && newState != AnimationState::DEATH) {
        return;
    }
    
    bool canInterrupt = true;
    
    if (m_currentState == AnimationState::DEATH) {
        canInterrupt = false;
    } else if (m_currentState == AnimationState::HURT || 
               m_currentState == AnimationState::ATTACK1 || 
               m_currentState == AnimationState::ATTACK2 || 
               m_currentState == AnimationState::ATTACK3 || 
               m_currentState == AnimationState::STRONG_ATTACK) {
        canInterrupt = false;
    }
    
    if (canInterrupt || newState == AnimationState::HURT || newState == AnimationState::DEATH) {
        setAnimationState(newState);
    }
}

void AnimatedCharacter::kill() {
    m_isDead = true;
    setAnimationState(AnimationState::DEATH);
}

void AnimatedCharacter::takeDamage() {
    if (!m_isDead) {
        setAnimationState(AnimationState::HURT);
    }
}
