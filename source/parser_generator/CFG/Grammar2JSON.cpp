//
// Created by joachimverleysen on 11/21/24.
//
#include "Grammar2JSON.h"

void Grammar2JSON::convert(const std::string &content, std::ostream &json_out, std::vector<std::string> &yaccStrings) {
        std::set<Variable> variables;
        std::set<Terminal> terminals;
        std::vector<Rule> productions;
        std::string startsymbol;
        std::istringstream stream(content);
        std::string line;

        int lineNr = 1;
        int production_lineNr=0;
        std::string productionGroup;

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
                productionGroup += line;
                production_lineNr++;
            }
            if (line.empty() || stream.eof() || line=="\r") {
                processProductionGroup(productionGroup, productions, variables, terminals, yaccStrings);
                productionGroup.clear();
                production_lineNr = 0;
            }

        }
    writeJSON(json_out, variables, terminals, productions, startsymbol);
}


void Grammar2JSON::processProductionGroup(std::string &production_group, std::vector<Rule> &productions, std::set<Variable> &variables,
                                          std::set<Terminal> &terminals, std::vector<std::string> &yacc_strings) {
    std::string body_string;
    int pos{0};
    auto head = getHead(production_group);
    pos += head.size() + 3;


    while (pos <= production_group.size()) {
        if (production_group[pos] == '\r') {
            pos++;
            continue;
        }
        body_string += production_group[pos];
        if (production_group[pos] == '\r') {
            pos++;
            continue;
        }
        if (production_group[pos] == '|' || pos == production_group.size()) {
            auto p = processProduction(body_string, variables, terminals, head);
            productions.push_back(p);
            yacc_strings.push_back(getYACC(body_string));
            body_string.clear();
            pos++;
            continue;
        }
        pos++;
    }

}


Grammar2JSON::Rule
Grammar2JSON::processProduction(std::string &body_string, std::set<Variable> &variables, std::set<Terminal> &terminals,
                                Variable &head) {
    Rule rule;
    ProductionBody body;

    size_t pos = 0;

    variables.emplace(head);
    rule.first = head;
    while (pos < body_string.size()) {

        // Begin of <Variable>
        if (body_string[pos] == '<') {
            auto variable = processVariable(body_string, pos);
            body.push_back(variable);
            variables.emplace(variable);
            pos += variable.size() + 1;
            continue;
        }
        // Begin of %Terminal%
        if (body_string[pos] == '%') {
            auto terminal = processTerminal(body_string, pos);
            body.push_back(terminal);
            terminals.emplace(terminal);
            pos += terminal.size() + 1;
            continue;
        }
        pos++;
    }
    rule.second = body;
    return rule;

}



Grammar2JSON::Variable Grammar2JSON::processVariable(std::string &production, int pos) {
    Variable variable;
    while(production[pos] != '>') {
        variable += production[pos++];
    }
    variable += ">";
    return variable;
}

Grammar2JSON::Terminal Grammar2JSON::processTerminal(std::string &production, size_t pos) {
    Terminal terminal = "%";
    pos++;
    while(production[pos] != '%') {
        terminal += production[pos++];
    }
    terminal += "%";
    return terminal;
}

void Grammar2JSON::writeJSON(std::ostream &json_out, std::set<Variable> &variables, std::set<Terminal> &terminals,
                             std::vector<Rule> &productions, std::string &startsymbol) {
    json_out << "{" << "\n";
    writeVariables(json_out, variables);
    writeTerminals(json_out, terminals);
    writeProductions(json_out, productions);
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

void Grammar2JSON::writeProductions(std::ostream &json_out, std::vector<Rule> &productions) {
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
    while (topline[pos-1] != '>')
        startsymbol += topline[pos++];

    return startsymbol;
}

std::string Grammar2JSON::getYACC(const std::string &production) {
    // Starting at end of a production
    size_t pos = production.find('{');
    if (pos == std::string::npos) {
        return "";
    }
    pos++;
    std::string yacc;
    while (production[pos] != '}') {
        yacc += production[pos++];
    }
    return yacc;
}


Grammar2JSON::Variable Grammar2JSON::getHead(std::string &production_group) {
    size_t pos{0};
    while (production_group[pos] != '<')
        pos++;
    auto head = processVariable(production_group, pos);
    return head;
}
