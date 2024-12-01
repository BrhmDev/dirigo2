
#ifndef MB_PROJECT_LRTABLEGENERATOR_H
#define MB_PROJECT_LRTABLEGENERATOR_H


#include <vector>
#include "CFG/CFG.h"


enum class TokenType;
enum class VariableType;

using State = int32_t;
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
};

class LRTableGenerator {
    class LRProduction {
    public:
        int dotIdx;
        int production;
        std::set<Terminal> lookAhead;

        bool operator==(const LRProduction& rhs) const;
        bool operator< (const LRProduction& rhs) const;
    };

    struct LRState {
        std::set<LRProduction> initialProductions; // every state can be uniquely identified by its initial productions


        bool operator==(const LRState& rhs) const;
    };

private:
    CFG* cfg;
    LRTable lrTable;
    std::vector<LRState> states;
    int stateCount;
    std::vector<std::vector<int>> variableToProductions;
    std::set<Variable> nullableVariables;

    std::map<Variable, std::set<Terminal>> firstTerminalMap;

    Terminal endOfInput;
    Variable augmentedStart;

    std::set<Terminal> first(int i, const std::vector<Symbol> &symbols, const std::set<Terminal> &defaultAhead);


    void
    first(int i, const std::vector<Symbol> &symbols, std::set<Terminal> &result,
          const std::set<Terminal> &defaultAhead);


    void closure(const LRProduction &production, std::set<LRProduction> &result);

    void closure(const std::set<LRProduction> &productions, std::set<LRProduction> &result);

    void generateState(int currentState, const LRState &stateID);

    void precomputeFirst();

    void printProduction(const LRProduction &production);

    void printProductions(const std::set<LRProduction> &productions);
public:
    LRTable generateTable(CFG& cfg);
};


#endif //MB_PROJECT_LRTABLEGENERATOR_H
