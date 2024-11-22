//
// Created by joachimverleysen on 11/21/24.
//
#include "Grammar2JSON.h"

void Grammar2JSON::convert(std::string &content, std::ofstream &json_out) {
        std::set<Variable> variables;
        std::set<Terminal> terminals;
        std::set<Rule> productions;
        std::string startsymbol;
        std::istringstream stream(content);
        std::string line;

        int production_lineNr=0;
        std::string production;

        std::string topline;
        if (std::getline(stream, topline)) {
            startsymbol = getStartSymbol(topline);
        }

        while (std::getline(stream, line)) {
            if (line.empty())
                continue;
            if (production_lineNr++ == 0 && line.find("=>") == std::string::npos) {
                throw std::string("Syntax error in inputfile: Did not find '=>'");
            }
            if (!line.empty()) {
                production += line;
            }
            else {
                processProduction(production, productions, variables, terminals);
                production.clear();
                production_lineNr = 0;
            }

        }
    writeJSON(json_out, variables, terminals, productions, startsymbol);
}

void Grammar2JSON::processProduction(std::string &production, std::set<Rule> productions, std::set<Variable> &variables,
                                     std::set<Terminal> &terminals) {
    Variable head;
    size_t pos = 0;
    while (production[pos] != '<')
        pos++;
    head = processVariable(production, pos);
    pos += head.size()+1;
    ProductionBody body;

    while (pos < production.size()) {
        while (production[pos] == ' ') {
            pos++;
        }
        if  (production[pos] == '<') {
            auto variable = processVariable(production, pos);
            body.push_back(variable);
            variables.emplace(variable);
            pos += variable.size() + 1;
            continue;
        }
        if (production[pos] == '%') {
            auto terminal = processTerminal(production, pos);
            body.push_back(terminal);
            terminals.emplace(terminal);
            pos += terminal.size() + 1;
            continue;
        }
        if (production [pos] == '|') {
            Rule rule{head, body};
            productions.emplace(rule);
            body.clear();
            pos++;
            continue;
        }
    }

}

Variable Grammar2JSON::processVariable(std::string &production, int pos) {
    throw std::string("Function not implemented");
    // Add variable to variables_
    // return <VARIABLE>
}

Terminal Grammar2JSON::processTerminal(std::string &production, int pos) {
    throw std::string("Function not implemented");
    // Add terminal to terminals_
    // return %TERMINAL%
}

void Grammar2JSON::writeJSON(std::ofstream &json_out, std::set<Variable> &variables, std::set<Terminal> &terminals,
                             std::set<Rule> &productions, std::string &startsymbol) {
    json_out << "{" << "\n";
    writeVariables(json_out, variables);
    writeTerminals(json_out, terminals);
    writeProductons(json_out, productions);
    writeStartSymbol(json_out, startsymbol);
    json_out << "}" << "\n";

}

void Grammar2JSON::writeVariables(std::ofstream &json_out, std::set<Variable> &variables) {
    throw std::string("Function not implemented");

}

void Grammar2JSON::writeTerminals(std::ofstream &json_out, std::set<Terminal> &terminals) {
    throw std::string("Function not implemented");

}

void Grammar2JSON::writeProductons(std::ofstream &json_out, std::set<Rule> &productions) {
    throw std::string("Function not implemented");

}

void Grammar2JSON::writeStartSymbol(std::ofstream &json_out, std::string &startsymbol) {
    throw std::string("Function not implemented");

}

std::string Grammar2JSON::getStartSymbol(std::string &topline) {
        throw std::string("Function not implemented");
    std::string startsymbol;
    if (topline.find("start:") == std::string::npos)
        throw std::string("Syntax error in inputfile: no startsymbol specified");
    // To be implemented

    return startsymbol;
}
