//
// Created by joachimverleysen on 11/9/24.
//

#ifndef CONTEXTFREEGRAMMAR_PARSETABLE_H
#define CONTEXTFREEGRAMMAR_PARSETABLE_H
#include <map>
#include <string>
#include <utility>
#include <vector>
#include <unordered_map>
#include <tuple>
#include <stdexcept>
#include <iostream>
#include "types.h"
struct ParseTable {
    std::map<Variable, std::map<Terminal, ProductionBody>> table;

    std::vector<std::string> variables_;
    std::vector<Terminal> terminals_;
    int nrColumns{0};
    int nrRows{0};
    std::vector<int> columnSizes;


    ParseTable(std::vector<Variable> variables, std::vector<Terminal>& terminals)
        : variables_(variables), terminals_(terminals){
        terminals_.push_back("<EOS>");
        nrColumns = terminals_.size() + 1;       // + 1 for header col
        nrRows = variables_.size() + 1;      // + 1 for header row
        columnSizes = std::vector<int>(nrColumns, 4);
        init_table();
    }

    void init_table() {
        for (const auto& variable : variables_) {
            for (const auto& terminal : terminals_) {
                table[variable][terminal] = ProductionBody{"<ERR>"};
            }
        }
    }

    void addRule(const Variable& variable, const Terminal& terminal, const ProductionBody & rule) {
        table[variable][terminal] = rule;
    }

    ProductionBody getRule(const Variable& variable, const Terminal& terminal) const {
        auto variableIt = table.find(variable);
        if (variableIt != table.end()) {
            auto terminalIt = variableIt->second.find(terminal);
            if (terminalIt != variableIt->second.end()) {
                return terminalIt->second;
            }

        }
        throw std::runtime_error("Geen productie gevonden voor het gegeven paar.");
    }

    void print() {
        updateColumnsizes();
        printHeaderRow();
        int row_index{0};
        for (const auto& variable : variables_) {
            std::vector<std::string> entries{variable};
            for (const auto& terminal : terminals_) {
                try {
                    auto rule = getRule(variable, terminal);
                    entries.push_back(rule2string(rule));
                }
                catch (std::runtime_error&) {
                    entries.push_back("");
                }
            }
            if (row_index++ == 0)
                printDashedRow();
            printEntryRow(entries);

        }
        printDashedRow();
    }


    void printHeaderRow() {
        std::string row;
        int index{0};

        // Header column (empty space)
        row += std::string(columnSizes[index++]+1, ' ');

        for (auto& terminal : terminals_) {
            updateColumnSize(index, terminal);
            row += "| " + terminal + std::string(columnSizes[index++] - 1 - terminal.size(), ' ');
        }
        row += "|";
        std::cout<<row<<std::endl;
    }

    void printDashedRow() {
        std::string row;
        for (auto s : columnSizes) {
            row += "|" + std::string(s, '-');
        }
        row += "|";
        std::cout<<row<<std::endl;
    }


    void printEntryRow(std::vector<std::string> entries) {
        std::string row;
        int index{0};

        for (auto& entry : entries) {
            updateColumnSize(index, entry);
            row += "| " + entry +  std::string(columnSizes[index++] - 1 - entry.size(), ' ');
        }
        row += "|";
        std::cout<<row<<std::endl;

    }
    void updateColumnsizes() {
        // Check header-row sizes
        int index{1};
        for (auto& terminal : terminals_) {
            updateColumnSize(index++, terminal);
        }

        // Check header-column sizes
        for (auto& variable : variables_) {
            updateColumnSize(0, variable);
        }

        // Check entry-sizes
        for (const auto& variable : variables_) {
            int column_index{1};
            for (const auto& terminal : terminals_) {
                try {
                    auto rule = getRule(variable, terminal);
                    std::string entry = rule2string(rule);
                    updateColumnSize(column_index++, entry);
                }
                catch (std::runtime_error& e) {
                    column_index++;
                    continue;
                }
            }
        }

    }

    void updateColumnSize(int col_index, std::string entry) {
        int min_size{4};
        if (entry.empty())
            min_size = 4;
        else
            min_size = computeMinimumColsize(entry);
        if (min_size > columnSizes[col_index])
            columnSizes[col_index] = min_size;
    }

    std::string rule2string(const ProductionBody& rule) {
        if (rule.size() == 1 &&
        (rule[0] == "<EOS>" || rule[0] == "<ERR>") )
            return rule[0];
        std::string result{"`"};
        if (rule.empty())
            return "";
        for (auto symbol : rule) {
            result += symbol + " ";
        }
        result.pop_back();
        result += "`";
        return result;
    }


    int computeMinimumColsize(std::string entry) {
        if (entry.empty())
            return 4;
        return 3 + entry.size();
    }




};

#endif //CONTEXTFREEGRAMMAR_PARSETABLE_H
