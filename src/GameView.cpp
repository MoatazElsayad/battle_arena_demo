#include "GameView.h"
#include <QDebug>
#include <QCoreApplication>
#include <QTransform>

GameView::GameView(QWidget* parent)
    : QGraphicsView(parent)
    , m_scene(new QGraphicsScene(this))
    , m_character(nullptr)
    , m_animManager(new AnimationManager())
    , m_moveTimerId(0)
    , m_characterX(400.0)
    , m_characterY(300.0)
{
    setScene(m_scene);
    setFixedSize(800, 600);
    m_scene->setSceneRect(0, 0, 800, 600);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    loadAnimations();

    m_character = new AnimatedCharacter();
    m_character->setAnimationManager(m_animManager);
    m_character->setPosition(m_characterX, m_characterY);
    m_character->setTransform(QTransform().translate(m_characterX, m_characterY).scale(1, 1).translate(-m_characterX, -m_characterY));
    m_scene->addItem(m_character);

    m_moveTimerId = startTimer(16);
}

GameView::~GameView() {
    delete m_animManager;
}

void GameView::loadAnimations() {
    QString basePath = "assets/kobold/FREE_Kobold Warrior 2D Pixel Art/Sprites/with_outline/";
    
    m_animManager->loadAnimation(AnimationState::IDLE, 6, basePath + "IDLE.png", true, 150);
    m_animManager->loadAnimation(AnimationState::RUN, 8, basePath + "RUN.png", true, 100);
    m_animManager->loadAnimation(AnimationState::ATTACK1, 6, basePath + "ATTACK 1.png", false, 80);
    m_animManager->loadAnimation(AnimationState::DASH, 5, basePath + "DASH.png", false, 60);
    m_animManager->loadAnimation(AnimationState::JUMP, 3, basePath + "JUMP.png", false, 100);
    m_animManager->loadAnimation(AnimationState::HURT, 4, basePath + "HURT.png", false, 100);
    m_animManager->loadAnimation(AnimationState::DEATH, 10, basePath + "DEATH.png", false, 120);
}

void GameView::keyPressEvent(QKeyEvent* event) {
    m_pressedKeys.insert(event->key());

    AnimationState currentState = m_character->getCurrentState();

    if (event->key() == Qt::Key_Space) {
        if (currentState != AnimationState::ATTACK1 && 
            currentState != AnimationState::ATTACK2 && 
            currentState != AnimationState::ATTACK3 &&
            currentState != AnimationState::STRONG_ATTACK &&
            currentState != AnimationState::DEATH) {
            m_character->setAnimationState(AnimationState::ATTACK1);
        }
    } else if (event->key() == Qt::Key_Shift) {
        if (currentState != AnimationState::DEATH) {
            m_character->setAnimationState(AnimationState::DASH);
        }
    } else if (event->key() == Qt::Key_W) {
        if (currentState != AnimationState::JUMP && currentState != AnimationState::DEATH) {
            m_character->setAnimationState(AnimationState::JUMP);
        }
    }

    QGraphicsView::keyPressEvent(event);
}

void GameView::keyReleaseEvent(QKeyEvent* event) {
    m_pressedKeys.remove(event->key());
    QGraphicsView::keyReleaseEvent(event);
}

void GameView::timerEvent(QTimerEvent* event) {
    if (event->timerId() == m_moveTimerId) {
        updateMovement();
    }
    QGraphicsView::timerEvent(event);
}

void GameView::updateMovement() {
    if (!m_character || m_character->isDead()) return;

    AnimationState currentState = m_character->getCurrentState();

    bool isMoving = false;
    qreal moveSpeed = MOVE_SPEED;

    if (currentState != AnimationState::ATTACK1 && 
        currentState != AnimationState::ATTACK2 && 
        currentState != AnimationState::ATTACK3 &&
        currentState != AnimationState::STRONG_ATTACK &&
        currentState != AnimationState::DEATH &&
        currentState != AnimationState::HURT) {
        
        if (m_pressedKeys.contains(Qt::Key_D)) {
            m_characterX += moveSpeed;
            isMoving = true;
            if (currentState != AnimationState::RUN) {
                m_character->setAnimationState(AnimationState::RUN);
            }
        } else if (m_pressedKeys.contains(Qt::Key_A)) {
            m_characterX -= moveSpeed;
            isMoving = true;
            if (currentState != AnimationState::RUN) {
                m_character->setAnimationState(AnimationState::RUN);
            }
        }

        if (!isMoving && currentState == AnimationState::RUN) {
            m_character->setAnimationState(AnimationState::IDLE);
        }
    }

    m_characterX = qBound(24.0, m_characterX, 776.0);
    m_character->setPosition(m_characterX, m_characterY);
}
