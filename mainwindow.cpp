#include "mainwindow.h"
#include "expression.h"
#include "tokenizer.h"
#include "parser.h"
#include "errorcheck.h"
#include "stepbystep.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QFormLayout>
#include <QLabel>
#include <QPushButton>
#include <QTabWidget>
#include <QLineEdit>
#include <QTextEdit>
#include <QSpinBox>
#include <QGroupBox>
#include <QFont>
#include <QApplication>
#include <QMenuBar>
#include <QStatusBar>
#include <sstream>

// ══════════════════════════════════════════════════════════════
//  Helpers — bridge between Qt strings and C++ calc engine
// ══════════════════════════════════════════════════════════════

static QString calcDiff(const QString& exprQ, const QString& wrtQ) {
    std::string expr = exprQ.toStdString();
    std::string wrt  = wrtQ.toStdString();

    ErrorCheck ec = detectErrors(expr);
    if (ec.hasError)
        return "⚠  Error: " + QString::fromStdString(ec.message)
             + "\n💡 Tip: "  + QString::fromStdString(ec.suggestion);

    try {
        NP tree   = parse(expr);
        NP result = simplify(diff(tree, wrt));
        return QString::fromStdString(toString(result));
    } catch (std::exception& e) {
        return "⚠  Parse error: " + QString::fromStdString(e.what());
    }
}

