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

LRTable::Action LRTable::Action::reduce(Grammar::Production& p) {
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

bool LRTable::setReduction(State state, Terminal terminal, Grammar::Production& p) {
    ensureTableSize(state);
    Action& action = entries[state].action(terminal);
    if (!action.isNone()) return false;
    action = Action::reduce(p);
    return true;
}

bool LRTable::setReductions(State state, const std::set<Terminal>& terminals, Grammar::Production& p) {
    bool errors = false;
    for (const Terminal &t: terminals) {
        if (!setReduction(state, t, p)) {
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
                auto reduction = action.getReduction();
                toPrint = "r(" + variableNames[static_cast<unsigned long long int>(std::get<0>(reduction))] + ", " + std::to_string(std::get<1>(reduction)) + ")";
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
    static size_t COLUMN_LENGTH = 25;
    size_t leftOver = COLUMN_LENGTH - value.size();
    std::cout << std::string(leftOver / 2, ' ') << value << std::string(leftOver / 2 + (leftOver % 2 != 0 ? 1 : 0), ' ') << "|";
}

void LRTable::save(std::ofstream& outputStream) const {

    LRTable lrTable;
    outputStream.write((char*) &nrOfActions, sizeof(nrOfActions));
    outputStream.write((char*) &nrOfGotos, sizeof(nrOfGotos));

    size_t nrOfEntries = entries.size();
    outputStream.write((char*) &nrOfEntries, sizeof(size_t));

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


    table.entries.resize(nrOfEntries, Entry(table.nrOfGotos, table.nrOfActions)); // data should not have to be initialized but it's not possible to create a vector without initializing the data.
    for (auto &entry : table.entries) {
        inputStream.read((char*) entry.gotoData(), sizeof(int) * table.nrOfGotos);
        inputStream.read((char*) entry.actionData(), sizeof(Action) * table.nrOfActions);
    }

    return table;
}
