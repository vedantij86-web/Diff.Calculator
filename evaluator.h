#pragma once
#include "node.h"
#include <map>
#include <cmath>
#include <stdexcept>

// ══════════════════════════════════════════════════════════════
//  evaluator.h  —  Evaluate an AST at given variable values
// ══════════════════════════════════════════════════════════════

using VarMap = std::map<std::string, double>;

inline double evaluate(const NP& n, const VarMap& vars) {
    switch (n->type) {
        case NT::Num: return n->value;

        case NT::Var: {
            auto it = vars.find(n->var);
            if (it == vars.end())
                throw std::runtime_error("Unbound variable: " + n->var);
            return it->second;
        }

        case NT::Add:  return evaluate(n->left, vars) + evaluate(n->right, vars);
        case NT::Sub:  return evaluate(n->left, vars) - evaluate(n->right, vars);
        case NT::Mul:  return evaluate(n->left, vars) * evaluate(n->right, vars);
        case NT::Div:  return evaluate(n->left, vars) / evaluate(n->right, vars);
        case NT::Pow:  return std::pow(evaluate(n->left, vars), evaluate(n->right, vars));
        case NT::Neg:  return -evaluate(n->left, vars);
        case NT::Sin:  return std::sin(evaluate(n->left, vars));
        case NT::Cos:  return std::cos(evaluate(n->left, vars));
        case NT::Tan:  return std::tan(evaluate(n->left, vars));
        case NT::Asin: return std::asin(evaluate(n->left, vars));
        case NT::Acos: return std::acos(evaluate(n->left, vars));
        case NT::Atan: return std::atan(evaluate(n->left, vars));
        case NT::Exp:  return std::exp(evaluate(n->left, vars));
        case NT::Ln:   return std::log(evaluate(n->left, vars));
        case NT::Log:  return std::log10(evaluate(n->left, vars));

        default:
            throw std::runtime_error("evaluate: unknown node type");
    }
}
