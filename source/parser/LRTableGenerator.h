//
// Created by goeie on 11/18/2024.
//

#ifndef MB_PROJECT_LRTABLEGENERATOR_H
#define MB_PROJECT_LRTABLEGENERATOR_H


#include <vector>
#include "CFG.h"


using State = size_t;
class LRTable {
public:
    enum class ActionType {
        NONE,
        SHIFT,
        REDUCE,
        ACCEPT,
    };

    class Action {
    public:
        ActionType actionType;
        int value;
        static Action shift(State state);

        [[nodiscard]] State getShift() const;
        [[nodiscard]] int getProduction() const;
    };

    struct entry {
    private:
        std::vector<Action> actions;
        std::vector<State> gotos;

    public:
        Action& action(Terminal terminal);
        State& gotoVariable(Variable variable);
    };

public:
    std::vector<entry> entries;

    [[nodiscard]] int nrOfStates() const;
    Action getAction(State state, Terminal terminal);
    State getGoto(State state, Variable variable);
    void setAction(State state, Terminal terminal, State newState);
    void setSymbol(State state, Symbol symbol, State newState);

    void setReduction(State state, Terminal terminal, int productionIdx);

    void setReductions(State state, const std::set<Terminal> &terminals, int productionIdx);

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
