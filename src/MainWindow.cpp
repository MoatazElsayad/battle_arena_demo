#include "MainWindow.h"
#include "BattleWidget.h"
#include "WelcomePage.h"
#include "LoginPage.h"
#include "SetupPage.h"
#include "ProfilePage.h"
#include "SettingsPage.h"
#include "LeaderboardPage.h"
#include "StatisticsPage.h"
#include "MainMenuPage.h"
#include "GamePage.h"
#include "GameOverPage.h"
#include "PausePage.h"
#include "GameManager.h"
#include "DatabaseManager.h"
#include "Player.h"
#include "Enums.h"
#include "SoundManager.h"
#include <QGuiApplication>
#include <QScreen>

enum PageIndex {
    PAGE_WELCOME = 0,
    PAGE_LOGIN = 1,
    PAGE_SETUP = 2,
    PAGE_PROFILE = 3,
    PAGE_SETTINGS = 4,
    PAGE_LEADERBOARD = 5,
    PAGE_STATISTICS = 6,
    PAGE_MAIN_MENU = 7,
    PAGE_GAME = 8,
    PAGE_GAME_OVER = 9,
    PAGE_PAUSE = 10
};

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent),
      ui(new Ui::MainWindow),
      welcomePage_(nullptr),
      loginPage_(nullptr),
      setupPage_(nullptr),
      profilePage_(nullptr),
      settingsPage_(nullptr),
      leaderboardPage_(nullptr),
      statisticsPage_(nullptr),
      mainMenu_(nullptr),
      gamePage_(nullptr),
      gameOverPage_(nullptr),
      gameManager_(new GameManager()),
      databaseManager_(new DatabaseManager()) {
    ui->setupUi(this);
    buildUi();
    
    resize(1120, 720);
    
    QScreen* screen = QGuiApplication::primaryScreen();
    if (screen) {
        QRect screenGeometry = screen->availableGeometry();
        int x = (screenGeometry.width() - 1120) / 2;
        int y = (screenGeometry.height() - 720) / 2;
        move(x, y);
    }
    
    showWelcome();
}

MainWindow::~MainWindow() {
    delete databaseManager_;
    delete gameManager_;
    delete ui;
}

void MainWindow::buildUi() {
    welcomePage_ = new WelcomePage();
    loginPage_ = new LoginPage();
    setupPage_ = new SetupPage();
    profilePage_ = new ProfilePage();
    settingsPage_ = new SettingsPage();
    leaderboardPage_ = new LeaderboardPage();
    statisticsPage_ = new StatisticsPage();
    mainMenu_ = new MainMenuPage();
    gamePage_ = new GamePage();
    gameOverPage_ = new GameOverPage();
    pausePage_ = new PausePage();

    ui->stackedWidget->addWidget(welcomePage_);
    ui->stackedWidget->addWidget(loginPage_);
    ui->stackedWidget->addWidget(setupPage_);
    ui->stackedWidget->addWidget(profilePage_);
    ui->stackedWidget->addWidget(settingsPage_);
    ui->stackedWidget->addWidget(leaderboardPage_);
    ui->stackedWidget->addWidget(statisticsPage_);
    ui->stackedWidget->addWidget(mainMenu_);
    ui->stackedWidget->addWidget(gamePage_);
    ui->stackedWidget->addWidget(gameOverPage_);
    ui->stackedWidget->addWidget(pausePage_);

    gamePage_->getBattleWidget()->setGameManager(gameManager_);

    connect(welcomePage_, &WelcomePage::finished, this, &MainWindow::showLogin);
    connect(loginPage_, &LoginPage::loginSuccess, this, &MainWindow::handleLogin);
    connect(loginPage_, &LoginPage::goToSetup, this, &MainWindow::showSetup);
    connect(setupPage_, &SetupPage::accountCreated, this, &MainWindow::handleAccountCreated);
    connect(setupPage_, &SetupPage::backToLogin, this, &MainWindow::showLogin);
    connect(profilePage_, &ProfilePage::playClicked, this, &MainWindow::startGame);
    connect(profilePage_, &ProfilePage::settingsClicked, this, &MainWindow::showSettings);
    connect(profilePage_, &ProfilePage::leaderboardClicked, this, &MainWindow::showLeaderboard);
    connect(profilePage_, &ProfilePage::statisticsClicked, this, &MainWindow::showStatistics);
    connect(profilePage_, &ProfilePage::logoutClicked, this, &MainWindow::handleLogout);
    connect(settingsPage_, &SettingsPage::backClicked, this, &MainWindow::showProfile);
    connect(leaderboardPage_, &LeaderboardPage::backClicked, this, &MainWindow::showProfile);
    connect(statisticsPage_, &StatisticsPage::backClicked, this, &MainWindow::showProfile);
    connect(mainMenu_, &MainMenuPage::playClicked, this, &MainWindow::startGame);
    connect(gamePage_->getBattleWidget(), &BattleWidget::backToMenuClicked, this, &MainWindow::showMainMenu);
    connect(gamePage_->getBattleWidget(), &BattleWidget::pauseRequested, this, &MainWindow::showPause);
    connect(gamePage_->getBattleWidget(), &BattleWidget::battleFinished, this, [this]() {
        showGameOver(gameManager_->getCurrentState() == GameState::VICTORY);
    });
    connect(gameOverPage_, &GameOverPage::backToMenu, this, &MainWindow::showProfile);
    connect(pausePage_, &PausePage::resumeClicked, this, &MainWindow::resumeGame);
    connect(pausePage_, &PausePage::menuClicked, this, &MainWindow::showMainMenu);

    SoundManager::instance().loadSettings();
}

