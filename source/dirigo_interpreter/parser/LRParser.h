//
// Created by arnok on 19/11/2024.
//

#ifndef MB_PROJECT_LRPARSER_H
#define MB_PROJECT_LRPARSER_H

#include "../../parser_generator/LRTable.h"
#include "AST.h"
#include <vector>
#include <filesystem>


struct ParseFrame {
    State state = -1;
    Symbol symbol;
    ASTNode* node = nullptr;
};

class LRParser {
    LRTable table;
    ASTNode* parsedAST = nullptr;

    void OnReduce(size_t production, const std::vector<ParseFrame>& frames, ParseFrame* resultFrame);

    void OnShift(ASTNode** result, Token &token);

    static ASTNode* createNode(Label label, ASTNode* n1 = nullptr, ASTNode* n2 = nullptr, ASTNode* n3 = nullptr, ASTNode* n4 = nullptr); // a maximum of 4 pointers


    static ASTNode *addNodeToFront(ASTNode *parent, ASTNode *child);

    static ASTNode *addNodeToBack(ASTNode *parent, ASTNode *child);

    void saveAST(ASTNode *pNode);

public:
    void loadTableFromFile(const std::filesystem::__cxx11::path &filePath);

    bool parse(const std::vector<Token> &tokens);

    ASTNode* getAST();
};


#endif //MB_PROJECT_LRPARSER_H
