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
    std::set<Rule> productions;
    std::set<Variable> variables_;
    std::set<Terminal> terminals_;
private:
    void processProduction(std::string &production);
    Variable processVariable(std::string &production, int pos);
    Terminal processTerminal(std::string &production, int pos);

    void writeJSON(std::ofstream json_out);
    void writeVariables(std::ofstream& json_out);
    void writeTerminals(std::ofstream& json_out);
    void writeProductons(std::ofstream& json_out);
    void writeStartSymbol(std::ofstream& json_out);

public:
    FilePath convert(std::string &content, std::ofstream &json_out);






};
#endif //MB_PROJECT_GRAMMAR2JSON_H
