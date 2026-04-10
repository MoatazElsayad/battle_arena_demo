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
#include "GameManager.h"
#include "DatabaseManager.h"
#include "Player.h"
#include "Enums.h"
#include "SoundManager.h"
#include <QVBoxLayout>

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
    PAGE_GAME_OVER = 9
};

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent),
      stack_(nullptr),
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
    buildUi();
    showWelcome();
}

MainWindow::~MainWindow() {
    delete databaseManager_;
    delete gameManager_;
}

void MainWindow::buildUi() {
    setWindowTitle("Battle Arena Demo");
    resize(1120, 720);

    auto* central = new QWidget(this);
    auto* rootLayout = new QVBoxLayout(central);
    rootLayout->setContentsMargins(0, 0, 0, 0);
    rootLayout->setSpacing(0);

    stack_ = new QStackedWidget(central);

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

    stack_->addWidget(welcomePage_);
    stack_->addWidget(loginPage_);
    stack_->addWidget(setupPage_);
    stack_->addWidget(profilePage_);
    stack_->addWidget(settingsPage_);
    stack_->addWidget(leaderboardPage_);
    stack_->addWidget(statisticsPage_);
    stack_->addWidget(mainMenu_);
    stack_->addWidget(gamePage_);
    stack_->addWidget(gameOverPage_);

    rootLayout->addWidget(stack_);
    setCentralWidget(central);

    setStyleSheet(
        "QMainWindow { background: #0f172a; }"
        "QWidget { color: #e2e8f0; font-family: 'Segoe UI'; }"
        "QPushButton { background: #ea580c; color: white; border: none; border-radius: 10px; padding: 12px 18px; font-size: 15px; font-weight: 600; }"
        "QPushButton:hover { background: #f97316; }");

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
    connect(gamePage_->getBattleWidget(), &BattleWidget::battleFinished, this, [this]() {
        showGameOver(gameManager_->getCurrentState() == GameState::VICTORY);
    });
    connect(gameOverPage_, &GameOverPage::backToMenu, this, &MainWindow::showProfile);

    SoundManager::instance().loadSettings();
}

void MainWindow::showWelcome() {
    stack_->setCurrentIndex(PAGE_WELCOME);
}

void MainWindow::showLogin() {
    stack_->setCurrentIndex(PAGE_LOGIN);
}

void MainWindow::showSetup() {
    stack_->setCurrentIndex(PAGE_SETUP);
}

void MainWindow::showProfile() {
    refreshProfile();
    stack_->setCurrentIndex(PAGE_PROFILE);
}

void MainWindow::showSettings() {
    stack_->setCurrentIndex(PAGE_SETTINGS);
}

void MainWindow::showLeaderboard() {
    leaderboardPage_->loadScores();
    stack_->setCurrentIndex(PAGE_LEADERBOARD);
}

void MainWindow::showStatistics() {
    statisticsPage_->loadStats();
    stack_->setCurrentIndex(PAGE_STATISTICS);
}

void MainWindow::showMainMenu() {
    if (gamePage_->getBattleWidget()) {
        gamePage_->getBattleWidget()->stopBattle();
    }
    gameManager_->returnToMenu();
    stack_->setCurrentIndex(PAGE_MAIN_MENU);
}

void MainWindow::startGame() {
    gameManager_->startGame(currentUsername_.toStdString());
    refreshProfile();
    gamePage_->setTitle(QString("Arena Battle - %1").arg(stateTitle()));
    stack_->setCurrentIndex(PAGE_GAME);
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
    stack_->setCurrentIndex(PAGE_GAME_OVER);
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
