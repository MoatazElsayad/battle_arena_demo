#ifndef GAMEVIEW_H
#define GAMEVIEW_H

#include <QGraphicsView>
#include <QGraphicsScene>
#include <QKeyEvent>
#include <QTimerEvent>
#include <QSet>
#include <QWidget>
#include "AnimatedCharacter.h"
#include "AnimationManager.h"

class GameView : public QGraphicsView {
    Q_OBJECT

public:
    explicit GameView(QWidget* parent = nullptr);
    ~GameView();

protected:
    void keyPressEvent(QKeyEvent* event) override;
    void keyReleaseEvent(QKeyEvent* event) override;
    void timerEvent(QTimerEvent* event) override;

private:
    void loadAnimations();
    void updateMovement();

    QGraphicsScene* m_scene;
    AnimatedCharacter* m_character;
    AnimationManager* m_animManager;
    QSet<int> m_pressedKeys;
    int m_moveTimerId;
    qreal m_characterX;
    qreal m_characterY;
    static constexpr qreal MOVE_SPEED = 3.0;
    static constexpr qreal GROUND_Y = 300.0;
};

#endif // GAMEVIEW_H
