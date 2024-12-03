

#include <cstdint>
#include <vector>
#include <set>
#include "CFG/CFG.h"

#ifndef MB_PROJECT_LRTABLE_H
#define MB_PROJECT_LRTABLE_H

#endif //MB_PROJECT_LRTABLE_H

using State = int32_t;

enum class TokenType;
enum class VariableType;

class LRTable {
public:
    LRTable();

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
        static Action reduce(Grammar::Production &p);
        static Action accept();

        [[nodiscard]] bool isNone() const;
        [[nodiscard]] State getShift() const;
        [[nodiscard]] std::tuple<VariableType, size_t> getReduction() const;
    };

    struct Entry {
        friend class LRTable;
    private:
        std::vector<Action> actions;
        std::vector<State> gotos;

    public:
        explicit Entry(size_t nrOfGotos, size_t nrOfActions);

        Action& action(Grammar::Terminal terminal);
        State& gotoVariable(Grammar::Variable variable);

        int* gotoData();
        Action* actionData();
    };

private:
    std::vector<Entry> entries;

    void ensureTableSize(State state);

public:
    size_t nrOfGotos;
    size_t nrOfActions;

    explicit LRTable(size_t nrOfVariables, size_t nrOfTerminals);

    [[nodiscard]] size_t nrOfStates() const;

    Action getAction(State state, TokenType tokenType);

    State getGoto(State state, VariableType variable);

    bool setSymbolTransition(State state, Grammar::Symbol symbol, State newState);

    bool setReduction(State state, Grammar::Terminal terminal, Grammar::Production &p);

    bool setReductions(State state, const std::set<Grammar::Terminal> &terminals, Grammar::Production &p);

    void setAccept(State state, Grammar::Terminal terminal);

    static void printTableEntry(const std::string &value);

    void printTable(std::vector<std::string> &variableNames, std::vector<std::string> &terminalNames);

    void save(std::ofstream &outputStream) const;
    static LRTable load(std::ifstream& inputStream);
};
