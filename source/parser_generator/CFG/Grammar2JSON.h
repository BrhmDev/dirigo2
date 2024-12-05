//
// Created by joachimverleysen on 11/21/24.
//


#ifndef MB_PROJECT_GRAMMAR2JSON_H
#define MB_PROJECT_GRAMMAR2JSON_H

#include <filesystem>
#include <fstream>
#include <set>
#include <vector>
#include "../../FileReader.h"


class Grammar2JSON {
private:
    using ProductionBody = std::vector<std::string>;
    using Rule = std::pair<std::string, ProductionBody>;
    using Variable = std::string;
    using Terminal = std::string;

    static void processProduction(std::string &production, std::set<Rule> &productions, std::set<Variable> &variables,
                                  std::set<Terminal> &terminals);
    static Variable processVariable(std::string &production, int pos);
    static Terminal processTerminal(std::string &production, int pos);
    static std::string getStartSymbol(std::string &topline);

    static void writeJSON(std::ostream &json_out, std::set<Variable> &variables, std::set<Terminal> &terminals,
                          std::set<Rule> &productions, std::string &startsymbol);
    static void writeVariables(std::ostream &json_out, std::set<Variable> &variables);
    static void writeTerminals(std::ostream &json_out, std::set<Terminal> &terminals);
    static void writeProductons(std::ostream &json_out, std::set<Rule> &productions);
    static void writeStartSymbol(std::ostream &json_out, std::string &startsymbol);
    static std::string getYACC(std::string& production);

public:
    static void convert(const std::string &content, std::ostream &json_out, std::vector<std::string>& YACC_strings);

};
#endif //MB_PROJECT_GRAMMAR2JSON_H
