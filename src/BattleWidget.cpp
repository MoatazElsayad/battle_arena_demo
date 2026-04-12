#include "BattleWidget.h"
#include "Enemy.h"
#include "GameManager.h"
#include "Player.h"
#include <QKeyEvent>
#include <QPainter>
#include <QPainterPath>
#include <QtMath>
#include <QDebug>
#include <QDir>
#include <QCoreApplication>
#include <cstdlib>

// ─────────────────────────────────────────────────────────────────────────────
//  Constants
// ─────────────────────────────────────────────────────────────────────────────
namespace {
constexpr double kArenaLeft          = 70.0;
constexpr double kArenaRight         = 930.0;
constexpr double kGroundY            = 360.0;
constexpr double kFighterWidth       = 82.0;
constexpr double kFighterHeight      = 118.0;
constexpr double kMoveSpeed          = 250.0;
constexpr double kEnemySpeed         = 190.0;
constexpr double kAttackRange        = 96.0;
constexpr double kPlayerAttackCooldown = 0.55;
constexpr double kEnemyAttackCooldown  = 0.85;
constexpr double kHealCooldown         = 3.0;
constexpr double kFlashDuration        = 0.18;
constexpr double kHpLerpSpeed          = 4.5;   // ratio/second
constexpr double kBobbingAmplitude     = 4.0;   // pixels
constexpr double kBobbingFrequency     = 2.2;   // Hz
constexpr double kDustInterval         = 0.08;  // seconds between dust spawns

constexpr int kSpriteWidth = 48;
constexpr int kSpriteHeight = 64;
}

// ─────────────────────────────────────────────────────────────────────────────
//  Constructor / Destructor
// ─────────────────────────────────────────────────────────────────────────────
BattleWidget::BattleWidget(QWidget *parent)
    : QWidget(parent),
      ui(new Ui::BattleWidget),
      gameManager_(nullptr),
      movingLeft_(false),
      movingRight_(false),
      attackPressed_(false),
      healPressed_(false),
      battleFinishedEmitted_(false),
      playerX_(230.0),
      enemyX_(760.0),
      playerVelocity_(0.0),
      enemyVelocity_(0.0),
      playerAttackCooldown_(0.0),
      enemyAttackCooldown_(0.0),
      playerHealCooldown_(0.0),
      playerAttackFlash_(0.0),
      enemyAttackFlash_(0.0),
      playerHpDisplay_(1.0),
      enemyHpDisplay_(1.0),
      timeAccum_(0.0),
      comboCount_(0),
      comboDisplayTime_(0.0),
      playerAnimState(AnimationState::IDLE),
      enemyAnimState(AnimationState::IDLE),
      playerFrameIndex(0),
      enemyFrameIndex(0),
      spriteLoaded(false) {
    ui->setupUi(this);
    setFocusPolicy(Qt::StrongFocus);

    frameTimer_.setInterval(16);
    connect(&frameTimer_, &QTimer::timeout, this, &BattleWidget::advanceFrame);

    animTimer.setInterval(100);
    connect(&animTimer, &QTimer::timeout, this, &BattleWidget::updateSpriteAnimation);

    loadSpriteAssets();
}

BattleWidget::~BattleWidget() {
    delete ui;
}

void BattleWidget::loadSpriteAssets() {
    // Get directories
    QString curDir = QDir::toNativeSeparators(QDir::currentPath());
    QString buildParent = curDir.left(curDir.lastIndexOf("/build"));
    if (buildParent.isEmpty()) buildParent = curDir;
    
    qDebug() << "=== PLAYER SPRITE LOADING ===";
    qDebug() << "Current dir:" << curDir;
    
    // Player sprites (Kobold)
    QStringList playerPaths = {
        curDir + "/assets/kobold/FREE_Kobold Warrior 2D Pixel Art/Sprites/with_outline",
        buildParent + "/assets/kobold/FREE_Kobold Warrior 2D Pixel Art/Sprites/with_outline"
    };
    
    QString playerBase;
    for (const QString& p : playerPaths) {
        QFileInfo check(p);
        if (check.exists() && check.isDir()) {
            playerBase = p + "/";
            qDebug() << "Player path:" << playerBase;
            break;
        }
    }
    
    // Load player animations
    auto loadPlayerAnim = [&](AnimationState state, const QString& filename, int frameCount, bool loops, int speed) {
        if (playerBase.isEmpty()) return;
        QPixmap sheet(playerBase + filename);
        if (sheet.isNull()) { qWarning() << "Player: failed " << filename; return; }
        
        int w = sheet.width() / frameCount;
        QVector<QPixmap> frames;
        for (int i = 0; i < frameCount; ++i) {
            frames.append(sheet.copy(i * w, 0, w, sheet.height()));
        }
        playerSpriteFrames[state] = frames;
        animationSpeeds[state] = speed;
        if (loops) loopingAnimations.insert(state);
        qDebug() << "Player loaded:" << filename << "frames:" << frameCount;
    };

    loadPlayerAnim(AnimationState::IDLE, "IDLE.png", 6, true, 150);
    loadPlayerAnim(AnimationState::RUN, "RUN.png", 8, true, 100);
    loadPlayerAnim(AnimationState::ATTACK1, "ATTACK 1.png", 6, false, 80);
    
    // Load enemy sprites (Flying Demon)
    loadEnemySprites();
    
    spriteLoaded = !playerSpriteFrames.isEmpty();
    if (spriteLoaded) {
        animTimer.start(100);
    }
}