static QString calcStepByStep(const QString& exprQ, const QString& wrtQ) {
    std::string expr = exprQ.toStdString();
    std::string wrt  = wrtQ.toStdString();

    ErrorCheck ec = detectErrors(expr);
    if (ec.hasError)
        return "⚠  Error: " + QString::fromStdString(ec.message)
             + "\n💡 Tip: "  + QString::fromStdString(ec.suggestion);

    try {
        NP tree = parse(expr);
        std::string rule;
        switch (tree->type) {
            case NT::Add: case NT::Sub: rule = "SUM RULE:  (f ± g)' = f' ± g'"; break;
            case NT::Mul: rule = "PRODUCT RULE:  (f·g)' = f'g + fg'"; break;
            case NT::Div: rule = "QUOTIENT RULE:  (f/g)' = (f'g − fg') / g²"; break;
            case NT::Pow: rule = isNum(tree->right)
                ? "POWER RULE:  (f^n)' = n·f^(n−1)·f'"
                : "GENERAL POWER RULE"; break;
            case NT::Sin: case NT::Cos: case NT::Tan:
            case NT::Exp: case NT::Ln: case NT::Log:
                rule = (tree->left && tree->left->type != NT::Var && tree->left->type != NT::Num)
                    ? "CHAIN RULE:  d/dx[f(g)] = f'(g)·g'"
                    : "BASIC RULE"; break;
            default: rule = "BASIC RULE"; break;
        }

        QString out;
        out += "═══════════════════════════════════════\n";
        out += "  STEP-BY-STEP SOLUTION\n";
        out += "═══════════════════════════════════════\n\n";
        out += "  Given:  f(" + wrtQ + ") = " + exprQ + "\n";
        out += "  Find:   d/d" + wrtQ + " [ f(" + wrtQ + ") ]\n\n";
        out += "───────────────────────────────────────\n";
        out += "  STEP 1: Identify Rule\n";
        out += "          → " + QString::fromStdString(rule) + "\n\n";

        int step = 2;

        if (tree->type == NT::Mul) {
            std::string f  = toString(tree->left);
            std::string g  = toString(tree->right);
            std::string fp = toString(simplify(diff(tree->left,  wrt)));
            std::string gp = toString(simplify(diff(tree->right, wrt)));
            out += "  STEP " + QString::number(step++) + ": Identify f and g\n";
            out += "          → f  =  " + QString::fromStdString(f)  + "\n";
            out += "          → g  =  " + QString::fromStdString(g)  + "\n\n";
            out += "  STEP " + QString::number(step++) + ": Differentiate f\n";
            out += "          → f' =  " + QString::fromStdString(fp) + "\n\n";
            out += "  STEP " + QString::number(step++) + ": Differentiate g\n";
            out += "          → g' =  " + QString::fromStdString(gp) + "\n\n";
            out += "  STEP " + QString::number(step++) + ": Apply  f'g + fg'\n";
            out += "          → (" + QString::fromStdString(fp) + ")·(" + QString::fromStdString(g) + ")\n";
            out += "            + (" + QString::fromStdString(f) + ")·(" + QString::fromStdString(gp) + ")\n\n";
        }
        else if (tree->type == NT::Div) {
            std::string f  = toString(tree->left);
            std::string g  = toString(tree->right);
            std::string fp = toString(simplify(diff(tree->left,  wrt)));
            std::string gp = toString(simplify(diff(tree->right, wrt)));
            out += "  STEP " + QString::number(step++) + ": Identify f and g\n";
            out += "          → f  =  " + QString::fromStdString(f)  + "\n";
            out += "          → g  =  " + QString::fromStdString(g)  + "\n\n";
            out += "  STEP " + QString::number(step++) + ": Differentiate f  →  f' = " + QString::fromStdString(fp) + "\n\n";
            out += "  STEP " + QString::number(step++) + ": Differentiate g  →  g' = " + QString::fromStdString(gp) + "\n\n";
            out += "  STEP " + QString::number(step++) + ": Numerator:   f'g − fg'\n";
            out += "          → (" + QString::fromStdString(fp) + ")·(" + QString::fromStdString(g) + ") − ("
                + QString::fromStdString(f) + ")·(" + QString::fromStdString(gp) + ")\n";
            out += "          Denominator: (" + QString::fromStdString(g) + ")²\n\n";
        }
        else if (tree->type == NT::Pow && isNum(tree->right)) {
            double c = tree->right->value;
            std::string f  = toString(tree->left);
            std::string fp = toString(simplify(diff(tree->left, wrt)));
            out += "  STEP " + QString::number(step++) + ": f = " + QString::fromStdString(f)
                + ",  n = " + QString::number(c) + "\n\n";
            out += "  STEP " + QString::number(step++) + ": f' = " + QString::fromStdString(fp) + "\n\n";
            out += "  STEP " + QString::number(step++) + ": Apply  n·f^(n−1)·f'\n";
            out += "          → " + QString::number(c) + "·(" + QString::fromStdString(f)
                + ")^" + QString::number(c - 1) + "·(" + QString::fromStdString(fp) + ")\n\n";
        }
        else if (tree->type == NT::Add || tree->type == NT::Sub) {
            std::string f  = toString(tree->left);
            std::string g  = toString(tree->right);
            std::string fp = toString(simplify(diff(tree->left,  wrt)));
            std::string gp = toString(simplify(diff(tree->right, wrt)));
            out += "  STEP " + QString::number(step++) + ": Differentiate left term\n";
            out += "          → f  =  " + QString::fromStdString(f)  + "\n";
            out += "          → f' =  " + QString::fromStdString(fp) + "\n\n";
            out += "  STEP " + QString::number(step++) + ": Differentiate right term\n";
            out += "          → g  =  " + QString::fromStdString(g)  + "\n";
            out += "          → g' =  " + QString::fromStdString(gp) + "\n\n";
            out += "  STEP " + QString::number(step++) + ": Combine\n\n";
        }
        else {
            // Chain / basic
            std::string inner = toString(tree->left);
            std::string ip    = toString(simplify(diff(tree->left, wrt)));
            std::string outerD;
            switch (tree->type) {
                case NT::Sin:  outerD = "cos(" + inner + ")"; break;
                case NT::Cos:  outerD = "-sin(" + inner + ")"; break;
                case NT::Tan:  outerD = "1/cos²(" + inner + ")"; break;
                case NT::Exp:  outerD = "exp(" + inner + ")"; break;
                case NT::Ln:   outerD = "1/(" + inner + ")"; break;
                default:       outerD = "f'(" + inner + ")"; break;
            }
            out += "  STEP " + QString::number(step++) + ": Outer derivative\n";
            out += "          → d/d" + wrtQ + "[outer] = " + QString::fromStdString(outerD) + "\n\n";
            out += "  STEP " + QString::number(step++) + ": Inner derivative\n";
            out += "          → d/d" + wrtQ + "[" + QString::fromStdString(inner) + "] = "
                + QString::fromStdString(ip) + "\n\n";
            out += "  STEP " + QString::number(step++) + ": Multiply (chain rule)\n\n";
        }

        NP finalResult = simplify(diff(tree, wrt));
        out += "───────────────────────────────────────\n";
        out += "  ✓ FINAL ANSWER:\n\n";
        out += "     f'(" + wrtQ + ")  =  " + QString::fromStdString(toString(finalResult)) + "\n";
        out += "═══════════════════════════════════════\n";
        return out;

    } catch (std::exception& e) {
        return "⚠  Error: " + QString::fromStdString(e.what());
    }
}

