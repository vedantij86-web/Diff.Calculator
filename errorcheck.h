#pragma once
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>

// ══════════════════════════════════════════════════════════════
//  errorcheck.h  —  Detect common student input mistakes
//                   and suggest auto-corrections
// ══════════════════════════════════════════════════════════════

struct ErrorCheck {
    bool        hasError  = false;
    std::string message;      // human-friendly error description
    std::string suggestion;   // how to fix it
    std::string autoFixed;    // auto-corrected expression (if possible)
};

inline ErrorCheck detectErrors(const std::string& expr) {
    ErrorCheck ec;

    // ── Check 1: Empty expression ──────────────────────────────
    std::string trimmed = expr;
    trimmed.erase(std::remove_if(trimmed.begin(), trimmed.end(), ::isspace), trimmed.end());
    if (trimmed.empty()) {
        ec.hasError   = true;
        ec.message    = "Expression is empty! Please type a math expression.";
        ec.suggestion = "Example: x^2 + 3*x + 5";
        return ec;
    }

    // ── Check 2: Unbalanced parentheses ───────────────────────
    int open = 0, close = 0;
    for (char c : expr) {
        if (c == '(') open++;
        if (c == ')') close++;
    }
    if (open != close) {
        ec.hasError   = true;
        ec.message    = "Unbalanced brackets! " + std::to_string(open) +
                        " opening '(' but " + std::to_string(close) + " closing ')'.";
        ec.suggestion = "Make sure every ( has a matching )";
        return ec;
    }

    // ── Check 3: Function name without parentheses ─────────────
    // Must check longer names first (asin before sin) to avoid partial match
    std::vector<std::string> funcs = {
        "asin", "acos", "atan", "sqrt",
        "sin", "cos", "tan", "exp", "ln", "log"
    };
    for (auto& f : funcs) {
        size_t pos = expr.find(f);
        while (pos != std::string::npos) {
            size_t after = pos + f.size();
            if (after < expr.size() && expr[after] != '(') {
                // Try to auto-fix: wrap the next word/letter in ()
                std::string fixed = expr;
                size_t varEnd = after;
                while (varEnd < fixed.size() &&
                       (std::isalnum(fixed[varEnd]) || fixed[varEnd] == '_'))
                    varEnd++;
                if (varEnd > after) {
                    std::string varName = fixed.substr(after, varEnd - after);
                    fixed = fixed.substr(0, pos) + f + "(" + varName + ")" +
                            fixed.substr(varEnd);
                }
                ec.hasError   = true;
                ec.message    = "Function '" + f + "' is missing parentheses!";
                ec.suggestion = "Write  " + f + "(x)   not   " + f + "x";
                ec.autoFixed  = fixed;
                return ec;
            }
            pos = expr.find(f, pos + 1);
        }
    }

    // ── Check 4: Implicit multiplication e.g. 2x or 3( ────────
    for (size_t i = 0; i + 1 < expr.size(); i++) {
        if (std::isdigit(expr[i]) && std::isalpha(expr[i + 1])) {
            std::string fixed = expr.substr(0, i + 1) + "*" + expr.substr(i + 1);
            ec.hasError   = true;
            ec.message    = "Missing '*' for multiplication (found '" +
                            std::string(1, expr[i]) + std::string(1, expr[i + 1]) + "').";
            ec.suggestion = "Use * for multiply:   " + fixed + "   not   " + expr;
            ec.autoFixed  = fixed;
            return ec;
        }
        if (std::isdigit(expr[i]) && expr[i + 1] == '(') {
            std::string fixed = expr.substr(0, i + 1) + "*" + expr.substr(i + 1);
            ec.hasError   = true;
            ec.message    = "Missing '*' before '(' (e.g. '2(' should be '2*(').";
            ec.suggestion = "Use: " + fixed;
            ec.autoFixed  = fixed;
            return ec;
        }
    }

    // ── Check 5: Wrong power syntax e.g. sin^2(x) ─────────────
    for (auto& f : funcs) {
        if (expr.find(f + "^") != std::string::npos) {
            ec.hasError   = true;
            ec.message    = "Wrong power syntax: '" + f + "^...' is not valid.";
            ec.suggestion = "Write  " + f + "(x)^2   not   " + f + "^2(x)";
            return ec;
        }
    }

    // ── Check 6: Double operators ──────────────────────────────
    for (auto& op : std::vector<std::string>{"++", "--", "**", "//", "^^"}) {
        if (expr.find(op) != std::string::npos) {
            ec.hasError   = true;
            ec.message    = "Double operator '" + op + "' found.";
            ec.suggestion = "Use only one operator:  +  not  ++,   *  not  **";
            return ec;
        }
    }

    return ec; // no error found
}
