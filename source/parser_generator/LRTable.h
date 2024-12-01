

#include <cstdint>
#include <vector>
#include <set>
#include "CFG/CFG.h"

#ifndef MB_PROJECT_LRTABLE_H
#define MB_PROJECT_LRTABLE_H

#endif //MB_PROJECT_LRTABLE_H

using State = int32_t;

using Variable = uint16_t;
using Terminal = uint16_t;

enum class TokenType;
enum class VariableType;

class LRTable {
public:
    LRTable();

private:

    enum class ActionType {
        NONE,
        SHIFT,
        REDUCE,
        ACCEPT,
    };

    class Action {
    private:
        uint32_t value;

        explicit Action(ActionType actionType, int32_t value);

    public:
        Action();

        ActionType actionType;

        static Action shift(State state);
        static Action reduce(Production &p);
        static Action accept();

        [[nodiscard]] bool isNone() const;
        [[nodiscard]] State getShift() const;
        [[nodiscard]] std::tuple<VariableType, size_t> getReduction() const;
    };

    struct Entry {
    private:
        std::vector<Action> actions;
        std::vector<State> gotos;

    public:
        explicit Entry(size_t nrOfVariables, size_t nrOfTerminals);

        Action& action(Terminal terminal);
        State& gotoVariable(Variable variable);
    };

    std::vector<Entry> entries;

    void ensureTableSize(State state);

public:
    size_t nrOfVariables;
    size_t nrOfTerminals;

    explicit LRTable(size_t nrOfVariables, size_t nrOfTerminals);

    [[nodiscard]] size_t nrOfStates() const;

    Action getAction(State state, TokenType tokenType);

    State getGoto(State state, VariableType variable);

    void setSymbolTransition(State state, Symbol symbol, State newState);

    void setReduction(State state, Terminal terminal, Production &p);

    void setReductions(State state, const std::set<Terminal> &terminals, Production &p);

    void setAccept(State state, Terminal terminal);

    static void printTableEntry(const std::string &value);

    void printTable(std::vector<std::string> &variableNames, std::vector<std::string> &terminalNames);
};
