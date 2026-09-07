#pragma once

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFrame>
#include <QScrollArea>
#include <QGraphicsOpacityEffect>
#include <QPropertyAnimation>
#include <QTimer>

// ══════════════════════════════════════════════════════════════
//  introwindow.h  —  Introduction / Splash screen
// ══════════════════════════════════════════════════════════════

class MainWindow;

class IntroWindow : public QWidget {
    Q_OBJECT

public:
    explicit IntroWindow(QWidget* parent = nullptr);

private slots:
    void onStart();
    void fadeIn();

private:
    void setupUI();
    void setupStyles();

    QPushButton* startBtn;
    QGraphicsOpacityEffect* opacityEffect;
};
