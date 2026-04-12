#include "LeaderboardPage.h"
#include "DatabaseManager.h"

LeaderboardPage::LeaderboardPage(QWidget* parent)
    : QWidget(parent),
      ui(new Ui::LeaderboardPage) {
    ui->setupUi(this);

    connect(ui->backBtn, &QPushButton::clicked, this, &LeaderboardPage::onBackClicked);
}

LeaderboardPage::~LeaderboardPage() {
    delete ui;
}

void LeaderboardPage::loadScores() {
    DatabaseManager db;
    auto scores = db.getTopScores(10);

    ui->tableWidget->setRowCount(scores.size());

    for (size_t i = 0; i < scores.size(); ++i) {
        QString rankText;
        QColor textColor;
        QColor bgColor;
        
        if (i == 0) {
            rankText = "1st";
            textColor = QColor("#fbbf24");
            bgColor = QColor(251, 191, 36, 30);
        } else if (i == 1) {
            rankText = "2nd";
            textColor = QColor("#94a3b8");
            bgColor = QColor(148, 163, 184, 20);
        } else if (i == 2) {
            rankText = "3rd";
            textColor = QColor("#d97706");
            bgColor = QColor(217, 119, 6, 20);
        } else {
            rankText = QString::number(i + 1);
            textColor = QColor("#e2e8f0");
            bgColor = QColor(0, 0, 0, 0);
        }

        auto* rankItem = new QTableWidgetItem(rankText);
        auto* nameItem = new QTableWidgetItem(QString::fromStdString(scores[i].playerName));
        auto* scoreItem = new QTableWidgetItem(QString::number(scores[i].score));

        rankItem->setTextAlignment(Qt::AlignCenter);
        nameItem->setTextAlignment(Qt::AlignCenter);
        scoreItem->setTextAlignment(Qt::AlignCenter);

        rankItem->setData(Qt::ForegroundRole, textColor);
        nameItem->setData(Qt::ForegroundRole, textColor);
        scoreItem->setData(Qt::ForegroundRole, textColor);

        if (i < 3) {
            rankItem->setData(Qt::BackgroundRole, bgColor);
            nameItem->setData(Qt::BackgroundRole, bgColor);
            scoreItem->setData(Qt::BackgroundRole, bgColor);
        }

        ui->tableWidget->setItem(i, 0, rankItem);
        ui->tableWidget->setItem(i, 1, nameItem);
        ui->tableWidget->setItem(i, 2, scoreItem);
    }

    if (scores.empty()) {
        ui->tableWidget->setRowCount(1);
        auto* emptyItem = new QTableWidgetItem("No scores yet - be the first!");
        emptyItem->setTextAlignment(Qt::AlignCenter);
        ui->tableWidget->setItem(0, 0, emptyItem);
        ui->tableWidget->setSpan(0, 0, 1, 3);
    }
}

void LeaderboardPage::onBackClicked() {
    emit backClicked();
}
