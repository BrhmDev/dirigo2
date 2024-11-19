//
// Created by joachimverleysen on 9/24/24.
//

#ifndef CONTEXTFREEGRAMMAR_CFG_H
#define CONTEXTFREEGRAMMAR_CFG_H


#include <set>
#include <string>
#include <map>
#include <vector>
#include <iostream>
#include <fstream>
#include "types.h"
#include "json.hpp"
#include "ParseTable.h"

class CFG1 {
public:

    std::vector<Variable> variables;
    std::vector<Terminal> terminals;
    std::vector<Rule> rules;
    std::string startsymbol;

public:
    CFG1();
    CFG1(const std::string& inputfile);

    std::vector<Terminal> first(std::string symbol) const;
    std::vector<Terminal> first(std::vector<std::string> body) const;
    std::vector<Terminal> follow(std::string symbol) const;

    void print_first();
    void print_follow();
    void ll();

    bool is_terminal(Terminal t) const;


    void print();

};


#endif //CONTEXTFREEGRAMMAR_CFG_H