static QString calcHigherOrder(const QString& exprQ, const QString& wrtQ, int order) {
    std::string expr = exprQ.toStdString();
    std::string wrt  = wrtQ.toStdString();

    ErrorCheck ec = detectErrors(expr);
    if (ec.hasError)
        return "⚠  Error: " + QString::fromStdString(ec.message);

    try {
        NP tree = parse(expr);
        QString out;
        out += "  f(" + wrtQ + ")  =  " + exprQ + "\n\n";
        for (int i = 1; i <= order; i++) {
            tree = simplify(diff(tree, wrt));
            QString ord;
            if      (i == 1) ord = "f'";
            else if (i == 2) ord = "f''";
            else if (i == 3) ord = "f'''";
            else             ord = "f^(" + QString::number(i) + ")";
            out += "  " + ord + "(" + wrtQ + ")  =  " + QString::fromStdString(toString(tree)) + "\n";
        }
        return out;
    } catch (std::exception& e) {
        return "⚠  Error: " + QString::fromStdString(e.what());
    }
}

static QString calcPartial(const QString& exprQ, const QString& wrtQ) {
    std::string expr = exprQ.toStdString();
    std::string wrt  = wrtQ.toStdString();

    ErrorCheck ec = detectErrors(expr);
    if (ec.hasError)
        return "⚠  Error: " + QString::fromStdString(ec.message);

    try {
        NP tree   = parse(expr);
        NP result = simplify(diff(tree, wrt));
        QString out;
        out += "  f(x,y,...)   =  " + exprQ + "\n\n";
        out += "  ∂f/∂" + wrtQ + "  =  " + QString::fromStdString(toString(result)) + "\n";
        return out;
    } catch (std::exception& e) {
        return "⚠  Error: " + QString::fromStdString(e.what());
    }
}

static QString calcEvaluate(const QString& exprQ, const QString& wrtQ, const QString& valsQ) {
    std::string expr = exprQ.toStdString();
    std::string wrt  = wrtQ.toStdString();

    ErrorCheck ec = detectErrors(expr);
    if (ec.hasError)
        return "⚠  Error: " + QString::fromStdString(ec.message);

    try {
        NP tree   = parse(expr);
        NP deriv  = simplify(diff(tree, wrt));
        QString derivStr = QString::fromStdString(toString(deriv));

        // Parse values like "x=2, y=3"
        VarMap vars;
        QStringList parts = valsQ.split(',', Qt::SkipEmptyParts);
        for (auto& part : parts) {
            auto kv = part.trimmed().split('=');
            if (kv.size() == 2) {
                vars[kv[0].trimmed().toStdString()] = kv[1].trimmed().toDouble();
            }
        }

        double val = evaluate(deriv, vars);
        QString out;
        out += "  f(" + wrtQ + ")    =  " + exprQ + "\n";
        out += "  f'(" + wrtQ + ")   =  " + derivStr + "\n\n";
        out += "  Values:   " + valsQ + "\n\n";
        out += "  ✓ Result  =  " + QString::number(val, 'g', 10) + "\n";
        return out;
    } catch (std::exception& e) {
        return "⚠  Error: " + QString::fromStdString(e.what());
    }
}

