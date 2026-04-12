
cmake_minimum_required(VERSION 3.16)
project(BattleArena)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC_SEARCH_PATHS ${CMAKE_SOURCE_DIR}/ui)

find_package(Qt6 REQUIRED COMPONENTS Widgets Multimedia)

set(SOURCES
    include/BattleWidget.h
    include/MainWindow.h
    include/WelcomePage.h
    include/LoginPage.h
    include/SetupPage.h
    include/ProfilePage.h
    include/SettingsPage.h
    include/LeaderboardPage.h
    include/StatisticsPage.h
    include/SoundManager.h
    include/MainMenuPage.h
    include/GamePage.h
    include/GameOverPage.h
    include/PausePage.h
    include/GameManager.h
    include/Character.h
    include/Player.h
    include/Enemy.h
    include/Enums.h
    include/InputHandler.h
    include/DatabaseManager.h
    ui/BattleWidget.ui
    ui/MainWindow.ui
    ui/WelcomePage.ui
    ui/LoginPage.ui
    ui/SetupPage.ui
    ui/ProfilePage.ui
    ui/SettingsPage.ui
    ui/LeaderboardPage.ui
    ui/StatisticsPage.ui
    ui/MainMenuPage.ui
    ui/GamePage.ui
    ui/GameOverPage.ui
    ui/PausePage.ui
    src/Character.cpp
    src/Player.cpp
    src/Enemy.cpp
    src/GameManager.cpp
    src/InputHandler.cpp
    src/DatabaseManager.cpp
    src/BattleWidget.cpp
    src/MainWindow.cpp
    src/WelcomePage.cpp
    src/LoginPage.cpp
    src/SetupPage.cpp
    src/ProfilePage.cpp
    src/SettingsPage.cpp
    src/LeaderboardPage.cpp
    src/StatisticsPage.cpp
    src/SoundManager.cpp
    src/MainMenuPage.cpp
    src/GamePage.cpp
    src/GameOverPage.cpp
    src/PausePage.cpp
    src/main.cpp
)

add_executable(battle_arena ${SOURCES})
target_include_directories(battle_arena PRIVATE include ui)
target_link_libraries(battle_arena PRIVATE Qt6::Widgets Qt6::Multimedia)
set_target_properties(battle_arena PROPERTIES WIN32_EXECUTABLE TRUE)
