#include <cassert>
#include <iostream>
#include <fstream>
#include "LRTable.h"
#include "CFG/CFG.h"

using namespace Grammar;

void LRTable::ensureTableSize(State state) {
    entries.reserve(state + 1);
    for (size_t i = nrOfStates(); i <= state; ++i) {
        entries.emplace_back(nrOfGotos, nrOfActions);
    }
}

State LRTable::Action::getShift() const {
    assert(actionType == ActionType::SHIFT);
    return value;
}


LRTable::Action LRTable::Action::shift(State state) {
    return LRTable::Action(ActionType::SHIFT, state);
}

LRTable::Action LRTable::Action::reduce(size_t reductionIdx) {
    return  Action {ActionType::REDUCE, static_cast<int32_t>(reductionIdx)};
}

LRTable::Action LRTable::Action::accept() {
    return Action {ActionType::ACCEPT, 0};
}
LRTable::Action::Action(LRTable::ActionType actionType, int32_t value) : value(value), actionType(actionType) {}

LRTable::Reduction LRTable::Action::getReduction(const LRTable &table) const {
    assert(actionType == ActionType::REDUCE);
    return table.reductions[value];
}

size_t LRTable::Action::getReductionIdx() const {
    assert(actionType == ActionType::REDUCE);
    return value;
}

LRTable::Action::Action(): actionType(ActionType::NONE), value(0) {}

bool LRTable::Action::isNone() const {
    return actionType == ActionType::NONE;
}


LRTable::Action& LRTable::Entry::action(Terminal terminal) {
    return actions[terminal];
}

State& LRTable::Entry::gotoVariable(Variable variable) {
    return gotos[variable];
}

LRTable::Entry::Entry(size_t nrOfGotos, size_t nrOfActions) {
    actions = std::vector<Action>(nrOfActions);
    gotos = std::vector<State>(nrOfGotos, -1);
}

int *LRTable::Entry::gotoData() {
    return gotos.data();
}

