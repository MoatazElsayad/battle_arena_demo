#ifndef BATTLEWIDGET_H
#define BATTLEWIDGET_H

#include <QElapsedTimer>
#include <QTimer>
#include <QWidget>
#include <QVector>
#include <QMap>
#include <QSet>
#include <QPixmap>
#include "ui_BattleWidget.h"
#include "Enums.h"

class Enemy;
class GameManager;
class Player;

// Floating damage number shown above a fighter when hit
struct DamageNumber {
    double x;
    double y;
    double vy;       // upward velocity
    double life;     // seconds remaining
    double maxLife;
    int    value;
    bool   isHeal;
};

// Dust particle emitted when a fighter moves
struct DustParticle {
    double x, y;
    double vx, vy;
    double life;
    double maxLife;
};

// Hit spark emitted on impact
struct HitSpark {
    double x, y;
    double vx, vy;
    double life;
    double maxLife;
};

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
    void pauseRequested();
    void battleFinished();

protected:
    void paintEvent(QPaintEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;

private slots:
    void advanceFrame();

private:
    // Core logic
    void resetArenaState();
    void updatePlayerMovement(double dt);
    void updateEnemyAI(double dt);
    void tryPlayerAttack();
    void tryEnemyAttack();
    void tryPlayerHeal();
    void syncBattleState(const QString& fallbackMessage = QString());

    // Particle helpers
    void spawnDamageNumber(double x, double y, int value, bool isHeal);
    void spawnHitSparks(double x, double y, bool isPlayerHit);
    void spawnDustParticles(double x, bool movingLeft);
    void updateParticles(double dt);

    // Drawing
    void drawArena(QPainter& painter);
    void drawHud(QPainter& painter);
    void drawFighter(QPainter& painter, const QRectF& bodyRect,
                     const QColor& primary, bool facingRight,
                     bool attacking, double bobbingOffset);
    void drawParticles(QPainter& painter);
    void drawHealthBar(QPainter& painter, const QRectF& rect,
                       const QString& label, int value, int maximum,
                       double displayRatio, const QColor& fill);
    void drawHealCooldownArc(QPainter& painter, double cx, double cy,
                              double radius, double cooldownFraction);
    void drawKeyHint(QPainter& painter, double cx, double cy,
                     const QString& key, bool dimmed);

    QRectF playerRect() const;
    QRectF enemyRect() const;

    // ── widgets / timers ──────────────────────────────────────────────
    Ui::BattleWidget* ui;
    GameManager *gameManager_;
    QTimer frameTimer_;
    QElapsedTimer elapsedTimer_;

    // ── input state ───────────────────────────────────────────────────
    bool movingLeft_;
    bool movingRight_;
    bool attackPressed_;
    bool healPressed_;
    bool battleFinishedEmitted_;

    // ── positions / physics ───────────────────────────────────────────
    double playerX_;
    double enemyX_;
    double playerVelocity_;
    double enemyVelocity_;

    // ── cooldowns ─────────────────────────────────────────────────────
    double playerAttackCooldown_;
    double enemyAttackCooldown_;
    double playerHealCooldown_;

    // ── flash timers ──────────────────────────────────────────────────
    double playerAttackFlash_;
    double enemyAttackFlash_;

    // ── smooth HP bars (lerp targets) ────────────────────────────────
    double playerHpDisplay_;   // 0.0 – 1.0 ratio currently rendered
    double enemyHpDisplay_;

    // ── idle bobbing ─────────────────────────────────────────────────
    double timeAccum_;         // total elapsed seconds (for sin)

    // ── particles ────────────────────────────────────────────────────
    QVector<DamageNumber> damageNumbers_;
    QVector<DustParticle> dustParticles_;
    QVector<HitSpark>     hitSparks_;

    // ── combo tracking ───────────────────────────────────────────────
    int    comboCount_;
    double comboDisplayTime_;  // seconds left to show combo text

    // ── status text ──────────────────────────────────────────────────
    QString statusMessage_;

    // ── Sprite Animation System ────────────────────────────────────
    QMap<AnimationState, QVector<QPixmap>> playerSpriteFrames;
    QMap<AnimationState, QVector<QPixmap>> enemySpriteFrames;
    QMap<AnimationState, int> animationSpeeds;
    QSet<AnimationState> loopingAnimations;
    AnimationState playerAnimState;
    AnimationState enemyAnimState;
    int playerFrameIndex;
    int enemyFrameIndex;
    QTimer animTimer;
    bool spriteLoaded;
    void loadSpriteAssets();
    void loadEnemySprites();
    void updateSpriteAnimation();
    void drawSpriteFighter(QPainter& painter, const QRectF& bodyRect,
                           AnimationState state, int frameIndex,
                           bool facingRight, bool isPlayer);
};

#endif // BATTLEWIDGET_H
