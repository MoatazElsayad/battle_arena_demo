#ifndef ANIMATEDCHARACTER_H
#define ANIMATEDCHARACTER_H

#include <QGraphicsPixmapItem>
#include <QObject>
#include <QTimer>
#include <QPointF>
#include "AnimationManager.h"
#include "Enums.h"

class AnimatedCharacter : public QGraphicsPixmapItem {
public:
    explicit AnimatedCharacter(QGraphicsItem* parent = nullptr);
    ~AnimatedCharacter();

    void setAnimationManager(AnimationManager* manager);
    void setAnimationState(AnimationState state);
    AnimationState getCurrentState() const { return m_currentState; }
    void setPosition(qreal x, qreal y);
    void updateAnimation();

    bool isDead() const { return m_isDead; }
    void kill();
    void takeDamage();

private:
    void advanceFrame();
    void tryChangeState(AnimationState newState);

    AnimationManager* m_animManager;
    AnimationState m_currentState;
    int m_frameIndex;
    bool m_facingRight;
    bool m_isDead;
    QTimer* m_animationTimer;
    QPointF m_velocity;
};

#endif // ANIMATEDCHARACTER_H
