//
// Created by joachimverleysen on 11/21/24.
//
#include "Grammar2JSON.h"

void Grammar2JSON::convert(const std::string &content, std::ostream &json_out, std::vector<std::string> &YACC_strings) {
        std::set<Variable> variables;
        std::set<Terminal> terminals;
        std::set<Rule> productions;
        std::string startsymbol;
        std::istringstream stream(content);
        std::string line;

        int lineNr = 1;
        int production_lineNr=0;
        std::string production;

        std::string topline;
        if (std::getline(stream, topline)) {
            startsymbol = getStartSymbol(topline);
            variables.emplace(startsymbol);
        }

        while (std::getline(stream, line)) {
            lineNr++;
            if ((line.empty() || line == "\r") && production_lineNr == 0 || line.starts_with("#"))
                continue;
            if (production_lineNr++ == 0 && line.find("=>") == std::string::npos) {
                throw std::invalid_argument("Syntax error in grammar on line: " + std::to_string(lineNr) + " Did not find '=>'");
            }
            if (!line.empty()) {
                production += line;
                production_lineNr++;
            }
            if (line.empty() || stream.eof() || line=="\r") {
                // For every production HEAD, one yacc string is parsed
                YACC_strings.push_back(getYACC(production));

                processProduction(production, productions, variables, terminals);
                production.clear();
                production_lineNr = 0;
            }

        }
    writeJSON(json_out, variables, terminals, productions, startsymbol);
}

void Grammar2JSON::processProduction(std::string &production, std::set<Rule> &productions, std::set<Variable> &variables,
                                     std::set<Terminal> &terminals) {
    Variable head;
    size_t pos = 0;
    while (production[pos] != '<')
        pos++;
    head = processVariable(production, pos);
    variables.emplace(head);
    pos += head.size()+1;
    ProductionBody body;
    char current_char;
    while (pos < production.size()) {
        current_char = production[pos];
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
        pos++;
    }
    Rule rule{head, body};
    productions.emplace(rule);

}

Grammar2JSON::Variable Grammar2JSON::processVariable(std::string &production, int pos) {
    Variable variable;
    while(production[pos] != '>') {
        variable += production[pos++];
    }
    variable += ">";
    return variable;
}

Grammar2JSON::Terminal Grammar2JSON::processTerminal(std::string &production, int pos) {
    Terminal terminal = "%";
    pos++;
    while(production[pos] != '%') {
        terminal += production[pos++];
    }
    terminal += "%";
    return terminal;
}

void Grammar2JSON::writeJSON(std::ostream &json_out, std::set<Variable> &variables, std::set<Terminal> &terminals,
                             std::set<Rule> &productions, std::string &startsymbol) {
    json_out << "{" << "\n";
    writeVariables(json_out, variables);
    writeTerminals(json_out, terminals);
    writeProductons(json_out, productions);
    writeStartSymbol(json_out, startsymbol);
    json_out << "}" << "\n";

}

void Grammar2JSON::writeVariables(std::ostream &json_out, std::set<Variable> &variables) {
    std::string result;
    result += "  \"Variables\": [";
    for (auto v : variables) {
        result += "\"" + v + "\", ";
    }
    result.pop_back();
    result.pop_back();
    result += "],\n";
    json_out << result;
}

void Grammar2JSON::writeTerminals(std::ostream &json_out, std::set<Terminal> &terminals) {
    std::string result;
    result += "  \"Terminals\": [";
    for (auto t : terminals) {
        result += "\"" + t + "\", ";
    }
    result.pop_back();
    result.pop_back();
    result += "],\n";
    json_out << result;
}

void Grammar2JSON::writeProductons(std::ostream &json_out, std::set<Rule> &productions) {
    std::string result;
    result += "  \"Productions\": [\n";
    for (const auto& production : productions) {
        result += "    ";
        result += R"({"head": ")" + production.first + R"(", "body": [)";
        for (const auto& symbol : production.second) {
            result += "\"" + symbol + "\", ";
        }
        if (! production.second.empty()) {
            result.pop_back();
            result.pop_back();
        }
        result += "]},\n";
    }
    result.pop_back();
    result.pop_back();  // Remove comma after last production
    result += "\n  ],\n";
    json_out << result;
}

void Grammar2JSON::writeStartSymbol(std::ostream &json_out, std::string &startsymbol) {
    std::string result = "  ";
    result += R"("Start": ")" + startsymbol + "\"\n";
    json_out << result;
}

std::string Grammar2JSON::getStartSymbol(std::string &topline) {
    std::string startsymbol;
    if (topline.find("start:") == std::string::npos)
        throw std::string("Syntax error in grammar_file: no startsymbol specified");
    int pos = 0;
    while (topline[pos] != '<')
        pos++;
    while (pos < topline.size())
        startsymbol += topline[pos++];

    return startsymbol;
}

std::string Grammar2JSON::getYACC(std::string &production) {
    if (production.find("$$") == std::string::npos)
        return "";
    std::string result;
    int pos{0};
    auto current_char = production[pos];
    while (production[pos] != '$')
        pos++;
    while (production[pos] != '}')
        result += production[pos++];
    return result;
}
