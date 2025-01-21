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

    static void processProductionGroup(std::string &production_group, std::vector<Rule> &productions, std::set<Variable> &variables,
                                       std::set<Terminal> &terminals, std::vector<std::string> &yacc_strings);
    static Grammar2JSON::Rule
    processProduction(std::string &body_string, std::set<Variable> &variables, std::set<Terminal> &terminals,
                      Variable &head);

    static Variable processVariable(std::string &production, int pos);
    static Terminal processTerminal(std::string &production, size_t pos);
    static std::string getStartSymbol(std::string &topline);

    static void writeJSON(std::ostream &json_out, std::set<Variable> &variables, std::set<Terminal> &terminals,
                          std::vector<Rule> &productions, std::string &startsymbol);
    static void writeVariables(std::ostream &json_out, std::set<Variable> &variables);
    static void writeTerminals(std::ostream &json_out, std::set<Terminal> &terminals);
    static void writeProductions(std::ostream &json_out, std::vector<Rule> &productions);
    static void writeStartSymbol(std::ostream &json_out, std::string &startsymbol);
    static std::string getYACC(const std::string &production);

public:
    static void convert(const std::string &content, std::ostream &json_out, std::vector<std::string>& yaccStrings);

    static Variable  getHead(std::string &production_group);
};
#endif //MB_PROJECT_GRAMMAR2JSON_H
