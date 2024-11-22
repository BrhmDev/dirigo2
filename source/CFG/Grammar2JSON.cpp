//
// Created by joachimverleysen on 11/21/24.
//
#include "Grammar2JSON.h"

FilePath Grammar2JSON::convert(std::string &content, std::ofstream &json_out) {
        std::istringstream stream(content);
        std::string line;

        size_t pos = 0;
        int lineCount=0;
        std::string production;

        while (std::getline(stream, line)) {
            if (lineCount++ == 0 && line.find("=>") == std::string::npos) {
                throw std::string("Syntax error in inputfile: Did not find '=>'");
            }
            if (!line.empty()) {
                production += line;
            }
            else {
                processProduction(production);
                production.clear();
                lineCount = 0;
            }

        }

        return FilePath{};
}

void Grammar2JSON::processProduction(std::string &production) {
    Variable head;
    size_t pos = 0;
    while (production[pos] != '<')
        pos++;
    head = processVariable(production, pos);
    pos += head.size()+1;
    ProductionBody body;

    while (pos < production.size()) {
        if (production[pos] == ' ') {
            pos++;
            continue;
        }
        if  (production[pos] == '<') {
            auto variable = processVariable(production, pos);
            body.push_back(variable);
            pos += variable.size() + 1;
            continue;
        }
        if (production[pos] == '%') {
            auto terminal = processTerminal(production, pos);
            body.push_back(terminal);
            pos += terminal.size() + 1;
            continue;
        }
        if (production [pos] == '|') {
            Rule rule{head, body};
            productions.emplace(rule);
            body.clear();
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

void Grammar2JSON::writeJSON(std::ofstream json_out) {
    json_out << "{" << "\n";
    writeVariables(json_out);
    writeTerminals(json_out);
    writeProductons(json_out);
    writeStartSymbol(json_out);
    json_out << "}" << "\n";

}

void Grammar2JSON::writeVariables(std::ofstream &json_out) {
    throw std::string("Function not implemented");

}

void Grammar2JSON::writeTerminals(std::ofstream &json_out) {
    throw std::string("Function not implemented");

}

void Grammar2JSON::writeProductons(std::ofstream &json_out) {
    throw std::string("Function not implemented");

}

void Grammar2JSON::writeStartSymbol(std::ofstream &json_out) {
    throw std::string("Function not implemented");

}
