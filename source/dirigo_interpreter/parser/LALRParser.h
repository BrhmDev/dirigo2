//
// Created by arnok on 19/11/2024.
//

#ifndef MB_PROJECT_LALRPARSER_H
#define MB_PROJECT_LALRPARSER_H

#include "../../parser_generator/LRTable.h"
#include "AbstractParseTree.h"
#include <vector>
#include <filesystem>


struct ParseFrame {
    State state = -1;
    Symbol symbol;
    ParseTree* node = nullptr;
};

class LALRParser {
    LRTable table;
    ParseTreeFactory* PF;

public:
    void setTable(const LRTable &table);

    bool parse(const std::vector<Token> &tokens);

    void loadTableFromFile(const std::filesystem::__cxx11::path &filePath);
};


#endif //MB_PROJECT_LALRPARSER_H
