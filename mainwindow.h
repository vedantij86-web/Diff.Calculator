#pragma once

#include <QMainWindow>
#include <QLineEdit>
#include <QTextEdit>
#include <QPushButton>
#include <QTabWidget>
#include <QLabel>
#include <QSpinBox>
#include <QGroupBox>
#include <QComboBox>

// ══════════════════════════════════════════════════════════════
//  mainwindow.h  —  Qt main window for Symbolic Diff Calculator
// ══════════════════════════════════════════════════════════════

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() = default;

private slots:
    // Tab 1 — Basic differentiation
    void onDifferentiate();

    // Tab 2 — Step-by-step
    void onStepByStep();

    // Tab 3 — Higher order
    void onHigherOrder();

    // Tab 4 — Partial derivative
    void onPartial();

    // Tab 5 — Evaluate at point
    void onEvaluate();

    // Clear buttons
    void onClear();

private:
    void setupUI();
    void setupStyles();
    void setupTab1(QWidget* tab);
    void setupTab2(QWidget* tab);
    void setupTab3(QWidget* tab);
    void setupTab4(QWidget* tab);
    void setupTab5(QWidget* tab);

    QString runCalc(const QString& expr, const QString& wrt);
    QString runStepByStep(const QString& expr, const QString& wrt);
    QString runHigherOrder(const QString& expr, const QString& wrt, int order);
    QString runPartial(const QString& expr, const QString& wrt);
    QString runEvaluate(const QString& expr, const QString& wrt, const QString& vals);

    // ── UI elements ──────────────────────────────────────────
    QTabWidget* tabWidget;

    // Tab 1 — Basic
    QLineEdit*  t1Expr;
    QLineEdit*  t1Var;
    QTextEdit*  t1Result;

    // Tab 2 — Step by step
    QLineEdit*  t2Expr;
    QLineEdit*  t2Var;
    QTextEdit*  t2Result;

    // Tab 3 — Higher order
    QLineEdit*  t3Expr;
    QLineEdit*  t3Var;
    QSpinBox*   t3Order;
    QTextEdit*  t3Result;

    // Tab 4 — Partial
    QLineEdit*  t4Expr;
    QLineEdit*  t4Var;
    QTextEdit*  t4Result;

    // Tab 5 — Evaluate
    QLineEdit*  t5Expr;
    QLineEdit*  t5Var;
    QLineEdit*  t5Vals;
    QTextEdit*  t5Result;
};
