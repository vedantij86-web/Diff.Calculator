#pragma once
#include <string>
#include <vector>
#include <stdexcept>
#include <cctype>

// ══════════════════════════════════════════════════════════════
//  tokenizer.h  —  Break input string into tokens
//
//  Token types:
//    NUMBER    →  3.14,  2,  1e-3
//    IDENT     →  x,  sin,  pi,  theta
//    PLUS      →  +
//    MINUS     →  -
//    STAR      →  *
//    SLASH     →  /
//    CARET     →  ^
//    LPAREN    →  (
//    RPAREN    →  )
//    END       →  end of input
// ══════════════════════════════════════════════════════════════

enum class TT {
    NUMBER, IDENT,
    PLUS, MINUS, STAR, SLASH, CARET,
    LPAREN, RPAREN,
    END
};

struct Token {
    TT          type;
    std::string text;   // raw text of token
    double      value;  // filled for NUMBER tokens
};

inline std::vector<Token> tokenize(const std::string& src) {
    std::vector<Token> tokens;
    size_t i = 0;

    while (i < src.size()) {

        // Skip whitespace
        if (std::isspace(src[i])) { i++; continue; }

        // Number: digits and optional decimal point + scientific notation
        if (std::isdigit(src[i]) || src[i] == '.') {
            size_t start = i;
            while (i < src.size() && (std::isdigit(src[i]) || src[i] == '.')) i++;
            // Scientific notation e.g. 1e-3 or 2E+5
            if (i < src.size() && (src[i] == 'e' || src[i] == 'E')) {
                i++;
                if (i < src.size() && (src[i] == '+' || src[i] == '-')) i++;
                while (i < src.size() && std::isdigit(src[i])) i++;
            }
            std::string text = src.substr(start, i - start);
            tokens.push_back({ TT::NUMBER, text, std::stod(text) });
            continue;
        }

        // Identifier: letters and underscores (function names, variables, constants)
        if (std::isalpha(src[i]) || src[i] == '_') {
            size_t start = i;
            while (i < src.size() && (std::isalnum(src[i]) || src[i] == '_')) i++;
            std::string text = src.substr(start, i - start);
            tokens.push_back({ TT::IDENT, text, 0 });
            continue;
        }

        // Single-character operators and brackets
        switch (src[i]) {
            case '+': tokens.push_back({ TT::PLUS,   "+", 0 }); break;
            case '-': tokens.push_back({ TT::MINUS,  "-", 0 }); break;
            case '*': tokens.push_back({ TT::STAR,   "*", 0 }); break;
            case '/': tokens.push_back({ TT::SLASH,  "/", 0 }); break;
            case '^': tokens.push_back({ TT::CARET,  "^", 0 }); break;
            case '(': tokens.push_back({ TT::LPAREN, "(", 0 }); break;
            case ')': tokens.push_back({ TT::RPAREN, ")", 0 }); break;
            default:
                throw std::runtime_error(
                    std::string("Tokenizer: Unknown character '") + src[i] + "'"
                );
        }
        i++;
    }

    tokens.push_back({ TT::END, "", 0 }); // sentinel
    return tokens;
}
