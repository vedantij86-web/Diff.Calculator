#pragma once
#include "node.h"
#include "printer.h"
#include "simplifier.h"
#include "differentiator.h"
#include <iostream>

// ══════════════════════════════════════════════════════════════
//  stepbystep.h  —  Show step-by-step differentiation solution
// ══════════════════════════════════════════════════════════════

inline std::string detectRule(const NP& n) {
    switch (n->type) {
        case NT::Add: case NT::Sub:  return "SUM_RULE";
        case NT::Mul:                return "PRODUCT_RULE";
        case NT::Div:                return "QUOTIENT_RULE";
        case NT::Pow:
            return isNum(n->right) ? "POWER_RULE" : "GENERAL_POWER_RULE";
        case NT::Sin: case NT::Cos: case NT::Tan:
        case NT::Asin: case NT::Acos: case NT::Atan:
        case NT::Exp: case NT::Ln: case NT::Log:
            if (n->left && n->left->type != NT::Var && n->left->type != NT::Num)
                return "CHAIN_RULE";
            return "BASIC_RULE";
        default: return "BASIC_RULE";
    }
}

inline void showStepByStep(const NP& expr, const std::string& wrt, const std::string& origStr) {
    std::string rule = detectRule(expr);
    int step = 1;

    std::cout << "\n  ┌─────────────────────────────────────────────────────┐\n";
    std::cout << "  │              STEP-BY-STEP SOLUTION                  │\n";
    std::cout << "  └─────────────────────────────────────────────────────┘\n\n";
    std::cout << "  Given:  f(" << wrt << ") = " << origStr << "\n";
    std::cout << "  Find:   d/d" << wrt << " f(" << wrt << ")\n\n";

    std::cout << "  STEP " << step++ << ": Identify the differentiation rule\n";

    if (rule == "SUM_RULE") {
        std::cout << "          → Expression is a SUM / DIFFERENCE\n";
        std::cout << "          → SUM RULE: (f ± g)' = f' ± g'\n";
        std::cout << "          → Differentiate each term separately\n\n";

        std::cout << "  STEP " << step++ << ": Differentiate left term\n";
        std::cout << "          → f  = " << toString(expr->left) << "\n";
        NP dl = simplify(diff(expr->left, wrt));
        std::cout << "          → f' = " << toString(dl) << "\n\n";

        std::cout << "  STEP " << step++ << ": Differentiate right term\n";
        std::cout << "          → g  = " << toString(expr->right) << "\n";
        NP dr = simplify(diff(expr->right, wrt));
        std::cout << "          → g' = " << toString(dr) << "\n\n";

        std::cout << "  STEP " << step++ << ": Combine\n";
        NP full = simplify(diff(expr, wrt));
        std::cout << "          → f'(" << wrt << ") = " << toString(full) << "\n\n";
    }
    else if (rule == "PRODUCT_RULE") {
        std::cout << "          → Expression is a PRODUCT: f * g\n";
        std::cout << "          → PRODUCT RULE: (f*g)' = f'g + fg'\n\n";

        std::cout << "  STEP " << step++ << ": Identify f and g\n";
        std::cout << "          → f = " << toString(expr->left)  << "\n";
        std::cout << "          → g = " << toString(expr->right) << "\n\n";

        std::cout << "  STEP " << step++ << ": Differentiate f\n";
        NP fp = simplify(diff(expr->left, wrt));
        std::cout << "          → f' = " << toString(fp) << "\n\n";

        std::cout << "  STEP " << step++ << ": Differentiate g\n";
        NP gp = simplify(diff(expr->right, wrt));
        std::cout << "          → g' = " << toString(gp) << "\n\n";

        std::cout << "  STEP " << step++ << ": Apply Product Rule  f'g + fg'\n";
        std::cout << "          → (" << toString(fp) << ") * (" << toString(expr->right) << ")\n";
        std::cout << "            + (" << toString(expr->left) << ") * (" << toString(gp) << ")\n\n";

        std::cout << "  STEP " << step++ << ": Simplify\n";
        NP full = simplify(diff(expr, wrt));
        std::cout << "          → f'(" << wrt << ") = " << toString(full) << "\n\n";
    }
    else if (rule == "QUOTIENT_RULE") {
        std::cout << "          → Expression is a DIVISION: f / g\n";
        std::cout << "          → QUOTIENT RULE: (f/g)' = (f'g - fg') / g²\n\n";

        std::cout << "  STEP " << step++ << ": Identify f and g\n";
        std::cout << "          → f = " << toString(expr->left)  << "\n";
        std::cout << "          → g = " << toString(expr->right) << "\n\n";

        std::cout << "  STEP " << step++ << ": Differentiate f  (numerator)\n";
        NP fp = simplify(diff(expr->left, wrt));
        std::cout << "          → f' = " << toString(fp) << "\n\n";

        std::cout << "  STEP " << step++ << ": Differentiate g  (denominator)\n";
        NP gp = simplify(diff(expr->right, wrt));
        std::cout << "          → g' = " << toString(gp) << "\n\n";

        std::cout << "  STEP " << step++ << ": Apply Quotient Rule\n";
        std::cout << "          → Numerator:   f'g - fg'\n";
        std::cout << "            = (" << toString(fp) << ") * (" << toString(expr->right) << ")\n";
        std::cout << "              - (" << toString(expr->left) << ") * (" << toString(gp) << ")\n";
        std::cout << "          → Denominator: g² = (" << toString(expr->right) << ")²\n\n";

        std::cout << "  STEP " << step++ << ": Simplify\n";
        NP full = simplify(diff(expr, wrt));
        std::cout << "          → f'(" << wrt << ") = " << toString(full) << "\n\n";
    }
    else if (rule == "POWER_RULE") {
        double exp_val = expr->right->value;
        std::cout << "          → Expression is f^n\n";
        std::cout << "          → POWER RULE: d/dx[f^n] = n * f^(n-1) * f'\n\n";

        std::cout << "  STEP " << step++ << ": Identify f and n\n";
        std::cout << "          → f = " << toString(expr->left) << "\n";
        std::cout << "          → n = " << fmtNum(exp_val) << "\n\n";

        std::cout << "  STEP " << step++ << ": Differentiate base f\n";
        NP fp = simplify(diff(expr->left, wrt));
        std::cout << "          → f' = " << toString(fp) << "\n\n";

        std::cout << "  STEP " << step++ << ": Apply Power Rule  n * f^(n-1) * f'\n";
        std::cout << "          → " << fmtNum(exp_val) << " * ("
                  << toString(expr->left) << ")^" << fmtNum(exp_val - 1)
                  << " * (" << toString(fp) << ")\n\n";

        std::cout << "  STEP " << step++ << ": Simplify\n";
        NP full = simplify(diff(expr, wrt));
        std::cout << "          → f'(" << wrt << ") = " << toString(full) << "\n\n";
    }
    else if (rule == "CHAIN_RULE") {
        std::string outer, derOuter;
        switch (expr->type) {
            case NT::Sin:  outer = "sin(u)";  derOuter = "cos(u)";       break;
            case NT::Cos:  outer = "cos(u)";  derOuter = "-sin(u)";      break;
            case NT::Tan:  outer = "tan(u)";  derOuter = "1 / cos²(u)";  break;
            case NT::Exp:  outer = "exp(u)";  derOuter = "exp(u)";       break;
            case NT::Ln:   outer = "ln(u)";   derOuter = "1 / u";        break;
            case NT::Log:  outer = "log(u)";  derOuter = "1/(u*ln(10))"; break;
            case NT::Asin: outer = "asin(u)"; derOuter = "1/√(1-u²)";   break;
            case NT::Acos: outer = "acos(u)"; derOuter = "-1/√(1-u²)";  break;
            case NT::Atan: outer = "atan(u)"; derOuter = "1/(1+u²)";    break;
            default:       outer = "f(u)";    derOuter = "f'(u)";        break;
        }
        std::string inner = toString(expr->left);

        std::cout << "          → Composite function → CHAIN RULE\n";
        std::cout << "          → d/d" << wrt << "[f(g)] = f'(g) * g'\n\n";

        std::cout << "  STEP " << step++ << ": Identify outer and inner functions\n";
        std::cout << "          → Outer: " << outer << "   (u = " << inner << ")\n";
        std::cout << "          → Inner: u = " << inner << "\n\n";

        std::cout << "  STEP " << step++ << ": Differentiate outer w.r.t u\n";
        std::cout << "          → d/du[" << outer << "] = " << derOuter << "\n\n";

        std::cout << "  STEP " << step++ << ": Differentiate inner w.r.t " << wrt << "\n";
        NP ip = simplify(diff(expr->left, wrt));
        std::cout << "          → d/d" << wrt << "[" << inner << "] = " << toString(ip) << "\n\n";

        std::cout << "  STEP " << step++ << ": Multiply  outer'(inner) * inner'\n";
        std::cout << "          → " << derOuter << "  *  (" << toString(ip) << ")\n\n";

        std::cout << "  STEP " << step++ << ": Simplify\n";
        NP full = simplify(diff(expr, wrt));
        std::cout << "          → f'(" << wrt << ") = " << toString(full) << "\n\n";
    }
    else {
        std::cout << "          → Apply basic differentiation rule directly\n\n";
        std::cout << "  STEP " << step++ << ": Differentiate\n";
        NP full = simplify(diff(expr, wrt));
        std::cout << "          → f'(" << wrt << ") = " << toString(full) << "\n\n";
    }

    NP finalAns = simplify(diff(expr, wrt));
    std::cout << "  ✓ FINAL ANSWER:  f'(" << wrt << ") = " << toString(finalAns) << "\n";
    std::cout << "  ─────────────────────────────────────────────────────\n\n";
}
