#pragma once
#include "node.h"
#include <sstream>
#include <iomanip>

// ══════════════════════════════════════════════════════════════
//  printer.h  —  Convert AST nodes to readable strings
// ══════════════════════════════════════════════════════════════

inline std::string fmtNum(double v) {
    if (v == (long long)v) return std::to_string((long long)v);
    std::ostringstream ss;
    ss << std::setprecision(6) << v;
    return ss.str();
}

inline std::string toString(const NP& n) {
    switch (n->type) {
        case NT::Num:  return fmtNum(n->value);
        case NT::Var:  return n->var;
        case NT::Add:  return "(" + toString(n->left) + " + " + toString(n->right) + ")";
        case NT::Sub:  return "(" + toString(n->left) + " - " + toString(n->right) + ")";
        case NT::Mul:  return "(" + toString(n->left) + " * " + toString(n->right) + ")";
        case NT::Div:  return "(" + toString(n->left) + " / " + toString(n->right) + ")";
        case NT::Pow:  return "(" + toString(n->left) + "^"   + toString(n->right) + ")";
        case NT::Neg:  return "(-"  + toString(n->left) + ")";
        case NT::Sin:  return "sin("  + toString(n->left) + ")";
        case NT::Cos:  return "cos("  + toString(n->left) + ")";
        case NT::Tan:  return "tan("  + toString(n->left) + ")";
        case NT::Asin: return "asin(" + toString(n->left) + ")";
        case NT::Acos: return "acos(" + toString(n->left) + ")";
        case NT::Atan: return "atan(" + toString(n->left) + ")";
        case NT::Exp:  return "exp("  + toString(n->left) + ")";
        case NT::Ln:   return "ln("   + toString(n->left) + ")";
        case NT::Log:  return "log("  + toString(n->left) + ")";
        default: return "?";
    }
}