// ══════════════════════════════════════════════════════════════
//  UI Helpers
// ══════════════════════════════════════════════════════════════

static QGroupBox* makeGroup(const QString& title) {
    auto* g = new QGroupBox(title);
    g->setStyleSheet(
        "QGroupBox { font-weight: bold; font-size: 13px; color: #1F4E79;"
        "  border: 2px solid #2E75B6; border-radius: 6px; margin-top: 10px; padding: 8px; }"
        "QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 4px; }"
    );
    return g;
}

static QLineEdit* makeInput(const QString& placeholder) {
    auto* e = new QLineEdit;
    e->setPlaceholderText(placeholder);
    e->setMinimumHeight(34);
    e->setStyleSheet(
        "QLineEdit { border: 1.5px solid #AAAAAA; border-radius: 5px;"
        "  padding: 4px 8px; font-size: 14px; font-family: 'Courier New'; }"
        "QLineEdit:focus { border-color: #2E75B6; }"
    );
    return e;
}

static QPushButton* makeButton(const QString& label, const QString& color = "#2E75B6") {
    auto* b = new QPushButton(label);
    b->setMinimumHeight(36);
    b->setCursor(Qt::PointingHandCursor);
    b->setStyleSheet(QString(
        "QPushButton { background: %1; color: white; border: none; border-radius: 6px;"
        "  font-size: 13px; font-weight: bold; padding: 6px 18px; }"
        "QPushButton:hover { background: #1F5F9E; }"
        "QPushButton:pressed { background: #154070; }"
    ).arg(color));
    return b;
}

static QTextEdit* makeOutput() {
    auto* t = new QTextEdit;
    t->setReadOnly(true);
    t->setMinimumHeight(180);
    t->setStyleSheet(
        "QTextEdit { background: #F8F8F8; border: 1.5px solid #CCCCCC; border-radius: 5px;"
        "  font-family: 'Courier New'; font-size: 13px; padding: 8px; color: #1A1A1A; }"
    );
    return t;
}

static QLabel* makeLabel(const QString& text) {
    auto* l = new QLabel(text);
    l->setStyleSheet("QLabel { font-size: 12px; color: #333333; font-weight: bold; }");
    return l;
}

// ══════════════════════════════════════════════════════════════
//  MainWindow
// ══════════════════════════════════════════════════════════════

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle("🧮  Symbolic Differentiation Calculator");
    setMinimumSize(680, 560);
    resize(760, 620);
    setupStyles();
    setupUI();
}

void MainWindow::setupStyles() {
    setStyleSheet(
        "QMainWindow { background: #F0F4F8; }"
        "QTabWidget::pane { border: 2px solid #2E75B6; border-radius: 6px; background: white; }"
        "QTabBar::tab { background: #D6E4F0; color: #1F4E79; font-weight: bold; font-size: 12px;"
        "  padding: 8px 16px; border-top-left-radius: 5px; border-top-right-radius: 5px;"
        "  margin-right: 2px; }"
        "QTabBar::tab:selected { background: #2E75B6; color: white; }"
        "QTabBar::tab:hover { background: #B0CCE4; }"
        "QStatusBar { background: #1F4E79; color: white; font-size: 11px; }"
    );
}

