//
// Created by arnok on 19/11/2024.
//

#ifndef MB_PROJECT_LALRPARSER_H
#define MB_PROJECT_LALRPARSER_H

#include "../Token.h"
#include "../parser_generator/LRTable.h"
#include <vector>
#include <variant>

enum class SymbolType {
    TOKEN,
    VARIABLE,
};

struct Symbol {
    SymbolType type;
    std::variant<Token, VariableType> value;
    static Symbol token(const Token &t);
    static Symbol variable(VariableType v);
};

struct ParseTree {
    Symbol content;
    std::vector<ParseTree*> children;

    ~ParseTree();
};

struct ParseFrame {
    State state;
    ParseTree* node;

    ParseFrame(State state, ParseTree* node);
};

class LALRParser {
    LRTable table;

public:
    void setTable(const LRTable &table);


    bool parse(const std::vector<Token> &tokens, ParseTree& parseTree);
};


#endif //MB_PROJECT_LALRPARSER_H
