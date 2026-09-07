QT       += core gui widgets

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

TARGET = DiffCalc
TEMPLATE = app

SOURCES += \
    main_qt.cpp \
    mainwindow.cpp \
    introwindow.cpp

HEADERS += \
    introwindow.h \
    mainwindow.h \
    node.h \
    printer.h \
    simplifier.h \
    differentiator.h \
    evaluator.h \
    expression.h \
    tokenizer.h \
    parser.h \
    errorcheck.h \
    stepbystep.h

macx {
    QMAKE_MACOSX_DEPLOYMENT_TARGET = 11.0
}
