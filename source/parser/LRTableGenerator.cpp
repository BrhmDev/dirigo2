//
// Created by goeie on 11/18/2024.
//

#include <algorithm>
#include "LRTableGenerator.h"

int LRTable::Action::getShift() const {
    return actionType == ActionType::SHIFT ? value : -1;
}

int LRTable::Action::getProduction() const {
    return actionType == ActionType::REDUCE ? value : -1;
}


LRTable::Action& LRTable::entry::action(int terminal) {
    return actions[terminal];
}

int& LRTable::entry::gotoVariable(int variable) {
    return gotos[variable];
}

LRTable::Action LRTable::LRTable::getAction(int state, int terminal) {
    return entries[state].action(terminal);
}

void LRTable::setAction(int state, Terminal terminal, int newState) {
    entries[state].action(terminal) = Action {ActionType::SHIFT, newState};
}

int LRTable::LRTable::getJump(int state, int variable) {
    return entries[state].gotoVariable(variable);
}

int LRTable::LRTable::nrOfStates() const {
    return entries.size();
}

void LRTable::setSymbol(int state, Symbol symbol, int newState) {
    if (symbol.type == SymbolType::TERMINAL) {
        entries[state].action(symbol.value) = Action {ActionType::SHIFT, newState};
    } else {
        entries[state].gotoVariable(symbol.value) = newState;
    }
}

void LRTable::setReduction(int state, Terminal terminal, int productionIdx) {
    entries[state].action(terminal) = {ActionType::REDUCE, productionIdx};
}

void LRTable::setReductions(int state, const std::set<Terminal>& terminals, int productionIdx) {
    for (const Terminal &t: terminals) {
        setReduction(state, t, productionIdx);
    }
}

LRTable LRTableGenerator::generateTable(CFG& cfg) {
    cfg = cfg;
    // transitionTable = LRTransitionTable();
    states = std::vector<LRState>();
    stateCount = 0;

    // precomputing steps
    variableToProductions = std::vector<std::vector<int>>(cfg.variableCount());
    for (int i = 0; i < cfg.productions.size(); ++i) {
        variableToProductions[cfg.productions[i].variable].emplace_back(i);
    }

    variableToLeftMostProductions = std::vector<std::vector<int>>(cfg.variableCount());
    for (Variable v = 0; v < cfg.variableCount(); ++v) {
        variableToLeftMostProductions[v] = getLeftMostProductions({SymbolType::VARIABLE, v});
    }

    nullableVariables = std::set<Variable>();
    for (int i = 0; i < cfg.variableCount(); ++i) {
        for (const auto &productionIdx : variableToProductions[i]) {
            if (cfg.productions[productionIdx].body.empty()) {
                nullableVariables.emplace(i);
                break;
            }
        }
    }

    generateTable(0);
}
std::set<Terminal> LRTableGenerator::first(int i, const std::vector<Symbol>& symbols, const std::set<Terminal>& defaultAhead) {
    std::set<Terminal> result;
    first(i, symbols, result, defaultAhead);
    return result;
}

void LRTableGenerator::first(int i, const std::vector<Symbol>& symbols, std::set<Terminal>& result,const std::set<Terminal>& defaultAhead) {
    if (i >= symbols.size() + 1) return;
    if (symbols[0].type == SymbolType::TERMINAL) {
        result.emplace(symbols[0].value);
        return;
    }

    bool nullable = false;
    for (const auto &productionIdx : variableToLeftMostProductions[symbols[i].value]) {
        auto production = cfg.productions[productionIdx];
        if (production.body.empty()) {
            nullable = true;
            continue;
        }
        if (production.body[0].type == SymbolType::TERMINAL) {
            result.emplace(production.body[0].value);
        }
    }
    if (nullable && i == symbols.size() - 1) {
        result.insert(defaultAhead.begin(), defaultAhead.end());
    } else if (nullable && std::find(symbols.begin(), symbols.begin() + i, symbols[i]) == symbols.end()) {
        first(i + 1, symbols, result);
    }
}

void LRTableGenerator::generateState(int currentState, const LRState& stateID) {
    std::set<LRProduction> stateProductions = stateID.initialProductions;
    closure(stateID.initialProductions, stateProductions);

    std::map<Symbol, std::vector<LRProduction>> firstSymbolToStateProduction;
    for (const LRProduction &p : stateProductions) {
        Production cfgProduction = cfg.productions[p.production];
        if (p.dotIdx >= cfgProduction.body.size()) {
            // reduce
            lrTable.setReductions(currentState,p.lookAhead,p.production);
            continue;
        }
        firstSymbolToStateProduction[cfgProduction.body[0]].emplace_back(p);
    }
    for (const auto &item: firstSymbolToStateProduction) {
        Symbol firstSymbol = item.first;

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
        lrTable.setSymbol(currentState, firstSymbol, newStateIdx);
    }
}

void LRTableGenerator::closure(const LRProduction& production, std::set<LRProduction>& result) {
    Production cfgProduction = cfg.productions[production.production];
    if (cfgProduction.body.empty()) return;
    Symbol nextSymbol = cfgProduction.body[production.dotIdx];
    if (nextSymbol.type != SymbolType::VARIABLE) return;

    std::set<Terminal> ahead = first(production.dotIdx + 1, cfgProduction.body, production.lookAhead);
    for (const auto &newProductionIdx : variableToProductions[nextSymbol.value]) {
        LRProduction newProduction = {0, newProductionIdx, ahead};
        if (!result.contains(newProduction)) {
            result.emplace(newProduction);
            closure(newProduction, result);
        }
    }
}

void LRTableGenerator::closure(const std::set<LRProduction>& productions, std::set<LRProduction>& result) {
    for (const auto &p : productions) {
        closure(p, result);
    }
}

void LRTableGenerator::getLeftMostProductionsRecursive(std::vector<int>& result, std::set<Variable>& variablesChecked ,Symbol s) {
    auto newProductions = variableToProductions[s.value];
    result.insert(result.end(), newProductions.begin(), newProductions.end());
    for (const auto &productionIdx: newProductions) {
        Production production = cfg.productions[productionIdx];
        if (production.body.empty()) continue;
        Symbol leftMostSymbol = production.body[0];
        if (leftMostSymbol.type == SymbolType::VARIABLE && !variablesChecked.contains(leftMostSymbol.value)) {
            variablesChecked.emplace(leftMostSymbol.value);
            getLeftMostProductionsRecursive(result, variablesChecked, leftMostSymbol);
        }
    }
}

std::vector<int> LRTableGenerator::getLeftMostProductions(Symbol s) {
    if (s.type == SymbolType::TERMINAL) return {};
    std::vector<int> result;
    std::set<Variable> varsChecked;
    getLeftMostProductionsRecursive(result, varsChecked, s);
    return result;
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