void MainWindow::setupUI() {
    // ── Header ──────────────────────────────────────────────
    auto* central = new QWidget(this);
    setCentralWidget(central);
    auto* mainLayout = new QVBoxLayout(central);
    mainLayout->setSpacing(10);
    mainLayout->setContentsMargins(12, 12, 12, 12);

    // Title bar
    auto* titleBar = new QWidget;
    titleBar->setStyleSheet("background: #1F4E79; border-radius: 8px;");
    auto* titleLayout = new QHBoxLayout(titleBar);
    auto* titleLabel = new QLabel("🧮  Symbolic Differentiation Calculator");
    titleLabel->setStyleSheet("color: white; font-size: 18px; font-weight: bold; padding: 8px;");
    auto* subtitleLabel = new QLabel("C++ powered · All 5 features");
    subtitleLabel->setStyleSheet("color: #ADD8F7; font-size: 12px; padding: 8px;");
    titleLayout->addWidget(titleLabel);
    titleLayout->addStretch();
    titleLayout->addWidget(subtitleLabel);
    mainLayout->addWidget(titleBar);

    // Tip bar
    auto* tipBar = new QLabel(
        "  💡  Tip:  Use * for multiply  (3*x not 3x)  |  sin(x) not sinx  |  x^2 not x2"
    );
    tipBar->setStyleSheet(
        "background: #EEF6FF; border: 1px solid #AED6F1; border-radius: 5px;"
        "color: #1F4E79; font-size: 11px; padding: 5px 10px;"
    );
    mainLayout->addWidget(tipBar);

    // ── Tabs ────────────────────────────────────────────────
    tabWidget = new QTabWidget;
    mainLayout->addWidget(tabWidget);

    auto* tab1 = new QWidget; setupTab1(tab1);
    auto* tab2 = new QWidget; setupTab2(tab2);
    auto* tab3 = new QWidget; setupTab3(tab3);
    auto* tab4 = new QWidget; setupTab4(tab4);
    auto* tab5 = new QWidget; setupTab5(tab5);

    tabWidget->addTab(tab1, "  d/dx  Differentiate  ");
    tabWidget->addTab(tab2, "  📋  Step-by-Step  ");
    tabWidget->addTab(tab3, "  f''  Higher Order  ");
    tabWidget->addTab(tab4, "  ∂f/∂x  Partial  ");
    tabWidget->addTab(tab5, "  =  Evaluate  ");

    statusBar()->showMessage("  Ready  |  Enter expression and click button  |  All calculus rules supported");
}

// ── Tab 1: Basic Differentiate ────────────────────────────────
void MainWindow::setupTab1(QWidget* tab) {
    auto* layout = new QVBoxLayout(tab);
    layout->setSpacing(10);
    layout->setContentsMargins(16, 16, 16, 16);

    auto* inputGroup = makeGroup("Input");
    auto* inputLayout = new QFormLayout(inputGroup);
    inputLayout->setSpacing(10);

    t1Expr = makeInput("e.g.  sin(x) * cos(x)   or   x^3 + 2*x");
    t1Var  = makeInput("e.g.  x");
    t1Var->setMaximumWidth(120);
    t1Var->setText("x");

    inputLayout->addRow(makeLabel("Expression f(x):"), t1Expr);
    inputLayout->addRow(makeLabel("Variable:"), t1Var);
    layout->addWidget(inputGroup);

    auto* btnRow = new QHBoxLayout;
    auto* btn = makeButton("   Differentiate   →");
    auto* clr = makeButton("Clear", "#888888");
    clr->setMaximumWidth(80);
    btnRow->addWidget(btn);
    btnRow->addWidget(clr);
    btnRow->addStretch();
    layout->addLayout(btnRow);

    auto* outGroup = makeGroup("Result  —  f'(x)");
    auto* outLayout = new QVBoxLayout(outGroup);
    t1Result = makeOutput();
    outLayout->addWidget(t1Result);
    layout->addWidget(outGroup);

    connect(btn, &QPushButton::clicked, this, &MainWindow::onDifferentiate);
    connect(clr, &QPushButton::clicked, [this]{ t1Expr->clear(); t1Result->clear(); });
    connect(t1Expr, &QLineEdit::returnPressed, this, &MainWindow::onDifferentiate);
}

