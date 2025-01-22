//
// Created by arnok on 19/11/2024.
//

#ifndef MB_PROJECT_LRPARSER_H
#define MB_PROJECT_LRPARSER_H

#include "../../parser_generator/LRTable.h"
#include "../AST.h"
#include "../../FileReader.h"
#include <utility>
#include <vector>
#include <filesystem>
#include <variant>

class LRParser {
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

    struct ParseFrame {
        State state = -1;
        Symbol symbol;
        ASTNode* node = nullptr;
    };

    LRTable table;
    ASTNode* parsedAST = nullptr;
    std::string source;

    void OnReduce(size_t production, const std::vector<ParseFrame>& frames, ParseFrame* resultFrame);

    void OnShift(ASTNode** result, Token &token);

    static ASTNode* createNode(Label label, ASTNode* n1 = nullptr, ASTNode* n2 = nullptr, ASTNode* n3 = nullptr, ASTNode* n4 = nullptr); // a maximum of 4 pointers

    static Statement* createIfStatement(Expression* condition, MultiStatement* ifBody, MultiStatement* elseBody = nullptr);

    static MultiStatement* createMultiStatement(Statement* child);

    static ASTNode *addNodeToFront(ASTNode *parent, ASTNode *child);

    static ASTNode *addNodeToBack(ASTNode *parent, ASTNode *child);

    void throwParserError(const Token& errorToken, State currentState);

    void saveAST(ASTNode *pNode);

public:
    explicit LRParser(std::string source);

    void loadTableFromFile(const std::filesystem::__cxx11::path &filePath);

    bool parse(const std::vector<Token> &tokens);

    ASTNode* getAST();
};


#endif //MB_PROJECT_LRPARSER_H