void BattleWidget::loadEnemySprites() {
    QString curDir = QDir::toNativeSeparators(QDir::currentPath());
    QString buildParent = curDir.left(curDir.lastIndexOf("/build"));
    if (buildParent.isEmpty()) buildParent = curDir;
    
    qDebug() << "=== ENEMY SPRITE LOADING ===";
    
    // Enemy sprites (Flying Demon)
    QStringList enemyPaths = {
        curDir + "/assets/Flying Demon 2D Pixel Art/Sprites/with_outline",
        buildParent + "/assets/Flying Demon 2D Pixel Art/Sprites/with_outline"
    };
    
    QString enemyBase;
    for (const QString& p : enemyPaths) {
        QFileInfo check(p);
        if (check.exists() && check.isDir()) {
            enemyBase = p + "/";
            qDebug() << "Enemy path:" << enemyBase;
            break;
        }
    }
    
    // Load enemy animations (Flying Demon has: IDLE, FLYING, ATTACK, HURT, DEATH)
    auto loadEnemyAnim = [&](AnimationState state, const QString& filename, int frameCount, bool loops, int speed) {
        if (enemyBase.isEmpty()) return;
        QPixmap sheet(enemyBase + filename);
        if (sheet.isNull()) { qWarning() << "Enemy: failed " << filename; return; }
        
        int w = sheet.width() / frameCount;
        QVector<QPixmap> frames;
        for (int i = 0; i < frameCount; ++i) {
            frames.append(sheet.copy(i * w, 0, w, sheet.height()));
        }
        enemySpriteFrames[state] = frames;
        if (loops) loopingAnimations.insert(state);
        qDebug() << "Enemy loaded:" << filename << "frames:" << frameCount;
    };

    loadEnemyAnim(AnimationState::IDLE, "IDLE.png", 5, true, 150);
    loadEnemyAnim(AnimationState::RUN, "FLYING.png", 6, true, 100);  // FLYING for movement
    loadEnemyAnim(AnimationState::ATTACK1, "ATTACK.png", 6, false, 80);
    loadEnemyAnim(AnimationState::HURT, "HURT.png", 4, false, 100);
    loadEnemyAnim(AnimationState::DEATH, "DEATH.png", 6, false, 120);
}

void BattleWidget::updateSpriteAnimation() {
    auto advanceFrame = [&](AnimationState& state, int& frameIndex, const QMap<AnimationState, QVector<QPixmap>>& frames) {
        auto it = frames.find(state);
        if (it == frames.end()) return;
        int frameCount = it.value().size();
        if (frameCount == 0) return;
        
        frameIndex++;
        if (frameIndex >= frameCount) {
            if (loopingAnimations.contains(state)) {
                frameIndex = 0;
            } else {
                frameIndex = frameCount - 1;
                if (state != AnimationState::DEATH) {
                    state = AnimationState::IDLE;
                    frameIndex = 0;
                }
            }
        }
    };
    
    advanceFrame(playerAnimState, playerFrameIndex, playerSpriteFrames);
    advanceFrame(enemyAnimState, enemyFrameIndex, enemySpriteFrames);
}

void BattleWidget::drawSpriteFighter(QPainter& painter, const QRectF& bodyRect,
                                   AnimationState state, int frameIndex,
                                   bool facingRight, bool isPlayer) {
    // Choose sprite frames based on player vs enemy
    const QMap<AnimationState, QVector<QPixmap>>& frames = isPlayer ? playerSpriteFrames : enemySpriteFrames;
    
    auto it = frames.find(state);
    if (it == frames.end() || it.value().isEmpty()) {
        // Fallback to drawn box
        if (isPlayer) {
            drawFighter(painter, bodyRect, QColor("#2563eb"), facingRight, false, 0);
        } else {
            drawFighter(painter, bodyRect, QColor("#dc2626"), facingRight, false, 0);
        }
        return;
    }
    
    if (frameIndex >= it.value().size()) return;
    QPixmap frame = it.value()[frameIndex];
    
    painter.save();
    painter.translate(bodyRect.center().x(), bodyRect.center().y());
    if (!facingRight) {
        painter.scale(-1.0, 1.0);
    }
    painter.translate(-bodyRect.center().x(), -bodyRect.center().y());
    
    // Scale sprite if needed (Flying Demon may be different size)
    QSize frameSize = frame.size();
    QRectF drawRect(bodyRect.x(), bodyRect.y() + kSpriteHeight - kFighterHeight, kSpriteWidth, kSpriteHeight);
    painter.drawPixmap(static_cast<int>(drawRect.x()), static_cast<int>(drawRect.y()), frame);
    
    painter.restore();
}

// ─────────────────────────────────────────────────────────────────────────────
//  Public API
// ─────────────────────────────────────────────────────────────────────────────
void BattleWidget::setGameManager(GameManager* gm) {
    gameManager_ = gm;
}

void BattleWidget::startBattle() {
    resetArenaState();
    syncBattleState();
    setFocus(Qt::OtherFocusReason);
    elapsedTimer_.restart();
    frameTimer_.start();
}

void BattleWidget::stopBattle() {
    frameTimer_.stop();
}

QString BattleWidget::lastStatusMessage() const {
    return statusMessage_;
}

// ─────────────────────────────────────────────────────────────────────────────
//  Qt event overrides
// ─────────────────────────────────────────────────────────────────────────────
void BattleWidget::paintEvent(QPaintEvent *event) {
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.fillRect(rect(), QColor("#0f172a"));

    drawArena(painter);
    drawParticles(painter);
    drawHud(painter);
}

void BattleWidget::keyPressEvent(QKeyEvent *event) {
    if (event->isAutoRepeat()) { event->ignore(); return; }

    switch (event->key()) {
        case Qt::Key_A: case Qt::Key_Left:  
            movingLeft_   = true;  
            if (spriteLoaded && playerAnimState != AnimationState::ATTACK1) {
                playerAnimState = AnimationState::RUN;
                playerFrameIndex = 0;
            }
            break;
        case Qt::Key_D: case Qt::Key_Right: 
            movingRight_  = true;  
            if (spriteLoaded && playerAnimState != AnimationState::ATTACK1) {
                playerAnimState = AnimationState::RUN;
                playerFrameIndex = 0;
            }
            break;
        case Qt::Key_Space: case Qt::Key_J: 
            attackPressed_ = true; 
            if (spriteLoaded && playerAnimState != AnimationState::ATTACK1) {
                playerAnimState = AnimationState::ATTACK1;
                playerFrameIndex = 0;
            }
            break;
        case Qt::Key_H: case Qt::Key_K:     healPressed_   = true; break;
        case Qt::Key_Escape:
            emit pauseRequested();
            break;
        default: break;
    }
    QWidget::keyPressEvent(event);
}

