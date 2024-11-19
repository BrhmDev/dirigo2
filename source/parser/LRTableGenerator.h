//
// Created by goeie on 11/18/2024.
//

#ifndef MB_PROJECT_LRTABLEGENERATOR_H
#define MB_PROJECT_LRTABLEGENERATOR_H


#include <vector>
#include "CFG.h"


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

        [[nodiscard]] int getShift() const;
        [[nodiscard]] int getProduction() const;
    };

    struct entry {
    private:
        std::vector<Action> actions;
        std::vector<int> jumps;

    public:
        Action& action(int terminal);
        int& jump(int variable);
    };

public:
    std::vector<entry> entries;

    [[nodiscard]] int nrOfStates() const;
    Action getAction(int state, int terminal);
    int getJump(int state, int variable);
    void setAction(int state, Terminal terminal, int newState);
    void setSymbol(int state, Symbol symbol, int newState);

    void setReduction(int state, Terminal terminal, int productionIdx);
};

class LRTableGenerator {
    class StateProduction {
    public:
        int dotIdx;
        int production;
        std::vector<Terminal> lookAhead;

        bool operator==(const StateProduction& rhs) const;
    };

    struct LRState {
        StateProduction stateProduction; // every state can be uniquely identified by its first production


        bool operator==(const LRState& rhs) const;
    };

    // using LRTransitionTable = std::map<LRState, std::vector<std::pair<Symbol, LRState>>>;

    CFG cfg;
    // LRTransitionTable transitionTable;
    LRTable lrTable;
    std::vector<LRState> states;
    int stateCount;
    std::vector<std::vector<int>> variableToProductions;
    std::vector<std::vector<int>> variableToLeftMostProductions;

    LRTable generateTable(CFG& cfg);

    void generateTable(int state);

    std::vector<int> getLeftMostProductions(Symbol s);

    void getLeftMostProductionsRecursive(std::vector<int> &result, std::set<Variable> &variablesChecked, Symbol s);

    int generateTable(StateProduction &stateProduction);
};


#endif //MB_PROJECT_LRTABLEGENERATOR_H
