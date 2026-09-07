#include <QApplication>
#include <QFont>
#include "introwindow.h"

// ══════════════════════════════════════════════════════════════
//  main_qt.cpp  —  Qt application entry point
//  Shows IntroWindow first → user clicks Start → MainWindow
// ══════════════════════════════════════════════════════════════

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    // App-wide font
    QFont font("Arial", 11);
    app.setFont(font);

    app.setApplicationName("Symbolic Differentiation Calculator");
    app.setApplicationVersion("2.0");
    app.setOrganizationName("Group A21 — Mini Project I");

    // Show intro window first
    IntroWindow* intro = new IntroWindow();
    intro->show();

    return app.exec();
}