// ── Tab 2: Step by Step ───────────────────────────────────────
void MainWindow::setupTab2(QWidget* tab) {
    auto* layout = new QVBoxLayout(tab);
    layout->setSpacing(10);
    layout->setContentsMargins(16, 16, 16, 16);

    auto* inputGroup = makeGroup("Input");
    auto* inputLayout = new QFormLayout(inputGroup);
    inputLayout->setSpacing(10);

    t2Expr = makeInput("e.g.  x^3   or   sin(x)/cos(x)   or   exp(x^2)");
    t2Var  = makeInput("e.g.  x");
    t2Var->setMaximumWidth(120);
    t2Var->setText("x");

    inputLayout->addRow(makeLabel("Expression f(x):"), t2Expr);
    inputLayout->addRow(makeLabel("Variable:"), t2Var);
    layout->addWidget(inputGroup);

    auto* btnRow = new QHBoxLayout;
    auto* btn = makeButton("   Show Step-by-Step   →");
    auto* clr = makeButton("Clear", "#888888");
    clr->setMaximumWidth(80);
    btnRow->addWidget(btn);
    btnRow->addWidget(clr);
    btnRow->addStretch();
    layout->addLayout(btnRow);

    auto* outGroup = makeGroup("Step-by-Step Solution");
    auto* outLayout = new QVBoxLayout(outGroup);
    t2Result = makeOutput();
    t2Result->setMinimumHeight(260);
    outLayout->addWidget(t2Result);
    layout->addWidget(outGroup);

    connect(btn, &QPushButton::clicked, this, &MainWindow::onStepByStep);
    connect(clr, &QPushButton::clicked, [this]{ t2Expr->clear(); t2Result->clear(); });
    connect(t2Expr, &QLineEdit::returnPressed, this, &MainWindow::onStepByStep);
}

// ── Tab 3: Higher Order ───────────────────────────────────────
void MainWindow::setupTab3(QWidget* tab) {
    auto* layout = new QVBoxLayout(tab);
    layout->setSpacing(10);
    layout->setContentsMargins(16, 16, 16, 16);

    auto* inputGroup = makeGroup("Input");
    auto* inputLayout = new QFormLayout(inputGroup);
    inputLayout->setSpacing(10);

    t3Expr  = makeInput("e.g.  sin(x)   or   x^5   or   exp(x)");
    t3Var   = makeInput("e.g.  x");
    t3Var->setMaximumWidth(120);
    t3Var->setText("x");
    t3Order = new QSpinBox;
    t3Order->setMinimum(1);
    t3Order->setMaximum(10);
    t3Order->setValue(2);
    t3Order->setMaximumWidth(80);
    t3Order->setStyleSheet(
        "QSpinBox { border: 1.5px solid #AAAAAA; border-radius: 5px;"
        "  padding: 4px 8px; font-size: 13px; min-height: 30px; }"
    );

    inputLayout->addRow(makeLabel("Expression f(x):"), t3Expr);
    inputLayout->addRow(makeLabel("Variable:"), t3Var);
    inputLayout->addRow(makeLabel("Order (n):"), t3Order);
    layout->addWidget(inputGroup);

    // Order hint
    auto* hint = new QLabel("  Order 2 = f''    Order 3 = f'''    Order 4 = f'''' ...");
    hint->setStyleSheet("color: #666666; font-size: 11px; font-style: italic;");
    layout->addWidget(hint);

    auto* btnRow = new QHBoxLayout;
    auto* btn = makeButton("   Compute   →");
    auto* clr = makeButton("Clear", "#888888");
    clr->setMaximumWidth(80);
    btnRow->addWidget(btn);
    btnRow->addWidget(clr);
    btnRow->addStretch();
    layout->addLayout(btnRow);

    auto* outGroup = makeGroup("Result  —  All derivatives up to order n");
    auto* outLayout = new QVBoxLayout(outGroup);
    t3Result = makeOutput();
    outLayout->addWidget(t3Result);
    layout->addWidget(outGroup);

    connect(btn, &QPushButton::clicked, this, &MainWindow::onHigherOrder);
    connect(clr, &QPushButton::clicked, [this]{ t3Expr->clear(); t3Result->clear(); });
    connect(t3Expr, &QLineEdit::returnPressed, this, &MainWindow::onHigherOrder);
}