LRTable::Action *LRTable::Entry::actionData() {
    return actions.data();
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

bool LRTable::setSymbolTransition(State state, Symbol symbol, State newState) {
    ensureTableSize(state);
    if (symbol.type == Grammar::SymbolType::TERMINAL) {
        Action& action = entries[state].action(symbol.value);
        if (!action.isNone()) return false;
        action = Action::shift(newState);
    } else {
        entries[state].gotoVariable(symbol.value) = newState;
    }
    return true;
}

bool LRTable::setReductionAction(State state, Terminal terminal, size_t reductionIdx) {
    ensureTableSize(state);
    Action& action = entries[state].action(terminal);
    if (!action.isNone()) return false;
    action = Action::reduce(reductionIdx);
    return true;
}

bool LRTable::setReductionActions(State state, const std::set<Grammar::Terminal> &terminals, size_t reductionIdx) {
    bool errors = false;
    for (const Terminal &t: terminals) {
        if (!setReductionAction(state, t, reductionIdx)) {
            errors = true;
        }
    }
    return !errors;
}

void LRTable::setAccept(State state, Terminal terminal) {
    ensureTableSize(state);
    entries[state].action(terminal) = Action::accept();
}

LRTable::LRTable(size_t nrOfVariables, size_t nrOfTerminals) : nrOfGotos(nrOfVariables),
                                                               nrOfActions(nrOfTerminals + 1) {}

LRTable::LRTable() : LRTable(0, 0){}


void LRTable::printTable(std::vector<std::string>& variableNames, std::vector<std::string>& terminalNames) {
    printTableEntry("STATE");
    for (const auto &t : terminalNames) {
        printTableEntry(t);
    }
    std::cout << "|"; // double
    for (const auto &v : variableNames) {
        printTableEntry(v);
    }
    std::cout << std::endl;
    for (State s = 0; s < entries.size(); ++s) {
        std::cout << std::endl;

        printTableEntry(std::to_string(s));
        auto stateEntry = entries[s];

        for (Terminal t = 0; t < terminalNames.size(); ++t) {
            auto action = stateEntry.action(t);
            std::string toPrint;
            if (action.isNone()) {
                toPrint = "";
            } else if (action.actionType == ActionType::ACCEPT) {
                toPrint = "accept";
            } else if (action.actionType == ActionType::SHIFT) {
                toPrint = "s" + std::to_string(action.getShift());
            } else if (action.actionType == ActionType::REDUCE) {
                auto reduction = action.getReduction(*this);
                toPrint = "r(" + variableNames[static_cast<unsigned long long int>(reduction.getVariable())] + ", " + std::to_string(reduction.getSize()) + ")";
            }
            printTableEntry(toPrint);
        }

        std::cout << "|"; // double
        for (Variable v = 0; v < variableNames.size(); ++v) {
            std::string toPrint;

            auto gto = stateEntry.gotoVariable(v);
            if (gto >= 0) {
                toPrint = std::to_string(gto);
            }
            printTableEntry(toPrint);
        }
    }
}

void LRTable::printTableEntry(const std::string& value) {
    static size_t COLUMN_LENGTH = 27;
    size_t leftOver = COLUMN_LENGTH - value.size();
    std::cout << std::string(leftOver / 2, ' ') << value << std::string(leftOver / 2 + (leftOver % 2 != 0 ? 1 : 0), ' ') << "|";
}

void LRTable::save(std::ofstream& outputStream) const {
    outputStream.write((char*) &nrOfActions, sizeof(nrOfActions));
    outputStream.write((char*) &nrOfGotos, sizeof(nrOfGotos));

    size_t nrOfEntries = entries.size();
    outputStream.write((char*) &nrOfEntries, sizeof(size_t));

    size_t nrOfReductions = reductions.size();
    outputStream.write((char*) &nrOfReductions, sizeof(size_t));
    outputStream.write((char*) reductions.data(), sizeof(Reduction) * reductions.size());

    for (auto &entry : entries) {
        outputStream.write((char*) entry.gotos.data(), sizeof(int) * nrOfGotos);
        outputStream.write((char*) entry.actions.data(), sizeof(Action) * nrOfActions);
    }
}

LRTable LRTable::load(std::ifstream &inputStream) {
    LRTable table;
    inputStream.read((char*) &table.nrOfActions, sizeof(table.nrOfActions));
    inputStream.read((char*) &table.nrOfGotos, sizeof(table.nrOfGotos));

    size_t nrOfEntries;
    inputStream.read((char*) &nrOfEntries, sizeof(size_t));

    size_t nrOfReductions;
    inputStream.read((char*) &nrOfReductions, sizeof(size_t));

    table.reductions.resize(nrOfReductions);
    inputStream.read((char*) table.reductions.data(), sizeof(Reduction) * nrOfReductions);

    table.entries.resize(nrOfEntries, Entry(table.nrOfGotos, table.nrOfActions)); // data should not have to be initialized but it's not possible to create a vector without initializing the data.
    for (auto &entry : table.entries) {
        inputStream.read((char*) entry.gotoData(), sizeof(int) * table.nrOfGotos);
        inputStream.read((char*) entry.actionData(), sizeof(Action) * table.nrOfActions);
    }

    return table;
}

void LRTable::setReductions(std::vector<Reduction> &reductions) {
    LRTable::reductions = reductions;
}

const std::vector<LRTable::Entry> &LRTable::getEntries() const { return entries; }

VariableType LRTable::Reduction::getVariable() const {
    return (VariableType) toVariable;
}

size_t LRTable::Reduction::getSize() const {
    return size;
}

LRTable::Reduction::Reduction() : toVariable(-1), size(-1) {}

LRTable::Reduction::Reduction(size_t toVariable, size_t size) : toVariable(toVariable), size(size) {}
