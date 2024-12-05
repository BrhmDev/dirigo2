//
// Created by arnok on 5/12/2024.
//

#ifndef MB_PROJECT_SYMBOL_H
#define MB_PROJECT_SYMBOL_H

#include "../Token.h"
#include <variant>

enum class SymbolType {
    TOKEN,
    VARIABLE,
};

struct Symbol {
    SymbolType type;
    std::variant<Token, VariableType> value;
    static Symbol token(const Token &t) {return Symbol(SymbolType::TOKEN, t);}
    static Symbol variable(VariableType v) {return Symbol(SymbolType::VARIABLE, v);}
};

#endif //MB_PROJECT_SYMBOL_H