// ── Tab 4: Partial Derivative ─────────────────────────────────
void MainWindow::setupTab4(QWidget* tab) {
    auto* layout = new QVBoxLayout(tab);
    layout->setSpacing(10);
    layout->setContentsMargins(16, 16, 16, 16);

    auto* inputGroup = makeGroup("Input");
    auto* inputLayout = new QFormLayout(inputGroup);
    inputLayout->setSpacing(10);

    t4Expr = makeInput("e.g.  x^2*y + sin(x*y)   or   x^3 + y^2 + z");
    t4Var  = makeInput("e.g.  x  or  y  or  z");
    t4Var->setMaximumWidth(120);
    t4Var->setText("x");

    inputLayout->addRow(makeLabel("Expression f(x,y,...):"), t4Expr);
    inputLayout->addRow(makeLabel("Differentiate w.r.t.:"), t4Var);
    layout->addWidget(inputGroup);

    auto* hint = new QLabel("  Other variables are treated as constants during differentiation.");
    hint->setStyleSheet("color: #666666; font-size: 11px; font-style: italic;");
    layout->addWidget(hint);

    auto* btnRow = new QHBoxLayout;
    auto* btn = makeButton("   Compute Partial   →");
    auto* clr = makeButton("Clear", "#888888");
    clr->setMaximumWidth(80);
    btnRow->addWidget(btn);
    btnRow->addWidget(clr);
    btnRow->addStretch();
    layout->addLayout(btnRow);

    auto* outGroup = makeGroup("Result  —  ∂f/∂x");
    auto* outLayout = new QVBoxLayout(outGroup);
    t4Result = makeOutput();
    outLayout->addWidget(t4Result);
    layout->addWidget(outGroup);

    connect(btn, &QPushButton::clicked, this, &MainWindow::onPartial);
    connect(clr, &QPushButton::clicked, [this]{ t4Expr->clear(); t4Result->clear(); });
    connect(t4Expr, &QLineEdit::returnPressed, this, &MainWindow::onPartial);
}

// ── Tab 5: Evaluate ───────────────────────────────────────────
void MainWindow::setupTab5(QWidget* tab) {
    auto* layout = new QVBoxLayout(tab);
    layout->setSpacing(10);
    layout->setContentsMargins(16, 16, 16, 16);

    auto* inputGroup = makeGroup("Input");
    auto* inputLayout = new QFormLayout(inputGroup);
    inputLayout->setSpacing(10);

    t5Expr = makeInput("e.g.  x^3 + 2*x");
    t5Var  = makeInput("e.g.  x");
    t5Var->setMaximumWidth(120);
    t5Var->setText("x");
    t5Vals = makeInput("e.g.  x=2   or   x=3.14, y=2");

    inputLayout->addRow(makeLabel("Expression f(x):"), t5Expr);
    inputLayout->addRow(makeLabel("Variable:"), t5Var);
    inputLayout->addRow(makeLabel("Values (name=value):"), t5Vals);
    layout->addWidget(inputGroup);

    auto* hint = new QLabel("  Computes f'(x) symbolically, then substitutes your values.");
    hint->setStyleSheet("color: #666666; font-size: 11px; font-style: italic;");
    layout->addWidget(hint);

    auto* btnRow = new QHBoxLayout;
    auto* btn = makeButton("   Evaluate   →");
    auto* clr = makeButton("Clear", "#888888");
    clr->setMaximumWidth(80);
    btnRow->addWidget(btn);
    btnRow->addWidget(clr);
    btnRow->addStretch();
    layout->addLayout(btnRow);

    auto* outGroup = makeGroup("Result");
    auto* outLayout = new QVBoxLayout(outGroup);
    t5Result = makeOutput();
    outLayout->addWidget(t5Result);
    layout->addWidget(outGroup);

    connect(btn, &QPushButton::clicked, this, &MainWindow::onEvaluate);
    connect(clr, &QPushButton::clicked, [this]{ t5Expr->clear(); t5Vals->clear(); t5Result->clear(); });
    connect(t5Expr, &QLineEdit::returnPressed, this, &MainWindow::onEvaluate);
}

