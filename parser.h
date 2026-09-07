#pragma once
#include "node.h"
#include "tokenizer.h"
#include <cmath>
#include <stdexcept>

// ══════════════════════════════════════════════════════════════
//  parser.h  —  Recursive-descent parser
//               Uses tokens from tokenizer.h to build an AST
//
//  Grammar:
//    expr   := term   { ('+' | '-') term   }
//    term   := factor { ('*' | '/') factor }
//    factor := base   { '^' factor }         ← right-associative
//    base   := '-' base
//            | NUMBER
//            | IDENT '(' expr ')'            ← function call
//            | IDENT                         ← variable or constant
//            | '(' expr ')'
// ══════════════════════════════════════════════════════════════

struct Parser {
    std::vector<Token> tokens;
    size_t pos = 0;

    // ── Constructor: tokenize on creation ─────────────────────
    explicit Parser(const std::string& src) {
        tokens = tokenize(src);
    }

    // ── Token access helpers ───────────────────────────────────
    Token& peek()  { return tokens[pos]; }
    Token  get()   { return tokens[pos++]; }

    bool accept(TT type) {
        if (peek().type == type) { pos++; return true; }
        return false;
    }
    Token expect(TT type, const std::string& what) {
        if (peek().type != type)
            throw std::runtime_error("Expected " + what + ", got '" + peek().text + "'");
        return get();
    }

    // ── Grammar rules ──────────────────────────────────────────

    // expr := term { ('+' | '-') term }
    NP parseExpr() {
        NP lhs = parseTerm();
        while (true) {
            if      (accept(TT::PLUS))  lhs = Add_(lhs, parseTerm());
            else if (accept(TT::MINUS)) lhs = Sub_(lhs, parseTerm());
            else break;
        }
        return lhs;
    }

    // term := factor { ('*' | '/') factor }
    NP parseTerm() {
        NP lhs = parseFactor();
        while (true) {
            if      (accept(TT::STAR))  lhs = Mul_(lhs, parseFactor());
            else if (accept(TT::SLASH)) lhs = Div_(lhs, parseFactor());
            else break;
        }
        return lhs;
    }

    // factor := base { '^' factor }   (right-associative)
    NP parseFactor() {
        NP base = parseBase();
        if (accept(TT::CARET))
            return Pow_(base, parseFactor());
        return base;
    }

    // base := '-' base | NUMBER | IDENT(...) | IDENT | '(' expr ')'
    NP parseBase() {
        // Unary minus
        if (accept(TT::MINUS))
            return Neg_(parseBase());

        // Parenthesised expression
        if (accept(TT::LPAREN)) {
            NP inner = parseExpr();
            expect(TT::RPAREN, "')'");
            return inner;
        }

        // Number literal
        if (peek().type == TT::NUMBER) {
            Token t = get();
            return mkNum(t.value);
        }

        // Identifier: function call, constant, or variable
        if (peek().type == TT::IDENT) {
            Token t = get();
            std::string name = t.text;

            // Function call: name '(' expr ')'
            if (accept(TT::LPAREN)) {
                NP arg = parseExpr();
                expect(TT::RPAREN, "')' after function argument");

                if (name == "sin")  return Sin_(arg);
                if (name == "cos")  return Cos_(arg);
                if (name == "tan")  return Tan_(arg);
                if (name == "asin") return Asin_(arg);
                if (name == "acos") return Acos_(arg);
                if (name == "atan") return Atan_(arg);
                if (name == "exp")  return Exp_(arg);
                if (name == "ln")   return Ln_(arg);
                if (name == "log")  return Log_(arg);
                if (name == "sqrt") return Pow_(arg, mkNum(0.5));

                throw std::runtime_error("Unknown function: '" + name + "'");
            }

            // Built-in constants
            if (name == "pi" || name == "PI") return mkNum(M_PI);
            if (name == "e")                  return mkNum(M_E);

            // Variable
            return mkVar(name);
        }

        throw std::runtime_error(
            "Unexpected token: '" + peek().text + "'"
        );
    }
};

// ── Top-level parse function ───────────────────────────────────
inline NP parse(const std::string& src) {
    Parser p(src);
    NP result = p.parseExpr();
    if (p.peek().type != TT::END)
        throw std::runtime_error(
            "Unexpected input near: '" + p.peek().text + "'"
        );
    return result;
}
