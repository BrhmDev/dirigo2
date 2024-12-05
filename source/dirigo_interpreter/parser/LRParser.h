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

public:
    void setTable(const LRTable &table);

    bool parse(const std::vector<Token> &tokens);

    static ASTNode* createNode(ASTNode* n1, ASTNode* n2, ASTNode* n3, ASTNode* n4); // a maximum of 4 pointers

    void loadTableFromFile(const std::filesystem::__cxx11::path &filePath);
};


#endif //MB_PROJECT_LRPARSER_H
