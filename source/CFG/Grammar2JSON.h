//
// Created by joachimverleysen on 11/21/24.
//


#ifndef MB_PROJECT_GRAMMAR2JSON_H
#define MB_PROJECT_GRAMMAR2JSON_H

#include <filesystem>
#include <fstream>
#include <set>
#include "types.h"
#include "json.hpp"
#include "../FileReader.h"


class Grammar2JSON {
private:
    std::set<Rule> productions_;
    std::set<Variable> variables_;
    std::set<Terminal> terminals_;
private:
    static void processProduction(std::string &production, std::set<Rule> productions);
    static Variable processVariable(std::string &production, int pos);
    static Terminal processTerminal(std::string &production, int pos);
    static std::string getStartSymbol(std::string &topline);

    static void writeJSON(std::ofstream &json_out, std::set<Variable> &variables, std::set<Terminal> &terminals,
                          std::set<Rule> &productions, std::string &startsymbol);
    static void writeVariables(std::ofstream &json_out, std::set<Variable> &variables);
    static void writeTerminals(std::ofstream &json_out, std::set<Terminal> &terminals);
    static void writeProductons(std::ofstream &json_out, std::set<Rule> &productions);
    static void writeStartSymbol(std::ofstream &json_out, std::string &startsymbol);

public:
    static void convert(std::string &content, std::ofstream &json_out);






};
#endif //MB_PROJECT_GRAMMAR2JSON_H
