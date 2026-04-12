/********************************************************************************
** Form generated from reading UI file 'SettingsPage.ui'
**
** Created by: Qt User Interface Compiler version 6.4.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_SETTINGSPAGE_H
#define UI_SETTINGSPAGE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSlider>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_SettingsPage
{
public:
    QLabel *titleLabel;
    QLabel *musicLabel;
    QSlider *musicSlider;
    QLabel *musicValueLabel;
    QLabel *sfxLabel;
    QSlider *sfxSlider;
    QLabel *sfxValueLabel;
    QLabel *diffLabel;
    QComboBox *difficultyCombo;
    QPushButton *backBtn;

    void setupUi(QWidget *SettingsPage)
    {
        if (SettingsPage->objectName().isEmpty())
            SettingsPage->setObjectName("SettingsPage");
        SettingsPage->resize(400, 500);
        SettingsPage->setStyleSheet(QString::fromUtf8("background: #0f172a;"));
        titleLabel = new QLabel(SettingsPage);
        titleLabel->setObjectName("titleLabel");
        titleLabel->setGeometry(QRect(100, 30, 200, 40));
        titleLabel->setStyleSheet(QString::fromUtf8("font-size: 32px; font-weight: bold; color: #ea580c; margin-bottom: 30px;"));
        titleLabel->setAlignment(Qt::AlignCenter);
        musicLabel = new QLabel(SettingsPage);
        musicLabel->setObjectName("musicLabel");
        musicLabel->setGeometry(QRect(50, 100, 300, 25));
        musicLabel->setStyleSheet(QString::fromUtf8("font-size: 16px; color: #e2e8f0;"));
        musicSlider = new QSlider(SettingsPage);
        musicSlider->setObjectName("musicSlider");
        musicSlider->setGeometry(QRect(50, 130, 300, 30));
        musicSlider->setStyleSheet(QString::fromUtf8("QSlider::groove:horizontal { background: #1e293b; height: 8px; border-radius: 4px; } QSlider::handle:horizontal { background: #ea580c; width: 20px; margin: -6px 0; border-radius: 10px; } QSlider::add-page:horizontal { background: #334155; border-radius: 4px; } QSlider::sub-page:horizontal { background: #ea580c; border-radius: 4px; }"));
        musicSlider->setOrientation(Qt::Horizontal);
        musicSlider->setMinimum(0);
        musicSlider->setMaximum(100);
        musicSlider->setValue(50);
        musicValueLabel = new QLabel(SettingsPage);
        musicValueLabel->setObjectName("musicValueLabel");
        musicValueLabel->setGeometry(QRect(160, 132, 50, 25));
        musicValueLabel->setStyleSheet(QString::fromUtf8("font-size: 14px; color: #94a3b8; min-width: 50px;"));
        musicValueLabel->setAlignment(Qt::AlignCenter);
        sfxLabel = new QLabel(SettingsPage);
        sfxLabel->setObjectName("sfxLabel");
        sfxLabel->setGeometry(QRect(50, 180, 300, 25));
        sfxLabel->setStyleSheet(QString::fromUtf8("font-size: 16px; color: #e2e8f0; margin-top: 15px;"));
        sfxSlider = new QSlider(SettingsPage);
        sfxSlider->setObjectName("sfxSlider");
        sfxSlider->setGeometry(QRect(50, 210, 300, 30));
        sfxSlider->setStyleSheet(QString::fromUtf8("QSlider::groove:horizontal { background: #1e293b; height: 8px; border-radius: 4px; } QSlider::handle:horizontal { background: #ea580c; width: 20px; margin: -6px 0; border-radius: 10px; } QSlider::add-page:horizontal { background: #334155; border-radius: 4px; } QSlider::sub-page:horizontal { background: #ea580c; border-radius: 4px; }"));
        sfxSlider->setOrientation(Qt::Horizontal);
        sfxSlider->setMinimum(0);
        sfxSlider->setMaximum(100);
        sfxSlider->setValue(50);
        sfxValueLabel = new QLabel(SettingsPage);
        sfxValueLabel->setObjectName("sfxValueLabel");
        sfxValueLabel->setGeometry(QRect(160, 212, 50, 25));
        sfxValueLabel->setStyleSheet(QString::fromUtf8("font-size: 14px; color: #94a3b8; min-width: 50px;"));
        sfxValueLabel->setAlignment(Qt::AlignCenter);
        diffLabel = new QLabel(SettingsPage);
        diffLabel->setObjectName("diffLabel");
        diffLabel->setGeometry(QRect(50, 260, 300, 25));
        diffLabel->setStyleSheet(QString::fromUtf8("font-size: 16px; color: #e2e8f0; margin-top: 15px;"));
        difficultyCombo = new QComboBox(SettingsPage);
        difficultyCombo->setObjectName("difficultyCombo");
        difficultyCombo->setGeometry(QRect(50, 290, 300, 40));
        difficultyCombo->setStyleSheet(QString::fromUtf8("QComboBox { background: #1e293b; color: #e2e8f0; border: 1px solid #334155; border-radius: 8px; padding: 10px; font-size: 14px; } QComboBox:focus { border: 1px solid #ea580c; }"));
        backBtn = new QPushButton(SettingsPage);
        backBtn->setObjectName("backBtn");
        backBtn->setGeometry(QRect(100, 380, 200, 40));
        backBtn->setStyleSheet(QString::fromUtf8("QPushButton { background: #1e293b; color: white; border-radius: 8px; font-size: 14px; } QPushButton:hover { background: #334155; }"));

        retranslateUi(SettingsPage);

        QMetaObject::connectSlotsByName(SettingsPage);
    } // setupUi

    void retranslateUi(QWidget *SettingsPage)
    {
        titleLabel->setText(QCoreApplication::translate("SettingsPage", "SETTINGS", nullptr));
        musicLabel->setText(QCoreApplication::translate("SettingsPage", "Music Volume", nullptr));
        musicValueLabel->setText(QCoreApplication::translate("SettingsPage", "50%", nullptr));
        sfxLabel->setText(QCoreApplication::translate("SettingsPage", "Sound Effects Volume", nullptr));
        sfxValueLabel->setText(QCoreApplication::translate("SettingsPage", "50%", nullptr));
        diffLabel->setText(QCoreApplication::translate("SettingsPage", "Difficulty", nullptr));
        backBtn->setText(QCoreApplication::translate("SettingsPage", "Back", nullptr));
        (void)SettingsPage;
    } // retranslateUi

};

namespace Ui {
    class SettingsPage: public Ui_SettingsPage {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SETTINGSPAGE_H
