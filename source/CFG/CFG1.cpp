//
// Created by joachimverleysen on 9/24/24.
//

#include "CFG1.h"
#include "json.hpp"
#include "ParseTable.h"
#include <algorithm>

using json = nlohmann::json;


void CFG1::print() {
    std::string V = "V = {";
        for (int i=0; i < variables.size(); i++) {
            V += variables[i];
            if (i != variables.size()-1) {
                V += ", ";
            }
        }
        V += "}";
        std::cout << V <<"\n";

        std::string T = "T = {";
        for (int i=0; i < terminals.size(); i++) {
            T += terminals[i];
            if (i != terminals.size()-1) {
                T += ", ";
            }
        }
        T += "}";
        std::cout << T <<"\n";


        std::string P = "P = {\n";
        for (auto & rule : rules) {
            P += "    " + rule.first;


            P += "\t-> ";
            P += "`";
            if (rule.second.empty()) {
                P += "`\n";
                continue;
            }
            for (int j=0; j < rule.second.size(); j++) {
                P += rule.second[j];
                if (j != rule.second.size()-1) {
                    P += " ";
                }
                else {
                    P += "`\n";
                }

            }
        }
        P += "}";
        std::cout << P <<"\n";

        std::cout << "S = " + startsymbol << std::endl;


}



CFG1::CFG1() {
        startsymbol = "S";
}

CFG1::CFG1(const std::string& inputfile) {
// inlezen uit file
    std::ifstream input(inputfile);
    json j;
    input >> j;

    for (auto &var : j["Variables"]) {
        variables.push_back(var);
    }
    std::sort(variables.begin(), variables.end());

    for (auto &terminal : j["Terminals"]) {
        std::string s = to_string(terminal);
        auto terminal_Terminal = std::string(1, s[1]);
        terminals.push_back(terminal_Terminal);
    }
    std::sort(terminals.begin(), terminals.end());

    for (auto& rule : j["Productions"]) {
        Rule new_rule;
        new_rule.first = rule["head"];
        ProductionBody body;
        for (auto& symbol : rule["body"]) {
            body.push_back(symbol);
        }
        new_rule.second = body;
        rules.push_back(new_rule);
    }
//    std::sort(rules.begin(), rules.end());

    std::string start_string = j["Start"];
    startsymbol = start_string.c_str()[0];

}

bool CFG1::is_terminal(Terminal t) const {
    return std::find(terminals.begin(), terminals.end(), t) != terminals.end();
}

std::vector<Terminal> CFG1::first(std::string symbol) const{
    std::vector<Terminal> result;

    if (symbol == "") {
        result.push_back(symbol);
        return result;
    }
    if (symbol.size() == 1 && is_terminal(symbol)) {
        result.push_back(symbol);
        return result;
    }



    for (auto rule : rules) {
        if (rule.first == symbol) {
            if (rule.second.empty()) {
                result.push_back("");    // Epsilon
                continue;
            }
            auto tmp = first(rule.second[0]);
            result.insert(
                    result.end(),
                    tmp.begin(),
                    tmp.end()
                    );
        }
    }
    return result;
}



std::vector<Terminal> CFG1::follow(std::string symbol) const{
    std::vector<Terminal> result;
    if (symbol == startsymbol)
        result.push_back("<EOS>");


    for (auto rule : rules) {
        for (auto it=rule.second.begin(); it!=rule.second.end(); it++) {
            auto current_symbol = *it;
            auto next = std::next(it);
            auto tmp1 = first(rule.second);

            if (current_symbol == symbol &&
            (next == rule.second.end() ||
            std::find(tmp1.begin(), tmp1.end(), "") != tmp1.end())) {
                auto tmp = follow(rule.first);
                result.insert(
                        result.end(),
                        tmp.begin(),
                        tmp.end()
                        );
            }


            else if (current_symbol == symbol && next != rule.second.end()) {
                auto next_symbol = *next;
                auto tmp = first(next_symbol);
                result.insert(
                        result.end(),
                        tmp.begin(),
                        tmp.end()
                        );
            }

        }
    }

    // Removing duplicates
    std::set<std::string> tmp(result.begin(), result.end());
    std::vector<std::string> tmp2(tmp.begin(), tmp.end());
    result = tmp2;
    return result;
}


void CFG1::print_first() {
    std::cout << " >> FIRST:" << std::endl;
    for (auto variable : variables) {

        auto f = first(variable);
        std::string out = "    " + variable + ": {";
        for (auto terminal : f) {
            out += terminal + ", ";
        }

        if (! f.empty()) {
            out.pop_back();
            out.pop_back();
        }
        out += "}";
        std::cout << out << std::endl;
    }
}

void CFG1::print_follow() {
    std::cout << " >> FOLLOW:" << std::endl;
    for (auto variable : variables) {

        auto f = follow(variable);
        std::string out = "    " + variable + ": {";
        for (auto terminal : f) {
            out += terminal + ", ";
        }

        if (! f.empty()) {
            out.pop_back();
            out.pop_back();
        }
        out += "}";
        std::cout << out << std::endl;
    }
}

void CFG1::ll() {
    std::cout << ">>> Building LL(1) Table" << std::endl;
    print_first();
    print_follow();
    std::cout << ">>> Table is built." << std::endl << std::endl;
    std::cout << std::string(37, '-') << std::endl << std::endl;

    ParseTable table(variables, terminals);
    for (const auto& rule : rules) {
        auto first_rhs = first(rule.second);
        for (const auto& terminal : first_rhs) {
            table.addRule(rule.first, terminal, rule.second);
        }
        if (std::find(first_rhs.begin(), first_rhs.end(), "") != first_rhs.end()) {
            for (const auto& terminal : follow(rule.first)) {
                            table.addRule(rule.first, terminal, rule.second);

            }
        }
    }
    table.print();

}

std::vector<Terminal> CFG1::first(std::vector<std::string> body) const {
    std::vector<std::string> result;
    bool has_epsilon{true};
    for (const auto& symbol : body) {
        auto tmp = first(symbol);
        result.insert(
                result.end(),
                tmp.begin(),
                tmp.end()
                );
        if (std::find(tmp.begin(), tmp.end(), "") == tmp.end()) {
            has_epsilon = false;
            break;
        }
    }
    if (has_epsilon)
        result.push_back("");
    return result;
}





