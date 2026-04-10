#include "BattleWidget.h"
#include "Enemy.h"
#include "GameManager.h"
#include "Player.h"
#include <QKeyEvent>
#include <QPainter>
#include <QPainterPath>
#include <QtMath>

namespace {
constexpr double kArenaLeft = 70.0;
constexpr double kArenaRight = 930.0;
constexpr double kGroundY = 360.0;
constexpr double kFighterWidth = 82.0;
constexpr double kFighterHeight = 118.0;
constexpr double kMoveSpeed = 250.0;
constexpr double kEnemySpeed = 190.0;
constexpr double kAttackRange = 96.0;
constexpr double kPlayerAttackCooldown = 0.55;
constexpr double kEnemyAttackCooldown = 0.85;
constexpr double kHealCooldown = 3.0;
constexpr double kFlashDuration = 0.18;
}

BattleWidget::BattleWidget(QWidget *parent)
    : QWidget(parent),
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
      enemyAttackFlash_(0.0) {
    setFocusPolicy(Qt::StrongFocus);
    setMinimumSize(980, 620);

    frameTimer_.setInterval(16);
    connect(&frameTimer_, &QTimer::timeout, this, &BattleWidget::advanceFrame);
}

BattleWidget::~BattleWidget() {}

void BattleWidget::setGameManager(GameManager* gameManager) {
    gameManager_ = gameManager;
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

void BattleWidget::paintEvent(QPaintEvent *event) {
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.fillRect(rect(), QColor("#0f172a"));

    drawArena(painter);
    drawHud(painter);
}

void BattleWidget::keyPressEvent(QKeyEvent *event) {
    if (event->isAutoRepeat()) {
        event->ignore();
        return;
    }

    switch (event->key()) {
        case Qt::Key_A:
        case Qt::Key_Left:
            movingLeft_ = true;
            break;
        case Qt::Key_D:
        case Qt::Key_Right:
            movingRight_ = true;
            break;
        case Qt::Key_Space:
        case Qt::Key_J:
            attackPressed_ = true;
            break;
        case Qt::Key_H:
        case Qt::Key_K:
            healPressed_ = true;
            break;
        case Qt::Key_Escape:
            emit backToMenuClicked();
            break;
        default:
            break;
    }

    QWidget::keyPressEvent(event);
}

void BattleWidget::keyReleaseEvent(QKeyEvent *event) {
    if (event->isAutoRepeat()) {
        event->ignore();
        return;
    }

    switch (event->key()) {
        case Qt::Key_A:
        case Qt::Key_Left:
            movingLeft_ = false;
            break;
        case Qt::Key_D:
        case Qt::Key_Right:
            movingRight_ = false;
            break;
        case Qt::Key_Space:
        case Qt::Key_J:
            attackPressed_ = false;
            break;
        case Qt::Key_H:
        case Qt::Key_K:
            healPressed_ = false;
            break;
        default:
            break;
    }

    QWidget::keyReleaseEvent(event);
}

void BattleWidget::advanceFrame() {
    if (!gameManager_ || !gameManager_->isBattleActive()) {
        frameTimer_.stop();
        update();
        return;
    }

    const double deltaSeconds = qMin(0.033, elapsedTimer_.restart() / 1000.0);

    playerAttackCooldown_ = qMax(0.0, playerAttackCooldown_ - deltaSeconds);
    enemyAttackCooldown_ = qMax(0.0, enemyAttackCooldown_ - deltaSeconds);
    playerHealCooldown_ = qMax(0.0, playerHealCooldown_ - deltaSeconds);
    playerAttackFlash_ = qMax(0.0, playerAttackFlash_ - deltaSeconds);
    enemyAttackFlash_ = qMax(0.0, enemyAttackFlash_ - deltaSeconds);

    updatePlayerMovement(deltaSeconds);
    updateEnemyAI(deltaSeconds);

    if (healPressed_) {
        tryPlayerHeal();
    }
    if (attackPressed_) {
        tryPlayerAttack();
    }
    tryEnemyAttack();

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

void BattleWidget::resetArenaState() {
    movingLeft_ = false;
    movingRight_ = false;
    attackPressed_ = false;
    healPressed_ = false;
    battleFinishedEmitted_ = false;

    playerX_ = 240.0;
    enemyX_ = 760.0;
    playerVelocity_ = 0.0;
    enemyVelocity_ = 0.0;
    playerAttackCooldown_ = 0.0;
    enemyAttackCooldown_ = 0.7;
    playerHealCooldown_ = 0.0;
    playerAttackFlash_ = 0.0;
    enemyAttackFlash_ = 0.0;
    statusMessage_ = "Move with A / D, attack with Space, heal with H.";
}

void BattleWidget::updatePlayerMovement(double deltaSeconds) {
    playerVelocity_ = 0.0;
    if (movingLeft_ && !movingRight_) {
        playerVelocity_ = -kMoveSpeed;
    } else if (movingRight_ && !movingLeft_) {
        playerVelocity_ = kMoveSpeed;
    }

    playerX_ += playerVelocity_ * deltaSeconds;
    playerX_ = qBound(kArenaLeft, playerX_, kArenaRight - 240.0);
}

void BattleWidget::updateEnemyAI(double deltaSeconds) {
    if (!gameManager_ || !gameManager_->getCurrentEnemy() || !gameManager_->getCurrentEnemy()->isAlive()) {
        return;
    }

    const double distance = enemyX_ - playerX_;
    if (distance > 130.0) {
        enemyVelocity_ = -kEnemySpeed;
        enemyX_ += enemyVelocity_ * deltaSeconds;
    } else if (distance < 80.0) {
        enemyVelocity_ = kEnemySpeed * 0.65;
        enemyX_ += enemyVelocity_ * deltaSeconds;
    } else {
        enemyVelocity_ = 0.0;
    }

    enemyX_ = qBound(playerX_ + 90.0, enemyX_, kArenaRight);
}

void BattleWidget::tryPlayerAttack() {
    if (!gameManager_ || playerAttackCooldown_ > 0.0) {
        return;
    }

    Player *player = gameManager_->getPlayerMutable();
    Enemy *enemy = gameManager_->getCurrentEnemyMutable();
    if (!player || !enemy || !enemy->isAlive()) {
        return;
    }

    if (enemyX_ - playerX_ <= kAttackRange) {
        player->attack(*enemy);
        playerAttackCooldown_ = kPlayerAttackCooldown;
        playerAttackFlash_ = kFlashDuration;
        syncBattleState(QString("%1 lands a sword strike on %2.")
            .arg(QString::fromStdString(player->getName()))
            .arg(QString::fromStdString(enemy->getName())));
    }
}

void BattleWidget::tryEnemyAttack() {
    if (!gameManager_ || enemyAttackCooldown_ > 0.0) {
        return;
    }

    Enemy *enemy = gameManager_->getCurrentEnemyMutable();
    Player *player = gameManager_->getPlayerMutable();
    if (!enemy || !player || !enemy->isAlive()) {
        return;
    }

    if (enemyX_ - playerX_ <= kAttackRange + 10.0) {
        enemy->attack(*player);
        enemyAttackCooldown_ = kEnemyAttackCooldown;
        enemyAttackFlash_ = kFlashDuration;
        syncBattleState(QString("%1 slashes back at %2.")
            .arg(QString::fromStdString(enemy->getName()))
            .arg(QString::fromStdString(player->getName())));
    }
}

void BattleWidget::tryPlayerHeal() {
    if (!gameManager_ || playerHealCooldown_ > 0.0) {
        return;
    }

    Player *player = gameManager_->getPlayerMutable();
    if (!player) {
        return;
    }

    player->heal(10);
    playerHealCooldown_ = kHealCooldown;
    syncBattleState(QString("%1 uses a recovery skill.").arg(QString::fromStdString(player->getName())));
}

void BattleWidget::syncBattleState(const QString& fallbackMessage) {
    if (!gameManager_) {
        return;
    }

    const Enemy *currentEnemyBefore = gameManager_->getCurrentEnemy();
    const QString enemyNameBefore = currentEnemyBefore
        ? QString::fromStdString(currentEnemyBefore->getName())
        : QString();

    const std::string engineMessage = gameManager_->processBattleState();
    if (!engineMessage.empty()) {
        statusMessage_ = QString::fromStdString(engineMessage);
    } else if (!fallbackMessage.isEmpty()) {
        statusMessage_ = fallbackMessage;
    }

    const Enemy *currentEnemyAfter = gameManager_->getCurrentEnemy();
    if (currentEnemyAfter && !enemyNameBefore.isEmpty()
        && QString::fromStdString(currentEnemyAfter->getName()) != enemyNameBefore) {
        enemyX_ = 780.0;
        enemyAttackCooldown_ = 1.0;
        enemyAttackFlash_ = 0.0;
    }
}

void BattleWidget::drawArena(QPainter& painter) {
    const QRectF arenaRect(28.0, 110.0, width() - 56.0, height() - 220.0);

    QLinearGradient background(arenaRect.topLeft(), arenaRect.bottomLeft());
    background.setColorAt(0.0, QColor("#4a1d1f"));
    background.setColorAt(0.35, QColor("#7c3a2d"));
    background.setColorAt(0.7, QColor("#8b6b59"));
    background.setColorAt(1.0, QColor("#c8beb2"));
    painter.setPen(Qt::NoPen);
    painter.setBrush(background);
    painter.drawRoundedRect(arenaRect, 26.0, 26.0);

    painter.setBrush(QColor(255, 255, 255, 24));
    for (int i = 0; i < 6; ++i) {
        painter.drawRect(QRectF(80.0 + (i * 150.0), 130.0, 90.0, 90.0));
    }

    painter.setBrush(QColor("#d4c7bb"));
    painter.drawRect(QRectF(arenaRect.left(), kGroundY + 80.0, arenaRect.width(), 70.0));
    painter.setBrush(QColor("#b4a599"));
    for (int i = 0; i < 8; ++i) {
        painter.drawEllipse(QPointF(90.0 + i * 120.0, kGroundY + 110.0), 16.0 + (i % 3) * 5.0, 8.0 + (i % 2) * 3.0);
    }

    painter.setBrush(QColor(255, 255, 255, 36));
    painter.drawRoundedRect(QRectF(playerX_ - 22.0, kGroundY + 86.0, 130.0, 12.0), 6.0, 6.0);
    painter.drawRoundedRect(QRectF(enemyX_ - 70.0, kGroundY + 86.0, 130.0, 12.0), 6.0, 6.0);

    drawFighter(painter, playerRect(), QColor("#2563eb"), true, playerAttackFlash_ > 0.0);
    drawFighter(painter, enemyRect(), QColor("#dc2626"), false, enemyAttackFlash_ > 0.0);

    if (playerAttackFlash_ > 0.0) {
        painter.setPen(QPen(QColor(255, 255, 255, 200), 8.0, Qt::SolidLine, Qt::RoundCap));
        painter.drawLine(QPointF(playerX_ + 64.0, kGroundY + 22.0), QPointF(playerX_ + 120.0, kGroundY + 5.0));
    }
    if (enemyAttackFlash_ > 0.0) {
        painter.setPen(QPen(QColor(255, 190, 190, 210), 8.0, Qt::SolidLine, Qt::RoundCap));
        painter.drawLine(QPointF(enemyX_ - 20.0, kGroundY + 16.0), QPointF(enemyX_ - 90.0, kGroundY + 6.0));
    }
}

void BattleWidget::drawHud(QPainter& painter) {
    const Player *player = gameManager_ ? gameManager_->getPlayer() : nullptr;
    const Enemy *enemy = gameManager_ ? gameManager_->getCurrentEnemy() : nullptr;

    painter.setRenderHint(QPainter::TextAntialiasing, true);
    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor("#111827"));
    painter.drawRoundedRect(QRectF(28.0, 20.0, width() - 56.0, 70.0), 20.0, 20.0);

    auto drawBar = [&painter](const QRectF& rect, const QString& label, int value, int maximum, const QColor& fill) {
        painter.setPen(QColor("#f8fafc"));
        painter.setFont(QFont("Segoe UI", 11, QFont::Bold));
        painter.drawText(QRectF(rect.left(), rect.top() - 4.0, rect.width(), 20.0), label);
        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor("#374151"));
        painter.drawRoundedRect(rect, 10.0, 10.0);
        const double ratio = maximum > 0 ? static_cast<double>(value) / maximum : 0.0;
        painter.setBrush(fill);
        painter.drawRoundedRect(QRectF(rect.left(), rect.top(), rect.width() * ratio, rect.height()), 10.0, 10.0);
        painter.setPen(QColor("#f8fafc"));
        painter.setFont(QFont("Segoe UI", 10, QFont::Bold));
        painter.drawText(rect, Qt::AlignCenter, QString("%1 / %2").arg(value).arg(maximum));
    };

    if (player) {
        drawBar(QRectF(46.0, 48.0, 300.0, 18.0),
                QString::fromStdString(player->getName()),
                player->getHealth(),
                player->getMaxHealth(),
                QColor("#22c55e"));
    }

    if (enemy) {
        drawBar(QRectF(width() - 346.0, 48.0, 300.0, 18.0),
                QString::fromStdString(enemy->getName()),
                enemy->getHealth(),
                enemy->getMaxHealth(),
                QColor("#ef4444"));
    }

    painter.setPen(QColor("#e2e8f0"));
    painter.setFont(QFont("Segoe UI", 11, QFont::Medium));
    painter.drawText(QRectF(40.0, height() - 86.0, width() - 80.0, 28.0), statusMessage_);

    painter.setPen(QColor("#94a3b8"));
    painter.drawText(QRectF(40.0, height() - 52.0, width() - 80.0, 24.0),
                     "Controls: A / D move, Space attack, H heal, Esc menu");
}

