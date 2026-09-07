#include "introwindow.h"
#include "mainwindow.h"

#include <QApplication>
#include <QScreen>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QFrame>
#include <QGraphicsOpacityEffect>
#include <QPropertyAnimation>
#include <QTimer>
#include <QScrollArea>
#include <QPainter>
#include <QPainterPath>

// ══════════════════════════════════════════════════════════════
//  IntroWindow — Dark Gold theme, full screen, impressive
// ══════════════════════════════════════════════════════════════

IntroWindow::IntroWindow(QWidget* parent) : QWidget(parent) {
    setWindowTitle("Symbolic Differentiation Calculator");
    showMaximized();
    setupStyles();
    setupUI();

    opacityEffect = new QGraphicsOpacityEffect(this);
    opacityEffect->setOpacity(0.0);
    setGraphicsEffect(opacityEffect);
    QTimer::singleShot(100, this, &IntroWindow::fadeIn);
}

void IntroWindow::fadeIn() {
    auto* anim = new QPropertyAnimation(opacityEffect, "opacity");
    anim->setDuration(800);
    anim->setStartValue(0.0);
    anim->setEndValue(1.0);
    anim->setEasingCurve(QEasingCurve::OutCubic);
    anim->start(QAbstractAnimation::DeleteWhenStopped);
}

void IntroWindow::setupStyles() {
    setStyleSheet(R"(
        QWidget#bg {
            background-color: #0A0A0A;
        }
        QScrollArea {
            border: none;
            background: #0A0A0A;
        }
        QScrollBar:vertical {
            width: 5px;
            background: #111111;
        }
        QScrollBar::handle:vertical {
            background: #C9A84C;
            border-radius: 2px;
        }

        /* Title */
        #mainTitle {
            color: #F8F6F1;
            font-size: 38px;
            font-weight: bold;
        }
        #titleAccent {
            color: #C9A84C;
            font-size: 38px;
            font-weight: bold;
        }
        #tagLabel {
            color: #C9A84C;
            font-size: 11px;
            font-weight: bold;
            letter-spacing: 2px;
        }
        #subtitleLabel {
            color: #6B6B6B;
            font-size: 13px;
            letter-spacing: 2px;
        }
        #descLabel {
            color: #888888;
            font-size: 13px;
            line-height: 1.8;
        }

        /* Section heads */
        #sectionHead {
            color: #C9A84C;
            font-size: 10px;
            font-weight: bold;
            letter-spacing: 3px;
        }

        /* Feature items */
        #featText {
            color: #AAAAAA;
            font-size: 12px;
        }

        /* Formula card */
        #fcard {
            background: rgba(255,255,255,0.03);
            border: 1px solid rgba(255,255,255,0.07);
            border-radius: 10px;
        }
        #fcardRule {
            color: rgba(201,168,76,0.7);
            font-size: 9px;
            font-weight: bold;
            letter-spacing: 1px;
        }
        #fcardFormula {
            color: #F8F6F1;
            font-size: 14px;
        }

        /* Demo card */
        #demoCard {
            background: rgba(255,255,255,0.03);
            border: 1px solid rgba(255,255,255,0.08);
            border-radius: 16px;
        }
        #demoHeader {
            background: rgba(255,255,255,0.04);
            border-bottom: 1px solid rgba(255,255,255,0.06);
            border-radius: 16px 16px 0 0;
        }
        #demoHeaderText {
            color: rgba(255,255,255,0.25);
            font-size: 10px;
        }
        #demoInput  { color: #888888; font-size: 12px; }
        #demoResult { color: #C9A84C; font-size: 12px; font-weight: bold; }
        #demoRule   {
            color: rgba(201,168,76,0.6);
            font-size: 9px;
            font-weight: bold;
            letter-spacing: 1px;
            background: rgba(201,168,76,0.08);
            border: 1px solid rgba(201,168,76,0.15);
            border-radius: 4px;
            padding: 1px 6px;
        }

        /* Info cards */
        #infoCard {
            background: rgba(255,255,255,0.02);
            border: 1px solid rgba(255,255,255,0.06);
            border-radius: 12px;
        }
        #infoHead {
            color: rgba(201,168,76,0.7);
            font-size: 10px;
            font-weight: bold;
            letter-spacing: 2px;
        }
        #memberName {
            color: rgba(248,246,241,0.8);
            font-size: 13px;
        }
        #guideName {
            color: #F8F6F1;
            font-size: 15px;
            font-weight: bold;
        }
        #guideDept {
            color: #666666;
            font-size: 11px;
        }
        #acadYear {
            color: #C9A84C;
            font-size: 26px;
            font-weight: bold;
        }
        #acadDetail {
            color: #555555;
            font-size: 11px;
        }

        /* Start button */
        #startBtn {
            background: #C9A84C;
            color: #0A0A0A;
            font-size: 15px;
            font-weight: bold;
            border: none;
            border-radius: 10px;
            padding: 16px 60px;
            letter-spacing: 1px;
        }
        #startBtn:hover { background: #E8C96A; }
        #startBtn:pressed { background: #A88835; }

        /* Version */
        #versionLabel {
            color: #2A2A2A;
            font-size: 10px;
        }
    )");
}

