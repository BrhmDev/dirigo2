
#include <algorithm>
#include <cassert>
#include <iostream>
#include "LRTableGenerator.h"

using namespace Grammar;

LRTable LRTableGenerator::generateTable(CFG& cfg) {
    this->cfg = &cfg;
    lrTable = LRTable(cfg.variableCount(), cfg.terminalCount());
    states = std::vector<LRState>();
    endOfInput = cfg.terminalCount();

    std::vector<LRTable::Reduction> reductions(cfg.productions.size());
    for (int i = 0; i < cfg.productions.size(); ++i) {
        auto p = cfg.productions[i];
        reductions[i] = {p.variable, p.body.size()};
    }
    lrTable.setReductions(reductions);

    stateCount = 0;

    // precomputing steps
    variableToProductions = std::vector<std::vector<int>>(cfg.variableCount());
    for (int i = 0; i < cfg.productions.size(); ++i) {
        variableToProductions[cfg.productions[i].variable].emplace_back(i);
    }

    precomputeFirst();

    nullableVariables = std::set<Variable>();
    for (int i = 0; i < cfg.variableCount(); ++i) {
        for (const auto &productionIdx : variableToProductions[i]) {
            if (cfg.productions[productionIdx].body.empty()) {
                nullableVariables.emplace(i);
                break;
            }
        }
    }


    // augment cfg
    augmentedStart = cfg.addVariable("S'");
    int productionIdx = cfg.addProduction({augmentedStart, {Symbol {SymbolType::VARIABLE, cfg.startVariable}}});

    generateState(stateCount++, LRState {{LRProduction {0, productionIdx, {endOfInput}}}});
    return lrTable;
}

void LRTableGenerator::precomputeFirst() {
    std::vector<std::set<Variable>> firstSymbolMap(cfg->variableCount());
    for (Variable v = 0; v < cfg->variableCount(); ++v) {
        for (const auto &productionIdx : variableToProductions[v]) {
            Production cfgProduction = cfg->productions[productionIdx];
            if (cfgProduction.body.empty()) continue;
            if (cfgProduction.body[0].type == SymbolType::VARIABLE) {
                firstSymbolMap[v].emplace(cfgProduction.body[0].value);
            } else {
                firstTerminalMap[v].emplace(cfgProduction.body[0].value);
            }
        }
    }
    bool noChange = false;
    while (!noChange) {
        noChange = true;
        for (Variable v = 0; v < cfg->variableCount(); ++v) {
            auto vars = variableToProductions[v];
            for (const auto &firstV : firstSymbolMap[v]) {

                auto& firstElements = firstTerminalMap[v];
                size_t currentSize = firstTerminalMap[v].size();

                auto newElements = firstTerminalMap[firstV];
                firstElements.insert(newElements.begin(), newElements.end());
                if (currentSize != firstElements.size()) {
                    noChange = false;
                }
            }
        }
    }
}

std::set<Terminal> LRTableGenerator::first(int i, const std::vector<Symbol>& symbols, const std::set<Terminal>& defaultAhead) {
    std::set<Terminal> result;
    first(i, symbols, result, defaultAhead);
    return result;
}

void LRTableGenerator::first(int i, const std::vector<Symbol>& symbols, std::set<Terminal>& result,const std::set<Terminal>& defaultAhead) {
    for (; i < symbols.size(); ++i) {
        Symbol s = symbols[i];
        if (s.type == SymbolType::TERMINAL) {
            result.emplace(s.value);
            return;
        }
        result.insert(firstTerminalMap[s.value].begin(), firstTerminalMap[s.value].end());
        if (!nullableVariables.contains(s.value)) {
            break;
        }
    }
    if (i == symbols.size()) {
        result.insert(defaultAhead.begin(), defaultAhead.end());
    }
}

void LRTableGenerator::printProduction(const LRProduction& production, std::ostream& stream) {
    auto cfgProduction = cfg->productions[production.production];
    stream << cfg->getVariableName(cfgProduction.variable) << " =>";
    for (int i = 0; i < cfgProduction.body.size(); ++i) {
        if (i == production.dotIdx) {
            stream << " .";
        }
        stream << " " << cfg->getSymbolName(cfgProduction.body[i]);
    }
    if (cfgProduction.body.size() == production.dotIdx) stream << " .";
    stream << " , ";
    for (Terminal t: production.lookAhead) {
        std::string terminalName;
        if (cfg->terminalCount() == t) { // end of string
            terminalName = "$";
        } else {
            terminalName = cfg->getTerminalName(t);
        }
        stream << terminalName << " | ";
    }
    stream << std::endl;
}

