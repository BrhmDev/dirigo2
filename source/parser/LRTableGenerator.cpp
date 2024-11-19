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

    generateTable(0);
}
std::vector<Terminal> first(std::vector<Symbol> symbols, LRS) {

}

int LRTableGenerator::generateTable(StateProduction& stateProduction) {
    LRState stateID;
    int currentState = stateCount++;
    Production cfgProduction = cfg.productions[stateProduction.production];
    Symbol nextSymbol = cfgProduction.body[stateProduction.dotIdx];
    if (stateProduction.dotIdx >= cfgProduction.body.size()) {
        lrTable.setReduction(currentState, , stateProduction.production);
    }

    stateID.stateProduction = stateProduction;
    if (nextSymbol.type == SymbolType::VARIABLE) {
        for (const auto &productionIdx : variableToLeftMostProductions[nextSymbol.value]) {
            auto production = cfg.productions[productionIdx];
            if (production.body.empty()) continue;
            StateProduction newStateProduction = {1, productionIdx}; // calc lookahead too

            auto it = std::find(states.begin(), states.end(), LRState {newStateProduction});
            int newState = -1;
            bool alreadyExisted = false;
            if (it != states.end()) {
                newState = it - states.begin();
                alreadyExisted = true;
            } else {
                newState = generateTable(newStateProduction);
            }
            Symbol leftMostSymbol = production.body[0];
            lrTable.setSymbol(currentState, leftMostSymbol, newState);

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
