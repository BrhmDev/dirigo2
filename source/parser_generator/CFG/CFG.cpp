//
// Created by goeie on 10/6/2024.
//

#include <iostream>
#include <fstream>
#include "CFG.h"
#include "../json.hpp"

using namespace Grammar;

Grammar::CFG::CFG(std::iostream& jsonStream) {
    nlohmann::json j;
    jsonStream >> j;

    std::vector<std::string> v = j["Variables"];
    variableNames = v;
    std::vector<std::string> t = j["Terminals"];
    terminalsValues = t;
    auto p = j["Productions"];
    for (const auto &jProduction : p) {
        std::string head = jProduction["head"];
        std::vector<std::string> body = jProduction["body"];

        std::vector<Grammar::Symbol> symbols;
        for (const auto &item: body) {
            Grammar::SymbolType type = std::find(variableNames.begin(), variableNames.end(), item) != variableNames.end() ? SymbolType::VARIABLE : SymbolType::TERMINAL;
            int value;
            if (type == SymbolType::VARIABLE) {
                value = getVariable(item);
            } else {
                value = getTerminal(item);
            }
            symbols.emplace_back(type, value);
        }
        Grammar::Production production(getVariable(head), symbols);
        productions.emplace_back(production);
    }
    startVariable= getVariable(j["Start"]);
}

std::string withoutTicks(const std::string& str) {
    std::string cpy = str;
    cpy.erase(std::remove(cpy.begin(),cpy.end(), '`'), cpy.end());
    return cpy;
}

int stupidCompare(std::string& first, std::string& second) {
    return withoutTicks(first) < withoutTicks(second);
}

void Grammar::CFG::print() {
    std::cout << "V = {";
    printCommaSeparatedList(variableNames);
    std::cout << "}" << std::endl;
    std::cout << "T = {";
    printCommaSeparatedList(terminalsValues);
    std::cout << "}" << std::endl;

    std::cout << "P = {" << std::endl;
    std::vector<std::string> lines;
    lines.reserve(productions.size());
    for (const auto &item: productions) {
        lines.emplace_back("\t" + variableNames[item.variable] + " -> `" + item.bodyAsString() + "`" + "\n");
    }
    std::sort(lines.begin(), lines.end(), stupidCompare);
    for (const auto &line: lines) {
        std::cout << line;
    }
    std::cout << "}" << std::endl;
    std::cout << "S = " + variableNames[startVariable];
}

void Grammar::CFG::printCommaSeparatedList(std::vector<std::string>& list) {
    std::string toPrint;
    for (const auto &item: list) {
        toPrint += item + ", ";
    }
    std::cout << toPrint.substr(0, toPrint.length() - 2);
}

Grammar::CFG::CFG(const std::vector<std::string> &variables, const std::vector<std::string> &terminals,
                  const std::vector<Grammar::Production> &productions, const std::string &start) : variableNames(variables),
                                                                                                   terminalsValues(terminals),
                                                                                                   productions(productions) {
    startVariable = getVariable(start);
}

std::string Grammar::Production::bodyAsString() const {
    std::string result;
    for (const auto &item: body) {
        result += item.value + " ";
    }
    return result.substr(0, result.length() - 1);
}

// bool CFG::accepts(const std::string& str) {
//     auto table = calculateCYK(str);
//     table.print(str.length());
//     auto topEntry = table.get(0, str.length() -1);
//     bool result = topEntry.find(start) != topEntry.end();
//     std::cout << (result ? "true" : "false") << std::endl;
//     return result;
// }

// CYKTable CFG::calculateCYK(const std::string& str) {
//     CYKTable table;
//     for (int length = 1; length <= str.length(); ++length) {
//         for (int start = 0; start + length <= str.length(); start++) {
//             int end = start + length - 1;
//             auto& tableEntry = table.get(start, end);
//             for (const auto &production: productions) {
//                 if (start == end) {
//                     if (production.body[0][0] == str[start] && production.body.size() == 1) {
//                         tableEntry.emplace(production.variable);
//                     }
//                     continue;
//                 }
//                 for (int k = start; k < end; k++) {
//                    if (table.get(start, k).find(production.body[0]) != table.get(start, k).end()
//                     && table.get(k + 1, end).find(production.body[1]) != table.get(k + 1, end).end()) {
//                        tableEntry.emplace(production.variable);
//                    }
//                 }
//             }
//         }
//     }
//     return table;
// }

Variable Grammar::CFG::getVariable(const std::string &name) {
    return std::find(variableNames.begin(), variableNames.end(), name) - variableNames.begin();
}

Terminal Grammar::CFG::getTerminal(const std::string &name) {
    return std::find(terminalsValues.begin(), terminalsValues.end(), name) - terminalsValues.begin();
}

size_t Grammar::CFG::variableCount() const {
    return variableNames.size();
}

size_t Grammar::CFG::terminalCount() const {
    return terminalsValues.size();
}

int Grammar::CFG::addVarialbe(const std::string &name) {
    variableNames.emplace_back(name);
    return variableCount() - 1;
}

int Grammar::CFG::addProduction(const Grammar::Production &p) {
    productions.emplace_back(p);
    return productions.size() - 1;
}

std::string Grammar::CFG::getSymbolName(Grammar::Symbol s) {
    if (s.type == SymbolType::TERMINAL) return terminalsValues[s.value];
    return variableNames[s.value];
}

std::string Grammar::CFG::getVariableName(Variable v) {
    return variableNames[v];
}

std::string Grammar::CFG::getTerminalName(Terminal t) {
    return terminalsValues[t];
}

// Production::Production(const std::string& basicString, const std::vector<std::string>& vector1) {
//     variable = basicString;
//     body = vector1;
// }

std::set<std::string>& Grammar::CYKTable::get(int i, int j) {
    return table[std::make_pair(i, j)];
}

void Grammar::CYKTable::print(int size) {

    for (int length = size - 1; length >= 0 ; --length) {
        std::cout << "|";
        for (int start = 0; start + length < size; start++) {
            int end = start + length;
            auto entry = get(start, end);

            std::string list = " {";
            for (auto itr = entry.begin(); itr != entry.end(); itr++) {
                list += (*itr);
                if (std::next(itr) != entry.end()) {
                    list += " ,";
                }
            }
            list += "} ";
            std::cout << list << std::string(16 - list.length(), ' ') << "|";
        }
        std::cout << std::endl;
    }
}

bool Grammar::Symbol::operator==(const Grammar::Symbol &rhs) const {
    return type == rhs.type && value == rhs.value;
}

bool Grammar::Symbol::operator<(const Grammar::Symbol &rhs) const {
    if (type != rhs.type) return type == Grammar::SymbolType::TERMINAL;
    return value < rhs.value;
}