void LRTableGenerator::printProductions(const std::set<LRProduction>& productions, std::ostream& stream) {
    for (const auto &item: productions) {
        printProduction(item, stream);
    }
}

void LRTableGenerator::printProductions(const std::vector<LRProduction>& productions, std::ostream stream) {
    for (const auto &item: productions) {
        printProduction(item, stream);
    }
}

void LRTableGenerator::generateState(int currentState, const LRState& stateID) {
    states.emplace_back(stateID);
    auto stateProductions = closure(stateID.initialProductions);

    // debug
    // std::cout << "State: " << currentState << std::endl;
    // printProductions(stateProductions, std::cout);
    // std::cout << std::endl << std::endl;

    std::map<Symbol, std::vector<LRProduction>> nextSymbolToStateProduction;
    for (const LRProduction &p : stateProductions) {
        Production cfgProduction = cfg->productions[p.production];
        if (p.dotIdx >= cfgProduction.body.size()) {
            if (cfgProduction.variable == augmentedStart) {
                lrTable.setAccept(currentState, endOfInput);
                return;
            }
            // reduce
            bool success = lrTable.setReductionActions(currentState, p.lookAhead, p.production);
            if (!success) std::cerr << "Error in state: " + std::to_string(currentState) + ", tried to reduce but action already present." << std::endl;
            continue;
        }
        nextSymbolToStateProduction[cfgProduction.body[p.dotIdx]].emplace_back(p);
    }

    for (const auto &item: nextSymbolToStateProduction) {
        Symbol nextSymbol = item.first;

        std::vector<LRProduction> newStateInitialProductions = item.second;
        for (LRProduction& p: newStateInitialProductions) {
            p.dotIdx++;
        }

        LRState newState = {std::set<LRProduction>(newStateInitialProductions.begin(), newStateInitialProductions.end())};
        auto it = std::find(states.begin(), states.end(), newState);

        int newStateIdx;
        if (it != states.end()) {
            newStateIdx = it - states.begin();
        } else {
            newStateIdx = stateCount++;
            generateState(newStateIdx, newState);
        }
        // shift or goto
        bool success = lrTable.setSymbolTransition(currentState, nextSymbol, newStateIdx);
        if (!success) std::cerr << "Error in state: " + std::to_string(currentState) + ", tried to shift but action already present." << std::endl;
    }
}

void LRTableGenerator::closure(const LRProduction& production, std::set<LRProduction, CompareExcludingLookAhead>& result) {
    Production cfgProduction = cfg->productions[production.production];
    if (production.dotIdx >= cfgProduction.body.size()) return;
    Symbol nextSymbol = cfgProduction.body[production.dotIdx];
    if (nextSymbol.type != SymbolType::VARIABLE) return;

    std::set<Terminal> ahead = first(production.dotIdx + 1, cfgProduction.body, production.lookAhead);
    for (const auto &newProductionIdx : variableToProductions[nextSymbol.value]) {
        LRProduction newProduction = {0, newProductionIdx, ahead};
        auto existing  = result.find(newProduction);
        if (existing != result.end()) {
            auto& existingProd = *existing;

            newProduction.lookAhead.insert(existingProd.lookAhead.begin(), existingProd.lookAhead.end());
            if (existingProd.lookAhead.size() == newProduction.lookAhead.size()) {
                return;
            }
            result.erase(existingProd);
        }
        result.emplace(newProduction);
        closure(newProduction, result);
    }
}

std::set<LRTableGenerator::LRProduction> LRTableGenerator::closure(const std::set<LRProduction>& productions) {
    std::set<LRProduction, CompareExcludingLookAhead> result;
    result.insert(productions.begin(), productions.end());
    for (const auto &p : productions) {
        closure(p, result);
    }
    return {result.begin(), result.end()};
}

bool LRTableGenerator::LRProduction::operator==(const LRTableGenerator::LRProduction &rhs) const {
    return dotIdx == rhs.dotIdx
        && production == rhs.production
        && lookAhead == rhs.lookAhead;
}

bool LRTableGenerator::LRProduction::operator<(const LRTableGenerator::LRProduction &rhs) const {
    if (dotIdx != rhs.dotIdx) return dotIdx < rhs.dotIdx;
    if (production != rhs.production) return production < rhs.production;
    return lookAhead < rhs.lookAhead;
}

bool LRTableGenerator::LRState::operator==(const LRTableGenerator::LRState &rhs) const {
    return initialProductions == rhs.initialProductions;
}

bool LRTableGenerator::CompareExcludingLookAhead::operator()(const LRTableGenerator::LRProduction &a,
                                                             const LRTableGenerator::LRProduction &b) const {
    if (a.dotIdx != b.dotIdx) return a.dotIdx < b.dotIdx;
    return a.production < b.production;
}
