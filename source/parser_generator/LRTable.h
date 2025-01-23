#ifndef MB_PROJECT_LRTABLE_H
#define MB_PROJECT_LRTABLE_H

#include <cstdint>
#include <vector>
#include <set>
#include "CFG/CFG.h"

using State = int32_t;

enum class TokenType;
using VariableType = size_t;

class LRTable {
public:
    LRTable();

    enum class ActionType {
        NONE,
        SHIFT,
        REDUCE,
        ACCEPT,
    };

    class Reduction {
        size_t toVariable{};
        size_t size{};
    public:
        Reduction();

        Reduction(size_t toVariable, size_t size);

        [[nodiscard]] VariableType getVariable() const;
        [[nodiscard]] size_t getSize() const;
    };

    class Action {
    private:
        uint32_t value;

        explicit Action(ActionType actionType, int32_t value);

    public:
        Action();

        ActionType actionType;

        static Action shift(State state);
        static Action reduce(size_t reductionIdx);
        static Action accept();

        [[nodiscard]] bool isNone() const;
        [[nodiscard]] State getShift() const;
        [[nodiscard]] Reduction getReduction(const LRTable& table) const;
        [[nodiscard]] size_t getReductionIdx() const;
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
    std::vector<Reduction> reductions;
    std::vector<Entry> entries;

    void ensureTableSize(State state);

public:
    size_t nrOfGotos;
    size_t nrOfActions;

    explicit LRTable(size_t nrOfVariables, size_t nrOfTerminals);

    [[nodiscard]] size_t nrOfStates() const;

    Action getAction(State state, TokenType tokenType);

    State getGoto(State state, VariableType variable);

    [[nodiscard]] const std::vector<Entry> &getEntries() const;

    bool setSymbolTransition(State state, Grammar::Symbol symbol, State newState);

    bool setReductionAction(State state, Grammar::Terminal terminal, size_t reductionIdx);

    bool setReductionActions(State state, const std::set<Grammar::Terminal> &terminals, size_t reductionIdx);

    void setAccept(State state, Grammar::Terminal terminal);

    void setReductions(std::vector<Reduction>& reductions);

    static void printTableEntry(const std::string &value);

    void printTable(std::vector<std::string> &variableNames, std::vector<std::string> &terminalNames);

    void save(std::ofstream &outputStream) const;
    static LRTable load(std::ifstream& inputStream);
};

#endif //MB_PROJECT_LRTABLE_H