void BattleWidget::keyReleaseEvent(QKeyEvent *event) {
    if (event->isAutoRepeat()) { event->ignore(); return; }

    switch (event->key()) {
        case Qt::Key_A: case Qt::Key_Left:  movingLeft_   = false; 
            if (spriteLoaded && !movingRight_ && playerAnimState == AnimationState::RUN) {
                playerAnimState = AnimationState::IDLE;
                playerFrameIndex = 0;
            }
            break;
        case Qt::Key_D: case Qt::Key_Right: movingRight_  = false; 
            if (spriteLoaded && !movingLeft_ && playerAnimState == AnimationState::RUN) {
                playerAnimState = AnimationState::IDLE;
                playerFrameIndex = 0;
            }
            break;
        case Qt::Key_Space: case Qt::Key_J: attackPressed_ = false; break;
        case Qt::Key_H: case Qt::Key_K:     healPressed_   = false; break;
        default: break;
    }
    QWidget::keyReleaseEvent(event);
}

// ─────────────────────────────────────────────────────────────────────────────
//  Frame update
// ─────────────────────────────────────────────────────────────────────────────
void BattleWidget::advanceFrame() {
    if (!gameManager_ || !gameManager_->isBattleActive()) {
        frameTimer_.stop();
        update();
        return;
    }

    const double dt = qMin(0.033, elapsedTimer_.restart() / 1000.0);
    timeAccum_ += dt;

    // Tick cooldowns
    playerAttackCooldown_ = qMax(0.0, playerAttackCooldown_ - dt);
    enemyAttackCooldown_  = qMax(0.0, enemyAttackCooldown_  - dt);
    playerHealCooldown_   = qMax(0.0, playerHealCooldown_   - dt);
    playerAttackFlash_    = qMax(0.0, playerAttackFlash_    - dt);
    enemyAttackFlash_     = qMax(0.0, enemyAttackFlash_     - dt);
    comboDisplayTime_     = qMax(0.0, comboDisplayTime_     - dt);

    updatePlayerMovement(dt);
    updateEnemyAI(dt);

    if (healPressed_)   tryPlayerHeal();
    if (attackPressed_) tryPlayerAttack();
    tryEnemyAttack();

    // Lerp HP display ratios
    const Player *player = gameManager_->getPlayer();
    const Enemy  *enemy  = gameManager_->getCurrentEnemy();
    if (player) {
        double target = player->getMaxHealth() > 0
            ? static_cast<double>(player->getHealth()) / player->getMaxHealth()
            : 0.0;
        playerHpDisplay_ += (target - playerHpDisplay_) * qMin(1.0, kHpLerpSpeed * dt);
    }
    if (enemy) {
        double target = enemy->getMaxHealth() > 0
            ? static_cast<double>(enemy->getHealth()) / enemy->getMaxHealth()
            : 0.0;
        enemyHpDisplay_ += (target - enemyHpDisplay_) * qMin(1.0, kHpLerpSpeed * dt);
    }

    updateParticles(dt);
    syncBattleState();

    if (!gameManager_->isBattleActive()) {
        frameTimer_.stop();
        if (!battleFinishedEmitted_) {
            battleFinishedEmitted_ = true;
            emit battleFinished();
        }
    }

    update();
}

// ─────────────────────────────────────────────────────────────────────────────
//  Reset
// ─────────────────────────────────────────────────────────────────────────────
void BattleWidget::resetArenaState() {
    movingLeft_ = movingRight_ = attackPressed_ = healPressed_ = false;
    battleFinishedEmitted_ = false;

    playerX_ = 240.0;
    enemyX_  = 760.0;
    playerVelocity_ = enemyVelocity_ = 0.0;
    playerAttackCooldown_ = 0.0;
    enemyAttackCooldown_  = 0.7;
    playerHealCooldown_   = 0.0;
    playerAttackFlash_    = 0.0;
    enemyAttackFlash_     = 0.0;
    playerHpDisplay_      = 1.0;
    enemyHpDisplay_       = 1.0;
    timeAccum_            = 0.0;
    comboCount_           = 0;
    comboDisplayTime_     = 0.0;

    if (spriteLoaded) {
        playerAnimState = AnimationState::IDLE;
        enemyAnimState = AnimationState::IDLE;
        playerFrameIndex = 0;
        enemyFrameIndex = 0;
    }

    damageNumbers_.clear();
    dustParticles_.clear();
    hitSparks_.clear();

    statusMessage_ = "Move: A / D   Attack: Space   Heal: H   Pause: Esc";
}

// ─────────────────────────────────────────────────────────────────────────────
//  Movement & AI
// ─────────────────────────────────────────────────────────────────────────────
void BattleWidget::updatePlayerMovement(double dt) {
    playerVelocity_ = 0.0;
    if (movingLeft_  && !movingRight_) playerVelocity_ = -kMoveSpeed;
    if (movingRight_ && !movingLeft_)  playerVelocity_ =  kMoveSpeed;

    playerX_ += playerVelocity_ * dt;
    playerX_  = qBound(kArenaLeft, playerX_, kArenaRight - 240.0);

    // Dust when moving
    static double dustTimer = 0.0;
    dustTimer += dt;
    if (playerVelocity_ != 0.0 && dustTimer >= kDustInterval) {
        dustTimer = 0.0;
        spawnDustParticles(playerX_ + kFighterWidth * 0.5, playerVelocity_ < 0);
    }
}

void BattleWidget::updateEnemyAI(double dt) {
    if (!gameManager_ || !gameManager_->getCurrentEnemy()
        || !gameManager_->getCurrentEnemy()->isAlive()) return;

    const double dist = enemyX_ - playerX_;
    if      (dist > 130.0) { enemyVelocity_ = -kEnemySpeed; enemyX_ += enemyVelocity_ * dt; }
    else if (dist <  80.0) { enemyVelocity_ =  kEnemySpeed * 0.65; enemyX_ += enemyVelocity_ * dt; }
    else                   { enemyVelocity_ = 0.0; }

    // Enemy animation state
    if (spriteLoaded && enemyAnimState != AnimationState::ATTACK1 && enemyAnimState != AnimationState::HURT && enemyAnimState != AnimationState::DEATH) {
        if (enemyVelocity_ != 0.0) {
            enemyAnimState = AnimationState::RUN;  // FLYING animation for enemy
            enemyFrameIndex = 0;
        } else if (enemyAnimState == AnimationState::RUN) {
            enemyAnimState = AnimationState::IDLE;
            enemyFrameIndex = 0;
        }
    }

    enemyX_ = qBound(playerX_ + 90.0, enemyX_, kArenaRight);
}

