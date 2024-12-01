
#include <algorithm>
#include <cassert>
#include <iostream>
#include "LRTableGenerator.h"

State LRTable::Action::getShift() const {
    assert(actionType == ActionType::SHIFT);
    return value;
}


LRTable::Action LRTable::Action::shift(State state) {
    return LRTable::Action(ActionType::SHIFT, state);
}

LRTable::Action LRTable::Action::reduce(Production& p) {
    return  Action {ActionType::REDUCE, static_cast<int32_t>((p.variable | (p.body.size() << 16)))};
}

LRTable::Action LRTable::Action::accept() {
    return Action {ActionType::ACCEPT, 0};
}
LRTable::Action::Action(LRTable::ActionType actionType, int32_t value) : value(value), actionType(actionType) {}

std::tuple<VariableType, size_t> LRTable::Action::getReduction() const {
    assert(actionType == ActionType::REDUCE);
    return std::tuple(static_cast<VariableType>(value & 0xFFFF), value >> 16);
}

LRTable::Action::Action(): actionType(ActionType::NONE), value(0) {}


LRTable::Action& LRTable::Entry::action(Terminal terminal) {
    return actions[terminal];
}

State& LRTable::Entry::gotoVariable(Variable variable) {
    return gotos[variable];
}

LRTable::Entry::Entry(size_t nrOfVariables, size_t nrOfTerminals) {
    actions = std::vector<Action>(nrOfTerminals);
    gotos = std::vector<State>(nrOfVariables, -1);
}

LRTable::Action LRTable::LRTable::getAction(State state, TokenType tokenType) {
    return entries[state].action(static_cast<Terminal>(tokenType));
}

State LRTable::LRTable::getGoto(State state, VariableType variable) {
    return entries[state].gotoVariable(static_cast<Variable>(variable));
}

size_t LRTable::LRTable::nrOfStates() const {
    return entries.size();
}

void LRTable::setSymbolTransition(State state, Symbol symbol, State newState) {
    ensureTableSize(state);
    if (symbol.type == SymbolType::TERMINAL) {
        entries[state].action(symbol.value) = Action::shift(newState);
    } else {
        entries[state].gotoVariable(symbol.value) = newState;
    }
}

void LRTable::setReduction(State state, Terminal terminal, Production& p) {
    ensureTableSize(state);
    entries[state].action(terminal) = Action::reduce(p);
}

void LRTable::setReductions(State state, const std::set<Terminal>& terminals, Production& p) {
    for (const Terminal &t: terminals) {
        setReduction(state, t, p);
    }
}

void LRTable::setAccept(State state, Terminal terminal) {
    ensureTableSize(state);
    entries[state].action(terminal) = Action::accept();
}

LRTable::LRTable(size_t nrOfVariables, size_t nrOfTerminals) : nrOfVariables(nrOfVariables),
                                                               nrOfTerminals(nrOfTerminals) {}

LRTable::LRTable() : LRTable(0, 0){}

void LRTable::ensureTableSize(State state) {
    entries.reserve(state + 1);
    for (size_t i = nrOfStates(); i <= state; ++i) {
        entries.emplace_back(nrOfVariables, nrOfTerminals);
    }
}

LRTable LRTableGenerator::generateTable(CFG& cfg) {
    this->cfg = &cfg;
    lrTable = LRTable(cfg.variableCount(), cfg.terminalCount());
    states = std::vector<LRState>();
    endOfInput = cfg.terminalCount();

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
    augmentedStart = cfg.addVarialbe("S'");
    int productionIdx = cfg.addProduction({augmentedStart, {Symbol {SymbolType::VARIABLE, cfg.startVariable}}});

    generateState(stateCount++, LRState {{LRProduction {0, productionIdx, {endOfInput}}}});
    return lrTable;
}

void LRTableGenerator::precomputeFirst() {
    std::vector<std::set<Symbol>> firstSymbolMap(cfg->variableCount());
    for (Variable v = 0; v < cfg->variableCount(); ++v) {
        for (const auto &productionIdx : variableToProductions[v]) {
            Production cfgProduction = cfg->productions[productionIdx];
            if (cfgProduction.body.empty()) continue;
            firstSymbolMap[v].emplace(cfgProduction.body[0]);
        }
    }
    bool noChange = false;
    while (!noChange) {
        noChange = true;
        for (Variable v = 0; v < cfg->variableCount(); ++v) {
            for (const auto &productionIdx : variableToProductions[v]) {
                Production cfgProduction = cfg->productions[productionIdx];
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
        firstTerminalMap[v] = terminalSet;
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

void LRTableGenerator::printProduction(const LRProduction& production) {
    auto cfgProduction = cfg->productions[production.production];
    std::cout << cfg->getVariableName(cfgProduction.variable) << " =>";
    for (int i = 0; i < cfgProduction.body.size(); ++i) {
        if (i == production.dotIdx) {
            std::cout << " .";
        }
        std::cout << " " << cfg->getSymbolName(cfgProduction.body[i]);
    }
    std::cout << " , ";
    for (Terminal t: production.lookAhead) {
        std::string terminalName;
        if (cfg->terminalCount() == t) { // end of string
            terminalName = "$";
        } else {
            terminalName = cfg->getTerminalName(t);
        }
        std::cout << terminalName << " | ";
    }
    std::cout << std::endl;
}

void LRTableGenerator::printProductions(const std::set<LRProduction>& productions) {
    for (const auto &item: productions) {
        printProduction(item);
    }
}

void LRTableGenerator::generateState(int currentState, const LRState& stateID) {
    states.emplace_back(stateID);

    std::set<LRProduction> stateProductions = stateID.initialProductions;
    closure(stateID.initialProductions, stateProductions);

    // // debug
    // std::cout << "State: " << currentState << std::endl;
    // printProductions(stateProductions);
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
            lrTable.setReductions(currentState,p.lookAhead, cfgProduction);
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
        lrTable.setSymbolTransition(currentState, nextSymbol, newStateIdx);
    }
}

void LRTableGenerator::closure(const LRProduction& production, std::set<LRProduction>& result) {
    Production cfgProduction = cfg->productions[production.production];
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