void MainWindow::showWelcome() {
    transitionToPage(PAGE_WELCOME);
}

void MainWindow::showLogin() {
    transitionToPage(PAGE_LOGIN);
}

void MainWindow::showSetup() {
    transitionToPage(PAGE_SETUP);
}

void MainWindow::showProfile() {
    refreshProfile();
    transitionToPage(PAGE_PROFILE);
}

void MainWindow::showSettings() {
    transitionToPage(PAGE_SETTINGS);
}

void MainWindow::showLeaderboard() {
    leaderboardPage_->loadScores();
    transitionToPage(PAGE_LEADERBOARD);
}

void MainWindow::showStatistics() {
    statisticsPage_->loadStats();
    transitionToPage(PAGE_STATISTICS);
}

void MainWindow::showMainMenu() {
    if (gamePage_->getBattleWidget()) {
        gamePage_->getBattleWidget()->stopBattle();
    }
    gameManager_->returnToMenu();
    transitionToPage(PAGE_MAIN_MENU);
}

void MainWindow::startGame() {
    gameManager_->startGame(currentUsername_.toStdString());
    refreshProfile();
    gamePage_->setTitle(QString("Arena Battle - %1").arg(stateTitle()));
    transitionToPage(PAGE_GAME);
    gamePage_->startBattle();
    SoundManager::instance().playBackgroundMusic();
}

void MainWindow::showGameOver(bool win) {
    gamePage_->stopBattle();
    SoundManager::instance().stopBackgroundMusic();

    if (win) {
        SoundManager::instance().playVictorySound();
    } else {
        SoundManager::instance().playDefeatSound();
    }

    const Player* player = gameManager_->getPlayer();
    if (player) {
        int score = player->getLevel() * 100 + (player->getExperience() / 2);
        databaseManager_->saveScore(player->getName(), score, player->getLevel());
    }

    gameOverPage_->setResult(win);
    transitionToPage(PAGE_GAME_OVER);
}

void MainWindow::showPause() {
    if (gamePage_->getBattleWidget()) {
        gamePage_->getBattleWidget()->stopBattle();
    }
    transitionToPage(PAGE_PAUSE);
}

void MainWindow::resumeGame() {
    transitionToPage(PAGE_GAME);
    gamePage_->startBattle();
}

void MainWindow::transitionToPage(int pageIndex) {
    QWidget* currentPage = ui->stackedWidget->currentWidget();
    QWidget* nextPage = ui->stackedWidget->widget(pageIndex);
    
    if (!currentPage || !nextPage) {
        ui->stackedWidget->setCurrentIndex(pageIndex);
        return;
    }

    currentPage->setGraphicsEffect(nullptr);
    
    QGraphicsOpacityEffect* fadeEffect = new QGraphicsOpacityEffect(currentPage);
    currentPage->setGraphicsEffect(fadeEffect);
    
    pageTransitionAnimation_ = new QPropertyAnimation(fadeEffect, "opacity");
    pageTransitionAnimation_->setDuration(200);
    pageTransitionAnimation_->setStartValue(1.0);
    pageTransitionAnimation_->setEndValue(0.0);
    pageTransitionAnimation_->setEasingCurve(QEasingCurve::InOutQuad);
    
    connect(pageTransitionAnimation_, &QPropertyAnimation::finished, [this, pageIndex, nextPage, currentPage]() {
        ui->stackedWidget->setCurrentIndex(pageIndex);
        
        QGraphicsOpacityEffect* nextEffect = new QGraphicsOpacityEffect(nextPage);
        nextEffect->setOpacity(0.0);
        nextPage->setGraphicsEffect(nextEffect);
        
        QPropertyAnimation* fadeIn = new QPropertyAnimation(nextEffect, "opacity");
        fadeIn->setDuration(200);
        fadeIn->setStartValue(0.0);
        fadeIn->setEndValue(1.0);
        fadeIn->setEasingCurve(QEasingCurve::InOutQuad);
        
        connect(fadeIn, &QPropertyAnimation::finished, nextPage, [nextPage]() {
            nextPage->setGraphicsEffect(nullptr);
        });
        
        fadeIn->start(QPropertyAnimation::DeleteWhenStopped);
        currentPage->setGraphicsEffect(nullptr);
    });
    
    pageTransitionAnimation_->start(QPropertyAnimation::DeleteWhenStopped);
}

void MainWindow::handleLogin(const QString& username) {
    currentUsername_ = username;
    showProfile();
}

void MainWindow::handleAccountCreated(const QString& username) {
    currentUsername_ = username;
    showProfile();
}

void MainWindow::handleLogout() {
    currentUsername_.clear();
    showLogin();
}

void MainWindow::refreshProfile() {
    int level = 1;
    int wins = 0;
    int losses = 0;

    if (gameManager_->getPlayer()) {
        level = gameManager_->getPlayer()->getLevel();
    }

    auto topScores = databaseManager_->getTopScores(50);
    for (const auto& entry : topScores) {
        if (entry.playerName == currentUsername_.toStdString()) {
            wins += entry.score / 100;
            break;
        }
    }

    profilePage_->setUserInfo(currentUsername_, level, wins, losses);
}

QString MainWindow::stateTitle() const {
    switch (gameManager_->getCurrentState()) {
        case GameState::MENU:
            return "Menu";
        case GameState::BATTLE:
            return "Battle";
        case GameState::GAME_OVER:
            return "Defeat";
        case GameState::VICTORY:
            return "Victory";
        default:
            return "Arena";
    }
}
