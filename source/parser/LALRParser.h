//
// Created by arnok on 19/11/2024.
//

#ifndef MB_PROJECT_LALRPARSER_H
#define MB_PROJECT_LALRPARSER_H

#include "../Token.h"
#include "../parser_generator/LRTable.h"
#include <vector>
#include <variant>

struct ParseTreeNode {
    Token token;
    std::vector<ParseTreeNode*> children;

    ParseTreeNode(const Token& token): token(token) {}

    ~ParseTreeNode();
};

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

struct ParseFrame {
    State state;
    Symbol symbol;
};

class ParseTree {
    ParseTreeNode root;
};

class LALRParser {
    LRTable table;

public:
    void setTable(const LRTable &table);


    bool parse(const std::vector<Token> &tokens, const ParseTree& parseTree);
};


#endif //MB_PROJECT_LALRPARSER_H
