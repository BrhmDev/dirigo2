//
// Created by joachimverleysen on 10/14/24.
//

#ifndef CONTEXTFREEGRAMMAR_TYPES_H
#define CONTEXTFREEGRAMMAR_TYPES_H
#include <map>
#include <string>
#include <utility>
#include <vector>
#include <unordered_map>
#include <tuple>


using ProductionBody = std::vector<std::string>;
using Rule = std::pair<std::string, ProductionBody>;
using Variable = std::string;
using Terminal = std::string;
using FilePath = std::string;

struct Transition {
    std::string from;
    std::string to;
    char input;
    std::string stacktop;
    std::vector<std::string> replacement;

    Transition(std::string from, std::string to, char input, std::string stacktop,
               const std::vector<std::string> &replacement)
               : from(std::move(from)), to(std::move(to)), input(input),
               stacktop(std::move(stacktop)), replacement(replacement) {}
};

struct Variable_ {
private:
    std::string name;
public:
    std::string from;
    std::string to;
    std::string pop_symbol;

    std::string getName() const {
        return name;
    }



public:
    Variable_() = default;
    Variable_(std::string from, std::string to, std::string pop_symbol)
        : from(from), to(to), pop_symbol(pop_symbol)
        {
        name = "[" + from + "," + pop_symbol + "," + to + "]";
    }
};





#endif //CONTEXTFREEGRAMMAR_TYPES_H
