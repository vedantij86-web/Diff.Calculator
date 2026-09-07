#pragma once
#include "node.h"
#include "simplifier.h"

// ══════════════════════════════════════════════════════════════
//  differentiator.h  —  Symbolic differentiation rules
// ══════════════════════════════════════════════════════════════

inline NP diff(const NP& n, const std::string& wrt) {
    switch (n->type) {

        // ── Constants & Variables ──────────────────────────────
        case NT::Num: return mkNum(0);
        case NT::Var: return mkNum(n->var == wrt ? 1.0 : 0.0);

        // ── Sum / Difference Rule: (f±g)' = f'±g' ─────────────
        case NT::Add: return Add_(diff(n->left, wrt), diff(n->right, wrt));
        case NT::Sub: return Sub_(diff(n->left, wrt), diff(n->right, wrt));
        case NT::Neg: return Neg_(diff(n->left, wrt));

        // ── Product Rule: (fg)' = f'g + fg' ───────────────────
        case NT::Mul:
            return Add_(
                Mul_(diff(n->left, wrt),  n->right),
                Mul_(n->left, diff(n->right, wrt))
            );

        // ── Quotient Rule: (f/g)' = (f'g - fg') / g² ─────────
        case NT::Div:
            return Div_(
                Sub_(
                    Mul_(diff(n->left, wrt),  n->right),
                    Mul_(n->left, diff(n->right, wrt))
                ),
                Pow_(n->right, mkNum(2))
            );

        // ── Power Rule ─────────────────────────────────────────
        case NT::Pow:
            // Constant exponent: (f^c)' = c * f^(c-1) * f'
            if (isNum(n->right)) {
                double c = n->right->value;
                return Mul_(
                    Mul_(mkNum(c), Pow_(n->left, mkNum(c - 1))),
                    diff(n->left, wrt)
                );
            }
            // Constant base: (c^g)' = c^g * ln(c) * g'
            if (isNum(n->left)) {
                return Mul_(
                    Mul_(Pow_(n->left, n->right), Ln_(n->left)),
                    diff(n->right, wrt)
                );
            }
            // General: (f^g)' = f^g * (g'*ln(f) + g*(f'/f))
            {
                auto fp = diff(n->left, wrt);
                auto gp = diff(n->right, wrt);
                return Mul_(
                    Pow_(n->left, n->right),
                    Add_(
                        Mul_(gp, Ln_(n->left)),
                        Mul_(n->right, Div_(fp, n->left))
                    )
                );
            }

        // ── Trig Rules ─────────────────────────────────────────
        case NT::Sin:  // (sin f)' = cos(f) * f'
            return Mul_(Cos_(n->left), diff(n->left, wrt));

        case NT::Cos:  // (cos f)' = -sin(f) * f'
            return Mul_(Neg_(Sin_(n->left)), diff(n->left, wrt));

        case NT::Tan:  // (tan f)' = f' / cos²(f)
            return Mul_(
                Div_(mkNum(1), Pow_(Cos_(n->left), mkNum(2))),
                diff(n->left, wrt)
            );

        // ── Inverse Trig Rules ─────────────────────────────────
        case NT::Asin: // (asin f)' = f' / sqrt(1 - f²)
            return Div_(
                diff(n->left, wrt),
                Pow_(Sub_(mkNum(1), Pow_(n->left, mkNum(2))), mkNum(0.5))
            );

        case NT::Acos: // (acos f)' = -f' / sqrt(1 - f²)
            return Div_(
                Neg_(diff(n->left, wrt)),
                Pow_(Sub_(mkNum(1), Pow_(n->left, mkNum(2))), mkNum(0.5))
            );

        case NT::Atan: // (atan f)' = f' / (1 + f²)
            return Div_(
                diff(n->left, wrt),
                Add_(mkNum(1), Pow_(n->left, mkNum(2)))
            );

        // ── Exponential & Log Rules ────────────────────────────
        case NT::Exp:  // (e^f)' = e^f * f'
            return Mul_(Exp_(n->left), diff(n->left, wrt));

        case NT::Ln:   // (ln f)' = f' / f
            return Div_(diff(n->left, wrt), n->left);

        case NT::Log:  // (log10 f)' = f' / (f * ln(10))
            return Div_(
                diff(n->left, wrt),
                Mul_(n->left, Ln_(mkNum(10)))
            );

        default:
            throw std::runtime_error("diff: unknown node type");
    }
}

// ── Higher-order derivative ────────────────────────────────────
inline NP diffN(NP expr, const std::string& wrt, int order) {
    for (int i = 0; i < order; i++)
        expr = simplify(diff(expr, wrt));
    return expr;
}
