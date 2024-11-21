//
// Created by goeie on 11/18/2024.
//

#include <algorithm>
#include "LRTableGenerator.h"

State LRTable::Action::getShift() const {
    return actionType == ActionType::SHIFT ? value : -1;
}

int LRTable::Action::getProduction() const {
    return actionType == ActionType::REDUCE ? value : -1;
}

LRTable::Action LRTable::Action::shift(State state) {
    return LRTable::Action(ActionType::SHIFT, state);
}


LRTable::Action& LRTable::entry::action(int terminal) {
    return actions[terminal];
}

State& LRTable::entry::gotoVariable(Variable variable) {
    return gotos[variable];
}

LRTable::Action LRTable::LRTable::getAction(State state, Terminal terminal) {
    return entries[state].action(terminal);
}

void LRTable::setAction(State state, Terminal terminal, State newState) {
    entries[state].action(terminal) = Action::shift(newState);
}

State LRTable::LRTable::getGoto(State state, Variable variable) {
    return entries[state].gotoVariable(variable);
}

int LRTable::LRTable::nrOfStates() const {
    return entries.size();
}

void LRTable::setSymbol(State state, Symbol symbol, State newState) {
    if (symbol.type == SymbolType::TERMINAL) {
        entries[state].action(symbol.value) = Action::shift(newState);
    } else {
        entries[state].gotoVariable(symbol.value) = newState;
    }
}

void LRTable::setReduction(State state, Terminal terminal, int productionIdx) {
    entries[state].action(terminal) = {ActionType::REDUCE, productionIdx};
}

void LRTable::setReductions(State state, const std::set<Terminal>& terminals, int productionIdx) {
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
    Variable newStart = cfg.addVarialbe("S'");
    int productionIdx = cfg.addProduction({newStart, {Symbol {SymbolType::VARIABLE, cfg.startVariable}}});

    generateState(stateCount++, LRState {{LRProduction {0, productionIdx, {}}}});
}

void LRTableGenerator::precomputeFirst() {
    std::vector<std::set<Symbol>> firstSymbolMap;
    for (Variable v = 0; v < cfg.variableCount(); ++v) {
        for (const auto &productionIdx : variableToProductions[v]) {
            Production cfgProduction = cfg.productions[productionIdx];
            if (cfgProduction.body.empty()) continue;
            firstSymbolMap[v].emplace(cfgProduction.body[0]);
        }
    }
    bool noChange = false;
    while (!noChange) {
        noChange = true;
        for (Variable v = 0; v < cfg.variableCount(); ++v) {
            for (const auto &productionIdx : variableToProductions[v]) {
                Production cfgProduction = cfg.productions[productionIdx];
                if (cfgProduction.body.empty()) continue;
                Symbol firstSymbol = cfgProduction.body[0];
                if (firstSymbol.type != SymbolType::TERMINAL) continue;

                auto& firstElements = firstSymbolMap[cfgProduction.variable];
                size_t currentSize = firstElements.size();

                auto newElements = firstSymbolMap[firstSymbol.value];
                firstElements.insert(newElements.begin(), newElements.end());
                if (currentSize != firstElements.size()) {
                    noChange = false;
                }
            }
        }
    }
    for (Variable v = 0; v < firstSymbolMap.size(); ++v) {
        auto sSet = firstSymbolMap[v];

        std::set<Terminal> terminalSet;
        for (const auto &s: sSet) {
            terminalSet.emplace(s.value);
        }
        firstMap[v] = terminalSet;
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
        result.insert(firstMap[s.value].begin(), firstMap[s.value].end());
        if (!nullableVariables.contains(s.value)) {
            break;
        }
    }
    if (i == symbols.size() - 1) {
        result.insert(defaultAhead.begin(), defaultAhead.end());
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