// ─────────────────────────────────────────────────────────────────────────────
//  Combat
// ─────────────────────────────────────────────────────────────────────────────
void BattleWidget::tryPlayerAttack() {
    if (!gameManager_ || playerAttackCooldown_ > 0.0) return;

    Player *player = gameManager_->getPlayerMutable();
    Enemy  *enemy  = gameManager_->getCurrentEnemyMutable();
    if (!player || !enemy || !enemy->isAlive()) return;

    if (enemyX_ - playerX_ <= kAttackRange) {
        int hpBefore = enemy->getHealth();
        player->attack(*enemy);
        int dmg = hpBefore - enemy->getHealth();

        playerAttackCooldown_ = kPlayerAttackCooldown;
        playerAttackFlash_    = kFlashDuration;

        // Trigger enemy hurt animation if hit and alive
        if (dmg > 0 && spriteLoaded && enemy->isAlive()) {
            enemyAnimState = AnimationState::HURT;
            enemyFrameIndex = 0;
        }
        
        // Trigger enemy death animation
        if (!enemy->isAlive() && spriteLoaded) {
            enemyAnimState = AnimationState::DEATH;
            enemyFrameIndex = 0;
        }

        // Combo
        ++comboCount_;
        comboDisplayTime_ = 1.8;

        // Particles
        spawnDamageNumber(enemyX_ - kFighterWidth * 0.5, kGroundY - kFighterHeight * 0.7, dmg, false);
        spawnHitSparks(enemyX_ - kFighterWidth * 0.5, kGroundY - kFighterHeight * 0.5, false);

        syncBattleState(QString("%1 lands a sword strike on %2.")
            .arg(QString::fromStdString(player->getName()))
            .arg(QString::fromStdString(enemy->getName())));
    }
}

void BattleWidget::tryEnemyAttack() {
    if (!gameManager_ || enemyAttackCooldown_ > 0.0) return;

    Enemy  *enemy  = gameManager_->getCurrentEnemyMutable();
    Player *player = gameManager_->getPlayerMutable();
    if (!enemy || !player || !enemy->isAlive()) return;

    if (enemyX_ - playerX_ <= kAttackRange + 10.0) {
        // Trigger enemy attack animation
        if (spriteLoaded && enemyAnimState != AnimationState::ATTACK1 && 
            enemyAnimState != AnimationState::HURT && enemyAnimState != AnimationState::DEATH) {
            enemyAnimState = AnimationState::ATTACK1;
            enemyFrameIndex = 0;
        }
        
        int hpBefore = player->getHealth();
        enemy->attack(*player);
        int dmg = hpBefore - player->getHealth();

        enemyAttackCooldown_ = kEnemyAttackCooldown;
        enemyAttackFlash_    = kFlashDuration;
        comboCount_          = 0;   // reset combo on taking damage

        spawnDamageNumber(playerX_ + kFighterWidth * 0.5, kGroundY - kFighterHeight * 0.7, dmg, false);
        spawnHitSparks(playerX_ + kFighterWidth * 0.5, kGroundY - kFighterHeight * 0.5, true);

        syncBattleState(QString("%1 slashes back at %2.")
            .arg(QString::fromStdString(enemy->getName()))
            .arg(QString::fromStdString(player->getName())));
    }
}

void BattleWidget::tryPlayerHeal() {
    if (!gameManager_ || playerHealCooldown_ > 0.0) return;

    Player *player = gameManager_->getPlayerMutable();
    if (!player) return;

    player->heal(10);
    playerHealCooldown_ = kHealCooldown;

    spawnDamageNumber(playerX_ + kFighterWidth * 0.5, kGroundY - kFighterHeight * 0.8, 10, true);
    syncBattleState(QString("%1 uses a recovery skill.").arg(QString::fromStdString(player->getName())));
}

void BattleWidget::syncBattleState(const QString& fallback) {
    if (!gameManager_) return;

    const Enemy  *enemyBefore = gameManager_->getCurrentEnemy();
    const QString nameBefore  = enemyBefore
        ? QString::fromStdString(enemyBefore->getName()) : QString();

    const std::string msg = gameManager_->processBattleState();
    if (!msg.empty())          statusMessage_ = QString::fromStdString(msg);
    else if (!fallback.isEmpty()) statusMessage_ = fallback;

    const Enemy *enemyAfter = gameManager_->getCurrentEnemy();
    if (enemyAfter && !nameBefore.isEmpty()
        && QString::fromStdString(enemyAfter->getName()) != nameBefore) {
        enemyX_              = 780.0;
        enemyAttackCooldown_ = 1.0;
        enemyAttackFlash_    = 0.0;
        enemyHpDisplay_      = 1.0;
    }
}

// ─────────────────────────────────────────────────────────────────────────────
//  Particle helpers
// ─────────────────────────────────────────────────────────────────────────────
void BattleWidget::spawnDamageNumber(double x, double y, int value, bool isHeal) {
    DamageNumber dn;
    dn.x       = x + (std::rand() % 20 - 10);
    dn.y       = y;
    dn.vy      = -55.0;
    dn.life    = 0.9;
    dn.maxLife = 0.9;
    dn.value   = value;
    dn.isHeal  = isHeal;
    damageNumbers_.append(dn);
}

void BattleWidget::spawnHitSparks(double x, double y, bool /*isPlayerHit*/) {
    for (int i = 0; i < 8; ++i) {
        HitSpark s;
        s.x       = x;
        s.y       = y;
        double angle = (std::rand() % 360) * M_PI / 180.0;
        double speed = 60.0 + std::rand() % 80;
        s.vx      = qCos(angle) * speed;
        s.vy      = qSin(angle) * speed;
        s.life    = 0.25 + (std::rand() % 15) / 100.0;
        s.maxLife = s.life;
        hitSparks_.append(s);
    }
}

