#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>

class WelcomePage;
class LoginPage;
class SetupPage;
class ProfilePage;
class SettingsPage;
class LeaderboardPage;
class StatisticsPage;
class MainMenuPage;
class GamePage;
class GameOverPage;
class GameManager;
class DatabaseManager;

class MainWindow : public QMainWindow {
    Q_OBJECT

private:
    QStackedWidget* stack_;

    WelcomePage* welcomePage_;
    LoginPage* loginPage_;
    SetupPage* setupPage_;
    ProfilePage* profilePage_;
    SettingsPage* settingsPage_;
    LeaderboardPage* leaderboardPage_;
    StatisticsPage* statisticsPage_;
    MainMenuPage* mainMenu_;
    GamePage* gamePage_;
    GameOverPage* gameOverPage_;

    GameManager* gameManager_;
    DatabaseManager* databaseManager_;
    QString currentUsername_;

public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

public slots:
    void showWelcome();
    void showLogin();
    void showSetup();
    void showProfile();
    void showSettings();
    void showLeaderboard();
    void showStatistics();
    void showMainMenu();
    void startGame();
    void showGameOver(bool win);
    void handleLogin(const QString& username);
    void handleAccountCreated(const QString& username);
    void handleLogout();

private:
    void buildUi();
    void refreshProfile();
    QString stateTitle() const;
};

#endif // MAINWINDOW_H