void BattleWidget::drawFighter(QPainter& painter, const QRectF& bodyRect, const QColor& primary, bool facingRight, bool attacking) {
    painter.save();
    painter.translate(bodyRect.center());
    if (!facingRight) {
        painter.scale(-1.0, 1.0);
    }
    painter.translate(-bodyRect.center());

    painter.setPen(Qt::NoPen);
    painter.setBrush(primary.lighter(attacking ? 140 : 100));
    painter.drawRoundedRect(bodyRect, 22.0, 22.0);

    painter.setBrush(QColor("#111827"));
    painter.drawRoundedRect(QRectF(bodyRect.left() + 18.0, bodyRect.top() + 10.0, 46.0, 34.0), 10.0, 10.0);
    painter.setBrush(QColor("#f8fafc"));
    painter.drawEllipse(QRectF(bodyRect.left() + 58.0, bodyRect.top() + 22.0, 10.0, 10.0));

    painter.setPen(QPen(primary.darker(160), 9.0, Qt::SolidLine, Qt::RoundCap));
    painter.drawLine(QPointF(bodyRect.left() + 30.0, bodyRect.bottom() - 2.0), QPointF(bodyRect.left() + 20.0, bodyRect.bottom() + 24.0));
    painter.drawLine(QPointF(bodyRect.left() + 54.0, bodyRect.bottom() - 2.0), QPointF(bodyRect.left() + 60.0, bodyRect.bottom() + 24.0));
    painter.drawLine(QPointF(bodyRect.left() + 14.0, bodyRect.top() + 48.0), QPointF(bodyRect.left() - 6.0, bodyRect.top() + 76.0));
    painter.drawLine(QPointF(bodyRect.right() - 10.0, bodyRect.top() + 54.0),
                     QPointF(bodyRect.right() + (attacking ? 38.0 : 18.0), bodyRect.top() + 40.0));

    painter.setPen(QPen(QColor("#cbd5e1"), 6.0, Qt::SolidLine, Qt::RoundCap));
    painter.drawLine(QPointF(bodyRect.right() + 10.0, bodyRect.top() + 42.0),
                     QPointF(bodyRect.right() + (attacking ? 62.0 : 40.0), bodyRect.top() + 34.0));

    painter.restore();
}

QRectF BattleWidget::playerRect() const {
    return QRectF(playerX_, kGroundY - kFighterHeight, kFighterWidth, kFighterHeight);
}

QRectF BattleWidget::enemyRect() const {
    return QRectF(enemyX_ - kFighterWidth, kGroundY - kFighterHeight, kFighterWidth, kFighterHeight);
}