void BattleWidget::spawnDustParticles(double x, bool movingLeft) {
    for (int i = 0; i < 3; ++i) {
        DustParticle p;
        p.x    = x + (std::rand() % 16 - 8);
        p.y    = kGroundY + 4.0;
        p.vx   = (movingLeft ? 1.0 : -1.0) * (20.0 + std::rand() % 30);
        p.vy   = -(5.0 + std::rand() % 10);
        p.life    = 0.35;
        p.maxLife = 0.35;
        dustParticles_.append(p);
    }
}

void BattleWidget::updateParticles(double dt) {
    for (auto& dn : damageNumbers_) {
        dn.y    += dn.vy * dt;
        dn.vy   *= 0.92;
        dn.life -= dt;
    }
    damageNumbers_.erase(
        std::remove_if(damageNumbers_.begin(), damageNumbers_.end(),
                       [](const DamageNumber& d){ return d.life <= 0.0; }),
        damageNumbers_.end());

    for (auto& p : dustParticles_) {
        p.x    += p.vx * dt;
        p.y    += p.vy * dt;
        p.vy   += 40.0 * dt;
        p.life -= dt;
    }
    dustParticles_.erase(
        std::remove_if(dustParticles_.begin(), dustParticles_.end(),
                       [](const DustParticle& p){ return p.life <= 0.0; }),
        dustParticles_.end());

    for (auto& s : hitSparks_) {
        s.x    += s.vx * dt;
        s.y    += s.vy * dt;
        s.vy   += 120.0 * dt;
        s.life -= dt;
    }
    hitSparks_.erase(
        std::remove_if(hitSparks_.begin(), hitSparks_.end(),
                       [](const HitSpark& s){ return s.life <= 0.0; }),
        hitSparks_.end());
}

// ─────────────────────────────────────────────────────────────────────────────
//  Drawing – Arena
// ─────────────────────────────────────────────────────────────────────────────
void BattleWidget::drawArena(QPainter& painter) {
    const QRectF arenaRect(28.0, 110.0, width() - 56.0, height() - 220.0);

    // Background gradient
    QLinearGradient bg(arenaRect.topLeft(), arenaRect.bottomLeft());
    bg.setColorAt(0.0,  QColor("#4a1d1f"));
    bg.setColorAt(0.35, QColor("#7c3a2d"));
    bg.setColorAt(0.7,  QColor("#8b6b59"));
    bg.setColorAt(1.0,  QColor("#c8beb2"));
    painter.setPen(Qt::NoPen);
    painter.setBrush(bg);
    painter.drawRoundedRect(arenaRect, 26.0, 26.0);

    // Crowd silhouettes along the top
    painter.setBrush(QColor(30, 10, 10, 120));
    for (int i = 0; i < 14; ++i) {
        double cx = arenaRect.left() + 40.0 + i * 65.0;
        double cy = arenaRect.top() + 18.0;
        // Head
        painter.drawEllipse(QPointF(cx, cy), 10.0, 12.0);
        // Shoulders
        painter.drawEllipse(QPointF(cx - 8.0, cy + 18.0), 8.0, 6.0);
        painter.drawEllipse(QPointF(cx + 8.0, cy + 18.0), 8.0, 6.0);
    }

    // Arch windows (decorative)
    painter.setBrush(QColor(255, 255, 255, 18));
    for (int i = 0; i < 5; ++i) {
        double ax = arenaRect.left() + 60.0 + i * 170.0;
        double ay = arenaRect.top() + 50.0;
        QPainterPath arch;
        arch.moveTo(ax, ay + 60.0);
        arch.lineTo(ax, ay + 20.0);
        arch.arcTo(QRectF(ax, ay, 60.0, 40.0), 180.0, -180.0);
        arch.lineTo(ax + 60.0, ay + 60.0);
        arch.closeSubpath();
        painter.drawPath(arch);
    }

    // Animated torches
    for (int i = 0; i < 2; ++i) {
        double tx = (i == 0) ? arenaRect.left() + 55.0 : arenaRect.right() - 55.0;
        double ty = arenaRect.top() + 75.0;
        double flicker = qSin(timeAccum_ * 8.0 + i * 2.5) * 4.0;

        // Torch pole
        painter.setPen(QPen(QColor("#8b6b59"), 4.0));
        painter.drawLine(QPointF(tx, ty + 20.0), QPointF(tx, ty + 40.0));

        // Flame (outer)
        QRadialGradient flame(tx, ty + flicker, 14.0);
        flame.setColorAt(0.0, QColor(255, 220, 80, 220));
        flame.setColorAt(0.5, QColor(255, 100, 20, 160));
        flame.setColorAt(1.0, QColor(200, 40,  0,   0));
        painter.setPen(Qt::NoPen);
        painter.setBrush(flame);
        painter.drawEllipse(QPointF(tx, ty + flicker), 12.0, 16.0 + flicker * 0.5);
    }

    // Ground platform
    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor("#d4c7bb"));
    painter.drawRect(QRectF(arenaRect.left(), kGroundY + 80.0, arenaRect.width(), 70.0));
    painter.setBrush(QColor("#b4a599"));
    for (int i = 0; i < 8; ++i) {
        painter.drawEllipse(QPointF(90.0 + i * 120.0, kGroundY + 110.0),
                            16.0 + (i % 3) * 5.0, 8.0 + (i % 2) * 3.0);
    }

    // Fighter shadows
    painter.setBrush(QColor(0, 0, 0, 55));
    painter.drawEllipse(QPointF(playerX_ + kFighterWidth * 0.5, kGroundY + 90.0), 38.0, 10.0);
    painter.drawEllipse(QPointF(enemyX_  - kFighterWidth * 0.5, kGroundY + 90.0), 38.0, 10.0);

    // Fighters with idle bobbing
    const double playerBob = qSin(timeAccum_ * kBobbingFrequency * 2.0 * M_PI) * kBobbingAmplitude;
    const double enemyBob  = qSin(timeAccum_ * kBobbingFrequency * 2.0 * M_PI + M_PI) * kBobbingAmplitude;

    QRectF pRect = playerRect();
    pRect.translate(0.0, playerBob);
    QRectF eRect = enemyRect();
    eRect.translate(0.0, enemyBob);

    // Use sprite animations if loaded, otherwise fallback to drawn fighter
    if (spriteLoaded) {
        qDebug() << "Using sprite render - player state:" << static_cast<int>(playerAnimState) << "frame:" << playerFrameIndex;
        drawSpriteFighter(painter, pRect, playerAnimState, playerFrameIndex, true, true);
        drawSpriteFighter(painter, eRect, enemyAnimState, enemyFrameIndex, false, false);
    } else {
        qDebug() << "Using fallback box render";
        drawFighter(painter, pRect, QColor("#2563eb"), true,  playerAttackFlash_ > 0.0, playerBob);
        drawFighter(painter, eRect, QColor("#dc2626"), false, enemyAttackFlash_  > 0.0, enemyBob);
    }

    // Attack slash lines
    if (playerAttackFlash_ > 0.0) {
        painter.setPen(QPen(QColor(255, 255, 255, 200), 8.0, Qt::SolidLine, Qt::RoundCap));
        painter.drawLine(QPointF(playerX_ + 64.0, kGroundY + 22.0 + playerBob),
                         QPointF(playerX_ + 120.0, kGroundY + 5.0  + playerBob));
        painter.setPen(QPen(QColor(255, 255, 100, 160), 4.0, Qt::SolidLine, Qt::RoundCap));
        painter.drawLine(QPointF(playerX_ + 60.0, kGroundY + 30.0 + playerBob),
                         QPointF(playerX_ + 115.0, kGroundY + 15.0 + playerBob));
    }
    if (enemyAttackFlash_ > 0.0) {
        painter.setPen(QPen(QColor(255, 190, 190, 210), 8.0, Qt::SolidLine, Qt::RoundCap));
        painter.drawLine(QPointF(enemyX_ - 20.0, kGroundY + 16.0 + enemyBob),
                         QPointF(enemyX_ - 90.0, kGroundY + 6.0  + enemyBob));
        painter.setPen(QPen(QColor(255, 100, 100, 140), 4.0, Qt::SolidLine, Qt::RoundCap));
        painter.drawLine(QPointF(enemyX_ - 25.0, kGroundY + 26.0 + enemyBob),
                         QPointF(enemyX_ - 85.0, kGroundY + 18.0 + enemyBob));
    }

    // Vignette overlay (darken edges)
    QRadialGradient vignette(arenaRect.center(), arenaRect.width() * 0.65);
    vignette.setColorAt(0.0, QColor(0, 0, 0, 0));
    vignette.setColorAt(1.0, QColor(0, 0, 0, 90));
    painter.setBrush(vignette);
    painter.setPen(Qt::NoPen);
    painter.drawRoundedRect(arenaRect, 26.0, 26.0);
}

