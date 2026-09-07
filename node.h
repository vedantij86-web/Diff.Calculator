#pragma once
#include <memory>
#include <string>

// ══════════════════════════════════════════════════════════════
//  node.h  —  AST Node types and factory functions
// ══════════════════════════════════════════════════════════════

enum class NT {
    Num, Var,
    Add, Sub, Mul, Div, Pow,
    Neg,
    Sin, Cos, Tan,
    Asin, Acos, Atan,
    Exp, Ln, Log
};

struct Node {
    NT type;
    double value = 0;
    std::string var;
    std::shared_ptr<Node> left, right;
};

using NP = std::shared_ptr<Node>;

// ── Factories ──────────────────────────────────────────────────
inline NP mkNum(double v)             { auto n=std::make_shared<Node>(); n->type=NT::Num; n->value=v; return n; }
inline NP mkVar(const std::string& s) { auto n=std::make_shared<Node>(); n->type=NT::Var; n->var=s;   return n; }
inline NP mkB(NT t, NP l, NP r)       { auto n=std::make_shared<Node>(); n->type=t; n->left=l; n->right=r; return n; }
inline NP mkU(NT t, NP l)             { auto n=std::make_shared<Node>(); n->type=t; n->left=l; return n; }

inline NP Add_(NP l,NP r){ return mkB(NT::Add,l,r); }
inline NP Sub_(NP l,NP r){ return mkB(NT::Sub,l,r); }
inline NP Mul_(NP l,NP r){ return mkB(NT::Mul,l,r); }
inline NP Div_(NP l,NP r){ return mkB(NT::Div,l,r); }
inline NP Pow_(NP l,NP r){ return mkB(NT::Pow,l,r); }
inline NP Neg_(NP l)     { return mkU(NT::Neg,l);  }
inline NP Sin_(NP l)     { return mkU(NT::Sin,l);  }
inline NP Cos_(NP l)     { return mkU(NT::Cos,l);  }
inline NP Tan_(NP l)     { return mkU(NT::Tan,l);  }
inline NP Asin_(NP l)    { return mkU(NT::Asin,l); }
inline NP Acos_(NP l)    { return mkU(NT::Acos,l); }
inline NP Atan_(NP l)    { return mkU(NT::Atan,l); }
inline NP Exp_(NP l)     { return mkU(NT::Exp,l);  }
inline NP Ln_(NP l)      { return mkU(NT::Ln,l);   }
inline NP Log_(NP l)     { return mkU(NT::Log,l);  }

// ── Helpers ────────────────────────────────────────────────────
inline bool isNum(const NP& n, double v){ return n->type==NT::Num && n->value==v; }
inline bool isNum(const NP& n)          { return n->type==NT::Num; }