// ── Helper: make a horizontal divider ────────────────────────
static QFrame* makeDivider(const QString& color = "rgba(255,255,255,0.06)") {
    auto* f = new QFrame;
    f->setFixedHeight(1);
    f->setStyleSheet(QString("background: %1;").arg(color));
    return f;
}

// ── Helper: make tag pill ─────────────────────────────────────
static QLabel* makeTag(const QString& text) {
    auto* l = new QLabel(text);
    l->setObjectName("tagLabel");
    l->setStyleSheet(
        "color:#C9A84C; font-size:11px; font-weight:bold; letter-spacing:2px;"
        "background:rgba(201,168,76,0.1); border:1px solid rgba(201,168,76,0.25);"
        "border-radius:12px; padding:4px 14px;"
    );
    return l;
}

void IntroWindow::setupUI() {
    auto* bg = new QWidget;
    bg->setObjectName("bg");
    bg->setStyleSheet("background:#0A0A0A;");

    auto* scroll = new QScrollArea(this);
    scroll->setWidget(bg);
    scroll->setWidgetResizable(true);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    scroll->setStyleSheet("border:none; background:#0A0A0A;");

    auto* outerL = new QVBoxLayout(this);
    outerL->setContentsMargins(0,0,0,0);
    outerL->addWidget(scroll);

    auto* root = new QVBoxLayout(bg);
    root->setContentsMargins(80, 56, 80, 40);
    root->setSpacing(0);

    // ════════════════════════════════════════════════════════
    // HERO ROW
    // ════════════════════════════════════════════════════════
    auto* heroRow = new QHBoxLayout;
    heroRow->setSpacing(60);
    heroRow->setAlignment(Qt::AlignTop);

    // ── LEFT ─────────────────────────────────────────────────
    auto* leftCol = new QVBoxLayout;
    leftCol->setSpacing(0);
    leftCol->setAlignment(Qt::AlignTop);

    // Tag
    auto* tagRow = new QHBoxLayout;
    tagRow->setAlignment(Qt::AlignLeft);
    tagRow->addWidget(makeTag("● Mini Project I  ·  Group A21"));
    tagRow->addStretch();
    leftCol->addLayout(tagRow);
    leftCol->addSpacing(20);

    // Title
    auto* t1 = new QLabel("Symbolic");
    t1->setObjectName("mainTitle");
    t1->setStyleSheet("color:#F8F6F1; font-size:40px; font-weight:bold;");
    leftCol->addWidget(t1);

    auto* t2 = new QLabel("Differentiation");
    t2->setStyleSheet("color:#C9A84C; font-size:40px; font-weight:bold; font-style:italic;");
    leftCol->addWidget(t2);

    auto* t3 = new QLabel("Calculator");
    t3->setStyleSheet("color:#F8F6F1; font-size:40px; font-weight:bold;");
    leftCol->addWidget(t3);
    leftCol->addSpacing(10);

    auto* subL = new QLabel("C++17  ·  OOP Architecture  ·  11 Modules");
    subL->setObjectName("subtitleLabel");
    leftCol->addWidget(subL);
    leftCol->addSpacing(18);

    auto* desc = new QLabel(
        "A symbolic math engine that computes exact algebraic\n"
        "derivatives — not approximations. Built on a recursive-\n"
        "descent parser and Abstract Syntax Tree, applying\n"
        "every calculus rule with precision."
    );
    desc->setObjectName("descLabel");
    leftCol->addWidget(desc);
    leftCol->addSpacing(24);

    // Features
    struct Feat { QString icon; QString text; };
    QList<Feat> feats = {
        {"∂",  "Symbolic differentiation — exact algebraic output"},
        {"≡",  "Step-by-step solutions with rule identification"},
        {"f″", "Higher-order derivatives up to any order n"},
        {"∂²", "Partial derivatives for multi-variable expressions"},
        {"=",  "Numeric evaluation of f′(x) at any given point"},
    };
    for (auto& f : feats) {
        auto* row = new QHBoxLayout;
        row->setSpacing(12);
        row->setAlignment(Qt::AlignLeft);

        auto* ico = new QLabel(f.icon);
        ico->setFixedSize(32, 32);
        ico->setAlignment(Qt::AlignCenter);
        ico->setStyleSheet(
            "background:rgba(201,168,76,0.1);"
            "border:1px solid rgba(201,168,76,0.2);"
            "border-radius:8px; color:#C9A84C; font-size:14px; font-weight:bold;"
        );
        row->addWidget(ico);

        auto* txt = new QLabel(f.text);
        txt->setObjectName("featText");
        row->addWidget(txt);
        row->addStretch();
        leftCol->addLayout(row);
        leftCol->addSpacing(6);
    }
    leftCol->addSpacing(28);

    // Start button
    auto* btnRow = new QHBoxLayout;
    btnRow->setAlignment(Qt::AlignLeft);
    startBtn = new QPushButton("▶   Launch Calculator");
    startBtn->setObjectName("startBtn");
    startBtn->setMinimumWidth(240);
    startBtn->setCursor(Qt::PointingHandCursor);
    connect(startBtn, &QPushButton::clicked, this, &IntroWindow::onStart);
    btnRow->addWidget(startBtn);
    btnRow->addStretch();
    leftCol->addLayout(btnRow);

    heroRow->addLayout(leftCol, 1);

    // ── RIGHT: Demo card ─────────────────────────────────────
    auto* rightCol = new QVBoxLayout;
    rightCol->setAlignment(Qt::AlignTop);

    auto* demoCard = new QFrame;
    demoCard->setObjectName("demoCard");
    demoCard->setMinimumWidth(380);

    auto* demoL = new QVBoxLayout(demoCard);
    demoL->setContentsMargins(0, 0, 0, 0);
    demoL->setSpacing(0);

    // Card header
    auto* demoHdr = new QWidget;
    demoHdr->setObjectName("demoHeader");
    demoHdr->setStyleSheet(
        "background:rgba(255,255,255,0.04);"
        "border-bottom:1px solid rgba(255,255,255,0.06);"
        "border-radius:16px 16px 0 0;"
    );
    auto* demoHdrL = new QHBoxLayout(demoHdr);
    demoHdrL->setContentsMargins(16, 12, 16, 12);

    // Traffic lights
    auto makeCircle = [](const QString& color) {
        auto* l = new QLabel;
        l->setFixedSize(12, 12);
        l->setStyleSheet(QString("background:%1; border-radius:6px;").arg(color));
        return l;
    };
    auto* dotsW = new QWidget;
    auto* dotsL = new QHBoxLayout(dotsW);
    dotsL->setContentsMargins(0,0,0,0);
    dotsL->setSpacing(6);
    dotsL->addWidget(makeCircle("#FF5F57"));
    dotsL->addWidget(makeCircle("#FFBD2E"));
    dotsL->addWidget(makeCircle("#27C93F"));
    demoHdrL->addWidget(dotsW);

    auto* hdrTxt = new QLabel("diff_engine — live examples");
    hdrTxt->setObjectName("demoHeaderText");
    hdrTxt->setAlignment(Qt::AlignCenter);
    demoHdrL->addWidget(hdrTxt, 1);
    demoL->addWidget(demoHdr);

    // Demo rows
    auto* demoBody = new QWidget;
    auto* demoBodyL = new QVBoxLayout(demoBody);
    demoBodyL->setContentsMargins(20, 16, 20, 16);
    demoBodyL->setSpacing(0);

    struct DemoRow { QString label; QString input; QString result; QString rule; };
    QList<DemoRow> rows = {
        {"input",  "x^3 + 2*x",        "3*x^2 + 2",          "POWER"},
        {"input",  "sin(x)*cos(x)",     "cos^2(x)-sin^2(x)",  "PRODUCT"},
        {"input",  "exp(x^2)",          "2*x*exp(x^2)",        "CHAIN"},
        {"input",  "ln(x)/x",           "(1-ln(x))/x^2",       "QUOTIENT"},
        {"d/dx",   "x^2*y + sin(x*y)",  "2*x*y + y*cos(x*y)", "PARTIAL"},
        {"f''(x)", "sin(x)",            "-sin(x)",             "2ND ORDER"},
        {"f'(3)",  "x^3  at x=3",       "27.0",                "EVALUATE"},
    };

    for (int i = 0; i < rows.size(); i++) {
        auto& r = rows[i];
        auto* rowW = new QWidget;
        auto* rowL = new QHBoxLayout(rowW);
        rowL->setContentsMargins(0, 8, 0, 8);
        rowL->setSpacing(8);

        auto* lbl = new QLabel(r.label);
        lbl->setStyleSheet("color:rgba(255,255,255,0.25); font-size:10px; font-family:'Courier New';");
        lbl->setFixedWidth(55);
        lbl->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
        rowL->addWidget(lbl);

        auto* inp = new QLabel(r.input);
        inp->setObjectName("demoInput");
        inp->setStyleSheet("color:#777777; font-size:12px; font-family:'Courier New';");
        rowL->addWidget(inp);

        auto* arr = new QLabel("→");
        arr->setStyleSheet("color:rgba(201,168,76,0.4); font-size:12px;");
        rowL->addWidget(arr);

        auto* res = new QLabel(r.result);
        res->setObjectName("demoResult");
        res->setStyleSheet("color:#C9A84C; font-size:12px; font-weight:bold; font-family:'Courier New';");
        rowL->addWidget(res);

        auto* rule = new QLabel(r.rule);
        rule->setObjectName("demoRule");
        rule->setStyleSheet(
            "color:rgba(201,168,76,0.6); font-size:8px; font-weight:bold;"
            "background:rgba(201,168,76,0.08); border:1px solid rgba(201,168,76,0.15);"
            "border-radius:3px; padding:1px 5px; letter-spacing:1px;"
        );
        rowL->addWidget(rule);
        rowL->addStretch();

        demoBodyL->addWidget(rowW);

        if (i < rows.size() - 1) {
            auto* sep = new QFrame;
            sep->setFixedHeight(1);
            sep->setStyleSheet("background:rgba(255,255,255,0.04);");
            demoBodyL->addWidget(sep);
        }
    }

    demoL->addWidget(demoBody);
    rightCol->addWidget(demoCard);
    heroRow->addLayout(rightCol);

    root->addLayout(heroRow);
    root->addSpacing(48);

    // ════════════════════════════════════════════════════════
    // CALCULUS RULES SECTION
    // ════════════════════════════════════════════════════════
    root->addWidget(makeDivider());
    root->addSpacing(28);

    auto* rulesHead = new QLabel("CALCULUS RULES IMPLEMENTED");
    rulesHead->setObjectName("sectionHead");
    root->addWidget(rulesHead);
    root->addSpacing(14);

    auto* rulesRow = new QHBoxLayout;
    rulesRow->setSpacing(12);

    struct Rule { QString name; QString formula; };
    QList<Rule> rules = {
        {"SUM RULE",     "(f ± g)′ = f′ ± g′"},
        {"PRODUCT RULE", "(fg)′ = f′g + fg′"},
        {"QUOTIENT RULE","(f/g)′ = (f′g−fg′)/g²"},
        {"POWER RULE",   "(fⁿ)′ = n·fⁿ⁻¹·f′"},
        {"CHAIN RULE",   "(f∘g)′ = f′(g)·g′"},
    };

    for (auto& r : rules) {
        auto* card = new QFrame;
        card->setObjectName("fcard");
        card->setStyleSheet(
            "background:rgba(255,255,255,0.03);"
            "border:1px solid rgba(255,255,255,0.07);"
            "border-radius:10px;"
        );
        auto* cardL = new QVBoxLayout(card);
        cardL->setContentsMargins(14, 14, 14, 14);
        cardL->setSpacing(8);
        cardL->setAlignment(Qt::AlignCenter);

        auto* rn = new QLabel(r.name);
        rn->setAlignment(Qt::AlignCenter);
        rn->setStyleSheet("color:rgba(201,168,76,0.7); font-size:9px; font-weight:bold; letter-spacing:1px;");
        cardL->addWidget(rn);

        auto* rf = new QLabel(r.formula);
        rf->setAlignment(Qt::AlignCenter);
        rf->setWordWrap(true);
        rf->setStyleSheet("color:#F8F6F1; font-size:13px;");
        cardL->addWidget(rf);

        rulesRow->addWidget(card, 1);
    }
    root->addLayout(rulesRow);
    root->addSpacing(36);

    // ════════════════════════════════════════════════════════
    // INFO STRIP: Members · Guide · Academic
    // ════════════════════════════════════════════════════════
    root->addWidget(makeDivider());
    root->addSpacing(28);

    auto* infoRow = new QHBoxLayout;
    infoRow->setSpacing(20);
    infoRow->setAlignment(Qt::AlignTop);

    auto makeInfoCard = [](const QString& head, QLayout* body) -> QFrame* {
        auto* card = new QFrame;
        card->setObjectName("infoCard");
        card->setStyleSheet(
            "background:rgba(255,255,255,0.02);"
            "border:1px solid rgba(255,255,255,0.06);"
            "border-radius:12px;"
        );
        auto* cl = new QVBoxLayout(card);
        cl->setContentsMargins(20, 18, 20, 18);
        cl->setSpacing(10);

        auto* hl = new QLabel(head);
        hl->setStyleSheet("color:rgba(201,168,76,0.7); font-size:10px; font-weight:bold; letter-spacing:2px;");
        cl->addWidget(hl);

        auto* div = new QFrame;
        div->setFixedHeight(1);
        div->setStyleSheet("background:rgba(255,255,255,0.05);");
        cl->addWidget(div);

        cl->addLayout(body);
        return card;
    };

    // Members card
    auto* membL = new QVBoxLayout;
    membL->setSpacing(8);
    QStringList members = {
        "Riya Santosh Gujar",
        "Sudarshan Gunwant Halgare",
        "Vedanti Satish Jagtap",
        "Avishkar Anil Kamble"
    };
    int mi = 1;
    for (auto& m : members) {
        auto* row = new QHBoxLayout;
        row->setSpacing(10);
        auto* num = new QLabel(QString::number(mi++));
        num->setFixedSize(22, 22);
        num->setAlignment(Qt::AlignCenter);
        num->setStyleSheet(
            "background:rgba(201,168,76,0.1); border:1px solid rgba(201,168,76,0.2);"
            "border-radius:11px; color:#C9A84C; font-size:9px; font-weight:bold;"
        );
        row->addWidget(num);
        auto* mn = new QLabel(m);
        mn->setObjectName("memberName");
        row->addWidget(mn);
        row->addStretch();
        membL->addLayout(row);
    }
    infoRow->addWidget(makeInfoCard("CREATED BY", membL), 1);

    // Guide card
    auto* guideL = new QVBoxLayout;
    guideL->setSpacing(6);
    auto* gn = new QLabel("Mr. V. D. Chougule");
    gn->setObjectName("guideName");
    guideL->addWidget(gn);
    auto* gd = new QLabel(
        "Department of Computer Science\n"
        "Bharati Vidyapeeth's College\n"
        "of Engineering, Kolhapur"
    );
    gd->setObjectName("guideDept");
    guideL->addWidget(gd);
    guideL->addStretch();
    infoRow->addWidget(makeInfoCard("GUIDED BY", guideL), 1);

    // Academic card
    auto* acadL = new QVBoxLayout;
    acadL->setSpacing(6);
    auto* ay = new QLabel("2025 – 26");
    ay->setObjectName("acadYear");
    acadL->addWidget(ay);
    auto* ad = new QLabel(
        "Second Year  ·  Semester III\n"
        "Mini Project I\n"
        "CSE Department  ·  Group A21"
    );
    ad->setObjectName("acadDetail");
    acadL->addWidget(ad);
    acadL->addStretch();
    infoRow->addWidget(makeInfoCard("ACADEMIC DETAILS", acadL), 1);

    root->addLayout(infoRow);
    root->addSpacing(32);

    // ── Bottom bar ────────────────────────────────────────────
    root->addWidget(makeDivider());
    root->addSpacing(14);

    auto* botRow = new QHBoxLayout;
    auto* botL = new QLabel("∂  Symbolic Differentiation Calculator — v2.0");
    botL->setStyleSheet("color:#2A2A2A; font-size:10px;");
    auto* botR = new QLabel("Built with C++17  ·  Qt Widgets  ·  11 Modules");
    botR->setStyleSheet("color:#2A2A2A; font-size:10px;");
    botRow->addWidget(botL);
    botRow->addStretch();
    botRow->addWidget(botR);
    root->addLayout(botRow);
}

void IntroWindow::onStart() {
    startBtn->setText("▶   Opening...");
    startBtn->setEnabled(false);

    auto* fadeOut = new QPropertyAnimation(opacityEffect, "opacity");
    fadeOut->setDuration(400);
    fadeOut->setStartValue(1.0);
    fadeOut->setEndValue(0.0);
    fadeOut->setEasingCurve(QEasingCurve::InCubic);
    fadeOut->start(QAbstractAnimation::DeleteWhenStopped);

    QTimer::singleShot(450, this, [this]() {
        auto* calc = new MainWindow();
        calc->showMaximized();
        this->close();
    });
}