// ══════════════════════════════════════════════════════════════
//  Slots
// ══════════════════════════════════════════════════════════════

void MainWindow::onDifferentiate() {
    QString expr = t1Expr->text().trimmed();
    QString wrt  = t1Var->text().trimmed();
    if (expr.isEmpty()) { t1Result->setText("⚠  Please enter an expression."); return; }
    if (wrt.isEmpty())  wrt = "x";
    QString result = calcDiff(expr, wrt);
    t1Result->setText("  f(" + wrt + ")   =  " + expr + "\n\n  f'(" + wrt + ")  =  " + result);
    statusBar()->showMessage("  ✓ Done  |  f'(" + wrt + ") computed");
}

void MainWindow::onStepByStep() {
    QString expr = t2Expr->text().trimmed();
    QString wrt  = t2Var->text().trimmed();
    if (expr.isEmpty()) { t2Result->setText("⚠  Please enter an expression."); return; }
    if (wrt.isEmpty())  wrt = "x";
    t2Result->setText(calcStepByStep(expr, wrt));
    statusBar()->showMessage("  ✓ Done  |  Step-by-step shown");
}

void MainWindow::onHigherOrder() {
    QString expr  = t3Expr->text().trimmed();
    QString wrt   = t3Var->text().trimmed();
    int     order = t3Order->value();
    if (expr.isEmpty()) { t3Result->setText("⚠  Please enter an expression."); return; }
    if (wrt.isEmpty())  wrt = "x";
    t3Result->setText(calcHigherOrder(expr, wrt, order));
    statusBar()->showMessage("  ✓ Done  |  Order " + QString::number(order) + " derivative computed");
}

void MainWindow::onPartial() {
    QString expr = t4Expr->text().trimmed();
    QString wrt  = t4Var->text().trimmed();
    if (expr.isEmpty()) { t4Result->setText("⚠  Please enter an expression."); return; }
    if (wrt.isEmpty())  wrt = "x";
    t4Result->setText(calcPartial(expr, wrt));
    statusBar()->showMessage("  ✓ Done  |  ∂f/∂" + wrt + " computed");
}

void MainWindow::onEvaluate() {
    QString expr = t5Expr->text().trimmed();
    QString wrt  = t5Var->text().trimmed();
    QString vals = t5Vals->text().trimmed();
    if (expr.isEmpty()) { t5Result->setText("⚠  Please enter an expression."); return; }
    if (wrt.isEmpty())  wrt = "x";
    t5Result->setText(calcEvaluate(expr, wrt, vals));
    statusBar()->showMessage("  ✓ Done  |  Evaluation complete");
}

void MainWindow::onClear() {
    t1Expr->clear(); t1Result->clear();
    t2Expr->clear(); t2Result->clear();
    t3Expr->clear(); t3Result->clear();
    t4Expr->clear(); t4Result->clear();
    t5Expr->clear(); t5Vals->clear(); t5Result->clear();
}
