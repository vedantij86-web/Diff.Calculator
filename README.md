# Symbolic Differentiation Calculator — Qt GUI
## macOS Setup & Run Guide

---

## PROJECT FILES

```
DiffCalc.pro        ← Qt project file (open this in Qt Creator)
main_qt.cpp         ← App entry point
mainwindow.h        ← Main window declaration
mainwindow.cpp      ← Main window implementation (all 5 tabs)

node.h              ← AST Node types
printer.h           ← Convert tree to string
simplifier.h        ← Algebraic simplification
differentiator.h    ← All calculus rules
evaluator.h         ← Numeric evaluation
expression.h        ← Master header
tokenizer.h         ← String tokenizer
parser.h            ← Expression parser
errorcheck.h        ← Input error detection
stepbystep.h        ← Step-by-step logic
```

---

## STEP 1 — Install Qt on macOS

1. Go to: https://www.qt.io/download-qt-installer
2. Download **Qt Online Installer**
3. Run installer, create free Qt account
4. Select:
   - ✅ Qt 6.x (latest)
   - ✅ macOS
   - ✅ Qt Creator IDE
5. Click Install

---

## STEP 2 — Open Project in Qt Creator

1. Open **Qt Creator**
2. Click **File → Open File or Project**
3. Navigate to this folder
4. Select **DiffCalc.pro**
5. Click **Configure Project** → select your Qt kit → OK

---

## STEP 3 — Build and Run

1. Press **Cmd + R**  (or click the green ▶ Run button)
2. Qt Creator will compile and launch the app
3. The calculator window opens!

---

## FEATURES IN THE APP

| Tab | Feature |
|-----|---------|
| d/dx Differentiate | Basic differentiation of any expression |
| Step-by-Step | Full numbered solution with rule identification |
| f'' Higher Order | Compute f'', f''', f'''' up to any order |
| ∂f/∂x Partial | Partial derivatives (multi-variable) |
| = Evaluate | Compute numeric value of f' at a point |

---

## EXAMPLE INPUTS TO TRY

```
sin(x) * cos(x)          → Product rule
sin(x) / cos(x)          → Quotient rule
x^3 + 2*x                → Sum + Power rule
exp(x^2)                 → Chain rule
x^2*y + sin(x*y)         → Partial (try d/dx and d/dy)
sin(x)  order=4          → Higher order
x^3 + 2*x  at x=2        → Evaluate
```

---

## RULES

- Always use  *  for multiplication:  3*x  not  3x
- Always use parentheses for functions:  sin(x)  not  sinx
- Use ^ for power:  x^2  not  x2
- Variables: x, y, t, theta — any letter works

---

## COMPILE FROM TERMINAL (alternative)

```bash
# Install Qt via Homebrew
brew install qt

# Add Qt to PATH
export PATH="/opt/homebrew/opt/qt/bin:$PATH"

# Build
cd /path/to/this/folder
qmake DiffCalc.pro
make -j4

# Run
./DiffCalc.app/Contents/MacOS/DiffCalc
```

---

Built with Qt Widgets + C++17 | All calculus logic from the 10 header files