// ─────────────────────────────────────────────────────────────────────────────
//  Drawing – Particles
// ─────────────────────────────────────────────────────────────────────────────
void BattleWidget::drawParticles(QPainter& painter) {
    painter.setRenderHint(QPainter::Antialiasing, true);

    // Dust
    for (const auto& p : dustParticles_) {
        double alpha = (p.life / p.maxLife) * 120.0;
        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor(200, 180, 160, static_cast<int>(alpha)));
        double r = 4.0 * (p.life / p.maxLife);
        painter.drawEllipse(QPointF(p.x, p.y), r, r * 0.5);
    }

    // Hit sparks
    for (const auto& s : hitSparks_) {
        double frac  = s.life / s.maxLife;
        double alpha = frac * 255.0;
        painter.setPen(QPen(QColor(255, static_cast<int>(200 * frac), 50,
                                   static_cast<int>(alpha)), 2.5,
                            Qt::SolidLine, Qt::RoundCap));
        double len = 8.0 * frac;
        painter.drawLine(QPointF(s.x, s.y),
                         QPointF(s.x - s.vx * 0.04 * len,
                                 s.y - s.vy * 0.04 * len));
    }

    // Damage numbers
    painter.setFont(QFont("Segoe UI", 14, QFont::Black));
    for (const auto& dn : damageNumbers_) {
        double frac  = dn.life / dn.maxLife;
        double alpha = frac * 255.0;
        double scale = 1.0 + (1.0 - frac) * 0.4;

        painter.save();
        painter.translate(dn.x, dn.y);
        painter.scale(scale, scale);

        QColor col = dn.isHeal ? QColor(34, 197, 94, static_cast<int>(alpha))
                               : QColor(239, 68, 68, static_cast<int>(alpha));
        // Shadow
        painter.setPen(QColor(0, 0, 0, static_cast<int>(alpha * 0.6)));
        painter.drawText(QRectF(-25.0 + 1, -12.0 + 1, 50.0, 24.0),
                         Qt::AlignCenter,
                         (dn.isHeal ? "+" : "-") + QString::number(dn.value));
        // Main text
        painter.setPen(col);
        painter.drawText(QRectF(-25.0, -12.0, 50.0, 24.0),
                         Qt::AlignCenter,
                         (dn.isHeal ? "+" : "-") + QString::number(dn.value));
        painter.restore();
    }
}

// ─────────────────────────────────────────────────────────────────────────────
//  Drawing – HUD
// ─────────────────────────────────────────────────────────────────────────────
void BattleWidget::drawHealthBar(QPainter& painter, const QRectF& rect,
                                  const QString& label, int value, int maximum,
                                  double displayRatio, const QColor& fill) {
    // Label
    painter.setPen(QColor("#f8fafc"));
    painter.setFont(QFont("Segoe UI", 11, QFont::Bold));
    painter.drawText(QRectF(rect.left(), rect.top() - 18.0, rect.width(), 18.0), label);

    // Background track
    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor("#374151"));
    painter.drawRoundedRect(rect, 10.0, 10.0);

    // Filled portion (lerped)
    if (displayRatio > 0.0) {
        // Color transitions: green → yellow → red
        QColor barColor = fill;
        if (fill == QColor("#22c55e")) {  // player bar
            if      (displayRatio < 0.25) barColor = QColor("#ef4444");
            else if (displayRatio < 0.50) barColor = QColor("#eab308");
            else                          barColor = QColor("#22c55e");
        }
        painter.setBrush(barColor);
        painter.drawRoundedRect(
            QRectF(rect.left(), rect.top(), rect.width() * displayRatio, rect.height()),
            10.0, 10.0);

        // Shine highlight
        painter.setBrush(QColor(255, 255, 255, 30));
        painter.drawRoundedRect(
            QRectF(rect.left(), rect.top(), rect.width() * displayRatio, rect.height() * 0.45),
            10.0, 10.0);
    }

    // Value text
    painter.setPen(QColor("#f8fafc"));
    painter.setFont(QFont("Segoe UI", 10, QFont::Bold));
    painter.drawText(rect, Qt::AlignCenter, QString("%1 / %2").arg(value).arg(maximum));
}

