//
// Created by goeie on 11/18/2024.
//

#include "LRTableGenerator.h"

int LRTable::Action::getShift() const {
    return actionType == actionType::SHIFT ? value : -1;
}

int LRTable::Action::getProduction() const {
    return actionType == actionType::REDUCE ? value : -1;
}


LRTable::Action LRTable::entry::action(int state) {
    return actions[state];
}

int LRTable::entry::jump(int variable) {
    return jumps[variable];
}

LRTable::Action LRTable::LRTable::getAction(int state, int terminal) {
    return entries[state].action(terminal);
}

int LRTable::LRTable::getJump(int state, int variable) {
    return entries[state].jump(variable);
}

int LRTable::LRTable::nrOfStates() const {
    return entries.size();
}

LRTable LRTableGenerator::generateTable(CFG& cfg) {
    cfg = cfg;
    transitionTable = LRTransitionTable();
    states = std::vector<LRState>();
    stateCount = 0;

    // precomputing steps
    variableToProductions = std::vector<std::vector<Production>>(cfg.variableCount());
    for (const auto &production : cfg.productions) {
        variableToProductions[production.variable].emplace_back(production);
    }

    variableToLeftMostProductions = std::vector<std::vector<Production>>(cfg.variableCount());
    for (Variable v = 0; v < cfg.variableCount(); ++v) {
        variableToLeftMostProductions[v] = getLeftMostProductions({SymbolType::VARIABLE, v});
    }

    generateTable(0);
}
std::vector<Terminal> first(std::vector<Symbol> symbols, LRS) {

}

void LRTableGenerator::generateTable(int state, StateProduction& stateProduction) {
    LRState stateID;
    Production cfgProduction = cfg.productions[stateProduction.production];
    Symbol nextSymbol = cfgProduction.body[stateProduction.dotIdx];

    stateID.productions.emplace_back(stateProduction);
    if (nextSymbol.type == SymbolType::VARIABLE) {
        for (const auto &production : variableToLeftMostProductions[nextSymbol.value]) {
            stateID.productions.emplace_back(0, production);
        }
    }
}


void LRTableGenerator::getLeftMostProductionsRecursive(std::vector<Production>& result, std::set<Variable>& variablesChecked ,Symbol s) {
    auto newProductions = variableToProductions[s.value];
    result.insert(result.end(), newProductions.begin(), newProductions.end());
    for (const auto &production: newProductions) {
        if (production.body.empty()) continue;
        Symbol leftMostSymbol = production.body[0];
        if (leftMostSymbol.type == SymbolType::VARIABLE && !variablesChecked.contains(leftMostSymbol.value)) {
            variablesChecked.emplace(leftMostSymbol.value);
            getLeftMostProductionsRecursive(result, variablesChecked, leftMostSymbol);
        }
    }
}

std::vector<Production> LRTableGenerator::getLeftMostProductions(Symbol s) {
    if (s.type == SymbolType::TERMINAL) return {};
    std::vector<Production> result;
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
    return productions == rhs.productions;
}
