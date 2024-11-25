
#ifndef MB_PROJECT_LRTABLEGENERATOR_H
#define MB_PROJECT_LRTABLEGENERATOR_H


#include <vector>
#include "CFG.h"


using State = int32_t;
class LRTable {
public:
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
        [[nodiscard]] std::tuple<Variable, size_t> getReduction() const;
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

    Action getAction(State state, Terminal terminal);

    State getGoto(State state, Variable variable);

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
    CFG cfg;
    // LRTransitionTable transitionTable;
    LRTable lrTable;
    std::vector<LRState> states;
    int stateCount;
    std::vector<std::vector<int>> variableToProductions;
    std::vector<std::vector<int>> variableToLeftMostProductions;
    std::set<Variable> nullableVariables;

    std::map<Variable, std::set<Terminal>> firstMap;

    Terminal endOfInput;
    Variable augmentedStart;

    std::set<Terminal> first(int i, const std::vector<Symbol> &symbols, const std::set<Terminal> &defaultAhead);


    void
    first(int i, const std::vector<Symbol> &symbols, std::set<Terminal> &result,
          const std::set<Terminal> &defaultAhead);


    void closure(const LRProduction &production, std::set<LRProduction> &result);

    void closure(const std::set<LRProduction> &productions, std::set<LRProduction> &result);

    void generateState(int currentState, const LRState &stateID);

public:
    LRTable generateTable(CFG& cfg);

    void precomputeFirst();
};


#endif //MB_PROJECT_LRTABLEGENERATOR_H