void BattleWidget::drawHealCooldownArc(QPainter& painter, double cx, double cy,
                                        double radius, double cooldownFraction) {
    // Background circle
    painter.setPen(QPen(QColor("#374151"), 3.0));
    painter.setBrush(Qt::NoBrush);
    painter.drawEllipse(QPointF(cx, cy), radius, radius);

    if (cooldownFraction < 1.0) {
        // Filled arc (ready portion)
        QPen arcPen(QColor("#22c55e"), 3.0);
        arcPen.setCapStyle(Qt::RoundCap);
        painter.setPen(arcPen);
        int spanAngle = static_cast<int>((1.0 - cooldownFraction) * 360.0 * 16);
        painter.drawArc(QRectF(cx - radius, cy - radius, radius * 2, radius * 2),
                        90 * 16, spanAngle);
    }

    // "H" label inside
    painter.setPen(cooldownFraction < 1.0 ? QColor("#22c55e") : QColor("#64748b"));
    painter.setFont(QFont("Segoe UI", 7, QFont::Bold));
    painter.drawText(QRectF(cx - radius, cy - radius, radius * 2, radius * 2),
                     Qt::AlignCenter, "H");
}

void BattleWidget::drawKeyHint(QPainter& painter, double cx, double cy,
                                const QString& key, bool dimmed) {
    QColor bg  = dimmed ? QColor("#1e293b") : QColor("#334155");
    QColor txt = dimmed ? QColor("#475569") : QColor("#e2e8f0");

    painter.setPen(Qt::NoPen);
    painter.setBrush(bg);
    painter.drawRoundedRect(QRectF(cx - 14.0, cy - 10.0, 28.0, 20.0), 4.0, 4.0);

    painter.setPen(txt);
    painter.setFont(QFont("Segoe UI", 8, QFont::Bold));
    painter.drawText(QRectF(cx - 14.0, cy - 10.0, 28.0, 20.0), Qt::AlignCenter, key);
}

void BattleWidget::drawHud(QPainter& painter) {
    const Player *player = gameManager_ ? gameManager_->getPlayer() : nullptr;
    const Enemy  *enemy  = gameManager_ ? gameManager_->getCurrentEnemy() : nullptr;

    painter.setRenderHint(QPainter::TextAntialiasing, true);

    // ── HUD background panel ──────────────────────────────────────────
    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor("#111827"));
    painter.drawRoundedRect(QRectF(28.0, 14.0, width() - 56.0, 88.0), 20.0, 20.0);

    // ── Player HP bar ─────────────────────────────────────────────────
    if (player) {
        drawHealthBar(painter,
                      QRectF(46.0, 52.0, 280.0, 18.0),
                      QString::fromStdString(player->getName()),
                      player->getHealth(), player->getMaxHealth(),
                      playerHpDisplay_, QColor("#22c55e"));

        // Level badge
        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor("#ea580c"));
        painter.drawRoundedRect(QRectF(46.0, 74.0, 52.0, 16.0), 8.0, 8.0);
        painter.setPen(QColor("#ffffff"));
        painter.setFont(QFont("Segoe UI", 8, QFont::Bold));
        painter.drawText(QRectF(46.0, 74.0, 52.0, 16.0), Qt::AlignCenter,
                         QString("Lv.%1").arg(player->getLevel()));

        // XP bar (thin, below HP)
        int xpCurrent = player->getExperience();
        int xpNeeded  = player->getLevel() * 100;
        double xpRatio = xpNeeded > 0 ? qMin(1.0, static_cast<double>(xpCurrent) / xpNeeded) : 0.0;
        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor("#1e293b"));
        painter.drawRoundedRect(QRectF(104.0, 76.0, 222.0, 8.0), 4.0, 4.0);
        if (xpRatio > 0.0) {
            painter.setBrush(QColor("#a855f7"));
            painter.drawRoundedRect(QRectF(104.0, 76.0, 222.0 * xpRatio, 8.0), 4.0, 4.0);
        }
        painter.setPen(QColor("#94a3b8"));
        painter.setFont(QFont("Segoe UI", 7));
        painter.drawText(QRectF(104.0, 74.0, 222.0, 12.0), Qt::AlignCenter,
                         QString("XP %1/%2").arg(xpCurrent).arg(xpNeeded));
    }

    // ── Enemy HP bar ──────────────────────────────────────────────────
    if (enemy) {
        drawHealthBar(painter,
                      QRectF(width() - 326.0, 52.0, 280.0, 18.0),
                      QString::fromStdString(enemy->getName()),
                      enemy->getHealth(), enemy->getMaxHealth(),
                      enemyHpDisplay_, QColor("#ef4444"));
    }

    // ── Heal cooldown arc (top-center) ────────────────────────────────
    double healFrac = kHealCooldown > 0.0 ? playerHealCooldown_ / kHealCooldown : 0.0;
    drawHealCooldownArc(painter, width() * 0.5, 50.0, 18.0, healFrac);

    // ── Wave / round indicator ────────────────────────────────────────
    if (gameManager_) {
        const Enemy *e = gameManager_->getCurrentEnemy();
        if (e) {
            painter.setPen(QColor("#94a3b8"));
            painter.setFont(QFont("Segoe UI", 9, QFont::Bold));
            painter.drawText(QRectF(width() * 0.5 - 60.0, 26.0, 120.0, 16.0),
                             Qt::AlignCenter,
                             QString("Wave %1").arg(gameManager_->getRoundCount() + 1));
        }
    }

    // ── Combo counter ─────────────────────────────────────────────────
    if (comboCount_ >= 2 && comboDisplayTime_ > 0.0) {
        double alpha = qMin(1.0, comboDisplayTime_ * 2.0);
        double scale = 1.0 + qSin(timeAccum_ * 8.0) * 0.04;

        painter.save();
        painter.translate(width() * 0.5, 115.0);
        painter.scale(scale, scale);

        painter.setFont(QFont("Segoe UI", 18, QFont::Black));
        painter.setPen(QColor(0, 0, 0, static_cast<int>(alpha * 180)));
        painter.drawText(QRectF(-80.0 + 2, -16.0 + 2, 160.0, 32.0),
                         Qt::AlignCenter, QString("x%1 COMBO!").arg(comboCount_));
        painter.setPen(QColor(251, 191, 36, static_cast<int>(alpha * 255)));
        painter.drawText(QRectF(-80.0, -16.0, 160.0, 32.0),
                         Qt::AlignCenter, QString("x%1 COMBO!").arg(comboCount_));
        painter.restore();
    }

    // ── Status message ────────────────────────────────────────────────
    painter.setPen(QColor("#e2e8f0"));
    painter.setFont(QFont("Segoe UI", 11, QFont::Medium));
    painter.drawText(QRectF(40.0, height() - 86.0, width() - 80.0, 28.0), statusMessage_);

    // ── Key hints bar ─────────────────────────────────────────────────
    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor("#0f172a"));
    painter.drawRoundedRect(QRectF(28.0, height() - 52.0, width() - 56.0, 38.0), 10.0, 10.0);

    struct KeyHint { QString key; QString label; bool dimmed; };
    QVector<KeyHint> hints = {
        { "A",     "Left",   false },
        { "D",     "Right",  false },
        { "Space", "Attack", playerAttackCooldown_ > 0.0 },
        { "H",     "Heal",   playerHealCooldown_   > 0.0 },
        { "Esc",   "Pause",  false }
    };

    double hx = 60.0;
    for (const auto& h : hints) {
        drawKeyHint(painter, hx, height() - 33.0, h.key, h.dimmed);
        painter.setPen(h.dimmed ? QColor("#475569") : QColor("#94a3b8"));
        painter.setFont(QFont("Segoe UI", 8));
        painter.drawText(QRectF(hx + 16.0, height() - 42.0, 50.0, 18.0), h.label);
        hx += 90.0;
    }
}

