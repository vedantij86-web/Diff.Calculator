#pragma once
#include "node.h"
#include <cmath>

// ══════════════════════════════════════════════════════════════
//  simplifier.h  —  Algebraic simplification of AST
// ══════════════════════════════════════════════════════════════

inline NP simplify(NP n) {
    if (!n) return n;
    if (n->left)  n->left  = simplify(n->left);
    if (n->right) n->right = simplify(n->right);

    // ── Fold two numeric constants ─────────────────────────────
    if (n->left && n->right && isNum(n->left) && isNum(n->right)) {
        double l = n->left->value, r = n->right->value;
        switch (n->type) {
            case NT::Add: return mkNum(l + r);
            case NT::Sub: return mkNum(l - r);
            case NT::Mul: return mkNum(l * r);
            case NT::Div: if (r != 0) return mkNum(l / r); break;
            case NT::Pow: return mkNum(std::pow(l, r));
            default: break;
        }
    }

    // ── Fold single constant through unary ops ─────────────────
    if (n->left && isNum(n->left)) {
        double l = n->left->value;
        switch (n->type) {
            case NT::Neg:  return mkNum(-l);
            case NT::Sin:  return mkNum(std::sin(l));
            case NT::Cos:  return mkNum(std::cos(l));
            case NT::Tan:  return mkNum(std::tan(l));
            case NT::Asin: return mkNum(std::asin(l));
            case NT::Acos: return mkNum(std::acos(l));
            case NT::Atan: return mkNum(std::atan(l));
            case NT::Exp:  return mkNum(std::exp(l));
            case NT::Ln:   if (l > 0) return mkNum(std::log(l));    break;
            case NT::Log:  if (l > 0) return mkNum(std::log10(l));  break;
            default: break;
        }
    }

    // ── Algebraic identities ───────────────────────────────────
    switch (n->type) {
        case NT::Add:
            if (isNum(n->left,  0)) return n->right;
            if (isNum(n->right, 0)) return n->left;
            break;
        case NT::Sub:
            if (isNum(n->right, 0)) return n->left;
            if (isNum(n->left,  0)) return Neg_(n->right);
            break;
        case NT::Mul:
            if (isNum(n->left,  0) || isNum(n->right, 0)) return mkNum(0);
            if (isNum(n->left,  1)) return n->right;
            if (isNum(n->right, 1)) return n->left;
            if (isNum(n->left, -1)) return Neg_(n->right);
            if (isNum(n->right,-1)) return Neg_(n->left);
            break;
        case NT::Div:
            if (isNum(n->left,  0)) return mkNum(0);
            if (isNum(n->right, 1)) return n->left;
            break;
        case NT::Pow:
            if (isNum(n->right, 0)) return mkNum(1);
            if (isNum(n->right, 1)) return n->left;
            if (isNum(n->left,  0)) return mkNum(0);
            if (isNum(n->left,  1)) return mkNum(1);
            break;
        case NT::Neg:
            if (n->left->type == NT::Neg) return n->left->left; // -(-x) = x
            break;
        default: break;
    }
    return n;
}
