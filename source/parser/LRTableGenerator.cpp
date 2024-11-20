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

int& LRTable::entry::jump(int variable) {
    return jumps[variable];
}

LRTable::Action LRTable::LRTable::getAction(int state, int terminal) {
    return entries[state].action(terminal);
}

void LRTable::setAction(int state, Terminal terminal, int newState) {
    entries[state].action(terminal) = Action {ActionType::SHIFT, newState};
}

int LRTable::LRTable::getJump(int state, int variable) {
    return entries[state].jump(variable);
}

int LRTable::LRTable::nrOfStates() const {
    return entries.size();
}

void LRTable::setSymbol(int state, Symbol symbol, int newState) {
    if (symbol.type == SymbolType::TERMINAL) {
        entries[state].action(symbol.value) = Action {ActionType::SHIFT, newState};
    } else {
        entries[state].jump(symbol.value) = newState;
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

int LRTableGenerator::generateState(int currentState, const StateProduction& stateProduction) {
    LRState stateID {stateProduction};
    Production cfgProduction = cfg.productions[stateProduction.production];
    Symbol nextSymbol = cfgProduction.body[stateProduction.dotIdx];

    if (stateProduction.dotIdx >= cfgProduction.body.size()) {
        lrTable.setReductions(currentState, stateProduction.lookAhead, stateProduction.production);
    }

    if (nextSymbol.type == SymbolType::VARIABLE) {
        std::set<Terminal> ahead = first(stateProduction.dotIdx + 1, cfgProduction.body, stateProduction.lookAhead);

        for (const auto &newProductionIdx : variableToProductions[nextSymbol.value]) {
            auto newCfgProduction = cfg.productions[newProductionIdx];
            if (newCfgProduction.body.empty()) {
                // reduce
                lrTable.setReductions(currentState, ahead, newProductionIdx);
            } else {
                auto leftMostSymbol = cfgProduction.body[0];

                // add transition to new state
                int newState = -1;
                StateProduction newStateProduction = {1, newProductionIdx, ahead};
                auto it = std::find(states.begin(), states.end(), LRState {newStateProduction});
                if (it != states.end()) {
                    newState = it - states.begin();
                } else {
                    newState = stateCount++;
                    generateState(newState, newStateProduction);
                }
                lrTable.setSymbol(currentState, leftMostSymbol, newState);

                if (leftMostSymbol.type == SymbolType::VARIABLE) {
                    // continue generatign rest of current state
                    generateState(currentState, StateProduction {0, newProductionIdx, ahead});
                }
            }
        }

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

bool LRTableGenerator::StateProduction::operator==(const LRTableGenerator::StateProduction &rhs) const {
    return dotIdx == rhs.dotIdx
        && production == rhs.production
        && lookAhead == rhs.lookAhead;
}

bool LRTableGenerator::LRState::operator==(const LRTableGenerator::LRState &rhs) const {
    return stateProduction == rhs.stateProduction;
}