// ─────────────────────────────────────────────────────────────────────────────
//  Drawing – Fighter
// ─────────────────────────────────────────────────────────────────────────────
void BattleWidget::drawFighter(QPainter& painter, const QRectF& bodyRect,
                                const QColor& primary, bool facingRight,
                                bool attacking, double /*bobbingOffset*/) {
    painter.save();
    painter.translate(bodyRect.center());
    if (!facingRight) painter.scale(-1.0, 1.0);
    painter.translate(-bodyRect.center());

    painter.setPen(Qt::NoPen);

    // Body glow when attacking
    if (attacking) {
        QRadialGradient glow(bodyRect.center(), kFighterWidth * 0.9);
        glow.setColorAt(0.0, QColor(primary.red(), primary.green(), primary.blue(), 80));
        glow.setColorAt(1.0, QColor(primary.red(), primary.green(), primary.blue(), 0));
        painter.setBrush(glow);
        painter.drawEllipse(bodyRect.adjusted(-12, -12, 12, 12));
    }

    // Body
    painter.setBrush(primary.lighter(attacking ? 145 : 100));
    painter.drawRoundedRect(bodyRect, 22.0, 22.0);

    // Armor highlight
    painter.setBrush(QColor(255, 255, 255, 35));
    painter.drawRoundedRect(QRectF(bodyRect.left() + 8.0, bodyRect.top() + 6.0,
                                   bodyRect.width() - 16.0, bodyRect.height() * 0.4),
                            18.0, 18.0);

    // Helmet / head
    painter.setBrush(QColor("#111827"));
    painter.drawRoundedRect(QRectF(bodyRect.left() + 18.0, bodyRect.top() + 10.0, 46.0, 34.0),
                            10.0, 10.0);

    // Visor slit
    painter.setBrush(QColor("#f8fafc"));
    painter.drawEllipse(QRectF(bodyRect.left() + 58.0, bodyRect.top() + 22.0, 10.0, 10.0));

    // Legs
    painter.setPen(QPen(primary.darker(160), 9.0, Qt::SolidLine, Qt::RoundCap));
    painter.drawLine(QPointF(bodyRect.left() + 30.0, bodyRect.bottom() - 2.0),
                     QPointF(bodyRect.left() + 20.0, bodyRect.bottom() + 24.0));
    painter.drawLine(QPointF(bodyRect.left() + 54.0, bodyRect.bottom() - 2.0),
                     QPointF(bodyRect.left() + 60.0, bodyRect.bottom() + 24.0));

    // Shield arm
    painter.drawLine(QPointF(bodyRect.left() + 14.0, bodyRect.top() + 48.0),
                     QPointF(bodyRect.left() - 6.0,  bodyRect.top() + 76.0));

    // Sword arm
    painter.drawLine(QPointF(bodyRect.right() - 10.0, bodyRect.top() + 54.0),
                     QPointF(bodyRect.right() + (attacking ? 38.0 : 18.0), bodyRect.top() + 40.0));

    // Sword blade
    painter.setPen(QPen(QColor("#cbd5e1"), 6.0, Qt::SolidLine, Qt::RoundCap));
    painter.drawLine(QPointF(bodyRect.right() + 10.0, bodyRect.top() + 42.0),
                     QPointF(bodyRect.right() + (attacking ? 62.0 : 40.0), bodyRect.top() + 34.0));

    // Sword shine
    if (attacking) {
        painter.setPen(QPen(QColor(255, 255, 255, 180), 2.0, Qt::SolidLine, Qt::RoundCap));
        painter.drawLine(QPointF(bodyRect.right() + 12.0, bodyRect.top() + 40.0),
                         QPointF(bodyRect.right() + 60.0, bodyRect.top() + 32.0));
    }

    painter.restore();
}

// ─────────────────────────────────────────────────────────────────────────────
//  Geometry helpers
// ─────────────────────────────────────────────────────────────────────────────
QRectF BattleWidget::playerRect() const {
    return QRectF(playerX_, kGroundY - kFighterHeight, kFighterWidth, kFighterHeight);
}

QRectF BattleWidget::enemyRect() const {
    return QRectF(enemyX_ - kFighterWidth, kGroundY - kFighterHeight, kFighterWidth, kFighterHeight);
}
