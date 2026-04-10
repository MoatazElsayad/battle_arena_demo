#ifndef BATTLEWIDGET_H
#define BATTLEWIDGET_H

#include <QElapsedTimer>
#include <QTimer>
#include <QWidget>

class Enemy;
class GameManager;
class Player;

class BattleWidget : public QWidget {
    Q_OBJECT

public:
    explicit BattleWidget(QWidget *parent = nullptr);
    ~BattleWidget();

    void setGameManager(GameManager* gameManager);
    void startBattle();
    void stopBattle();
    QString lastStatusMessage() const;

signals:
    void backToMenuClicked();
    void battleFinished();

protected:
    void paintEvent(QPaintEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;

private slots:
    void advanceFrame();

private:
    void resetArenaState();
    void updatePlayerMovement(double deltaSeconds);
    void updateEnemyAI(double deltaSeconds);
    void tryPlayerAttack();
    void tryEnemyAttack();
    void tryPlayerHeal();
    void syncBattleState(const QString& fallbackMessage = QString());
    void drawArena(QPainter& painter);
    void drawHud(QPainter& painter);
    void drawFighter(QPainter& painter, const QRectF& bodyRect, const QColor& primary, bool facingRight, bool attacking);
    QRectF playerRect() const;
    QRectF enemyRect() const;

    GameManager *gameManager_;
    QTimer frameTimer_;
    QElapsedTimer elapsedTimer_;

    bool movingLeft_;
    bool movingRight_;
    bool attackPressed_;
    bool healPressed_;
    bool battleFinishedEmitted_;

    double playerX_;
    double enemyX_;
    double playerVelocity_;
    double enemyVelocity_;
    double playerAttackCooldown_;
    double enemyAttackCooldown_;
    double playerHealCooldown_;
    double playerAttackFlash_;
    double enemyAttackFlash_;

    QString statusMessage_;
};

#endif // BATTLEWIDGET_H
