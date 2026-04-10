#include "LeaderboardPage.h"
#include "DatabaseManager.h"
#include <QVBoxLayout>
#include <QPushButton>
#include <QTableWidget>
#include <QLabel>

LeaderboardPage::LeaderboardPage(QWidget* parent)
    : QWidget(parent),
      table_(new QTableWidget(this)) {

    setStyleSheet("background: #0f172a;");

    auto* layout = new QVBoxLayout(this);
    layout->setSpacing(15);
    layout->setContentsMargins(40, 40, 40, 40);

    auto* title = new QLabel("LEADERBOARD", this);
    title->setStyleSheet("font-size: 32px; font-weight: bold; color: #ea580c; margin-bottom: 20px;");
    title->setAlignment(Qt::AlignCenter);

    table_->setColumnCount(3);
    table_->setHorizontalHeaderLabels({"Rank", "Player", "Score"});
    table_->setStyleSheet(
        "QTableWidget { background: #1e293b; color: #e2e8f0; border: none; gridline-color: #334155; }"
        "QTableWidget::item { padding: 10px; }"
        "QTableWidget::item:selected { background: #334155; }"
        "QHeaderView::section { background: #0f172a; color: #94a3b8; padding: 10px; border: none; font-weight: bold; }");
    table_->horizontalHeader()->setStretchLastSection(true);
    table_->verticalHeader()->setVisible(false);
    table_->setShowGrid(false);
    table_->setFixedSize(500, 400);

    auto* backBtn = new QPushButton("Back", this);
    backBtn->setFixedWidth(200);
    connect(backBtn, &QPushButton::clicked, this, &LeaderboardPage::onBackClicked);

    layout->addWidget(title);
    layout->addWidget(table_, 0, Qt::AlignCenter);
    layout->addWidget(backBtn, 0, Qt::AlignCenter);
}

void LeaderboardPage::loadScores() {
    DatabaseManager db;
    auto scores = db.getTopScores(10);

    table_->setRowCount(scores.size());

    for (size_t i = 0; i < scores.size(); ++i) {
        auto* rankItem = new QTableWidgetItem(QString("#") + QString::number(i + 1));
        auto* nameItem = new QTableWidgetItem(QString::fromStdString(scores[i].playerName));
        auto* scoreItem = new QTableWidgetItem(QString::number(scores[i].score));

        rankItem->setTextAlignment(Qt::AlignCenter);
        nameItem->setTextAlignment(Qt::AlignCenter);
        scoreItem->setTextAlignment(Qt::AlignCenter);

        if (i == 0) {
            rankItem->setData(Qt::ForegroundRole, QColor("#fbbf24"));
            nameItem->setData(Qt::ForegroundRole, QColor("#fbbf24"));
            scoreItem->setData(Qt::ForegroundRole, QColor("#fbbf24"));
        } else if (i == 1) {
            rankItem->setData(Qt::ForegroundRole, QColor("#94a3b8"));
            nameItem->setData(Qt::ForegroundRole, QColor("#94a3b8"));
            scoreItem->setData(Qt::ForegroundRole, QColor("#94a3b8"));
        } else if (i == 2) {
            rankItem->setData(Qt::ForegroundRole, QColor("#d97706"));
            nameItem->setData(Qt::ForegroundRole, QColor("#d97706"));
            scoreItem->setData(Qt::ForegroundRole, QColor("#d97706"));
        }

        table_->setItem(i, 0, rankItem);
        table_->setItem(i, 1, nameItem);
        table_->setItem(i, 2, scoreItem);
    }

    if (scores.empty()) {
        table_->setRowCount(1);
        auto* emptyItem = new QTableWidgetItem("No scores yet - be the first!");
        emptyItem->setTextAlignment(Qt::AlignCenter);
        table_->setItem(0, 0, emptyItem);
        table_->setSpan(0, 0, 1, 3);
    }
}

void LeaderboardPage::onBackClicked() {
    emit backClicked();
}
